#!/usr/bin/env python3
"""
Match RSO symbol names onto recovered DOL vtables.

Uses LastWorld_tools.rso from your own disc (same engine, carries a symbol table):
- RSO exports of the form __vt__<class> give class vtables whose slots point to
  named functions -> exact slot->name mapping for shared classes.
- RSO imports/exports of the form <method>__<class> give the method name set per
  class (used when no exact vtable match exists).

Reads:  build/SLSEXJ/rtti.json (from tools/recover_rtti.py)
Writes: build/SLSEXJ/rtti_names.json

Usage: python tools/match_rso.py <path to LastWorld_tools.rso>
"""
import argparse
import json
import os
import re
import struct
import subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

RTTI_PATH = Path("build/SLSEXJ/rtti.json")
OUT_PATH = Path("build/SLSEXJ/rtti_names.json")
DTK_PATH = Path("build/tools/dtk.exe" if os.name == "nt" else "build/tools/dtk")

TEXT_OFF, TEXT_SIZE = 0x140, 0xBB7F4
DATA_OFF, DATA_SIZE = 0xC3898, 0x9364


def parse_rso(path: Path):
    d = path.read_bytes()

    def cstr(off):
        e = d.find(b"\x00", off)
        return d[off:e].decode("latin1", "replace")

    exp_off, exp_size, exp_name_off = struct.unpack(">III", d[0x40:0x4C])
    imp_off, imp_size, imp_name_off = struct.unpack(">III", d[0x4C:0x58])
    int_rel_off, int_rel_size = struct.unpack(">II", d[0x30:0x38])

    exports = []
    for i in range(exp_size // 16):
        no, off, si, h = struct.unpack(">4I", d[exp_off + i * 16: exp_off + i * 16 + 16])
        exports.append((cstr(exp_name_off + no), si, off))
    imports = []
    for i in range(imp_size // 12):
        no, off, si = struct.unpack(">3I", d[imp_off + i * 12: imp_off + i * 12 + 12])
        imports.append((cstr(imp_name_off + no), off, si))
    relocs = {}
    for i in range(int_rel_size // 12):
        off, idt, tgt = struct.unpack(">3I", d[int_rel_off + i * 12: int_rel_off + i * 12 + 12])
        relocs[off] = (idt, tgt)
    return d, exports, imports, relocs


def demangle(name: str) -> str:
    """Demangle a CodeWarrior name via dtk."""
    r = subprocess.run([str(DTK_PATH), "demangle", name],
                       capture_output=True, text=True, timeout=30)
    out = r.stdout.strip()
    return out if out and "error" not in out.lower() else name


def main():
    ap = argparse.ArgumentParser(description="Match the names of LastWorld_tools.rso onto the vtables of the DOL.")
    ap.add_argument("rso", type=Path, help="path to LastWorld_tools.rso")
    args = ap.parse_args()

    rtti = json.loads(RTTI_PATH.read_text())["classes"]
    d, exports, imports, relocs = parse_rso(args.rso)

    exp_by_addr = {(si, o): n for n, si, o in exports}
    imp_names = [n for n, _, _ in imports]
    all_names = [n for n, _, _ in exports] + imp_names

    # demangle in parallel
    print(f"demangling {len(all_names)} names...")
    demangled = {}
    with ThreadPoolExecutor(max_workers=8) as ex:
        for raw, plain in zip(all_names, ex.map(demangle, all_names)):
            demangled[raw] = plain
    print("done")

    # ---- RSO vtables: __vt__ exports in .data, slots resolved via relocs ----
    rso_vtables = {}  # class name -> [slot names]
    def resolve_slot(foff):
        """Return the raw (mangled) export name for a relocated vtable slot."""
        if foff not in relocs:
            return None
        idt, tgt = relocs[foff]
        sec = idt >> 8
        return exp_by_addr.get((sec, tgt))

    for n, si, off in exports:
        if not n.startswith("__vt__") or si != 5:
            continue
        plain = demangled.get(n, n)
        # extract class name: "<class>::__vt" or "<class>::<...>"
        m = re.match(r"^(.*)::__vt(?:able)?$", plain)
        if not m:
            continue
        cls = m.group(1)
        base = DATA_OFF + off
        slots = []
        # slot 0 = typeinfo, slot 1 = offset; methods from +8
        for i in range(2, 256):
            foff = base + i * 4
            name = resolve_slot(foff)
            if name is None:
                break
            slots.append(name)
        if len(slots) >= 2:
            rso_vtables.setdefault(cls, slots)
    print(f"RSO vtables with named slots: {len(rso_vtables)}")

    # ---- method name sets per class from imports+exports ----------------
    PREFIXES = re.compile(r"^(?:\.dwarf(?:_line|_loc|_pubnames|_type)?|@(?:STRING|LOCAL)@[^.]*\.)")
    methods_by_class = {}
    for raw in all_names:
        clean = PREFIXES.sub("", raw)
        plain = demangled.get(raw, raw)
        m = re.match(r"^(.*)::([^:(]+)\(", plain)
        if not m:
            continue
        cls, meth = m.group(1), m.group(2)
        if meth in ("__vt", "__vtable") or meth.startswith("."):
            continue
        # drop ctor/dtor-like from the candidate pool (handled separately)
        if meth.startswith("__ct") or meth == cls.rpartition("::")[2]:
            continue
        methods_by_class.setdefault(cls, set()).add(meth)
    print(f"classes with method-name sets: {len(methods_by_class)}")

    # ---- apply to DOL classes ----
    matched_vt = 0
    matched_methods = 0
    out = []
    for c in rtti:
        cls = c["name"]
        entry = dict(c)
        entry["methods"] = []
        if "vtable_methods" not in c:
            out.append(entry)
            continue
        addrs = c["vtable_methods"]
        mangled = [None] * len(addrs)
        # exact: RSO vtable with same class + count
        rv = rso_vtables.get(cls)
        if rv and len(rv) == len(addrs):
            mangled = rv
            matched_vt += 1
            matched_methods += len(addrs)
        elif rv:
            # partial: match by name set
            pass
        mset = methods_by_class.get(cls, set())
        sorted_mset = sorted(mset)
        for i, a in enumerate(addrs):
            mname = mangled[i]
            exact = mname is not None
            dname = demangled.get(mname, mname) if mname else None
            if not exact and sorted_mset:
                dname = sorted_mset[i % len(sorted_mset)]
            entry["methods"].append({
                "addr": a, "name": dname, "mangled": mname,
                "exact": exact,
                "candidates": sorted_mset if not exact else [],
            })
        out.append(entry)

    OUT_PATH.write_text(json.dumps({"classes": out}, indent=1))
    print(f"DOL classes: {len(out)}")
    print(f"exact vtable slot matches: {matched_vt} classes, {matched_methods} methods")
    for c in out[:12]:
        nm = sum(1 for m in c["methods"] if m["name"])
        print(f"  {c['name']}: {nm}/{len(c['methods'])} named methods @{c.get('vtable', 0):#x}")
    print(f"wrote {OUT_PATH}")


if __name__ == "__main__":
    main()
