#!/usr/bin/env python3
"""
Generate C++ scaffold files (headers + stub implementations) from the recovered
RTTI/vtable data and RSO-matched method names.

Reads:  build/SLSEXJ/rtti_names.json
Writes:
    include/scaffold/<ns>/<Class>.h   class declaration w/ virtual methods
    src/scaffold/<ns>/<Class>.cpp     stub implementations (TODO bodies)
    build/SLSEXJ/vtable_method_map.txt  addr -> Class::method map
"""
import hashlib
import json
import re
from pathlib import Path

IN_PATH = Path("build/SLSEXJ/rtti_names.json")
INC_DIR = Path("include")
SRC_DIR = Path("src")
MAP_PATH = Path("build/SLSEXJ/vtable_method_map.txt")
SPLITS_PATH = Path("config/SLSEXJ/splits.txt")


def tu_name_for_class(name: str):
    """splits.txt object name for a class (matches gen_splits.py)."""
    tu = name.replace("::", "/")
    tu = re.sub(r"[^\w/]", "_", tu)
    if len(tu) > 60:
        h = hashlib.md5(name.encode()).hexdigest()[:8]
        tu = tu[:52] + "_" + h
    return tu + ".cpp"


def active_tu_names():
    """Set of object names in splits.txt (e.g. 'atn/DLAllocator.cpp')."""
    tus = set()
    for line in SPLITS_PATH.read_text().splitlines():
        m = re.match(r"^([\w/]+\.(?:cpp|c)):$", line.strip())
        if m:
            tus.add(m.group(1))
    return tus

BOOL_METHODS = re.compile(r"^(Is|Has|Can|Contains|Check|Enable)", re.I)
NUM_METHODS = re.compile(r"(Num|Size|Count|Number|Index)$", re.I)
VOID_METHODS = re.compile(
    r"^(Set|Add|Remove|Clear|Draw|Play|Stop|Update|Execute|Calc|Init|Load|Save|"
    r"Delete|Destroy|Start|End|Pause|Resume|Close|Open|Push|Pop|Release|Bind|"
    r"Unbind|Create|Build|Register|Change|Reset|Free|Alloc|Move|Fade|Copy|"
    r"Assign|Print|Format|Throw|Apply|Equip|SetTask|Group|Import|Export)", re.I)
PTR_METHODS = re.compile(r"^(Get|Find|Create)", re.I)


def guess_return(name: str) -> str:
    if not name or name.startswith("~") or name.startswith("operator"):
        return None
    if BOOL_METHODS.match(name):
        return "bool"
    if NUM_METHODS.search(name):
        return "unsigned int"
    if VOID_METHODS.match(name):
        return "void"
    if PTR_METHODS.match(name):
        return "void*"
    return "int"


def split_args(args: str):
    """Split 'int, atn::Task*, std::pair<int,float>' on top-level commas."""
    parts = []
    depth = 0
    cur = []
    for ch in args:
        if ch in "<(":
            depth += 1
        elif ch in ">)":
            depth -= 1
        if ch == "," and depth == 0:
            parts.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    if cur:
        parts.append("".join(cur).strip())
    return [p for p in parts if p]


def parse_sig(name: str):
    """From a demangled 'Class::Method(args)' -> (class, method, args_str)."""
    m = re.match(r"^(.*)::([^:(]+)\((.*)\)\s*(const)?\s*$", name)
    if not m:
        return None
    return m.group(1), m.group(2), m.group(3), m.group(4) == "const"


def ns_parts(ns: str):
    return [p for p in ns.split("::") if p]


def sanitize(name: str):
    return re.sub(r"[^\w]", "_", name)


def sanitize_cpp(name: str):
    """Keep '::' (valid C++ inside namespaces); mangle only template chars."""
    return re.sub(r"[^\w:]", "_", name) if name else name


