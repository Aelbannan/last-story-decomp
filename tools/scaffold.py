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
import json
import re
from pathlib import Path

IN_PATH = Path("build/SLSEXJ/rtti_names.json")
INC_DIR = Path("include")
SRC_DIR = Path("src")
MAP_PATH = Path("build/SLSEXJ/vtable_method_map.txt")
SPLITS_PATH = Path("config/SLSEXJ/splits.txt")


def active_tu_names():
    """Set of object names in splits.txt (e.g. 'atn/DLAllocator.cpp')."""
    tus = set()
    for line in SPLITS_PATH.read_text().splitlines():
        m = re.match(r"^([\w/]+\.cpp):$", line.strip())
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
    for p in parts:
        out.append(f"namespace {sanitize(p)} {{")
    base = cls.get("base_name")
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
                out.append(f"    virtual ~{leaf}();  // slot {i} 0x{addr:X}")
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
                out.append(f"{leaf}::~{leaf}() {{ /* TODO */ }}")
                out.append("")
                continue
            ret = guess_return(meth) or "int"
            params = split_args(args)
            pdecl = ", ".join(f"{p} p{j}" for j, p in enumerate(params)) or "void"
            cv = " const" if is_const else ""
            out.append(f"// slot {i} 0x{addr:X}")
            out.append(f"{ret} {leaf}::{sanitize(meth)}({pdecl}){cv} {{ /* TODO */ }}")
        else:
            cand = m.get("candidates") or []
            note = f"  // candidates: {', '.join(sorted(cand))}" if cand else ""
            out.append(f"// slot {i} 0x{addr:X}{note}")
            out.append(f"void {leaf}::vfunc{i}() {{ /* TODO */ }}")
        out.append("")
    for p in reversed(parts):
        out.append(f"}}  // namespace {sanitize(p)}")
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
        # only emit a .cpp for classes that are an active TU
        ns, _, leaf = name.rpartition("::")
        parts = ns_parts(ns)
        tu = "/".join([sanitize(p) for p in parts] + [sanitize(leaf) + ".cpp"])
        primary["_is_tu"] = tu in tus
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
        cpath = src_dir.joinpath(*safe_parts, leaf_s + ".cpp")
        hpath.parent.mkdir(parents=True, exist_ok=True)
        hpath.write_text(hdr)
        n_files += 1
        if not cls.get("_is_tu"):
            continue
        cpath.parent.mkdir(parents=True, exist_ok=True)
        cpath.write_text(cpp)
        for m in cls.get("methods", []):
            if m.get("name") and m.get("exact"):
                map_lines.append(f"0x{m['addr']:X} {m['name']}")
    MAP_PATH.write_text("\n".join(sorted(map_lines)) + "\n")
    cpps = len(list(SRC_DIR.rglob("*.cpp")))
    print(f"generated {n_files} headers, {cpps} cpp stubs (active TUs only)")
    print(f"exact method mappings: {len(map_lines)}")
    print(f"  headers: {INC_DIR}")
    print(f"  stubs:   {SRC_DIR}")
    print(f"  map:     {MAP_PATH}")


if __name__ == "__main__":
    main()
