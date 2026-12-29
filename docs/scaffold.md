# Scaffold files & naming pipeline

This is how the project got its first class names, files and stubs. **It is history, not a step of the build**: the
sources, `configure.py` and `config/SLSEXJ/splits.txt` have been edited by hand since, and three of the tools below
would overwrite that work. Save your changes before you try any tool that writes to `config/` or `src/`.

## Current state

- `config/SLSEXJ/splits.txt` names a file for all of the code and data; dtk generates no unit itself any more.
- The generated `auto_*.cpp` and `auto_*.h` files are deleted, and so is the list of `auto_*` units at the end of
  `configure.py`. Nothing needs them.
- Game code is built with `Wii/1.5`, the libraries with the compilers that their version strings name. See the groups
  in `configure.py`.
- Run `python configure.py progress` after a build for the current numbers. The build is byte-exact (`build.sha1`).

## The tools

| Tool | What it did | Today |
|---|---|---|
| `tools/recover_rtti.py` | vtables, type names and virtual methods from the DOL -> `build/SLSEXJ/rtti.json` | only writes to `build/` |
| `tools/match_rso.py` | names from `LastWorld_tools.rso` for these methods -> `build/SLSEXJ/rtti_names.json` | only writes to `build/`; takes the path of the RSO file of your own disc as its argument |
| `tools/gen_splits.py` | one file for each class whose methods lie together | **do not run**: writes `splits.txt` anew |
| `tools/scaffold.py` | headers and stubs of the classes, `auto_*` files, the lists in `configure.py` | **do not run**: see below |
| `tools/apply_names.py` | names of matched methods in `symbols.txt` | finds nothing: all of these methods have names. It still writes `symbols.txt` anew, on Windows with other line ends |
| `tools/name_tus_from_strings.py` | files from the `__FILE__` strings of asserts | **do not run**: changes `splits.txt` |

Later tools for finding files and names:

| Tool | What it did | Today |
|---|---|---|
| `tools/find_splits.py` | borders between the original files, from the constants, strings and static initialisers | only reads, apart from the files that `--json` and `--files` name; needs a build and `recover_rtti.py` |
| `tools/fingerprint_sdk.py` | compares compiled library sources with the functions of the game | only writes to `build/`; all library functions match |
| `tools/import_sdk_matches.py` | takes the names from these comparisons into `symbols.txt` | done; `--apply-symbols` writes `symbols.txt` anew |
| `tools/game_field_map.py` | list of the files with open functions; offsets that a file reads from `this` | only writes to `build/` |

For daily work: `tools/match_tu.py` compiles one file and compares its functions, `tools/lint_decomp.py` and
`tools/clean_tier.py` check the style of the source. The build itself uses `project.py`, `ninja_syntax.py`,
`download_tool.py`, `transform_dep.py`, `decompctx.py`, `changes_fmt.py` and `mwld_wrap.py`.

`tools/scaffold.py` replaces the part of `configure.py` between the markers `GENERATED: named TU objects` with a list
of `NonMatching` objects for one old compiler, writes `auto_*` files and the list of `auto_*` units again, and deletes
sources that it does not know.

## Adding or changing a file

1. Give the file its ranges in `config/SLSEXJ/splits.txt` (see [splits.txt](splits.md)).
2. Add an `Object(NonMatching, ...)` line to the right group in `configure.py`.
3. Compare the functions with objdiff or `tools/match_tu.py`. When the whole object matches, change the line to `Object(Matching, ...)` and
   check the SHA-1 with `ninja`.
4. Look for the names of its classes and functions in `lastworld_tools_symbols.txt`;
   [recovered_symbols.md](recovered_symbols.md) describes the evidence.

## Where the names come from

- The type names of the RTTI are in the DOL itself. They are proven.
- Method names come from the symbol tables of `LastWorld_tools.rso`, a module on the disc that was built from the same
  engine. A name is proven where the module has the vtable of the same class; otherwise the module only gives a set of
  possible names, and the function decides.
- The return types in the first headers were guesses from the names (`Get*`, `Is*`, `Set*`). A type that no matched
  function uses can still be such a guess.
