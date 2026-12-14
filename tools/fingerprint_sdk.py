#!/usr/bin/env python3
"""Deterministic PowerPC opcode fingerprinter for bulk-matching SDK/NW4R/MSL/DWC.

Parses ELF relocatable objects (.o) directly in pure Python (no external deps),
masks out relocation-bearing immediates and branch displacements, hashes each
function's normalized instruction stream, and matches reference .o files against
build/SLSEXJ/obj/.

Usage:
  # 1. Index our DOL's split objects and show stats
  python tools/fingerprint_sdk.py stats

  # 2. Match pre-compiled reference .o files against our DOL
  python tools/fingerprint_sdk.py match <ref_obj_dir> --out build/sdk_matches.json

  # 3. Compile reference C/C++ sources with our local mwcc and match them
  python tools/fingerprint_sdk.py compile-and-match <ref_src_dir> -I <inc1> -I <inc2> --mw Wii/1.3
"""

from __future__ import annotations

import argparse
import hashlib
import json
import struct
import subprocess
import sys
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor, as_completed
from dataclasses import dataclass
from pathlib import Path
from typing import Dict, List, Optional, Tuple

TARGET_OBJ_DIR = Path("build/SLSEXJ/obj")
COMPILERS_DIR = Path("build/compilers")

# PowerPC ELF relocation types
R_PPC_ADDR16_LO = 4
R_PPC_ADDR16_HI = 5
R_PPC_ADDR16_HA = 6
R_PPC_REL24 = 10
R_PPC_REL14 = 11
R_PPC_EMB_SDA21 = 109


@dataclass
class FuncFingerprint:
    name: str
    obj_rel: str
    size: int
    n_insns: int
    digest: str
    vaddr: int = 0


def _mask_ppc_word(word: int, reloc_type: Optional[int]) -> int:
    """Zero out relocation-dependent bits and branch displacements."""
    if reloc_type is not None:
        if reloc_type == R_PPC_REL24:
            return word & 0xFC000003
        if reloc_type == R_PPC_REL14:
            return word & 0xFFFF0003
        if reloc_type in (R_PPC_ADDR16_LO, R_PPC_ADDR16_HI, R_PPC_ADDR16_HA):
            return word & 0xFFFF0000
        if reloc_type == R_PPC_EMB_SDA21:
            return word & 0xFFE00000
        return word & 0xFC000000

    # Also mask local branch displacements (b/bl = op 18, bc = op 16)
    op = (word >> 26) & 0x3F
    if op == 18:
        return word & 0xFC000003
    if op == 16:
        return word & 0xFFFF0003
    return word


def parse_elf_functions(obj_path: Path, base_dir: Path) -> List[FuncFingerprint]:
    """Extract normalized PPC function fingerprints from a 32-bit big-endian ELF .o."""
    data = obj_path.read_bytes()
    if len(data) < 52 or data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 2:
        return []

    e_shoff, _, _, _, _, e_shentsize, e_shnum, e_shstrndx = struct.unpack_from(">IIHHHHHH", data, 32)
    sections = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        sh = struct.unpack_from(">IIIIIIIIII", data, off)
        sections.append(sh)  # (name, type, flags, addr, offset, size, link, info, addralign, entsize)

    if e_shstrndx >= len(sections):
        return []
    shstr_off = sections[e_shstrndx][4]

    def sec_name(idx: int) -> str:
        noff = shstr_off + sections[idx][0]
        end = data.find(b"\x00", noff)
        return data[noff:end].decode("latin1") if end != -1 else ""

    text_idx = None
    symtab_idx = None
    rela_text_idx = None
    for i, sh in enumerate(sections):
        name = sec_name(i)
        if name == ".text":
            text_idx = i
        elif sh[1] == 2:  # SHT_SYMTAB
            symtab_idx = i
        elif name == ".rela.text":
            rela_text_idx = i

    if text_idx is None or symtab_idx is None:
        return []

    text_off, text_size = sections[text_idx][4], sections[text_idx][5]
    text_bytes = data[text_off : text_off + text_size]

    # Map .text byte offset -> relocation type
    relocs: Dict[int, int] = {}
    if rela_text_idx is not None:
        r_off, r_size, _, _, _, r_entsize = sections[rela_text_idx][4:10]
        r_entsize = r_entsize or 12
        for pos in range(r_off, r_off + r_size, r_entsize):
            r_offset, r_info, _ = struct.unpack_from(">IIi", data, pos)
            relocs[r_offset & ~3] = r_info & 0xFF

    s_off, s_size, s_link, _, _, s_entsize = sections[symtab_idx][4:10]
    s_entsize = s_entsize or 16
    str_off = sections[s_link][4]

    def sym_name(noff: int) -> str:
        end = data.find(b"\x00", str_off + noff)
        return data[str_off + noff : end].decode("latin1") if end != -1 else ""

    rel_path = obj_path.relative_to(base_dir).as_posix()
    out: List[FuncFingerprint] = []

    for pos in range(s_off, s_off + s_size, s_entsize):
        st_name, st_value, st_size, st_info, _, st_shndx = struct.unpack_from(">IIIBBH", data, pos)
        st_type = st_info & 0xF
        if st_shndx != text_idx or st_type != 2 or st_size < 4 or (st_size % 4) != 0:
            continue
        if st_value + st_size > len(text_bytes):
            continue
        name = sym_name(st_name)
        if not name or name.startswith("."):
            continue

        n_insns = st_size // 4
        masked = bytearray(st_size)
        for j in range(n_insns):
            ioff = st_value + j * 4
            word = struct.unpack_from(">I", text_bytes, ioff)[0]
            mword = _mask_ppc_word(word, relocs.get(ioff))
            struct.pack_into(">I", masked, j * 4, mword)

        digest = hashlib.sha256(masked).hexdigest()[:16]
        out.append(FuncFingerprint(name=name, obj_rel=rel_path, size=st_size, n_insns=n_insns, digest=digest))

    return out


