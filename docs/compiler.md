# The game's build, and what it means for the source

What the code of the game says about how it was made. Everything here was read from the disc or tried out with public compilers.

## The files

- The main executable, `SLUS_211.34`, is linked from about 265 source files of the game and the libraries of Sony, the
  middleware and the C runtime. `config/units.csv` has the files with their places; it says for each how its name and its start are known.
  The executable keeps the symbol table of SN Systems' loader (`.sndata`): the names of functions, classes, members and parameter types here are the game's own.
- 135 modules (`*.rel`, SN's loadable format `SNR2`) hold enemies, weapons, rooms and screens. They come from 321 files, 21 of which are linked into several
  modules: `em10.cpp`, the common enemies, into 31 of them. Modules have few names; many of their file names here are guesses (`config/module_units.csv`).
- A member called `field_0x…` is known by its offset only.

## The compiler

SN Systems' GCC 2.95.3, build 1.36. Samples of the game's functions compiled with every public candidate
(`tools/bakeoff.py` has the command that repeats this):

| compiler | samples at `-O1` | at `-O2` |
| --- | --- | --- |
| **SN 2.95.3 build 1.36** | 40 of 47 | 43 of 46 |
| SN 2.95.3 build 1.14 | 14 | 24 |
| SN 2.95.2 build 2.73a | 15 | 25 |
| Sony 2.9-990721 | 12 | 8 |
| Sony 2.9-991111 | 11 | 8 |
| Sony 2.96 | 2 | 0 |

Sony's compilers refuse some of the samples altogether, 2.96 most of them.

Flags: `-G0 -g -fno-exceptions`. The level differs by file: `-O1` or `-O2` in the main executable (column `opt` of `config/units.csv`), `-O1` in the modules,
none in the modules `em40` to `em4f`. `cselib`, the sound code, is C with `-O1 -G8`. `config/compiler.json` has all of it.

The game's own build was probably a slightly later one. Three differences show, and the build makes up for each:

1. **Late loads** (`tools/late_loads.py`). Build 1.36 assumes that a store through a pointer to a member cannot change a global variable (GCC's alias.c,
   `fixed_scalar_and_varying_struct_p`) and loads the variable before the store. The game loads it afterwards, in every place found.
2. **One constant of two widths** (the same tool). In a loop, build 1.36 keeps one register for the number 1 of an `int` and the number 1 of a byte
   (loop.c, `combine_movables`). The game has two, in every place found.
3. **Short loops** (`tools/ps2as.py`). The processor needs loops of a minimum length. The assembler of build 1.36 fills them up with `nop` to 7 instructions, the game's to 6.

For the first two the build changes five bytes in a copy of the compiler. Everything that matched before the changes matched after them as well.

## The linker

SN's linker removed functions that nobody calls, and all copies but the first of an inline function, in steps of 8 bytes. A function with an odd number of
instructions leaves its last one behind. Its literals and tables also stay. `tools/deadstrip.py` does the same to our objects. That is why the source has
functions without a user: their remains are in the game. In the modules nothing was removed.

## What the marks in the source mean

- `/* FAKE: ... */` The code matches, but it is probably not what the programmers wrote; the comment says what is odd. Better forms are welcome.
- `/* GUESS: ... */` The game removed this function, or nothing reads these bytes. Only what the comment names is known, the rest is made up around it.
- Assembly stands only where the original had it: vector instructions (`include/vu0*.h`), system control (`include/eectrl.h`), 12 functions that are
  one block of vector code (`config/vector_functions.csv`) and sixteen short helpers of ordinary instructions that this compiler never produces.
  `tools/check_rules.py` holds their exact texts. The names of five vector helpers come from the public GameCube library, whose set they complete.

`tools/dk.sh python3 tools/check_rules.py --list` names every `FAKE` and `GUESS`.

## How the form of the source shows in the code

The order of the declarations, an inline function or a sign is enough to change the registers. The ones that decide most often:

| in the code | in the source |
| --- | --- |
| `slt` against `sltu`, tests of a `switch` in another order | signed or unsigned type of the variable |
| a loop that tests at its top and jumps back at its end | the condition calls an inline function: `i < getArrayNum()` |
| the same call in both arms of an `if`, not joined | the result goes into a variable, `return` stands behind the `if` |
| a branch to a block at the end of the function | the test is the other way round, with the early `return` first |
| extra jumps at the end of a function without optimisation | the function before it: one with a `switch` adds them, one that returns a local variable takes them away |
| unused constants in the read-only data of a file without optimisation | `const` variables in the headers it includes |
| a second copy of an inline function or a virtual table | the class is complete in the header and the file uses it |
