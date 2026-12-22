# F4: the modules

Built by `tools/modbuild.py` (rules), `tools/modsplit.py` (module -> asm per unit), `tools/mkrel.py` (linked ELF ->
`.rel`). Tables: `config/module_sections.csv` (where every unit lies), `config/module_units.csv` (the files, how sure
name and start are, `like` = nearest other file). `tools/modunits.py [MODULE | --unit U]` shows and checks them.

## File format, what was missing in `setup_tools_analysis.md`

- Text starts at 0x100 (0x80-0x100 is zero). Sections in order, each aligned to 0x80: `.text .data .rodata
  .gcc_except_table .sbss .bss`; commons of up to 8 bytes in `.sbss`, the others after the statics in `.bss`.
- Name hash: h = h * 31 + c, low 16 bits. First symbol: the empty name.
- Imported relocations: the field holds 0 for HI16, 26 and 32, but LO16 keeps the low half of the addend; the
  addend is in the table as well.
- Order of the own relocations: by address, but every `%hi` directly before its `%lo`. Which `%lo` depends on the
  assembler: rule `next_lo` for game files, `first_free_lo` for the runtime library. The rule works per
  file, so a wrong border between two files can show up as a wrong order (it corrected st3_0 and st5_0).

## Files

- 321 files in 135 modules, 21 of them in more than one; those are the same object linked several times: write them once.
- `new` (operators new and delete) is in every module. The `em10` file is one source: `-O1` in em10-17, 19-20,
  `-O0` in em40-4d, 4f (em4e is `-O0` too, but another file). Every enemy adds its own `emNN_set`.
- The ten modules em45-4d, 4f have the same code.
- Names from symbols or paths are 16; from a function (`R100Init`) 160; 145 are guesses. Starts marked `names` or
  `range` are the weak ones: look there first when a file has a function too many or too few.
- Second copies of inline functions lose their name and nobody calls them: 426 of 426 checked. A nameless function at the end
  of a file's code is such a copy; the compiler writes it by itself when the header is included.

## `-O0` files show the headers

- Unused `const` variables of the headers stay in `.rodata` at the end of the file (`include/angle.h` was found like that). The end of
  em40's `em10` .rodata (before 0x8ab10) has more, still to be put into headers.
- The return form of `-O0` (see `[flow]` in `process/idioms.md`) proves that a getter stood in a header of `new.cpp`.

## Files partly in C++ (F11)

- One mechanism with main: `INCLUDE_ASM` leaves two words, `tools/deadstrip.py --module M --unit U --partial` puts the function in, with
  relocations out of the module's table (`modsplit.Unit`). Nothing is removed in a module, so the n-th function of the
  object is the n-th of the file: a name is needed only where the module has one, and a source serves all its modules.
- `.data`, `.rodata`, `.bss` of a file that is not complete are assembled apart (`<unit>.data.o`). Function names and
  jump table cases that this assembly uses are addresses in the linker script (`modbuild.inner_names`).
- `tools/try.py` and `tools/progress.py` find static functions by the same order (`try.places`): no line in `config/symbols.csv`.
- Relocation order: rule `next_lo` for compiled files too; our assembler puts a `%hi` in a branch's delay slot elsewhere (`__tf7cSubAda`).
- Proven with real files: `sub_ada` complete (virtual table, type_info common, relocations); `pl_wep50` in part (static object with
  `.ctors` entry, two virtual tables, templates and the second copies of `cManager<cLight>::create`, which `light.h` alone brings).
- Largest test: `em10` as 394 / 440 `INCLUDE_ASM` lines, linked into 31 modules at both levels: all hashes right, 12 s for all.
- Counting: `config/functions.csv` lists each distinct code once, for the first image that has it; `progress.py` counts a
  function only when the source for that image is C. The `-O0` copies are other code and count for themselves.
- Time of `tools/verify.sh` after one changed function: 13 s on a quiet PC, 25 to 50 s with ten lanes at work; `em10` with its 31 modules
  adds about 10 s. Everything is built again (1 to 2 minutes) when `deadstrip.py`, `modsplit.py`, `mkrel.py` or `image.py` changed.