def gen_header(cls_name: str, cls: dict, extra_vtables=None):
    ns, _, leaf = cls_name.rpartition("::")
    parts = ns_parts(ns)
    inc_guard = "SCAFFOLD_" + "_".join(sanitize(p) for p in parts + [leaf]).upper()
    out = [f"// Auto-generated scaffold for {cls_name}",
           f"// primary vtable: 0x{cls.get('vtable', 0):X}  ({cls.get('virtual_count', 0)} virtuals)",
           f"// base:    {cls.get('base_name') or 'unknown'}"]
    if extra_vtables:
        out.append("// secondary vtables (multiple inheritance): "
                   + ", ".join(f"0x{v:X}" for v in extra_vtables))
    out += ["#pragma once",
            f"#ifndef {inc_guard}",
            f"#define {inc_guard}",
            ""]
    # include base class header so the class is self-contained
    base = cls.get("base_name")
    if base and base != cls_name:
        if "::" not in base:
            base = ns + "::" + base if ns else base  # qualify with class ns
        bns, _, bleaf = base.rpartition("::")
        bpath = "/".join([sanitize(x) for x in ns_parts(bns)] + [sanitize(bleaf) + ".h"])
        bfull = INC_DIR / bpath
        if not bfull.exists():
            # minimal stub for a base class we never recovered
            bfull.parent.mkdir(parents=True, exist_ok=True)
            guard = "STUB_" + re.sub(r"[^\w]", "_", bpath).upper()
            stub = [f"// Auto-generated stub header for {base} (base of {cls_name})",
                    "#pragma once", f"#ifndef {guard}", f"#define {guard}", ""]
            for p in ns_parts(bns):
                stub.append(f"namespace {sanitize(p)} {{")
            stub.append(f"class {sanitize(bleaf)} {{")
            stub.append("public:")
            stub.append(f"    virtual ~{sanitize(bleaf)}();")
            stub.append("};")
            for p in reversed(ns_parts(bns)):
                stub.append(f"}}  // namespace {sanitize(p)}")
            stub.append("")
            stub.append(f"#endif  // {guard}")
            bfull.write_text("\n".join(stub) + "\n")
        out.append(f'#include "{bpath}"')
        out.append("")
    # forward-declare types used in method signatures
    ftypes = set()
    tpl_types = set()
    for m in cls.get("methods", []):
        sig = parse_sig(m.get("name")) if m.get("name") else None
        if not sig:
            continue
        for t in split_args(sig[2]):
            for fm in re.finditer(r"((?:[A-Za-z_]\w*::)+)?([A-Za-z_]\w*)(<[^<>]*>)?", t):
                base = fm.group(2)
                if not base or base in ("int", "float", "double", "char", "bool",
                                        "long", "short", "unsigned", "signed",
                                        "void", "wchar_t", "size_t", "const",
                                        "struct", "class", "enum", "volatile"):
                    continue
                full = (fm.group(1) or "") + base
                if full.startswith(("std::", "boost::", "Metrowerks::")):
                    continue
                if fm.group(3):
                    tpl_types.add(full)
                else:
                    ftypes.add(full)
    for ty in sorted(ftypes):
        tparts = ty.split("::")
        indent = ""
        for tp in tparts[:-1]:
            out.append(f"{indent}namespace {sanitize(tp)} {{")
            indent += "    "
        out.append(f"{indent}class {sanitize(tparts[-1])};")
        for tp in reversed(tparts[:-1]):
            indent = indent[4:]
            out.append(f"{indent}}}  // namespace {sanitize(tp)}")
    for ty in sorted(tpl_types):
        tparts = ty.split("::")
        indent = ""
        for tp in tparts[:-1]:
            out.append(f"{indent}namespace {sanitize(tp)} {{")
            indent += "    "
        out.append(f"{indent}template <class T> class {sanitize(tparts[-1])};")
        for tp in reversed(tparts[:-1]):
            indent = indent[4:]
            out.append(f"{indent}}}  // namespace {sanitize(tp)}")
    if ftypes or tpl_types:
        out.append("")
    for p in parts:
        out.append(f"namespace {sanitize(p)} {{")
    base = cls.get("base_name")
    if base and "::" not in base and ns:
        base = ns + "::" + base
    base_str = f" : public {sanitize_cpp(base)}" if base and base != cls_name else ""
    out.append(f"class {sanitize_cpp(leaf)}{base_str} {{")
    out.append("public:")
    all_cands = sorted({c for m in cls.get("methods", []) for c in m.get("candidates", [])})
    if all_cands:
        out.append(f"    // candidate method names: {', '.join(all_cands)}")
    for i, m in enumerate(cls.get("methods", [])):
        name = m.get("name")
        addr = m["addr"]
        exact = m.get("exact")
        sig = parse_sig(name) if name else None
        if sig:
            _c, meth, args, is_const = sig
            if meth.startswith("~"):
                out.append(f"    virtual ~{sanitize_cpp(leaf)}();  // slot {i} 0x{addr:X}")
                continue
            ret = guess_return(meth) or "int"
            params = split_args(args)
            pdecl = ", ".join(f"{p} p{j}" for j, p in enumerate(params)) or "void"
            cv = " const" if is_const else ""
            tag = "" if exact else "  // unverified slot->name"
            out.append(f"    virtual {ret} {sanitize(meth)}({pdecl}){cv};  // slot {i} 0x{addr:X}{tag}")
        else:
            out.append(f"    virtual void vfunc{i}();  // slot {i} 0x{addr:X}")
    out.append("};")
    for p in reversed(parts):
        out.append(f"}}  // namespace {sanitize(p)}")
    out.append("")
    out.append(f"#endif  // {inc_guard}")
    return "\n".join(out) + "\n"


