# Matching guide

What an agent needs to match functions here. Under 250 lines; the main session keeps it
current. "(open)" = not proven for this game yet: whoever proves it removes the mark.

## The game's build

- C++ (`D:/ps2/Bio4/Prog/*.cpp`) and C libraries (`D:/ps2/Bio4/cselib/src/...`), GCC 2.9x name
  mangling (`endEvent__8cSubCharUi`), virtual tables, SN Systems loadable modules (`SNR2`).
- An object's order: ordinary functions in source order, then inline and implicit ones (weak in
  the symbol table), then `_GLOBAL_$I$`, `_GLOBAL_$D$`. A function without a name was `static`.
- Virtual tables: 8-byte entries {delta, index, function}; entry 0 is the type_info function.
- Compiler: SN Systems' build of GCC, `2.95.3 SN BUILD 1.36`; assembler `ps2eeas` through
  `tools/ps2as.py` (short loops are filled to 6 instructions, ours alone would fill to 7).
  Flags: `-G0 -g -fno-exceptions` and, by source file:
  - `-O1`: all modules; main from `cam_ctrl` to `ssprim`, and in the second run `event`, `filter…`, `id_sys`,
    `obj00`–`obj18`, `cockpit`, `cam_app`, `cam_qfps`, `em_shield`, `ps2otw`, `ps2sofdec`, …
  - `-O2`: the other files of main. Column `opt` of `config/units.csv`, used by `tools/cc.py`; a `?`
    there is weak evidence: when nothing fits, try the other level (`--flags`).
  - `-O0`: `em40`–`em4f`. **`em40` is the source of the `em10` family, not optimised**: every
    variable, inline function and block can be read there. Look at the em40 copy first.
- `-g` is part of the match: the assembler puts two `nop`s in front of a `div.s` / `sqrt.s` / `div` that
  is less than two instructions behind a label, and `-g` makes a label for every source line.
  So `nop; nop; div.s` in the middle of a block = a statement (line) begins there.
- Types: `bool` is 4 bytes, `long` 8, `long long` 16, `float` constants need the `f`.
- rtti is on; `__tf…` functions and virtual tables (`_vt$5cEm10`) come from the class.
- `cselib` (C, a library here; all 12 units done): the same compiler's `cc1`, `-O1 -G8 -g`, profile `ee-gcc2.95.3-136-c`, used for
  every `.c` file. Small variables are gp-relative (`.sdata`, `.sbss`); a static without a value is written at the end of the file, so
  its uses are `lui` + `lw`, gp-relative only in a delay slot. That is the assembler's work, not a sign of `volatile`.
- Japanese strings: write them as they are, in UTF-8; `tools/cc.py` gives them to the compiler as Shift-JIS.
- The linker removed unused functions and second copies of inline ones; one with an odd number of
  instructions left its last word there. The build does the same (`tools/deadstrip.py`): write classes
  complete, unused inline functions included, and the leftovers come out by themselves.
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
| `members.py CLASS.MEMBER` | every use of a member in the source, by the class; `--rename` names it everywhere (`process/notes/N1_names.md`) |
| `classes.py NAME` / `--top` / `--tree` | a class from the code: bases, size, virtual table, methods, members (`!` sure, `?` guess); `--at 0x1a0` who uses a member, `--fields` lines for a header |
| `demangle.py --classes` | classes with their members and virtual tables |
| `modunits.py em10`, `--unit U` | the source files of a module, the functions of one file |
| `image.py em10 --info` | a module: sections, functions, imports |
| `try.py SRC -f FUNC` | compile and compare: score, class, first differing rows, attempt log |
| `variants.py` | many forms of one function in one go |
| `permute.py SRC -f FUNC --from F` | above about 95%: changes the text by itself in small natural steps and keeps what is better; several thousand forms in 5 minutes. `-j 5`: other lanes need the PC too. Read a result before you use it |
| `lreg.py SRC "u32 Func("` | which variable got which saved register and why: uses, length, priority |
| `gcse.py SRC FUNC [--variants F]` | `-O2`: the order of the stack places of values kept over a loop, and how to turn it |
| `deadstrip.py OBJ --unit U -v -o OUT` | leftovers of removed functions: source against game |
| `verify.sh` | the whole check, as landing does it: 5 to 10 s, so use it freely. It and `ninja` build in `build/tree/`, a copy of your files (`tools/tree.py`) |
| `store.py` | the results that all lanes share (`verify.sh` says how many it took); works by itself, `--check` reads every entry |
| `check_files.py` | after `configure.py && ninja`: which file, unit and symbol differs |
| `newunit.py UNIT` | turns an asm unit into `src/<unit>.cpp` with one `INCLUDE_ASM` per function |
| `headers.py --owner TYPE` / `--print CLASS` | the header a type belongs in; a class as the names and tables give it |
| `selftest.py` | after any change to the compare tools |
| `progress.py --units` | what is done, per unit |

