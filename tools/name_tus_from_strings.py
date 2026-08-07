#!/usr/bin/env python3
"""
Recover real TU names from embedded source-file-name strings.

The game embeds __FILE__-style assert strings like "snd_SoundArchive.cpp" in
.rodata. The functions that reference those strings ARE the code of that file.
We attribute functions -> files, group attributed functions into contiguous
runs, and emit them as named TUs in splits.txt.

Name mapping: snd_* -> snd/*, atn_* -> atn/*, OS* -> os/*, else bare name.

Usage: python3 tools/name_tus_from_strings.py && ninja
"""
import bisect
import json
import re
import struct
from pathlib import Path

DOL_PATH = Path("orig/SLSEXJ/sys/main.dol")
SYMBOLS = Path("config/SLSEXJ/symbols.txt")
SPLITS = Path("config/SLSEXJ/splits.txt")

TEXT_LO, TEXT_HI = 0x80004000, 0x8072D2A0
SDA_BASE = 0x808856C0   # _SDA_BASE_  (r13)
SDA2_BASE = 0x808885A0  # _SDA2_BASE_ (r2)
FILE_RE = re.compile(rb"[\x20-\x7e]{5,}\.(cpp|c|h)\b", re.IGNORECASE)


def parse_dol(data):
    h = data[:0x100]
    toff = struct.unpack(">7I", h[0x00:0x1C])
    doff = struct.unpack(">11I", h[0x1C:0x48])
    taddr = struct.unpack(">7I", h[0x48:0x64])
    daddr = struct.unpack(">11I", h[0x64:0x90])
    tsz = struct.unpack(">7I", h[0x90:0xAC])
    dsz = struct.unpack(">11I", h[0xAC:0xD8])
    return [(o, a, s) for (o, a, s) in zip(toff + doff, taddr + daddr, tsz + dsz) if o]


