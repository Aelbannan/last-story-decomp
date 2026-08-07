# Scaffold files & naming pipeline

The tools in `tools/` recover class structure and names from the binary. Run them
in order; each is idempotent (safe to re-run).

```sh
python3 tools/recover_rtti.py        # Stage A: vtables/typeinfo/methods  -> rtti.json
python3 tools/match_rso.py           # Stage B: RSO names -> method sets    -> rtti_names.json
python3 tools/gen_splits.py          # Stage C: class-based splits.txt     (contiguous classes)
python3 tools/scaffold.py            # Stage D: headers + stubs + configure.py + TU inventory
python3 tools/apply_names.py         # Stage E: rename fn_XXXX in symbols.txt from mangled names
python3 tools/name_tus_from_strings.py  # Stage F: name TUs from embedded __FILE__ assert strings
```
Then `ninja` (dtk splits/analyzes from splits.txt + symbols.txt).

## Current state

- **88 named TUs** in the build: 79 class TUs + 8 recovered from assert strings +
  the `__init_cpp_exceptions` runtime. All 88 compile with mwcc (GC/3.0a5.2) as
  NonMatching objects in the generated `game` lib (`configure.py`).
- **~399 unattributed auto TUs** — commented inventory in `configure.py` with
  per-TU function counts; rename in `splits.txt` then enable in the `game` lib.
- **Progress**: `python3 configure.py progress` → 0/88 matched (0% decompiled).
- Build is byte-exact (`build.sha1` passes).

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

1. The 88 named TUs are compiled (NonMatching) — they don't affect the
   byte-exact `main.dol`, but they're tracked in progress/objdiff.
2. To decompile a function: read the asm in `build/SLSEXJ/asm/`, find it in the
   matching `src/<tu>.cpp`, write a real implementation, then flip that object to
   `Object(Matching, ...)` in configure.py's `game` lib and verify with `ninja`.
3. Rename identified functions in `config/SLSEXJ/symbols.txt` using
   `tools/apply_names.py` (from RSO mangled names) or the RSO import list in
   `docs/lastworld_tools_symbols.txt`.
4. To grow the named set: run `tools/gen_splits.py` / `tools/name_tus_from_strings.py`
   after identifying more code; new names appear automatically.

## Caveats

- Slot->name matches marked "exact" come from the RSO's own vtables (same class,
  same compiler, same slot count) — high confidence.
- Unverified slots carry the class's candidate method-name set; the real
  assignment is confirmed when the function is decompiled and matches.
- Return types are heuristic (Get* -> pointer, Is*/Has* -> bool, Set*/Draw*/... ->
  void, else int). Parameter types come from the demangled signatures and are
  reliable.