## Functions and units

- One source file per original source file: `src/<unit>.cpp`, unit = name in `config/units.csv` (a module's
  file: `src/modules/`); as soon as the file exists the build uses it. Always `configure.py` and then `ninja`. When a unit's `.data`,
  `.rodata` or `.bss` starts at the wrong place, correct `config/sections.csv`. Function order in the file = address order.
  `_GLOBAL_$I$...` / `$D$...` functions are generated from static objects and end a unit.
- Start a unit: `newunit.py UNIT`, build, land or go on. Then replace one `INCLUDE_ASM(name);` after the other by
  its function. Lines of inline functions and of `_GLOBAL_$I$...` go when the class or static object that makes the
  compiler write them is there: `deadstrip` says which function it misses, or has too many.
- As long as a file has an `INCLUDE_ASM`, its `.data`, `.rodata` and `.bss` come from the game's file. So any function
  can land alone. Named variables you define are compared with the game's, literals by `try.py` / `progress.py`; a
  variable you only use is `extern`. When the last `INCLUDE_ASM` is gone the file must give all its data itself;
  is that not possible yet, write `INCLUDE_DATA` (one line) in its place and say so in `leads.md`.
- A static function or variable without a name in the game: give it one, add `main,0xADDR,name` to
  `config/symbols.csv` (mangled as the compiler writes it), use it in `INCLUDE_ASM` and calls too.
- A byte-identical build does not prove a unit's borders: also check that its `.rodata`,
  strings and static data follow the same order.
- Modules: near-copies are one source built several times with other defines, not several
  sources. Match one, then look at what the others change.

## Files of the modules

- `modunits.py em10` lists the files of a module, `config/module_units.csv` where each is linked. One source `src/modules/<file>.cpp`
  serves all its modules; a file that is in `em40`-`em4f` too must match at `-O1` and `-O0`.
- `newunit.py modules/<file>`, then `configure.py`, `ninja`, land. From there as in main: one `INCLUDE_ASM` after the other becomes C++.
  `func_…` in a line is only a label (address in the first module): the order of the functions counts. When you write a
  static function, just name it; no line in `config/symbols.csv`. A static function that is still
  `INCLUDE_ASM` and has callers in C++: declare it without `static` and give its line your name, `INCLUDE_ASM(openBox__Fi);`.
- `try.py src/modules/x.cpp --all` compares with the first module, `--image em40` with another one; `progress.py` checks all.
- Nothing was removed in a module. **All functions the compiler writes must be there, and no more**: the inline ones at the end
  tell which classes and templates the file uses. A nameless one there is the second copy in the module; `newunit.py` names it.
  These lines go together: when the class is defined and its first virtual function is C++, `~X`, `__tfX`, `beginEvent`, ...
  appear by themselves, class by class in the order of the definitions.
- Without optimisation more inline functions stand at the end of a file: `newunit.py` writes both lists between `#ifdef __OPTIMIZE__`
  and `#endif` (`src/modules/em10.cpp`); the block goes as soon as the headers make the compiler write them.
- `_prolog`, `_epilog`, `_unresolved` are `extern "C"` functions of the file: they put the module's functions into pointers of main.
- Static object: `cMot3 mot3Wep50;` gives `__static_initialization_and_destruction_0` and `_GLOBAL_$I$...`; both `INCLUDE_ASM` lines go.
- A file built with other defines per module: `"units": {"src/modules/x.cpp": {"images": {"em10": "-DEM=10"}}}` in `config/compiler.json`.

## Headers

`include/<unit>.h` for each unit of main, written once by `tools/headers.py` from the symbol table, the virtual
tables and the type_info functions; now edited by hand. What that means for you:
- Every class and named function is already declared, in the header of the unit that owns it; types used by many have
  `types.h`, `vec.h`, `unit.h`, `coord.h`, `manager.h`, `gx.h`. Look with `cppscan.py NAME` or `headers.py --owner`
  before writing a type; never declare it a second time. A type that only one file uses stands in that `.cpp`.
- Sure: names, parameters, `const`, base classes, what is virtual and its slot. **Not sure**: `int` as return type (often a
  pointer or `bool`), `void` (may return something nobody reads), whether an implicit constructor or destructor was
  written. `struct X { };` and `enum X { X_0 };` are places to fill. `// inline` = the body belongs there.