def gen_cpp(cls_name: str, cls: dict, inc_rel: str):
    ns, _, leaf = cls_name.rpartition("::")
    parts = ns_parts(ns)
    out = [f"// Auto-generated scaffold for {cls_name}",
           f"// vtable: 0x{cls.get('vtable', 0):X}",
           f'#include "{inc_rel}"',
           ""]
    for p in parts:
        out.append(f"namespace {sanitize(p)} {{")
    for i, m in enumerate(cls.get("methods", [])):
        name = m.get("name")
        addr = m["addr"]
        sig = parse_sig(name) if name else None
        if sig:
            _c, meth, args, is_const = sig
            if meth.startswith("~"):
                out.append(f"// slot {i} 0x{addr:X}")
                out.append(f"{sanitize_cpp(leaf)}::~{sanitize_cpp(leaf)}() {{ /* TODO */ }}")
                out.append("")
                continue
            ret = guess_return(meth) or "int"
            params = split_args(args)
            pdecl = ", ".join(f"{p} p{j}" for j, p in enumerate(params)) or "void"
            cv = " const" if is_const else ""
            out.append(f"// slot {i} 0x{addr:X}")
            out.append(f"{ret} {sanitize_cpp(leaf)}::{sanitize(meth)}({pdecl}){cv} {{ /* TODO */ }}")
        else:
            cand = m.get("candidates") or []
            note = f"  // candidates: {', '.join(sorted(cand))}" if cand else ""
            out.append(f"// slot {i} 0x{addr:X}{note}")
            out.append(f"void {sanitize_cpp(leaf)}::vfunc{i}() {{ /* TODO */ }}")
        out.append("")
    for p in reversed(parts):
        out.append(f"}}  // namespace {sanitize(p)}")
    return "\n".join(out) + "\n"


CFG_PATH = Path("build/SLSEXJ/config.json")
ASM_DIR = Path("build/SLSEXJ/asm")


def gen_auto_cpp(unit_name: str, funcs):
    ext = ".h"
    rel = unit_name if unit_name.endswith((".cpp", ".c")) else unit_name + ".cpp"
    hname = rel[:-4] + ".h" if rel.endswith(".cpp") else rel[:-2] + ".h"
    out = [f"// Auto-generated scaffold for {unit_name}",
           f"// {len(funcs)} functions in this translation unit",
           f'#include "{hname}"',
           ""]
    for addr, fname, size in funcs:
        out.append(f"// {fname} @ {addr:#x} size {size:#x}")
        out.append(f"void {fname}() {{ /* TODO */ }}")
        out.append("")
    return "\n".join(out) + "\n"


