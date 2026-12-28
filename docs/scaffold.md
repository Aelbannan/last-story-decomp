# Scaffold files & naming pipeline

This is how the project got its first class names, files and stubs. **It is history, not a step of the build**: the
sources, `configure.py` and `config/SLSEXJ/splits.txt` have been edited by hand since, and three of the tools below
would overwrite that work.

## Current state

- `config/SLSEXJ/splits.txt` names a file for all of the code. The only unit that dtk still generates itself holds a
  piece of `.rodata`.
- The generated `auto_*.cpp` and `auto_*.h` files are deleted, and so is the list of `auto_*` units at the end of
  `configure.py`. Nothing needs them.
- Game code is built with `Wii/1.5`, the libraries with the compilers that their version strings name. See the groups
  in `configure.py`.
- Run `python configure.py progress` after a build for the current numbers. The build is byte-exact (`build.sha1`).

## The tools

| Tool | What it did | Today |
|---|---|---|
| `tools/recover_rtti.py` | vtables, type names and virtual methods from the DOL -> `build/SLSEXJ/rtti.json` | only writes to `build/` |
| `tools/match_rso.py` | names from `LastWorld_tools.rso` for these methods -> `build/SLSEXJ/rtti_names.json` | only writes to `build/`; needs the RSO file at the path in the script |
| `tools/gen_splits.py` | one file for each class whose methods lie together | **do not run**: writes `splits.txt` anew |
| `tools/scaffold.py` | headers and stubs of the classes, `auto_*` files, the lists in `configure.py` | **do not run**: see below |
| `tools/apply_names.py` | names of matched methods in `symbols.txt` | only touches symbols that are still `fn_*` |
| `tools/name_tus_from_strings.py` | files from the `__FILE__` strings of asserts | **do not run**: changes `splits.txt` |

`tools/scaffold.py` replaces the part of `configure.py` between the markers `GENERATED: named TU objects` with a list
of `NonMatching` objects for one old compiler, writes `auto_*` files and the list of `auto_*` units again, and deletes
sources that it does not know.

## Adding or changing a file

1. Give the file its ranges in `config/SLSEXJ/splits.txt` (see [splits.txt](splits.md)).
2. Add an `Object(NonMatching, ...)` line to the right group in `configure.py`.
3. Compare the functions with objdiff. When the whole object matches, change the line to `Object(Matching, ...)` and
   check the SHA-1 with `ninja`.
4. Names in `config/SLSEXJ/symbols.txt` that come from the RSO are listed in `lastworld_tools_symbols.txt`;
   [recovered_symbols.md](recovered_symbols.md) describes the evidence.

## Where the names come from

- The type names of the RTTI are in the DOL itself. They are proven.
- Method names come from the symbol tables of `LastWorld_tools.rso`, a module on the disc that was built from the same
  engine. A name is proven where the module has the vtable of the same class; otherwise the module only gives a set of
  possible names, and the function decides.
- The return types in the first headers were guesses from the names (`Get*`, `Is*`, `Set*`). A type that no matched
  function uses can still be such a guess.
