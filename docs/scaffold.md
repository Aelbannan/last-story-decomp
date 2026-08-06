# Scaffold files & naming pipeline

The tools in `tools/` recover class structure and names from the binary:

```sh
python3 tools/recover_rtti.py   # Stage A: vtables/typeinfo/methods -> build/SLSEXJ/rtti.json
python3 tools/match_rso.py      # Stage B: match RSO names onto methods -> build/SLSEXJ/rtti_names.json
python3 tools/scaffold.py       # Stage C: emit headers + stubs + method map
python3 tools/gen_splits.py     # Stage D: emit class-based config/SLSEXJ/splits.txt
```

## What each stage produces

**Stage A** (`recover_rtti.py`)
Scans the DOL for vtables (`{typeinfo, offset, methods...}` runs of code pointers)
and typeinfo structures (`{name_ptr, base_list}`). Output:
- 887 vtables, 16,971 virtual methods
- 872 classes named from RTTI strings (e.g. `atn::Task`, `AI::Script::AI_quark01`,
  `nw4hbm::lyt::Pane`, `Event::Actor`, ...)

**Stage B** (`match_rso.py`)
Demangles all 12,769 symbols of `LastWorld_tools.rso` (the disc's tools module,
built from the same engine with the same compiler) and:
- matches RSO vtables to DOL vtables for exact slot->name mapping
  (315 methods across 22 classes, e.g. the entire `nw4hbm::lyt::Pane` vtable)
- collects per-class method-name candidate sets (714 classes) for unverified slots

**Stage C** (`scaffold.py`)
- `include/<ns>/<Class>.h` — 845 class declarations with virtual methods,
  slot indices, and vtable addresses
- `src/<ns>/<Class>.cpp` — 845 stub implementations (`/* TODO */`)
- `build/SLSEXJ/vtable_method_map.txt` — `addr Class::method` lines for all 315
  exact-matched methods (use to rename `fn_*` symbols in `symbols.txt`)

**Stage D** (`gen_splits.py`)
Turns classes into translation units in `config/SLSEXJ/splits.txt`: for each class
whose virtual methods form a single contiguous cluster (compiled as one .cpp),
it emits `ns/Class.cpp:` with the exact `.text` range. Current: **79 class TUs**
(others are skipped when methods are scattered — e.g. `atn::Task` — or ranges
overlap recovered duplicates). The vtable `.data` is intentionally left in the
auto objects (vtable emission order contradicts code order and breaks dtk's link
order resolution; assign it when matching the class).
`ninja` must be re-run after regenerating; the build stays byte-exact.

## Using the scaffold

1. The scaffold files are reference-only: they are NOT in the build and don't
   affect the byte-exact `main.dol`.
2. To start decompiling a function: read the asm from
   `build/SLSEXJ/asm/`, find the matching class stub in `src/<ns>/<Class>.cpp`,
   write the real implementation, then add the object to `configure.py` as
   `Object(Matching, ...)` and verify with `objdiff` / `ninja`.
3. Rename identified functions in `config/SLSEXJ/symbols.txt` using the
   `vtable_method_map.txt` mapping (or the RSO import list in
   `docs/lastworld_tools_symbols.txt`).

## Caveats

- Slot->name matches marked "exact" come from the RSO's own vtables (same class,
  same compiler, same slot count) — high confidence.
- Unverified slots carry the class's candidate method-name set; the real
  assignment is confirmed when the function is decompiled and matches.
- Return types are heuristic (Get* -> pointer, Is*/Has* -> bool, Set*/Draw*/... ->
  void, else int). Parameter types come from the demangled signatures and are
  reliable.
