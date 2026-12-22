# Set-up: the analysis tools

All are Python 3 without packages (`funcasm.py` alone needs rabbitizer, so the container), print their
usage with `-h` and cache in `build/`. A function is written `image:0xaddr` everywhere (`main:0x19e418`,
`em10:0x4130`); a name works too, mangled or not.

| Tool | What it does |
|---|---|
| `tools/image.py` | loads main or a module: sections, symbols, relocations, functions, virtual tables; `--check` tests all boundaries |
| `tools/demangle.py` | GCC 2.9x names to readable ones; `--classes [CLASS]` members, statics, virtual table; `--check` |
| `tools/inventory.py` | writes `config/functions.csv` and `config/module_funcs.csv`, prints the totals below; `inventory.py em10` lists a module with the first copy of each function |
| `tools/similar.py` | nearest neighbours by opcodes, `--clusters`, `--cluster FUNC`, `--order` (reads `progress.py --done` once a build exists) |
| `tools/refs.py` | users of a function or address over all images, `--from`, `--strings`, `--ctors` |
| `tools/units.py` | the source files of main (`config/units.csv`): check, `--list`, `--csv` |
| `tools/card.py` | everything about one function in one call; `--only`, `--skip`, `--selftest`; 1 to 4 s |
| `tools/abi.py` | arguments and return type read from the code; `--check` tests that against the names and callers of main |
| `tools/cppscan.py` | where a function, class or variable is defined or declared in `src/` and `include/` |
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

## Inventory, source files of main

Settled in part F1: `process/notes/F1_inventory.md`. Other facts: 9,889 distinct names, 6,701 mangled and all demangled, 3,188
plain C. 281 classes in main, 198 with a virtual table (8-byte entries {delta, index, function}, entry 0 is the type_info function).

## Return types and drafts (`tools/abi.py`)

A mangled name never says the return type; the code does: v0 (f0) written and not read before the return. In the game code of main
callers read 7,250 results of 21,257 calls and contradict that in a handful of functions (v0 left over on purpose). 3,607 of 3,634 mangled
names take exactly the registers the code reads, or more; most others are `...` functions. Static member functions (19 found) do not
show in the name: their callers never set the last register.

m2c gets these declarations for the function and its callees (`funcasm.py --draft`). Without them its calls were often wrong
(arguments dropped or in another order). Its stack arguments are set to 8 bytes each, and `cvt.w.s`, which rabbitizer does not
know, is given as `trunc.w.s`. Clean drafts now: 86-88% of random game functions; nearly all others hold vector-unit code.

**-O0 twins.** The unnamed functions of the `em10` family stand in the same order in `em40`-`em45`: 346 of 355 pair up between the named ones, and in
312 of the 322 that use names the names agree. `card.py` prints the twin; its draft shows every variable and inline function.

## How it was checked

- 780 random functions of main and seven modules: the text of `funcasm.py` assembled with the
  R5900 assembler gives the original words (relocated fields masked) for all 780. Two functions were also compared with objdump.
- %hi/%lo pairing follows the registers: on 65,512 imported pairs, where the symbol is known, 194 are wrong (0.3%).
- m2c (`-t mipsee-gcc-c`): 82 random game functions, 69 clean drafts, 13 with `M2C_ERROR` marks (mostly lqc2 and other VU0 or MMI), 0 failures.
- `module_funcs.csv` is expanded again after writing and gives back every module function.

## Doubtful points

- References of main are recovered, not stored: a constant such as 0x3a0010 built by lui+addiu looks like an
  address, and a data word in the address range counts as a pointer. This also touches the masked code of main.
- `dup_of` joins all tiny functions with the same code (`return 0`), whatever class they belong to.
- There is no second GCC 2.x demangler here to compare with: binutils dropped that style. Checked by hand and by complete parsing only.
- Register names: `funcasm.py` prints t0 to t7 for $8 to $15; the drafts use a4 to a7, t0 to t3, as m2c wants for the EE.