def parse_asm_functions(unit_name: str):
    """(addr, fn_name, size) list from build/SLSEXJ/asm/<unit>.s"""
    last = unit_name.rsplit("/", 1)[-1]
    stem = unit_name[:unit_name.rindex(".")] if "." in last else unit_name
    path = ASM_DIR / (stem + ".s")
    if not path.exists():
        return []
    funcs = []
    for line in path.read_text().splitlines():
        m = re.match(r"^# \.\w+:0x[0-9A-F]+ \| (0x[0-9A-F]+) \| size: (0x[0-9A-F]+)$", line)
        if m:
            addr = int(m.group(1), 16)
            size = int(m.group(2), 16)
            # next line is .fn <name>,
            nxt = None
            funcs.append((addr, None, size))
            continue
        m2 = re.match(r"^\.fn (\S+),", line)
        if m2 and funcs and funcs[-1][1] is None:
            addr, _, size = funcs[-1]
            funcs[-1] = (addr, m2.group(1), size)
    # drop gap_*/pad_* padding stubs (alignment filler, not real functions)
    return [f for f in funcs if f[1] and not f[1].startswith(("gap_", "pad_"))]


DEMANGLE_CACHE = {}


def demangle_name(name: str) -> str:
    if name not in DEMANGLE_CACHE:
        import subprocess
        r = subprocess.run(["build/tools/dtk", "demangle", name],
                           capture_output=True, text=True, timeout=30)
        out = r.stdout.strip()
        DEMANGLE_CACHE[name] = out if out and "error" not in out.lower() else name
    return DEMANGLE_CACHE[name]


def prototype_for(name: str, addr: int, size: int):
    """C++ declaration for a function: real signature if mangled, else stub."""
    if "__Q" in name or re.match(r"^[A-Za-z_][\w]*__", name):
        d = demangle_name(name)
        sig = parse_sig(d)
        if sig:
            _c, meth, args, is_const = sig
            ret = guess_return(meth) or "void"
            params = split_args(args)
            pdecl = ", ".join(f"{p} p{j}" for j, p in enumerate(params)) or ""
            cv = " const" if is_const else ""
            return f"{ret} {sanitize(name)}({pdecl}){cv};"
    return f"void {sanitize(name)}();"


def collect_forward_types(funcs):
    """Qualified type names used in prototypes (skip std/boost/Metrowerks)."""
    types = set()
    for _addr, name, _size in funcs:
        if "__Q" not in name:
            continue
        d = demangle_name(name)
        sig = parse_sig(d)
        if not sig:
            continue
        for t in split_args(sig[2]):
            for m in re.finditer(r"([A-Za-z_]\w*::)+[A-Za-z_]\w*", t):
                ty = m.group(0)
                if ty.startswith(("std::", "boost::", "Metrowerks::")):
                    continue
                if "<" in ty or ">" in ty:
                    continue
                types.add(ty)
    return sorted(types)


def gen_tu_header(unit_name: str, funcs):
    ns = "/".join(unit_name.split("/")[:-1])
    leaf = unit_name.split("/")[-1]
    guard = "TU_" + re.sub(r"[^\w]", "_", unit_name).upper()
    out = [f"// Auto-generated header for {unit_name}",
           f"// {len(funcs)} functions",
           "#pragma once",
           f"#ifndef {guard}",
           f"#define {guard}",
           ""]
    ftypes = collect_forward_types(funcs)
    for ty in ftypes:
        parts = ty.split("::")
        indent = ""
        for p in parts[:-1]:
            out.append(f"{indent}namespace {sanitize(p)} {{")
            indent += "    "
        out.append(f"{indent}class {sanitize(parts[-1])};")
        for p in reversed(parts[:-1]):
            indent = indent[4:]
            out.append(f"{indent}}}  // namespace {sanitize(p)}")
    if ftypes:
        out.append("")
    cur_ns = None
    for addr, name, size in funcs:
        # group by top-level namespace
        ns_name = None
        if "__Q" in name:
            d = demangle_name(name)
            if "::" in d:
                ns_name = d.split("::")[0]
        if ns_name != cur_ns:
            if cur_ns is not None:
                out.append(f"}}  // namespace {cur_ns}")
                out.append("")
            if ns_name:
                out.append(f"namespace {sanitize(ns_name)} {{")
            cur_ns = ns_name
        out.append(f"// {name} @ {addr:#x} size {size:#x}")
        out.append(prototype_for(name, addr, size))
        out.append("")
    if cur_ns is not None:
        out.append(f"}}  // namespace {cur_ns}")
        out.append("")
    out.append(f"#endif  // {guard}")
    return "\n".join(out) + "\n"


