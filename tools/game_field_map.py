#!/usr/bin/env python3
"""Deterministic Game TU queue + per-class struct field-access mapper.

Helps cheap/automated decomp workers write clean, idiomatic C++ classes without
pointer-arithmetic hacks by extracting inferred `this` member offsets directly
from PowerPC load/store instructions in build/SLSEXJ/obj/.

Usage:
  python tools/game_field_map.py --queue --out build/game_tu_queue.json
  python tools/game_field_map.py --tu Event/MotionData
"""

from __future__ import annotations

import argparse
import json
import re
import struct
from collections import Counter, defaultdict
from pathlib import Path
from typing import Dict, List, Tuple

REPORT_PATH = Path("build/SLSEXJ/report.json")
OBJ_DIR = Path("build/SLSEXJ/obj")

# PPC load/store opcodes -> (C++ type hint, byte size, rw)
LS_OPCODES: Dict[int, Tuple[str, int, str]] = {
    32: ("u32/s32/ptr", 4, "r"),   # lwz
    34: ("u8/bool", 1, "r"),       # lbz
    36: ("u32/s32/ptr", 4, "w"),   # stw
    38: ("u8/bool", 1, "w"),       # stb
    40: ("u16", 2, "r"),           # lhz
    42: ("s16", 2, "r"),           # lha
    44: ("u16/s16", 2, "w"),       # sth
    48: ("float", 4, "r"),         # lfs
    50: ("double", 8, "r"),        # lfd
    52: ("float", 4, "w"),         # stfs
    54: ("double", 8, "w"),        # stfd
}


def _sign16(v: int) -> int:
    return v - 0x10000 if v >= 0x8000 else v