- A variable: `extern` in the header of the unit in whose `.data` / `.bss` it lies.
- The members come from the code (`tools/classes.py`): offsets are right, a type with `?` is a guess, `field_0x..` has no known
  meaning. Give a real name only with evidence. Classes of modules without a header: `classes.py NAME --fields`.
- Members in order with their offset: `u16 parent; /* 0x88 */`, unknown stretches `u8 field_0x0c[0x58]; /* 0x0C */`. Split a
  stretch only where you need it, one member per line: then two lanes rarely touch the same line. A changed shared
  header: `tools/verify.sh` checks all users; land it at once.
- Include only what you use; `struct X;` is enough for pointers and references.

A `cXxxMgr` hides the `create` of its base: call `LightMgr.cManager<cLight>::create(...)`; `cLightMgr` has inline ones that pass it on.
`new.h` (the library's `<new>`: "bad_alloc") and `light.h` (its three `cManager<cLight>::create`) are visible in a unit's literals and
leftovers: include them in a `.cpp` exactly when the game has these marks.

Functions of the C library and the kernel: `libc.h` (add there). `HALT(line)` in `debug.h` is the game's
`OSReport("HALT %s(%d)\n", __FILE__, __LINE__)` + write to 0x11111111; the unit defines `SOURCE_FILE` with the original path.
**A unit with classes, step by step** (model: `src/map_obj.cpp` with `include/map_obj.h`; smaller: `src/ctrl11.cpp`):
1. The unit's class first, its manager behind it: the order of the class definitions is the order of their inline functions, type_info
   functions and virtual tables in the object.
2. The manager: `memAlloc`, `memFree`, `memClear` get their one-line bodies in the class; constructor `: cManager<cMap>(sizeof(cMap), 0)`.
   The first argument in the asm is the size of the class: use it to check the members.
3. Destructors: write none that is not in the names. An implicit one that calls `_$_3OTW` or the like comes from a member with a destructor.
4. The object itself (`cMapMgr MapMgr;`) gives the static constructor and destructor. The function both call has the name
   `__static_initialization_and_destruction_0$map_obj`.
5. Work memory `u8 work[...]` of a general class: a struct of the unit, `CTRL11_WORK* wk = (CTRL11_WORK*)work;`.
6. No `INCLUDE_ASM` left: `deadstrip` compares order and leftovers, `check_files.py` the data; a start of `.data` / `.bss` that the unit's own
   variables contradict is wrong in `config/sections.csv`.
Model units: `src/light08.cpp` (complete with data), `src/main_mem.cpp` (statics, structs, arrays), `src/et.cpp`.

## Vector unit and 128-bit code

18% of the game's bytes are functions with vector-unit instructions; 97% of those are ordinary C++ around the 11 inline
functions of `include/vu0math.h`. They are the GameCube library's names; the game's code calls them like that.
- `PSVECAdd(a, b, &d)`, `PSVECSubtract`, `PSVECCrossProduct`, `PSVECScale(a, &d, f)`, `PSVECMag`, `PSVECSquareMag`, `PSVECDotProduct`,
  `PSVECDistance`, `PSVECSquareDistance`, `PSMTXIdentity(m)`, `TransMatrix(m, pos)`. Read the block, call the function; the operands are
  the `lqc2` (sources) and the `sqc2` (result). The others (`PSMTXConcat`, `PSVECNormalize`, ...) are real calls: `ps2mtx.h`.
- `pcpyld` / `pextlw` on `t0`-`t2`, `sq`, `addiu 16`, `sw 0(sp)`, `sw` = one `PutQuad(otw->ptr, ...)` of `include/vu0packet.h`, on the member itself.
- **Declare vectors as `Vec`, not `tagVec`** (`vec.h`): `Vec` lies on 16 bytes. `a = b` is then `ldl/ldr/sdl/sdr`; a copy of a struct that holds
  a `Vec`, and one passed by value, is `lq/sq`; `Vec v = { 0.0f, 0.0f, x }` is `por; sq` and the member stores that are not 0.
- A `lui at, 0x7000` in the middle of a block is the same function with a fixed address in the scratch pad as operand.
- A block that no function there makes: a small named `inline` function in `include/vu0<unit>.h` (two units: `vu0math.h`), one `asm` statement,
  C++ operands: `"m"(*v)` when the offset is in the `lqc2` itself (`0xC0(a0)`), `"r"(v)` with `"memory"` when it is 0 behind an `addiu`.
  Never `volatile`. Floats go in and out with `"r"`; `mfc1 $t0` inside the block means `"f"` and `$8`.
- Functions that are as a whole one block stand in `config/vector_functions.csv`: plain functions in the `.cpp` with one `asm`. `progress.py`
  reports them apart. `tools/check_rules.py` refuses every other `asm`. Which places are left: `process/notes/F9_vector.md`.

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
