#!/usr/bin/env python3
"""Safely apply SDK/NW4R/MSL fingerprint matches to symbols.txt and discover contiguous TUs.

Usage:
  python tools/import_sdk_matches.py --dry-run
  python tools/import_sdk_matches.py --apply-symbols
  python tools/import_sdk_matches.py --report-tus --out build/sdk_tus.json
"""

from __future__ import annotations

import argparse
import json
import re
from collections import Counter, defaultdict
from pathlib import Path
from typing import Dict, List, Tuple

SYMBOLS_PATH = Path("config/SLSEXJ/symbols.txt")
SPLITS_PATH = Path("config/SLSEXJ/splits.txt")
SDK_MIN_ADDR = 0x80575000

MATCH_FILES = [
    ("RVL_SDK", Path("build/rvl_matches.json")),
    ("OGWS_RVL", Path("build/ogws_rvl_matches.json")),
    ("nw4r", Path("build/nw4r_matches.json")),
    ("PowerPC_EABI_Support", Path("build/msl_matches.json")),
    ("GameSpy", Path("build/gs_matches.json")),
]


def load_symbols() -> Tuple[List[str], Dict[str, Tuple[int, int, int]], set[str]]:
    """Return (lines, sym_name -> (line_idx, addr, size), all_names)."""
    lines = SYMBOLS_PATH.read_text(encoding="utf-8").splitlines()
    sym_map: Dict[str, Tuple[int, int, int]] = {}
    all_names: set[str] = set()
    for idx, line in enumerate(lines):
        m = re.match(r"^(\S+)\s*=\s*\.text:(0x[0-9a-fA-F]+);.*size:(0x[0-9a-fA-F]+)", line)
        if m:
            name = m.group(1)
            all_names.add(name)
            sym_map[name] = (idx, int(m.group(2), 16), int(m.group(3), 16))
        else:
            m2 = re.match(r"^(\S+)\s*=", line)
            if m2:
                all_names.add(m2.group(1))
    return lines, sym_map, all_names


def load_existing_split_ranges() -> List[Tuple[int, int, str]]:
    text = SPLITS_PATH.read_text(encoding="utf-8")
    ranges: List[Tuple[int, int, str]] = []
    cur = None
    for line in text.splitlines():
        if line and not line[0].isspace() and line.endswith(":"):
            cur = line[:-1]
        elif cur and ".text" in line and "start:" in line:
            m = re.search(r"start:(0x[0-9a-fA-F]+)\s+end:(0x[0-9a-fA-F]+)", line)
            if m:
                ranges.append((int(m.group(1), 16), int(m.group(2), 16), cur))
    return ranges