def analyze_obj_this_offsets(obj_path: Path) -> Dict[int, Counter]:
    """Scan .text functions in obj_path for loads/stores relative to `this` (r3 or mr rX, r3)."""
    data = obj_path.read_bytes()
    if len(data) < 52 or data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 2:
        return {}

    e_shoff, _, _, _, _, e_shentsize, e_shnum, e_shstrndx = struct.unpack_from(">IIHHHHHH", data, 32)
    sections = [struct.unpack_from(">IIIIIIIIII", data, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    shstr_off = sections[e_shstrndx][4]

    def sec_name(idx: int) -> str:
        noff = shstr_off + sections[idx][0]
        end = data.find(b"\x00", noff)
        return data[noff:end].decode("latin1") if end != -1 else ""

    text_idx = next((i for i in range(e_shnum) if sec_name(i) == ".text"), None)
    symtab_idx = next((i for i, sh in enumerate(sections) if sh[1] == 2), None)
    if text_idx is None or symtab_idx is None:
        return {}

    text_off, text_size = sections[text_idx][4], sections[text_idx][5]
    text_bytes = data[text_off : text_off + text_size]
    s_off, s_size, _, _, _, s_entsize = sections[symtab_idx][4:10]
    s_entsize = s_entsize or 16

    offsets: Dict[int, Counter] = defaultdict(Counter)

    for pos in range(s_off, s_off + s_size, s_entsize):
        _, st_value, st_size, st_info, _, st_shndx = struct.unpack_from(">IIIBBH", data, pos)
        if st_shndx != text_idx or (st_info & 0xF) != 2 or st_size < 4:
            continue
        if st_value + st_size > len(text_bytes):
            continue

        # Track which GPRs currently hold `this` (starts as {3})
        this_regs = {3}
        n_insns = st_size // 4
        for j in range(n_insns):
            w = struct.unpack_from(">I", text_bytes, st_value + j * 4)[0]
            op = (w >> 26) & 0x3F
            rd = (w >> 21) & 0x1F
            ra = (w >> 16) & 0x1F
            rb = (w >> 11) & 0x1F

            # mr rA, rS  (or rA, rS, rS -> op=31, xo=444, rS=rd, rB=rd)
            if op == 31 and ((w >> 1) & 0x3FF) == 444 and rd == rb:
                if rd in this_regs:
                    this_regs.add(ra)
                else:
                    this_regs.discard(ra)
                continue

            # bl (call clobbers volatile r3)
            if op == 18 and (w & 1):
                this_regs.discard(3)
                continue

            # Load/Store D-form
            if op in LS_OPCODES:
                imm = _sign16(w & 0xFFFF)
                typ, sz, rw = LS_OPCODES[op]
                if ra in this_regs and 0 <= imm < 0x2000:
                    offsets[imm][typ] += 1
                # Load clobbers destination GPR (not FPR)
                if rw == "r" and op < 48:
                    this_regs.discard(rd)
                continue

            # Any other integer instruction writing rD (simple heuristic)
            if op in (14, 15, 24, 28, 31) and rd != 0:
                if op == 31:
                    this_regs.discard(rd)
                else:
                    this_regs.discard(rd)

    return offsets


def build_game_queue() -> List[dict]:
    data = json.loads(REPORT_PATH.read_text(encoding="utf-8"))
    queue = []
    for u in data.get("units", []):
        meta = u.get("metadata") or {}
        if "game" not in (meta.get("progress_categories") or []):
            continue
        m = u.get("measures") or {}
        tf = int(m.get("total_functions", 0))
        mf = int(m.get("matched_functions", 0))
        tc = int(m.get("total_code", 0))
        if tf == 0 or mf >= tf:
            continue
        fns = u.get("functions") or []
        max_fn = max((int(f.get("size", 0)) for f in fns), default=0)
        name = u.get("name", "").removeprefix("main/")
        # Tier by max function size: leaf/small (<=256B), medium (<=768B), large (>768B)
        tier = "easy" if max_fn <= 256 else ("medium" if max_fn <= 768 else "hard")
        queue.append(
            {
                "unit": name,
                "source": meta.get("source_path", ""),
                "tier": tier,
                "unmatched_funcs": tf - mf,
                "total_funcs": tf,
                "total_bytes": tc,
                "max_fn_bytes": max_fn,
            }
        )
    queue.sort(key=lambda x: (x["max_fn_bytes"], x["total_bytes"]))
    return queue


def main() -> int:
    ap = argparse.ArgumentParser(description="Game TU bottom-up queue & inferred `this` field map.")
    ap.add_argument("--queue", action="store_true", help="Print & write bottom-up Game TU queue")
    ap.add_argument("--out", type=Path, default=Path("build/game_tu_queue.json"))
    ap.add_argument("--tu", metavar="UNIT", help="Print inferred `this` member offsets for a TU (e.g. Event/MotionData)")
    args = ap.parse_args()

    if args.queue:
        q = build_game_queue()
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_text(json.dumps(q, indent=2), encoding="utf-8")
        by_tier = Counter(x["tier"] for x in q)
        print(f"Game TU queue: {len(q)} unmatched TUs -> {dict(by_tier)} (wrote {args.out})")
        for item in q[:20]:
            print(
                f"  [{item['tier']:6s}] {item['unmatched_funcs']:2d} fns | "
                f"max={item['max_fn_bytes']:4d}B | tot={item['total_bytes']:5d}B | {item['unit']}"
            )
        return 0

    if args.tu:
        unit = args.tu.replace("\\", "/").removeprefix("src/").removeprefix("main/")
        for sfx in (".cpp", ".c", ".o"):
            unit = unit.removesuffix(sfx)
        obj_path = OBJ_DIR / f"{unit}.o"
        if not obj_path.exists():
            print(f"Object not found: {obj_path}")
            return 1
        offs = analyze_obj_this_offsets(obj_path)
        print(f"=== Inferred `this` field accesses for {unit} ===")
        if not offs:
            print("  (no direct `this` loads/stores detected)")
            return 0
        for off in sorted(offs):
            types = ", ".join(f"{t}x{c}" for t, c in offs[off].most_common())
            print(f"  +0x{off:04X}: {types}")
        return 0

    ap.print_help()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
