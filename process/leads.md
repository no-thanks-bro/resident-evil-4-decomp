# Leads: things another lane can use right now

One line each: `unit or symptom | the fact | from which function`. Delete a line once it is
used up or has become an entry in `process/idioms.md`. This file merges by itself.

- Compiler flags: the game never uses gp-relative access (`-G 0`), `cselib` (0x298790-0x29c800) does, 51 places: other flags.
- Sections: every unit has one block in `.rodata`, in the order of the units (`tools/units.py --csv`); the pieces of removed inline functions stand at the end of its `.text`.
- Optimisation level: about 150 units of the boot ELF are `-O2`, about 90 `-O1`; list and test in `process/notes/F3_rebuild.md`. An "order" miss everywhere in a unit = the other level.
- light08: complete in C++, `process/parked/light08/light08.cpp`; waits for shared headers (F6).
