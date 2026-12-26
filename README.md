# The Last Story (Wii) Decompilation

A work-in-progress decompilation of **The Last Story** (Nintendo Wii).

- **Game ID:** `SLSEXJ` (NTSC-U, North America)
- **Publisher:** Xseed Games
- **Release:** 2012-08-14
- **Build system:** [decomp-toolkit](https://github.com/encounter/decomp-toolkit) (dtk) + Ninja
- **Status:** Decompilation to C/C++ is in progress. Run `python3 configure.py progress` after a build for current numbers.

## Layout

- `orig/SLSEXJ/sys/main.dol` — Original DOL (gitignored; supply it from your own copy of the game)
- `config/SLSEXJ/` — Project configuration: `config.yml`, `symbols.txt`, `splits.txt`, `build.sha1`
- `src/`, `include/` — Decompiled C/C++ sources; unfinished functions are `/* TODO */` stubs
- `build/` — Generated artifacts (gitignored)

## Getting started

Copy `main.dol` from your own disc to `orig/SLSEXJ/sys/main.dol` first. The build
cannot split or verify anything without it. Its SHA-1 must match
`config/SLSEXJ/build.sha1`.

```sh
git config core.hooksPath .githooks   # enable the lint + build pre-commit gate
python3 configure.py   # generate build.ninja (downloads toolchain on first run)
ninja                  # analyze + build; verifies against build.sha1
python3 configure.py progress   # progress report
```

To start a function: decompile the function's source into `src/` and compare it
with `objdiff`. Once every function in the object matches, configure the object as
matching in `configure.py` and verify with `ninja`. Check code quality with
`python3 tools/lint_decomp.py --strict <files>`.

## Toolchain (determined by byte-level fingerprinting)

- **Linker:** `GC/1.3.2` (mwld 2.4.2). The only linker that reproduces the DOL
  byte-exactly. Newer mwlds (GC/2.7+) drop the leading `__init_cpp_exceptions`
  entry from `.ctors`; 4.x-era mwlds crash under wibo. The original `.ctors`
  table carries the old linker's signature.
- **Compiler:** mwcc **Ver 4.1/4.2** (`GC/3.0a3` – `GC/3.0a5.2`). Verified by
  compiling the Metrowerks runtime sources (`__init_cpp_exceptions.cpp`,
  `global_destructor_chain.c`) with every available compiler version:
  - `GC/3.0a3` … `3.0a5.2` → byte-identical to the DOL (modulo relocations)
  - `GC/1.3` – `2.7` (mwcc 2.4.x) → `cmplwi` vs the game's `cmpwi` for a
    pointer-null check; older 2.3.x can't compile the runtime
  - `Wii/1.x` (mwcc 4.3) → `__init_cpp_exceptions` is 4 bytes longer
- Use `GC/3.0a5.2` (or any `3.0a*`) as `mw_version` for decompiled C. Multiple
  compiler versions can produce identical bytecode, so the exact build within
  the 4.1/4.2 family is not pinned — if a function doesn't match, try a sibling.

## Notes

- A custom linker script template (`config/SLSEXJ/ldscript.tpl`) is required:
  the original linker defined `__ArenaLo` equal to `_db_stack_addr` (0x8089B3B0)
  without the `+0x1f` rounding that decomp-toolkit's default template applies.
- The linker version / compiler flags in `configure.py` (mwcc via decomp-toolkit
  compiler pack, `GC/1.3.2` linker, `mw_comment_version: 11`) produce a byte-exact
  DOL, so they are correct for this game.

## Documentation

- [decomp-toolkit docs](https://github.com/encounter/decomp-toolkit)
- [Getting Started](docs/getting_started.md) · [symbols.txt](docs/symbols.md) · [splits.txt](docs/splits.md)
- GC/Wii Decompilation Discord: https://discord.gg/hKx3FJJgrV (see `#dtk`)
- [objdiff](https://github.com/encounter/objdiff) for local diffing
- [decomp.me](https://decomp.me) for collaborative matching
