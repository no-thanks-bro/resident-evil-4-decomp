# F3: the rebuild of the boot ELF

`tools/dk.sh python3 configure.py && tools/dk.sh ninja` (always both), `tools/verify.sh` checks. From nothing 23 s
(17 s of it splat), after one changed file 1-2 s.

| piece | what |
|---|---|
| `tools/split.py` | disc -> `asm/` through splat; its configuration is written from the ELF's sections, `config/units.csv`, `config/sections.csv` and the names of `tools/image.py`. Runs only when one of these changed |
| `configure.py` | `build.ninja`, linker script (every unit at its address in every section), `build/manifest.json`. A unit is C as soon as `src/<unit>.cpp` exists |
| `tools/deadstrip.py` | the original linker's removal of functions, on a compiled object |
| `tools/check_files.py`, `config/not_rebuilt.txt` | hashes of all 136 files; what is not rebuilt is named in the last line of `verify.sh`; an unlisted missing file, or a listed one that exists, is an error |

ELF header, section table and the vector unit overlays (`.DVP.overlay`: microcode that also lies in `.data`) are taken
over raw. `.sndata` is written by name: a C unit that lacks a named function, or has it under a wrong name, does not link.

## Leftovers of removed functions

The linker removed functions without a user, and all copies but the first of an inline function, in units of 8 bytes;
a function with an odd number of instructions leaves its last one and the padding word. Proof: the GCC runtime of main against the whole one in `em10`: of the nine functions removed
between `__unpack_f` and `fptoui` the six of odd size have their last words there, in order, the three of even size nothing.
Relocated fields of leftovers are 0. `.rodata` was not cleaned: second copies of virtual tables
and the literals of removed functions are still there.
A C unit gives them by itself when its classes are complete; `deadstrip.py -v` lists where source and game differ.
A leftover of an unknown function is taken from the disc, so it does not stop a unit.

First real test: `process/parked/light08/light08.cpp`, a complete C++ unit (constructor, virtual destructor, type_info).
With it the boot ELF keeps its hash; both leftovers at its end come from its own removed copies of `__tf5cUnit` and
`_$_5cUnit`. It waits only for shared headers.

## What the next parts need to know

- GCC writes inline functions and virtual tables into `.gnu.linkonce` sections. The game has them in `.text` and `.rodata`
  in the order of the compiler's output; the profile does that with a `sed` step (`sections`).
- `__ti...` (type_info nodes) are common variables: the linker put them at the end of `.bss`, now part of `lib`. All
  other commons too, probably. They still need a place of their own when `lib` is taken apart.
- Japanese strings are Shift-JIS; in `asm/` they are words. Sources need a conversion before the compiler.
- `INCLUDE_ASM`: no files per function yet (F6). The compiler's own assembler would have to read them, or the object gets
  them in a second step.
- Borders in `.data` and `.bss` are the first variable used by one unit only; `.bss` is the least certain.
- `tools/units.py --csv` gives a wrong `.rodata` start for `act_btn` (0x3af1b0 is the "bad_alloc" of the GCC runtime; right:
  0x3b5d90) and starts 12 units after their first virtual table; `config/sections.csv` has the corrected values.
- The clock of the container can be seconds ahead of the host's: a file edited right after a build looked older than it.
  `configure.py` corrects the times (`fresh()`); `ninja` alone can miss an edit.

## Optimisation level per unit

Not all of main is `-O1`. The type_info functions `__tf...` have one fixed form per level (`-O1`: registers are saved first,
then `lui`; `-O2`: `lui` in second place). Checked with the compiler: `__tf` at `-O2` is exactly the code of `__tf6cLight` and
`__tf6cEsp43`, at `-O1` that of `__tf8cLight08`. No unit has both forms. Units without a `__tf` are judged by how their functions
save registers (over 70% in one block: `-O1`, under 30%: `-O2`), which is weaker evidence.

The list is now column `opt` of `config/units.csv`, checked with compiled functions: `process/notes/F2_compiler.md`. Modules:
all `-O1`, but `em40`-`em45` and `em4e` `-O0`.
