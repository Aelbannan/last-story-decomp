# The Last Story (Wii) Decompilation

[![Code Matched](https://img.shields.io/badge/Code%20Matched-100.00%25-34d399?style=for-the-badge)](assets/progress.svg)
[![Units Linked](https://img.shields.io/badge/Units%20Linked-1%2C109%20%2F%201%2C110%20(99.93%25)-38bdf8?style=for-the-badge)](assets/progress.svg)
[![Data Linked](https://img.shields.io/badge/Data%20Linked-99.90%25-fbbf24?style=for-the-badge)](assets/progress.svg)
[![Platform](https://img.shields.io/badge/Platform-Nintendo%20Wii%20(SLSEXJ)-64748b?style=for-the-badge)](#)

A matching decompilation of **The Last Story** for Nintendo Wii (`SLSEXJ`, NTSC-U), built with [decomp-toolkit](https://github.com/encounter/decomp-toolkit) (`dtk`) and Ninja.

<p align="center">
  <img src="assets/progress.svg" alt="The Last Story (SLSEXJ) Decompilation Progress" width="880" />
</p>

## Overview

- **Game ID:** `SLSEXJ` (NTSC-U, North America)
- **Developer / Publisher:** Mistwalker & AQ Interactive / Xseed Games
- **Release:** 2012-08-14
- **Build system:** [decomp-toolkit](https://github.com/encounter/decomp-toolkit) (`dtk`) + Ninja
- **Status:** **100.00% of all code (18,104 / 18,104 functions, 7,477,212 bytes) matches byte-for-byte.** 1,109 of 1,110 translation units are linked (99.93% of code bytes); only `src/chr/ControlAppear.cpp` remains to be linked. Run `python3 configure.py progress` after a build for live numbers.

## Progress

| Category | Code Matched | Functions | Linked TUs | Data Linked |
|---|---:|---:|---:|---:|
| **Game Code** (`src/` + `src/atn/`) | `5,975,704 / 5,975,704 B` (**100.00%**) | `12,624 / 12,624` | `552 / 553` (99.91%) | `429,028 / 430,412 B` (99.68%) |
| **SDK & Libraries** (`libs/` + net/snd) | `1,501,508 / 1,501,508 B` (**100.00%**) | `5,480 / 5,480` | `557 / 557` (100.00%) | `996,059 / 996,059 B` (100.00%) |
| **Total (`main.dol`)** | **`7,477,212 / 7,477,212 B` (100.00%)** | **`18,104 / 18,104`** | **`1,109 / 1,110` (99.93%)** | **`1,425,087 / 1,426,471 B` (99.90%)** |

> **Note on `configure.py progress` data percentage:** `objdiff` reports `78.59%` pre-link `matched_data` (`32.94%` Game / `98.32%` SDK) because it compares unlinked `.o` data sections all-or-nothing before `mwld` dead-strips and deduplicates C++ weak data (string literals, float constants, RTTI, vtables). In the linked, SHA-1-verified `main.dol`, **99.90%** of data is linked and byte-exact (only `src/chr/ControlAppear.cpp`'s 1,384 bytes remain unlinked).

## Repository layout

- `orig/SLSEXJ/sys/main.dol` — Original DOL (gitignored; supply it from your own copy of the game)
- `config/SLSEXJ/` — Project configuration: `config.yml`, `symbols.txt`, `splits.txt`, `build.sha1`, `ldscript.tpl`
- `src/`, `include/` — Decompiled C/C++ sources of the game, the `atn` engine, the network libraries, and the `nw4r` sound files built by the game
- `libs/` — Decompiled sources and headers of the other libraries: RVL SDK, `nw4r`, `nw4hbm` (the HOME Menu copy of `nw4r`), Metrowerks MSL/Runtime/MetroTRK, Boost, GameSpy
- `tools/` — Build scripts and helpers, listed in [docs/scaffold.md](docs/scaffold.md)
- `assets/` — Visual assets, including [assets/progress.svg](assets/progress.svg)
- `build/` — Generated artifacts (gitignored)

## Getting started

Install Python and Ninja first — see [Dependencies](docs/dependencies.md). On Windows the command is `python` (and `python -m ninja` if Ninja is installed via pip).

Copy `main.dol` from your own disc to `orig/SLSEXJ/sys/main.dol` first. The build cannot split or verify anything without it. Its SHA-1 must match `config/SLSEXJ/build.sha1`.

```sh
git config core.hooksPath .githooks   # enable the lint + build pre-commit gate
python3 configure.py                  # generate build.ninja (downloads toolchain on first run)
ninja                                 # analyze + build; verifies against build.sha1
python3 configure.py progress         # print progress report
```

To work on a translation unit: edit its source in `src/` and compare it with `objdiff`, or in the terminal with `python3 tools/match_tu.py atn/ParseTree` (`--diff <symbol>` shows the instructions). Once every function in an object matches, configure the object as `Matching` in `configure.py` and verify with `ninja` — the SHA-1 check can still fail if data or weak-function ordering differs.

Check files you changed in `src/` and `include/` with `python3 tools/lint_decomp.py --strict <files>`. `python3 tools/clean_tier.py --check` runs this across all matched files; the pre-commit hook runs both.

## Toolchain (determined by byte-level fingerprinting)

- **Linker:** `GC/2.7`. Reproduces the DOL byte-exactly with `Runtime/__init_cpp_exceptions.cpp` linked from source: it places `.ctors$10`, `.dtors$10`, and `.dtors$15` into `.ctors` and `.dtors`. (`GC/1.3.2` puts them into `extab`; the `Wii/1.0` and `Wii/1.5` linkers crash.)
- **Compilers:** the game code and the libraries come from different compilers. Most libraries carry a version string ending with their compiler build (e.g., `(0x4302_145)`). The game code has none; `Wii/1.5` is the version whose output matches it.

  | Code | `mw_version` |
  |---|---|
  | Game, `atn` engine, and `nw4r` sound files built by the game | `Wii/1.5` (4.3 build 188) |
  | RVL SDK, HOME Menu (`nw4hbm`), `nw4r` | `Wii/1.0` (4.3 build 145) |
  | DWC, GameSpy, VF | `Wii/1.3` (4.3 build 172) |
  | RevoEX (NCD, NHTTP, NWC24, SO, SSL), NdevExi2A | `GC/3.0a5.2` |
  | Bluetooth stack (BTE) | `GC/3.0a3.4` |
  | Metrowerks C/C++ libraries and runtime | `Wii/1.1` |
  | MetroTRK | `Wii/1.0a` |

- A new file belongs in the group of its library in `configure.py`, which sets the compiler and flags. Files needing a different version or flag specify it on their own `Object(...)` line.

## Notes

- A custom linker script template (`config/SLSEXJ/ldscript.tpl`) is required: the original linker defined `__ArenaLo` equal to `_db_stack_addr` (`0x8089B3B0`) without the `+0x1f` rounding that decomp-toolkit's default template applies.
- The linker version and compiler flags in `configure.py`, together with `mw_comment_version: 11` in `config/SLSEXJ/config.yml`, produce a byte-exact DOL.

## Documentation

- [decomp-toolkit docs](https://github.com/encounter/decomp-toolkit)
- [Dependencies](docs/dependencies.md) · [symbols.txt](docs/symbols.md) · [splits.txt](docs/splits.md) · [Setup of a new dtk project](docs/getting_started.md)
- [Where the names come from](docs/recovered_symbols.md) · [History of the first files, and the tools](docs/scaffold.md)
- [Notes on the compiler and the linker](docs/compiler_notes.md)
- GC/Wii Decompilation Discord: https://discord.gg/hKx3FJJgrV (see `#dtk`)
- [objdiff](https://github.com/encounter/objdiff) for local diffing
- [decomp.me](https://decomp.me) for collaborative matching
