# F1: the inventory, settled

## The goal in numbers

**10,206 distinct game functions, 4,817,720 bytes** (what `tools/progress.py` counts).

| | functions | bytes | distinct | distinct bytes | named |
|---|---|---|---|---|---|
| boot ELF, game | 5,088 | 1,510,300 | 4,153 | 1,459,172 | 77% |
| modules, game | 23,524 | 16,028,464 | 6,053 | 3,358,548 | 24% |
| boot ELF, library (not counted) | 3,147 | 491,768 | 2,525 | 468,396 | |
| modules, library (not counted) | 18,317 | 2,129,572 | 56 | 6,920 | |

"Distinct" = same words after the relocated fields are cleared; the first copy counts. So `Esp0d_Create` and
`Esp13_Create` (same code, other table) count once, though both must be in the source: 935 functions (51 KB)
of the boot ELF are such copies. The table is written by `tools/inventory.py`.

By size (distinct): up to 128 bytes 2,908 functions, 0.20 MB; 129-512: 4,393, 1.23 MB; 513-2,048: 2,615, 2.47 MB; above: 290, 0.91 MB.

## Doubtful points, decided

| point | decision | evidence |
|---|---|---|
| 11 rows of kind `asm` | 10 are game, 1 library; the kind is gone | The 10 stand between compiled functions, inside a file by the unit table; a hand-written `.s` would be an object of its own. `0x227f60` is a plain C interrupt handler (only `sync`, `ei`). The others are inline vector-unit assembly in C++ (`PSMTXConcat` ...): `0x1f4888` even has its loop in it. That they were `asm` statements is a guess, that they belong to a game file is not. `0x100250` is a bare system call after `_exit`: start-up code |
| `cselib` | counts as game: 117 functions, 15,840 bytes (0.3%) | Its sound driver in `MODULES.DAT` prints "CAPCOM Sound Engine Ver.0.13", the paths are `D:/ps2/Bio4/cselib/src/*.c`: Capcom's own C code, built in the project's tree. Neither Sony nor bought middleware. To take it out again: its range back into `LIB` in `tools/inventory.py` |
| end of `cselib` | `0x29c800` | the two functions there are system call stubs (Sony's kernel library) |
| a game function equal to a library function | compared apart | 3 methods of `cFence20e` (`return 0` and the like) were hidden behind CRI functions |
| library ranges of the boot ELF | confirmed | names in both ranges are all GCC runtime, CRI, Sony, newlib; no game class in them |
| library part of the modules | confirmed | the 56 distinct ones are GCC runtime, soft float and `sceVu0...` (sscrn) |

For F2: `cselib` uses gp-relative access (51 places, `.sdata`/`.sbss`), the game never does. So the game was probably built with
`-G 0` and `cselib` with another value.

## The source files of the boot ELF

`config/units.csv`: **265 files** (253 of the game, 12 of `cselib`), every counted function of the boot ELF is in one.
`tools/units.py --list` prints them with size and place of literals and data, `--csv` for scripts, without an option it checks
them. 73 files are under 1 KB, 138 up to 8 KB, 54 above (these hold 967 KB). Largest: pl_npc 44 KB, sce_at 38, em_atck 37, em_door 34,
esp_sub 34, card 32, em_wep 31, item 29, ps2trans 27, EtcModel 27.

How the starts were found, strongest first:

1. `init`, 28: `_GLOBAL_$I$`/`$D$` closes a file. `weak`, 127: an ordinary function after weak ones.
2. `leftovers`, 44: nearly every file includes a header whose inline functions the linker removed when they came again. They stood at
   the end of the object and left their 8-byte pieces there: from 0x19d290 on `addiu sp,sp,0x40` + `addiu sp,sp,0x10`,
   before that one or two times 0x10. Of the 98 places with the 0x40+0x10 pair 43 are file starts, 49 stand before the weak
   functions and 5 before the initialiser of a file. The one exception is inside `em` (0x1bb1d8), where a static function
   is used across it.
3. `constants`, 17: each file has one block in `.rodata`, in the order of the files. Most start with the string "bad_alloc"
   (from a header) and many end with "5cUnit". From `esp` to `EtcModel` there are 17 such strings and 17 files.
4. `names`, 47: only the subject of the names changes. **These starts are guesses**; a wrong one does little harm, because no
   static function, literal or static variable is shared across it.

The check: no static function and no literal is used by two files, all blocks of literals are in the order of the files and no
block starts inside a file (0 contradictions). Open: two blocks between `ps2_dma` and `ps2gx` belong to no file (all functions
removed, or one of these files is really two).

File names: 23 from the initialiser symbols, 26 from path strings, **216 are guesses** after the class or the functions. They respect that
the files stand in three alphabetical runs (cam_ctrl ... ssprim, act_btn ... view, at_eff_info ... ik).
The guesses `em_cloth`, `em_set`, `em_atck` do not: their real names sort between `em` and `em_barred`. The numbers
of `obj13` to `obj41` are the ids that the `Set...` functions pass to `ObjMgr`; `obj02` and `obj06` follow from the order.

The modules have the same marks (`bad_alloc`, `_GLOBAL_$I$`, paths such as `ss_map.cpp`, `r51e.cpp`, `st1.cpp`), but not the leftovers. Their files: `process/notes/F4_modules.md`. Not split
here (`unit` is empty): part F4.

## Clusters

951 clusters at 0.85 opcode similarity hold 3,443 functions; 608 KB (12.6%) follow from a finished sibling. The biggest (bytes gained):

| first member | members | bytes |
|---|---|---|
| wep19:0x1ed0 `cObjHandGre::setMotion` (all weapons) | 36 | 19,104 |
| em13:0x4b258 `Em13Set` | 10 | 14,128 |
| main:0x2437f0 `PenClothMove3` | 3 | 10,649 |
| main:0x1fec58 `Et32_init` | 45 | 9,626 |
| em14:0x4b258 `Em14Set` | 6 | 8,439 |
| em40:0x7f460 `Em40Set` | 2 | 7,194 |
| em45:0x7f460 `Em45Set` | 3 | 6,791 |
| sscrn:0x1da20 | 21 | 6,725 |
| main:0x1fc408 `Et03_init` | 26 | 5,236 |
| em25:0x3990 | 6 | 4,829 |

## The 20 largest functions (instructions)

em40: 0x3eee8 2,554; 0x93f8 2,026; 0x4cd98 1,979; `Em40Set` 1,827; 0x69f00 1,778; 0x459d8 1,773; 0x1c918 1,627; `cEm10::move` 1,595;
0x3bf38 1,448; 0x3d5d8 1,409; 0x2288 1,384; 0x27d00 1,382. em41: `Em41Set` 1,810. st2_0: `cSceObj::move1` 1,773 (VU). st2_1: 0x9430 1,675.
st3_3: `R320Init` 1,580; `R320Main` 1,342. main: `PenClothMove3` 1,519, `PenClothMove` 1,465, `PenClothMove2` 1,364 (all VU).
48 functions have over 1,000 instructions (256 KB).

## Vector-unit code

969 distinct functions (860,700 bytes, 18%) contain VU0 instructions: 535 in the boot ELF, 434 in the modules. Mostly a few inline helpers
between normal code: under 10% of the instructions in 660, 10-50% in 290, over half in 19 (1,944 bytes, all in the boot ELF,
the largest `VecLinearDecomposition`, 312 bytes). A small set of inline helpers in `include/vu0*.h` covers most of it.
