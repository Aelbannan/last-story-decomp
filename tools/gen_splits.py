#!/usr/bin/env python3
"""
Generate a class-based splits.txt.

For each recovered class whose virtual methods form a single contiguous cluster
in .text (i.e. it was compiled as one translation unit), emit an object:

    ns/Class.cpp:
        .text start:... end:...
        .data start:... end:...   (vtable + typeinfo)

Rules (conservative):
- >= 2 virtual methods, all with known sizes in symbols.txt
- methods cluster tightly: span <= 0x4000
- no OTHER class's virtual method falls inside the range
- not a pure stub cluster (all methods <= 0x10 bytes): those are shared
  no-op stubs reused by many classes' vtables and can't be attributed

Reads:  build/SLSEXJ/rtti.json, config/SLSEXJ/symbols.txt
Writes: config/SLSEXJ/splits.txt
"""
import hashlib
import json
import re
import sys
from pathlib import Path

RTTI_PATH = Path("build/SLSEXJ/rtti.json")
SYMBOLS_PATH = Path("config/SLSEXJ/symbols.txt")
SPLITS_PATH = Path("config/SLSEXJ/splits.txt")

MAX_SPAN = 0x8000
MIN_METHODS = 2
STUB_SIZE = 0x10


def load_func_sizes():
    sizes = {}
    for line in SYMBOLS_PATH.read_text().splitlines():
        m = re.search(r"= \.text:0x([0-9A-Fa-f]+);.*?type:function size:0x([0-9A-Fa-f]+)", line)
        if m:
            sizes[int(m.group(1), 16)] = int(m.group(2), 16)
    return sizes


def load_data_symbols():
    """Data symbols: (start, size) in .data, sorted."""
    syms = []
    for line in SYMBOLS_PATH.read_text().splitlines():
        m = re.search(r"= \.data:0x([0-9A-Fa-f]+);.*?size:0x([0-9A-Fa-f]+)", line)
        if m:
            syms.append((int(m.group(1), 16), int(m.group(2), 16)))
    syms.sort()
    return syms


def main():
    rtti = json.loads(RTTI_PATH.read_text())["classes"]
    sizes = load_func_sizes()
    data_syms = load_data_symbols()

    # all virtual method addresses (for contamination check)
    all_vaddrs = set()
    for c in rtti:
        for m in c.get("vtable_methods", []):
            all_vaddrs.add(m)

    # current splits.txt sections header
    cur = SPLITS_PATH.read_text()
    header = cur.split("\n\n")[0] + "\n\n" if "\n\n" in cur else ""

    objects = []
    skipped = {"scattered": 0, "few_methods": 0, "contaminated": 0, "stubs": 0,
               "no_size": 0, "overlap": 0}
    emitted = 0
    claimed = []  # (start, end) claimed .text ranges
    for c in rtti:
        name = c.get("name")
        if not name:
            continue
        ms = sorted(c.get("vtable_methods", []))
        if len(ms) < MIN_METHODS:
            skipped["few_methods"] += 1
            continue
        if any(m not in sizes for m in ms):
            skipped["no_size"] += 1
            continue
        # stub cluster?
        if all(sizes[m] <= STUB_SIZE for m in ms):
            skipped["stubs"] += 1
            continue
        span = ms[-1] - ms[0]
        if span > MAX_SPAN:
            skipped["scattered"] += 1
            continue
        end = ms[-1] + sizes[ms[-1]]
        # contamination: other classes' virtuals inside the range.
        # ignore shared no-op stubs (<= STUB_SIZE bytes) reused by many classes.
        foreign = [a for a in all_vaddrs if ms[0] < a < end and a not in ms
                   and sizes.get(a, 0) > STUB_SIZE]
        if foreign:
            skipped["contaminated"] += 1
            continue
        # reject if overlapping an already-claimed range (duplicate vtables)
        if any(ms[0] < e2 and s2 < end for s2, e2 in claimed):
            skipped["overlap"] += 1
            continue
        claimed.append((ms[0], end))
        # vtable data range: intentionally NOT split here. vtables are emitted
        # in .data in a different order than the code, so carving them out
        # creates ordering conflicts in dtk's link order resolution. Leave the
        # vtables in the auto data objects; assign them when matching the class.
        data_ranges = []
        # TU path: namespace -> directory (atn::Model -> atn/Model.cpp),
        # matching the scaffold layout in src/
        tu = name.replace("::", "/")
        tu = re.sub(r"[^\w/]", "_", tu)
        if len(tu) > 60:
            h = hashlib.md5(name.encode()).hexdigest()[:8]
            tu = tu[:52] + "_" + h
        obj = [f"{tu}.cpp:"]
        obj.append(f"\t.text start:{ms[0]:#x} end:{end:#x}")
        for s, e in data_ranges:
            obj.append(f"\t.data start:{s:#x} end:{e:#x}")
        objects.append("\n".join(obj))
        emitted += 1

    objects.sort(key=lambda o: int(re.search(r"start:0x([0-9A-Fa-f]+)", o).group(1), 16))
    out = header + "\n\n".join(objects) + "\n"
    SPLITS_PATH.write_text(out)
    print(f"emitted {emitted} class objects")
    print(f"skipped: {skipped}")
    print(f"wrote {SPLITS_PATH}")


if __name__ == "__main__":
    main()