def index_obj_dir(obj_dir: Path, min_insns: int = 1) -> List[FuncFingerprint]:
    objs = sorted(obj_dir.rglob("*.o"))
    fps: List[FuncFingerprint] = []
    for o in objs:
        for fp in parse_elf_functions(o, obj_dir):
            if fp.n_insns >= min_insns:
                fps.append(fp)
    return fps


def cmd_stats(args: argparse.Namespace) -> int:
    fps = index_obj_dir(args.target_dir, min_insns=args.min_insns)
    by_hash = defaultdict(list)
    for fp in fps:
        by_hash[(fp.n_insns, fp.digest)].append(fp)
    unique = sum(1 for v in by_hash.values() if len(v) == 1)
    print(f"Indexed {len(fps)} functions (min_insns={args.min_insns}) from {args.target_dir}")
    print(f"Unique fingerprints: {unique} / {len(fps)} ({unique * 100.0 / max(1, len(fps)):.1f}%)")
    return 0


def run_match(
    target_dir: Path,
    ref_dir: Path,
    min_insns: int,
    out_json: Optional[Path],
) -> int:
    tgt_fps = index_obj_dir(target_dir, min_insns=min_insns)
    ref_fps = index_obj_dir(ref_dir, min_insns=min_insns)

    tgt_map: Dict[Tuple[int, str], List[FuncFingerprint]] = defaultdict(list)
    for fp in tgt_fps:
        tgt_map[(fp.n_insns, fp.digest)].append(fp)

    exact_1to1 = []
    ambiguous = 0
    matched_tgt_names = set()
    by_ref_tu: Dict[str, int] = defaultdict(int)

    for rfp in ref_fps:
        hits = tgt_map.get((rfp.n_insns, rfp.digest))
        if not hits:
            continue
        if len(hits) == 1:
            t = hits[0]
            if t.name not in matched_tgt_names:
                matched_tgt_names.add(t.name)
                exact_1to1.append(
                    {
                        "target_sym": t.name,
                        "target_obj": t.obj_rel,
                        "ref_sym": rfp.name,
                        "ref_obj": rfp.obj_rel,
                        "size": t.size,
                        "insns": t.n_insns,
                    }
                )
                by_ref_tu[rfp.obj_rel] += 1
        else:
            ambiguous += 1

    total_bytes = sum(x["size"] for x in exact_1to1)
    print(f"Reference functions (>= {min_insns} insns): {len(ref_fps)}")
    print(f"Target functions    (>= {min_insns} insns): {len(tgt_fps)}")
    print(f"Unambiguous 1-to-1 matches: {len(exact_1to1)} functions ({total_bytes:,} bytes)")
    print(f"Ambiguous multi-hits      : {ambiguous}")

    if by_ref_tu:
        print("\nTop matched reference TUs:")
        for tu, cnt in sorted(by_ref_tu.items(), key=lambda x: -x[1])[:25]:
            print(f"  {cnt:4d} funcs  {tu}")

    if out_json:
        out_json.parent.mkdir(parents=True, exist_ok=True)
        out_json.write_text(json.dumps(exact_1to1, indent=2), encoding="utf-8")
        print(f"\nWrote {len(exact_1to1)} matches to {out_json}")
    return 0