def main():
    data = DOL_PATH.read_bytes()
    secs = parse_dol(data)

    def f2v(f):
        for o, a, s in secs:
            if o <= f < o + s:
                return a + (f - o)
        return None

    def v2f(v):
        for o, a, s in secs:
            if a <= v < a + s:
                return o + (v - a)
        return None

    # file-name strings in the DOL
    file_strings = {}
    for m in FILE_RE.finditer(data):
        s = m.group(0).decode("latin1")
        if s.lower().endswith((".h",)):
            continue  # headers don't name TUs
        v = f2v(m.start())
        if v:
            file_strings.setdefault(s, v)

    # instructions in code
    insns = []
    f = v2f(TEXT_LO)
    fhi = v2f(TEXT_HI)
    while f < fhi:
        insns.append((f2v(f), struct.unpack(">I", data[f:f + 4])[0]))
        f += 4

    # refs: string addr -> set of referencing code vaddrs
    refs = {}
    for name, saddr in file_strings.items():
        varg = saddr - SDA2_BASE  # try r2 (sdata2) first
        r2disp = (varg + 0x8000) & 0xFFFF0000 == 0 and (-0x8000 <= varg <= 0x7FFF)
        varg13 = saddr - SDA_BASE
        r13disp = (-0x8000 <= varg13 <= 0x7FFF)
        for i, (v, w) in enumerate(insns):
            op = w >> 26
            if op == 14 and r2disp and ((w >> 16) & 0x1F) == 2:
                if (w & 0xFFFF) == (varg & 0xFFFF):
                    refs.setdefault(saddr, set()).add(v); continue
            if op == 14 and r13disp and ((w >> 16) & 0x1F) == 13:
                if (w & 0xFFFF) == (varg13 & 0xFFFF):
                    refs.setdefault(saddr, set()).add(v); continue
            if op != 15:
                continue
            rD, imm = (w >> 21) & 0x1F, w & 0xFFFF
            if imm not in (saddr >> 16, (saddr + 0x8000) >> 16):
                continue
            for j in range(i + 1, min(i + 14, len(insns))):
                _v2, w2 = insns[j]
                op2 = w2 >> 26
                if op2 in (14, 24) and ((w2 >> 21) & 0x1F) == rD:
                    lo = w2 & 0xFFFF
                    for ha in (imm, (saddr + 0x8000) >> 16):
                        lo_s = lo - 0x10000 if op2 == 14 and lo >= 0x8000 else lo
                        val = ((ha << 16) + lo_s) & 0xFFFFFFFF
                        if val == saddr:
                            refs.setdefault(saddr, set()).add(v)
                            break
                    break

    # functions: addr -> (name, size)
    funcs = []
    for line in SYMBOLS.read_text().splitlines():
        m = re.search(r"^(\S+) = \.text:0x([0-9A-Fa-f]+);.*?size:0x([0-9A-Fa-f]+)", line)
        if m:
            funcs.append((int(m.group(2), 16), m.group(1), int(m.group(3), 16)))
    funcs.sort()

    def func_of(addr):
        i = bisect.bisect_right(funcs, (addr, "\uffff", 0)) - 1
        if i >= 0:
            a, n, s = funcs[i]
            if a <= addr < a + s:
                return a, n, s
        return None

    # attribute functions to files
    file_funcs = {}  # file -> sorted set of function addresses
    for name, saddr in file_strings.items():
        for v in refs.get(saddr, ()):
            fa = func_of(v)
            if fa:
                file_funcs.setdefault(name, set()).add(fa[0])

    # existing claimed ranges (class TUs) to avoid conflicts
    claimed = []
    for line in SPLITS.read_text().splitlines():
        m = re.match(r"^\t\.text\s+start:(0x[0-9A-Fa-f]+) end:(0x[0-9A-Fa-f]+)", line)
        if m:
            claimed.append((int(m.group(1), 16), int(m.group(2), 16)))

    def convert_name(fname):
        base = fname.rsplit(".", 1)[0]
        if fname.startswith("snd_"):
            return f"snd/{base[4:]}.cpp"
        if fname.startswith("atn_"):
            return f"atn/{base[4:]}.cpp"
        if fname.startswith("OS"):
            return f"os/{fname}"
        return fname

    entries = []
    used_names = set()
    for fname, faddrs in sorted(file_funcs.items()):
        if len(faddrs) < 1:
            continue
        addrs = sorted(faddrs)
        # the original compiled each file as one .o, so its functions were
        # contiguous; merge all attributed functions into a single range
        runs = []
        for a in addrs:
            fa = func_of(a)
            if not fa:
                continue
            end = a + fa[2]
            if runs and a <= runs[-1][1]:
                runs[-1][1] = max(runs[-1][1], end)
            else:
                runs.append([a, end])
        if runs:
            runs = [[runs[0][0], max(e for _, e in runs)]]
        tu = convert_name(fname)
        if tu in used_names:
            print(f"  skip (name already used): {tu}")
            continue
        # check overlap with claimed class TUs
        overlap = any(a < e2 and s2 < b for a, b in runs for s2, e2 in claimed)
        if overlap:
            print(f"  skip (overlaps class TU): {tu}")
            continue
        used_names.add(tu)
        entries.append((tu, runs))
        for a, b in runs:
            claimed.append((a, b))
        print(f"  {fname:32s} -> {tu:32s} {len(addrs)} funcs in {len(runs)} run(s)")

    if not entries:
        print("no renames")
        return

    # rebuild splits.txt: keep header + everything before the marker,
    # then write the string-recovered TUs (idempotent)
    cur = SPLITS.read_text()
    MARK = "// string-recovered TUs"
    if MARK in cur:
        cur = cur[:cur.index(MARK)]
    block = [MARK]
    for tu, runs in sorted(entries, key=lambda e: e[1][0][0]):
        block.append(f"{tu}:")
        for a, b in runs:
            block.append(f"\t.text start:{a:#x} end:{b:#x}")
    SPLITS.write_text(cur.rstrip() + "\n\n" + "\n".join(block) + "\n")
    print(f"wrote {len(entries)} string-recovered TUs to {SPLITS}")


if __name__ == "__main__":
    main()