def main():
    data = json.loads(IN_PATH.read_text())
    classes = data["classes"]
    inc_dir = INC_DIR / "."
    src_dir = SRC_DIR / "."

    # group by class name; primary = most virtuals
    by_name = {}
    for cls in classes:
        if "vtable" not in cls:
            continue
        name = cls["name"] or f"Unknown_0x{cls.get('typeinfo', 0):X}"
        by_name.setdefault(name, []).append(cls)
    tus = active_tu_names()
    grouped = []
    for name, entries in by_name.items():
        entries.sort(key=lambda c: -c.get("virtual_count", 0))
        primary = entries[0]
        extras = [e["vtable"] for e in entries[1:]]
        # base fallback: any entry with a known base
        if not primary.get("base_name"):
            for e in entries:
                if e.get("base_name"):
                    primary["base_name"] = e["base_name"]
                    break
        primary["_tu_name"] = tu_name_for_class(name)
        primary["_is_tu"] = primary["_tu_name"] in tus
        grouped.append((name, primary, extras))

    map_lines = []
    n_files = 0
    for cls_name, cls, extras in grouped:
        ns, _, leaf = cls_name.rpartition("::")
        parts = ns_parts(ns)
        safe_parts = [sanitize(p) for p in parts]
        leaf_s = sanitize(leaf)
        inc_rel = "/".join(safe_parts + [leaf_s + ".h"])
        hdr = gen_header(cls_name, cls, extras)
        cpp = gen_cpp(cls_name, cls, inc_rel)
        hpath = inc_dir.joinpath(*safe_parts, leaf_s + ".h")
        hpath.parent.mkdir(parents=True, exist_ok=True)
        hpath.write_text(hdr)
        n_files += 1
        if not cls.get("_is_tu"):
            continue
        cpath = src_dir / cls["_tu_name"]
        cpath.parent.mkdir(parents=True, exist_ok=True)
        cpath.write_text(cpp)
        for m in cls.get("methods", []):
            if m.get("name") and m.get("exact"):
                map_lines.append(f"0x{m['addr']:X} {m['name']}")
    MAP_PATH.write_text("\n".join(sorted(map_lines)) + "\n")

    # auto TUs: scaffold every remaining code unit
    cfg = json.loads(CFG_PATH.read_text())
    class_tu_names = {p["_tu_name"] for _n, p, _e in grouped if p.get("_is_tu")}
    auto_cpps = 0
    for u in cfg["units"]:
        if u.get("code_size", 0) == 0:
            continue  # data-only unit
        unit_name = u["name"]
        if unit_name in class_tu_names:
            continue  # class TU - already scaffolded
        if (unit_name + ".cpp") in class_tu_names:
            continue  # already scaffolded as a class
        funcs = parse_asm_functions(unit_name)
        if not funcs:
            continue
        rel = (unit_name if unit_name.endswith((".cpp", ".c"))
               else unit_name + ".cpp")
        path = SRC_DIR / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(gen_auto_cpp(unit_name, funcs))
        auto_cpps += 1
        # TU header: declarations for every function in the unit
        hpath = INC_DIR / (rel[:-len(".cpp")] + ".h") if rel.endswith(".cpp") \
            else INC_DIR / (rel[:-len(".c")] + ".h")
        hpath.parent.mkdir(parents=True, exist_ok=True)
        hpath.write_text(gen_tu_header(unit_name, funcs))

    # sync cleanup: drop src files whose unit no longer exists (stale splits)
    valid = set()
    for u in cfg["units"]:
        n = u["name"]
        if n.endswith((".cpp", ".c")):
            valid.add(n)
        elif u.get("code_size", 0) > 0:
            valid.add(n + ".cpp")
    removed = 0
    for p in list(SRC_DIR.rglob("*")):
        if p.suffix not in (".cpp", ".c"):
            continue
        rel = str(p.relative_to(SRC_DIR))
        if rel in valid:
            continue
        p.unlink()
        removed += 1
        h = (INC_DIR / (rel[:-4] + ".h") if rel.endswith(".cpp")
             else INC_DIR / (rel[:-2] + ".h"))
        if h.exists():
            h.unlink()
    if removed:
        print(f"removed {removed} stale src files")

    cpps = len(list(SRC_DIR.rglob("*.cpp"))) + len(list(SRC_DIR.rglob("*.c")))
    print(f"generated {n_files} headers, {cpps} cpp stubs "
          f"({len(class_tu_names)} class TUs + {auto_cpps} auto TUs)")

    # ---- patch configure.py with named TU objects (NonMatching) ----
    named = sorted(tus | {"__init_cpp_exceptions.cpp"})
    block = "config.libs.append({\n" \
        '    "lib": "game",\n' \
        '    "mw_version": "GC/3.0a5.2",\n' \
        '    "cflags": cflags_base,\n' \
        '    "progress_category": "game",\n' \
        '    "objects": [\n'
    for tu in named:
        block += f'        Object(NonMatching, "{tu}"),\n'
    block += '    ],\n})\n'
    cfgpath = Path("configure.py")
    cfg_src = cfgpath.read_text()
    m1 = "# ==== BEGIN GENERATED: named TU objects ===="
    m2 = "# ==== END GENERATED: named TU objects ===="
    section = f"{m1}\n{block}{m2}\n"
    anchor = 'if args.mode == "configure":'
    if m1 in cfg_src:
        s = cfg_src.index(m1); e = cfg_src.index(m2) + len(m2)
        cfg_src = cfg_src[:s] + section + cfg_src[e + 1:]
    else:
        a = cfg_src.index(anchor)
        cfg_src = cfg_src[:a] + section + "\n" + cfg_src[a:]
    # commented inventory of remaining (auto) TUs
    auto_inv = ["    # ==== AUTO TUs: rename in splits.txt then add to 'game' above ====",
                "    # Each line: <unit name>: <function count>. To enable a TU, give it a",
                "    # name in splits.txt (e.g. atn/Model.cpp) and add Object() to 'game'."]
    for u in sorted(cfg["units"], key=lambda x: x["name"]):
        if u.get("code_size", 0) == 0:
            continue
        un = u["name"]
        if un in named or un.endswith((".cpp", ".c")):
            continue
        nf = len(parse_asm_functions(un))
        auto_inv.append(f"    # {un}: {nf} functions")
    # insert the two sections into configure.py
    a_m1 = "# ==== BEGIN GENERATED: auto TU inventory ===="
    a_m2 = "# ==== END GENERATED: auto TU inventory ===="
    a_sec = a_m1 + "\n" + "\n".join(auto_inv) + "\n" + a_m2 + "\n"
    if a_m1 in cfg_src:
        s = cfg_src.index(a_m1); e = cfg_src.index(a_m2) + len(a_m2)
        cfg_src = cfg_src[:s] + a_sec + cfg_src[e + 1:]
    else:
        cfg_src = cfg_src + "\n\n" + a_sec
    cfgpath.write_text(cfg_src)
    print(f"configure.py: {len(named)} named TU objects (NonMatching), "
          f"{len(auto_inv)-2} auto TUs inventoried")
    print(f"exact method mappings: {len(map_lines)}")
    print(f"  headers: {INC_DIR}")
    print(f"  stubs:   {SRC_DIR}")
    print(f"  map:     {MAP_PATH}")


if __name__ == "__main__":
    main()
