# Queue

Written by the main session. State: `open`, `lane N` (running), `done`. An agent finds its
part with `grep -n -A14 "Part F3:" process/queue.md`. Delete done parts at each checkpoint.

## Phase 0: the foundation (serial where it says "after")

| part | state | after | what |
| --- | --- | --- | --- |
| F1 | done | - | inventory settled |
| F2 | done | - | the compiler and its flags |
| F3 | done | - | split and byte-identical rebuild of the boot ELF |
| F4 | done | F3 | the modules: split and byte-identical rebuild |
| F5 | done | F1 | `card.py`: everything about a function in one call |
| F6 | done | F2, F3, F5 | C in the build; pilot of one plain unit |
| F7 | lane 3 | F6 | pilot of one C++ unit with virtual functions and static objects |
| F8 | lane 7 | F6, F11 | pilot of one module and its near-copies |
| F9 | done | F2 | how the vector-unit code was written |
| F10 | lane 2 | F2 | the class map |
| F11 | lane 4 | F4, F6 | modules partly in C++ |
| M1 | lane 1 | F9 | the math units; the second progress number |
| M2 | lane 5 | F6 | the sound engine `cselib` (C) |
| M3 | lane 6 | F6 | the PS2 system units |

F1, F2 and F3 start together (three lanes). The checks themselves are still being finished in this
phase, so parts F2, F3, F4 and F6 may change protected files: they land with `ALLOW_PROTECTED=1`,
run `tools/selftest.py` (must end `SELFTEST OK`) and say in the report what they changed. Never
`config/checksums.sha1`.

### Part F7: pilot of C++ units with classes
First the shared header behind the "bad_alloc" and "vector" literals and the leftovers of
`cManager<cLight>::create` (see `process/leads.md`): until it is found, most units cannot give their own data and
need `INCLUDE_DATA`. Also `cManager<T>::destroy` (one `nop` off). Then `ctrl11` (11 functions, `-O1`, virtual
functions) and `map_obj` (16, `-O1`, virtual functions) completely with their own data, no `INCLUDE_DATA`; then
`cam_motion` (5, `-O2`). Solve what comes from the class definition: virtual table, destructors, static
initialiser, inline members. Then take `INCLUDE_DATA` out of `et` and `main_mem` if the leads now allow it.
Done: these units landed; the pattern in `process/guide.md` as the model for all later units.

### Part F8: pilot of a module
One small module (`wep…` or `pl…`) completely, then its near-copies from the same source.

### Part F10: the class map
The types decide how fast the mass work goes. Collect what the game's files say about its classes, for the
boot ELF and the modules together, with a script that can run again: names and namespaces from mangled names;
base classes from `__tf` functions, constructors and virtual tables; virtual functions with their slot; size from
`new`, arrays, `cManager<T>` and the like; methods with parameter types; members from the offsets that methods of the
class use on `this` (offset, width, signedness, float, pointer to what, how often, by whom). Every entry says
whether it is proven or a guess. Output: `tools/classes.py NAME` (one class at a glance, under a second),
a table under `config/` if others need it, and `tools/card.py` shows the class of the function in short form.
Then write the headers of the classes most units depend on (by number of functions that use them: `cUnit`, `cModel`,
`cEm`, `cManager<T>` ... the script decides), in the layout that part F6 lands. Unknown members get a neutral name with
their offset (`field_0x1c`), never an invented meaning.
Done: the tool, the list of the 40 most used classes with size and how sure, the first shared headers.

### Part F11: modules partly in C++
`INCLUDE_ASM` works in the boot ELF but not in modules (`process/notes/F4_modules.md`, "Open"): make it work,
with the relocations of the functions still in assembly, also for a source that is linked into several modules
or built several times with other defines or another `-O` level. Then prove what no module source has shown yet,
each with a real file of the game: virtual tables, commons, `.ctors` / static objects, second copies of inline
functions. Settle which modules are `-O0` (F2 says em40-em45 and em4e, F4 says em40-4d and 4f) and correct
`config/compiler.json` and the notes. A function that stands in several modules must be counted once.
Done: one module file with some functions in C++ and the rest `INCLUDE_ASM`, landed, all 135 hashes right; the way
to turn a module file into C++ in `process/guide.md`.



### Part M1: the math units
`ps2mtx` (23 functions), `math` (22), `sub` (24), `geometry` (4), `rnd` (6), all `-O2`: many units call them and use
their inlines, so they come first. Find the `ABSF` form (`Vu0Cosf`, `Vu0Atan2f`). First of all a small thing: the
line `apart:` of `tools/progress.py` also appears in the landing line and in `README.md` (`tools/land.sh`,
`tools/progress_svg.py`), with a plain sentence that these functions are vector assembly in the original too and
are not part of the main number. The main number and its total stay as they are.

### Part M2: the sound engine `cselib`
12 small units of C code (`Cse*`, `eml*`, `efl*`, `ealMidSeq`; 16 KB), Capcom's own library. Its flags are not
settled: only 3 of 8 samples match with `-O1 -G8 -g` (`process/notes/F2_compiler.md`). Settle them first, with
samples that decide, then match the units one by one.

### Part M3: the PS2 system units
`ps2os`, `ps2scheduler`, `ps2_dma`, `ps2init`, `ps2ot`, `ps2vi`, `ps2gif`, `ps2global`, `ps2vif1`, then `ps2gx`,
`ps2pad`, `ps2dvd`. Mostly `-O2`, some on weak evidence: correct `opt` in `config/units.csv` by what matches. Sony
library functions and structures get their public names and types, in one header each. System control
instructions (`sync`, `ei`, `di`) follow the rule for vector code: small named inlines in one header.

## Gate before the mass work

All of F1–F11 done, `tools/verify.sh --clean` passes, one landing under 90 seconds, three lanes
landed at the same time without trouble. Then `process/playbook.md` §3: go up to 8 lanes.

## Phase 1 and later

Written by the main session after the gate: units and clusters by `process/playbook.md` §4. Boot
ELF units and module groups from the beginning in parallel, because they share classes.
