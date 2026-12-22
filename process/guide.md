# Matching guide

What an agent needs to match functions here. Under 250 lines; the main session keeps it
current. "(open)" = not proven for this game yet: whoever proves it removes the mark.

## The game's build

- C++ (`D:/ps2/Bio4/Prog/*.cpp`) and C libraries (`D:/ps2/Bio4/cselib/src/...`), GCC 2.9x name
  mangling (`endEvent__8cSubCharUi`), virtual tables, SN Systems loadable modules (`SNR2`).
- An object's order: ordinary functions in source order, then inline and implicit ones (weak in
  the symbol table), then `_GLOBAL_$I$`, `_GLOBAL_$D$`. A function without a name was `static`.
- Virtual tables: 8-byte entries {delta, index, function}; entry 0 is the type_info function.
- Compiler, version and flags: (open) — phase 0, part F2. Then written here exactly.
- `.sdata` holds only 0x128 bytes: the game code most likely does not use gp-relative
  addressing (`-G 0`). (open)
- Sony's libraries and middleware (video, sound) were built with other compilers; they are
  not part of the goal.

## Tools (all run as `tools/dk.sh python3 tools/X.py`, `--help` for more)

| tool | for |
| --- | --- |
| `card.py FUNC` | everything to start a function in one call (phase 0, part F5) |
| `funcasm.py FUNC [--draft]` | readable asm; with a first C draft |
| `similar.py FUNC` / `--clusters` / `--order` | nearest finished functions; sibling groups; work order |
| `refs.py SYM` | who calls or reads it, strings, unit evidence |
| `inventory.py em10` | a module's functions with the first copy of each |
| `demangle.py --classes` | classes with their members and virtual tables |
| `image.py em10 --info` | a module: sections, functions, imports |
| `try.py SRC -f FUNC` | compile and compare: score, class, first differing rows, attempt log |
| `variants.py` | many forms of one function in one go |
| `selftest.py` | after any change to the compare tools |
| `progress.py --units` | what is done, per unit |

## Functions and units

- One source file per original source file. Function order in the file = address order.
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
