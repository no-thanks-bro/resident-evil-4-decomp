# Matching guide

What an agent needs to match functions here. Under 250 lines; the main session keeps it
current. "(open)" = not proven for this game yet: whoever proves it removes the mark.

## The game's build

- C++ (`D:/ps2/Bio4/Prog/*.cpp`) and C libraries (`D:/ps2/Bio4/cselib/src/...`), GCC 2.9x name
  mangling (`endEvent__8cSubCharUi`), virtual tables, SN Systems loadable modules (`SNR2`).
- An object's order: ordinary functions in source order, then inline and implicit ones (weak in
  the symbol table), then `_GLOBAL_$I$`, `_GLOBAL_$D$`. A function without a name was `static`.
- Virtual tables: 8-byte entries {delta, index, function}; entry 0 is the type_info function.
- Compiler: SN Systems' build of GCC, `2.95.3 SN BUILD 1.36` (`tools/get_compilers.sh` fetches it),
  assembled with its own `ps2eeas`. Flags: `-O1 -G0 -fno-exceptions`, rtti on; the modules, and about 90
  units of the boot ELF. **About 150 units of the boot ELF are `-O2`**: list in `process/notes/F3_rebuild.md`. Profile `ee-gcc2.95.3-136` in `config/compiler.json`, the default of every C/C++ file.
- **`em40`–`em45` and `em4e` are built with `-O0`** (every game function sets up `$fp`). `em40` is the
  same source as `em10`, not optimised: every variable, inline function and block of the `em10`
  family can be read there. Look at the em40 copy of a function first.
- The linker removed unused functions and second copies of inline ones; one with an odd number of
  instructions left its last word there. The build does the same (`tools/deadstrip.py`): write classes
  complete, unused inline functions included, and the leftovers come out by themselves.
- `.sdata` holds only 0x128 bytes: the game code most likely does not use gp-relative
  addressing (`-G 0`). (open)
- Sony's libraries and middleware (video, sound) were built with other compilers; they are
  not part of the goal.

## Tools (all run as `tools/dk.sh python3 tools/X.py`, `--help` for more)

| tool | for |
| --- | --- |
| `card.py FUNC` | everything to start a function in one call; `--only asm`, `--skip near,callers` |
| `abi.py FUNC` | its arguments and return type, read from the code |
| `cppscan.py NAME` | where a function, class or variable stands in the source |
| `funcasm.py FUNC [--draft]` | readable asm; with a first C draft |
| `similar.py FUNC` / `--clusters` / `--order` | nearest finished functions; sibling groups; work order |
| `refs.py SYM` | who calls or reads it, strings, unit evidence |
| `inventory.py em10` | a module's functions with the first copy of each |
| `demangle.py --classes` | classes with their members and virtual tables |
| `image.py em10 --info` | a module: sections, functions, imports |
| `try.py SRC -f FUNC` | compile and compare: score, class, first differing rows, attempt log |
| `variants.py` | many forms of one function in one go |
| `deadstrip.py OBJ --unit U -v -o OUT` | leftovers of removed functions: source against game |
| `check_files.py` | after `configure.py && ninja`: which file, unit and symbol differs |
| `selftest.py` | after any change to the compare tools |
| `progress.py --units` | what is done, per unit |

## Functions and units

- One source file per original source file: `src/<unit>.cpp`, unit = name in `config/units.csv`; as soon
  as the file exists the build uses it. Always `configure.py` and then `ninja`. When a unit's `.data`,
  `.rodata` or `.bss` starts at the wrong place, correct `config/sections.csv`. Function order in the file = address order.
  `_GLOBAL_$I$...` / `$D$...` functions are generated from static objects and end a unit.
- A function that is not written yet is one `INCLUDE_ASM` line in its place.
- A byte-identical build does not prove a unit's borders: also check that its `.rodata`,
  strings and static data follow the same order.
- Modules: near-copies are one source built several times with other defines, not several
  sources. Match one, then look at what the others change.

## C++ things to look for before anything clever (open: confirm with the pilot)

- Member function or free function, `const` or not, reference or pointer: the mangled name
  says the parameters exactly (never the return type). Use it first.
- Small accessors, constructors, operators on vectors and math helpers were inline in class
  headers. Repeated instruction groups across functions are such an inline: find it once.
- Virtual call = load of the table, load of the entry with its `this` adjustment, `jalr`.
- An empty virtual destructor, implicit constructors and copy constructors generate code
  that nobody wrote: get them from the class definition, not by hand.
- Struct copies: size and alignment decide between word, double and quad moves.
- Loop shape, `unsigned` against `int`, `char`/`short` locals, and early returns against
  nested ifs change the flow; try those before touching declaration order.

## Compiler habits

Found ones go to `process/idioms.md`, by symptom.