def cmd_match(args: argparse.Namespace) -> int:
    return run_match(args.target_dir, args.ref_dir, args.min_insns, args.out)


def cmd_compile_and_match(args: argparse.Namespace) -> int:
    mwcc = COMPILERS_DIR / args.mw / "mwcceppc.exe"
    if not mwcc.exists():
        print(f"Compiler not found: {mwcc}", file=sys.stderr)
        return 1

    src_dir: Path = args.ref_src_dir
    out_obj_dir: Path = args.obj_out
    out_obj_dir.mkdir(parents=True, exist_ok=True)

    sources = sorted(list(src_dir.rglob("*.c")) + list(src_dir.rglob("*.cpp")))
    print(f"Compiling {len(sources)} reference sources with {args.mw}...")

    base_flags = [
        "-nodefaults",
        "-proc",
        "gekko",
        "-align",
        "powerpc",
        "-enum",
        "int",
        "-fp",
        "hardware",
        "-Cpp_exceptions",
        "off",
        "-RTTI",
        "off",
        "-O4,p",
        "-inline",
        "auto",
        "-fp_contract",
        "on",
        "-str",
        "reuse",
        "-enc",
        "SJIS",
        "-nosyspath",
        "-DNDEBUG=1",
    ]
    for inc in args.include:
        base_flags.extend(["-i", str(inc)])
    for d in args.define:
        base_flags.append(f"-D{d}")
    if args.lang:
        base_flags.extend(["-lang", args.lang])
    if args.extra_flags:
        base_flags.extend(args.extra_flags)

    ok = 0
    failed = 0

    def compile_one(src: Path) -> bool:
        rel = src.relative_to(src_dir).with_suffix(".o")
        out_o = out_obj_dir / rel
        out_o.parent.mkdir(parents=True, exist_ok=True)
        r = subprocess.run(
            [str(mwcc), *base_flags, "-c", str(src), "-o", str(out_o)],
            capture_output=True,
            text=True,
        )
        return r.returncode == 0

    with ThreadPoolExecutor(max_workers=args.jobs) as ex:
        futs = [ex.submit(compile_one, s) for s in sources]
        for fut in as_completed(futs):
            if fut.result():
                ok += 1
            else:
                failed += 1

    print(f"Compiled: {ok} ok, {failed} failed")
    return run_match(args.target_dir, out_obj_dir, args.min_insns, args.out)


def main() -> int:
    ap = argparse.ArgumentParser(description="PPC opcode fingerprinter for bulk SDK/NW4R matching.")
    ap.add_argument("--target-dir", type=Path, default=TARGET_OBJ_DIR)
    ap.add_argument("--min-insns", type=int, default=6, help="Minimum instructions per function (default: 6)")
    sub = ap.add_subparsers(dest="cmd", required=True)

    p_stats = sub.add_parser("stats", help="Index target objects and print uniqueness stats")
    p_stats.set_defaults(func=cmd_stats)

    p_match = sub.add_parser("match", help="Match pre-compiled reference .o files against target objects")
    p_match.add_argument("ref_dir", type=Path)
    p_match.add_argument("--out", type=Path, default=None)
    p_match.set_defaults(func=cmd_match)

    p_cm = sub.add_parser("compile-and-match", help="Compile reference C/C++ sources and match against target")
    p_cm.add_argument("ref_src_dir", type=Path)
    p_cm.add_argument("-I", "--include", action="append", default=[], help="Include directory")
    p_cm.add_argument("-D", "--define", action="append", default=[], help="Preprocessor define (e.g. -D _REVOLUTION)")
    p_cm.add_argument("--lang", default=None, help="Language mode (e.g. c99)")
    p_cm.add_argument("--mw", default="Wii/1.3", help="Compiler version (default: Wii/1.3)")
    p_cm.add_argument("--obj-out", type=Path, default=Path("build/ref_objs"))
    p_cm.add_argument("--out", type=Path, default=Path("build/sdk_matches.json"))
    p_cm.add_argument("-j", "--jobs", type=int, default=8)
    p_cm.add_argument("--extra-flags", nargs="*", default=[])
    p_cm.set_defaults(func=cmd_compile_and_match)

    args = ap.parse_args()
    return args.func(args)


if __name__ == "__main__":
    raise SystemExit(main())
