# Set-up: the analysis tools

All six are Python 3 without packages (`funcasm.py` alone needs rabbitizer, so the container), print their
usage with `-h` and cache in `build/`. A function is written `image:0xaddr` everywhere (`main:0x19e418`,
`em10:0x4130`); a name works too, mangled or not.

| Tool | What it does |
|---|---|
| `tools/image.py` | loads main or a module: sections, symbols, relocations, functions, virtual tables; `--check` tests all boundaries |
| `tools/demangle.py` | GCC 2.9x names to readable ones; `--classes [CLASS]` members, statics, virtual table; `--check` |
| `tools/inventory.py` | writes `config/functions.csv` and `config/module_funcs.csv`, prints the totals below; `inventory.py em10` lists a module with the first copy of each function |
| `tools/similar.py` | nearest neighbours by opcodes, `--clusters`, `--cluster FUNC`, `--order` (reads `progress.py --done` once a build exists) |
| `tools/refs.py` | users of a function or address over all images, `--from`, `--strings`, `--ctors`, `--units` |
| `tools/funcasm.py` | one function as GNU as text with names, strings, floats, switch tables; `--draft` = m2c's C |

## The SNDLL format (`SNR2`)

Header, 32-bit words (a module: pointers are offsets in the file, and the file is the loaded image, .bss
included; in main the header is at the start of .sndata, pointers are addresses and words 1 and 2 mean nothing):

| Word | Meaning |
|---|---|
| 0 | `SNR2` |
| 1, 2 | imported relocations: table, count. Entry 12 bytes: offset, `symbol index << 8 or ELF type` (2 = 32, 4 = 26, 5 = HI16, 6 = LO16), addend; the field itself holds 0 |
| 3, 4 | symbols: table, count. Entry 12 bytes: name pointer, value, `kind << 16 or 16-bit name hash`. Kind 1 import, 2 global, 3 weak, 4 absolute (`_gp`, `_end`, ...) |
| 5 | name of the ELF file (`..\PS2_EE_RELEASE\em10.elf`) |
| 6, 7 | `__do_global_ctors`, `__do_global_dtors` |
| 8 | pointer to {0, `_prolog`, `_epilog`} |
| 9, 10 | 3 and 0x80 in every module looked at (version and alignment?) |
| 11 | file size |
| 13, 14 | the module's own relocations: a byte stream up to the end of the file |

The own relocations: byte `b`: type = `b & 3` (0 LO16, 1 HI16, 2 26, 3 32), step = `b & 0xfc`, added to the
current offset. Step 0: a 32-bit absolute offset follows; offset 0 ends the stream. The fields hold module
offsets. All 135 modules decode to exactly the end of the file and every field fits its type (0 exceptions),
so the masked code of a module is exact.

Image of a module: .text from 0x80, then the data (aligned to 0x80) up to the first name string. The borders between
.data, .rodata and .bss are not stored; `image.py` calls all of it `.data`. Game code comes first, then
`_prolog`/`_epilog`, then from `__do_global_dtors` on a private copy of the GCC runtime.

Main has all of this in its symbol table too: the weak flag tells inline and implicit functions from
ordinary ones, a missing name means a static function.

## Function boundaries

50,076 functions: main 8,235, modules 41,841. No overlap, no code outside a function. Starts known by a symbol: 29,132;
called or jumped to 10,444; address taken 9,631; only by code following a finished function 869.
Blind test (symbols ignored, `main`, `em10`, `em40`, `sscrn`, `st1_0`, `wep05`): 23 of 7,453 named starts are missed, all
in library code (mostly after a call that does not return), and no false start is found. The 248 "doubtful" ends
are 242 times `terminate`/`unexpected` (they end in a call), three `sceVu0RotMatrix*`, two kernel
routines and `func_00100250` (a system call without a return), all library or start-up code.
GCC uses `b` inside functions; every forward `j` in main is a tail call (library code only).

**Leftovers of removed functions.** The .text of main holds 1,523 pieces of 8 bytes, one instruction (mostly
`addiu sp,sp,N`, the last delay slot) and a zero word: 763 in game code, 760 in libraries. It looks as if the linker removed unused functions
in units of 8 bytes, so that one with an odd number of instructions leaves its last one. They
are not functions, but a byte-exact main has to reproduce them (`Image.residue` lists them). Modules have none.

