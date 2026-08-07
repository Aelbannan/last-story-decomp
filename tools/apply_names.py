#!/usr/bin/env python3
"""
Apply recovered names to config/SLSEXJ/symbols.txt.

For every exact-matched vtable method (address -> RSO mangled name), rename the
fn_XXXX symbol to the mangled name. Guards:
- only touches symbols that are still fn_XXXX
- skips tiny shared stubs (<= 8 bytes) which are reused by many classes
- skips names that would collide with an existing symbol

Run: python3 tools/apply_names.py && ninja
"""
import json
import re
from pathlib import Path

RTTI_NAMES = Path("build/SLSEXJ/rtti_names.json")
SYMBOLS = Path("config/SLSEXJ/symbols.txt")

STUB_SIZE = 8


def main():
    data = json.loads(RTTI_NAMES.read_text())
    symbols = SYMBOLS.read_text()

    # current fn_XXXX -> line index
    func_sizes = {}
    lines = symbols.splitlines()
    for line in lines:
        m = re.search(r'^(fn_[0-9A-Fa-f]+) = \.text:0x([0-9A-Fa-f]+);.*?size:0x([0-9A-Fa-f]+)', line)
        if m:
            func_sizes[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))

    existing = set()
    for line in lines:
        m = re.match(r"^(\S+) = ", line)
        if m:
            existing.add(m.group(1))

    renamed = 0
    skipped = {"stub": 0, "already_named": 0, "collision": 0}
    for cls in data["classes"]:
        for m in cls.get("methods", []):
            mangled = m.get("mangled")
            addr = m.get("addr")
            if not mangled or not addr:
                continue
            fn_name = f"fn_{addr:08X}"
            if fn_name not in func_sizes:
                skipped["already_named"] += 1
                continue
            a, size = func_sizes[fn_name]
            if size <= STUB_SIZE:
                skipped["stub"] += 1
                continue
            if mangled in existing:
                skipped["collision"] += 1
                continue
            # rename: fn_XXXX = ... -> mangled = ... (keep rest of line)
            old_line = next(l for l in lines if l.startswith(fn_name + " = "))
            new_line = mangled + old_line[len(fn_name):]
            symbols = symbols.replace(old_line, new_line)
            existing.add(mangled)
            renamed += 1

    SYMBOLS.write_text(symbols)
    print(f"renamed {renamed} symbols")
    print(f"skipped: {skipped}")
    print(f"wrote {SYMBOLS}")


if __name__ == "__main__":
    main()
