# The Last Story (Wii) Decompilation

A work-in-progress decompilation of **The Last Story** (Nintendo Wii).

- **Game ID:** `SLSEXJ` (NTSC-U, North America)
- **Publisher:** Xseed Games
- **Release:** 2012-08-14
- **Build system:** [decomp-toolkit](https://github.com/encounter/decomp-toolkit) (dtk) + Ninja
- **Status:** Main DOL fully split (18103 functions / 361 objects), builds byte-perfect from assembled objects. Decompilation to C/C++ has not started yet.

## Layout

- `orig/SLSEXJ/sys/main.dol` — Original DOL (gitignored; not committed)
- `config/SLSEXJ/` — Project configuration: `config.yml`, `symbols.txt`, `splits.txt`, `build.sha1`
- `src/`, `include/` — Decompiled C/C++ sources (empty until decomp begins)
- `build/` — Generated artifacts (gitignored)

## Getting started

```sh
python3 configure.py   # generate build.ninja (downloads toolchain on first run)
ninja                  # analyze + build; verifies against build.sha1
python3 configure.py progress   # progress report
```

To start a function: decompile the function's source into `src/`, configure it as
matching in `configure.py`, and verify with `objdiff` / `ninja`.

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