## Inventory

| | functions | bytes | distinct | distinct bytes | named or with a named copy |
|---|---|---|---|---|---|
| main, game | 4,960 | 1,493,384 | 4,043 | 1,442,896 | 78% |
| main, hand-written (guess) | 12 | 1,084 | 11 | 1,032 | 36% |
| main, library | 3,263 | 507,600 | 2,596 | 483,148 | 59% |
| modules, game | 25,081 | 16,067,320 | 6,051 | 3,358,532 | 24% |
| modules, library | 16,760 | 2,090,716 | 56 | 6,920 | 91% |

- **Distinct game code: 4,802,460 bytes in 10,105 functions** (main 1,443,928, modules 3,358,532). Library share of main: 25%.
- Biggest modules by new code: em40 526 KB, em10 307 KB, st5_0 193 KB, sscrn 182 KB, st2_3 119 KB, st2_1 114 KB, em39 106 KB.
- VU0 macro instructions in 535 functions of main (443,788 bytes) and 434 of the modules (416,912 bytes): 18% of the
  game code, so inline VU0 assembly is a main topic.
- Over 1,000 instructions: 48 functions, 256,396 bytes; the largest are em40:0x3eee8 (2,554), em40:0x93f8 (2,026), em40:0x4cd98 (1,979).
- Siblings at 0.85 opcode similarity: 949 clusters, 3,408 functions, 607 KB that follow from a sibling (12.6%);
  at 0.70: 1,205 clusters, 1,106 KB (23%). Largest: `setMotion` of the weapon objects (36 members, 19 KB),
  `Em1xSet` (10 + 6, 22 KB), `PenClothMove3` (3, 11 KB), `EtNN_init` (45 + 26, 15 KB).
- Names: 9,889 distinct, 6,701 mangled and all demangled, 3,188 plain C. 281 classes in main, 198 with a virtual table.
  Virtual tables have 8-byte entries {delta, index, function}, entry 0 is the type_info function.

## Source files of main

`refs.py --units` proposes 241 files: 157 starts are hard, 83 soft, 1 from a doubled string; 39 have a known name.
An object is laid out as ordinary functions in source order, weak ones, `_GLOBAL_$I$`, `_GLOBAL_$D$`. None of the
hard starts is contradicted by a static function or a literal shared across it. The game's files come
in two alphabetical runs: cam_ctrl ... sscrn (0x100250 to 0x1756f0) and act_btn ... tv_mode, effects
(0x19d290 to 0x298790); between them the GCC runtime and CRI ADX, after them cselib, Sony's libraries, newlib, CRI Sofdec.
cselib has path strings `D:/ps2/Bio4/cselib/src/*.c`; it counts as library here.

## How it was checked

- 780 random functions of main and seven modules: the text of `funcasm.py` assembled with the
  R5900 assembler gives the original words (relocated fields masked) for all 780. Two functions were also compared with objdump.
- %hi/%lo pairing follows the registers: on 65,512 imported pairs, where the symbol is known, 194 are wrong (0.3%).
- m2c (`-t mipsee-gcc-c`): 82 random game functions, 69 clean drafts, 13 with `M2C_ERROR` marks (mostly lqc2 and other VU0 or MMI), 0 failures.
- `module_funcs.csv` is expanded again after writing and gives back every module function.

## Doubtful points

- References of main are recovered, not stored: a constant such as 0x3a0010 built by lui+addiu looks like an
  address, and a data word in the address range counts as a pointer. This also touches the masked code of main.
- `kind` is by address range and content only. The 12 `asm` rows (`PSMTXConcat`, ...) may be C functions with inline VU0 code.
- `dup_of` joins all tiny functions with the same code (`return 0`), whatever class they belong to.
- Soft unit starts split too much where one file has several classes, and two files without weak functions,
  constructors or a change of names between them stay joined.
- There is no second GCC 2.x demangler here to compare with: binutils dropped that style. Checked by hand and by complete parsing only.
- Register names: `funcasm.py` prints t0 to t7 for $8 to $15; the drafts use a4 to a7, t0 to t3, as m2c wants for the EE.