def main() -> int:
    ap = argparse.ArgumentParser(description="Apply safe SDK symbol renames and find contiguous SDK TUs.")
    ap.add_argument("--dry-run", action="store_true", help="Show planned renames without writing")
    ap.add_argument("--apply-symbols", action="store_true", help="Apply safe renames to config/SLSEXJ/symbols.txt")
    ap.add_argument("--report-tus", action="store_true", help="Report contiguous SDK TUs ready to import")
    ap.add_argument("--out", type=Path, default=Path("build/sdk_tus.json"))
    args = ap.parse_args()

    lines, sym_map, all_names = load_symbols()

    # Load all matches and filter to SDK region >= 0x80575000
    all_matches = []
    ref_sym_counts: Counter = Counter()
    for lib_name, path in MATCH_FILES:
        if not path.exists():
            continue
        for item in json.loads(path.read_text(encoding="utf-8")):
            tsym = item["target_sym"]
            info = sym_map.get(tsym)
            if not info:
                continue
            _, addr, sz = info
            if addr < SDK_MIN_ADDR:
                continue
            item["lib"] = lib_name
            item["addr"] = addr
            item["size"] = sz
            all_matches.append(item)
            ref_sym_counts[item["ref_sym"]] += 1

    # Safe renames: unnamed fn_*, unique ref_sym, not already in symbols.txt
    renames: Dict[str, Tuple[int, str]] = {}
    used_new_names = set(all_names)
    for m in all_matches:
        tsym = m["target_sym"]
        rsym = m["ref_sym"]
        if not tsym.startswith("fn_"):
            continue
        if ref_sym_counts[rsym] != 1:
            continue
        if rsym in used_new_names:
            continue
        # Skip compiler-generated local labels or suspicious static names
        if rsym.startswith("@") or rsym.startswith("."):
            continue
        line_idx = sym_map[tsym][0]
        renames[tsym] = (line_idx, rsym)
        used_new_names.add(rsym)

    print(f"SDK-region (>= 0x{SDK_MIN_ADDR:08X}) 1-to-1 matches: {len(all_matches)}")
    print(f"Safe unnamed fn_* -> SDK symbol renames: {len(renames)}")

    if args.apply_symbols and not args.dry_run:
        for tsym, (line_idx, rsym) in renames.items():
            lines[line_idx] = lines[line_idx].replace(f"{tsym} =", f"{rsym} =", 1)
        SYMBOLS_PATH.write_text("\n".join(lines) + "\n", encoding="utf-8")
        print(f"Applied {len(renames)} renames to {SYMBOLS_PATH}")

    if args.report_tus or args.dry_run:
        # Build sorted list of all DOL .text functions for contiguity check
        all_funcs = sorted((addr, addr + sz, name) for name, (_, addr, sz) in sym_map.items())
        existing_splits = load_existing_split_ranges()

        def overlaps_existing(lo: int, hi: int) -> bool:
            return any(not (hi <= s or lo >= e) for s, e, _ in existing_splits)

        by_tu = defaultdict(list)
        for m in all_matches:
            by_tu[(m["lib"], m["ref_obj"])].append(m)

        clean_tus = []
        for (lib_name, ref_obj), items in sorted(by_tu.items()):
            items.sort(key=lambda x: x["addr"])
            # Reject scattered matches (max span > 64KB or density < 50% of functions in span)
            lo = items[0]["addr"]
            hi = items[-1]["addr"] + items[-1]["size"]
            if hi - lo > 0x10000:
                continue
            if overlaps_existing(lo, hi):
                continue
            span_funcs = [f for f in all_funcs if lo <= f[0] < hi]
            if not span_funcs:
                continue
            coverage = len(items) / len(span_funcs)
            # Require at least 2 matched funcs and >= 75% of functions in span matched
            if len(items) >= 2 and coverage >= 0.75:
                clean_tus.append(
                    {
                        "lib": lib_name,
                        "ref_obj": ref_obj,
                        "start": f"0x{lo:08X}",
                        "end": f"0x{hi:08X}",
                        "size": hi - lo,
                        "matched_funcs": len(items),
                        "span_funcs": len(span_funcs),
                        "coverage": round(coverage * 100.0, 1),
                    }
                )

        clean_tus.sort(key=lambda x: int(x["start"], 16))
        tot_f = sum(x["matched_funcs"] for x in clean_tus)
        tot_b = sum(x["size"] for x in clean_tus)
        print(f"\nContiguous, non-overlapping SDK TUs (>= 2 funcs, >= 75% span coverage): {len(clean_tus)}")
        print(f"  Total: {tot_f} matched funcs, {tot_b:,} bytes")
        for t in clean_tus[:30]:
            print(
                f"  {t['start']}-{t['end']} ({t['size']:6d} B)  "
                f"{t['matched_funcs']:2d}/{t['span_funcs']:2d} ({t['coverage']:5.1f}%)  "
                f"{t['lib']}/{t['ref_obj']}"
            )
        if args.report_tus:
            args.out.parent.mkdir(parents=True, exist_ok=True)
            args.out.write_text(json.dumps(clean_tus, indent=2), encoding="utf-8")
            print(f"\nWrote {len(clean_tus)} contiguous TUs to {args.out}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
