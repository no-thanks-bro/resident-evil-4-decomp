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
  `-O0` in em40-4d, 4f. Every enemy adds its own `emNN_set`.
- The ten modules em45-4d, 4f have the same code.
- Names from symbols or paths are 16; from a function (`R100Init`) 160; 145 are guesses. Starts marked `names` or
  `range` are the weak ones: look there first when a file has a function too many or too few.
- Second copies of inline functions lose their name and nobody calls them: 426 of 426 checked. A nameless function at the end
  of a file's code is such a copy; the compiler writes it by itself when the header is included.

## `-O0` files show the headers

- Unused `const` variables of the headers stay in `.rodata` at the end of the file (`include/angle.h` was found like that). The end of
  em40's `em10` .rodata (before 0x8ab10) has more, still to be put into headers.
- The return form of `-O0` (see `[flow]` in `process/idioms.md`) proves that a getter stood in a header of `new.cpp`.

## Open

- `INCLUDE_ASM` does not work in modules: a source there must be complete. `tools/deadstrip.py --partial` has to fill functions
  with their relocations (`image.reloc_at`) and must run per module.
- Only `new` and `r534` were built from C++. Not tried yet: a file with virtual tables, commons, `.ctors`, or
  duplicate inline functions.
