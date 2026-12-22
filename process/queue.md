# Queue

Written by the main session. State: `open`, `lane N` (running), `done`. An agent finds its
part with `grep -n -A14 "Part F3:" process/queue.md`. Delete done parts at each checkpoint.

## Phase 0: the foundation (serial where it says "after")

| part | state | after | what |
| --- | --- | --- | --- |
| F1 | lane 1 | - | inventory settled |
| F2 | lane 2 | - | the compiler and its flags |
| F3 | lane 3 | - | split and byte-identical rebuild of the boot ELF |
| F4 | open | F3 | the modules: split and byte-identical rebuild |
| F5 | open | F1 | `card.py`: everything about a function in one call |
| F6 | open | F2, F3, F5 | C in the build; pilot of one plain unit |
| F7 | open | F6 | pilot of one C++ unit with virtual functions and static objects |
| F8 | open | F4, F6 | pilot of one module and its near-copies |

F1, F2 and F3 start together (three lanes). The checks themselves are still being finished in this
phase, so parts F2, F3, F4 and F6 may change protected files: they land with `ALLOW_PROTECTED=1`,
run `tools/selftest.py` (must end `SELFTEST OK`) and say in the report what they changed. Never
`config/checksums.sha1`.

### Part F1: inventory settled
`config/functions.csv` and `config/module_funcs.csv` are there as a first version. Settle the
doubtful points of `process/notes/setup_tools_analysis.md` (library or game, the 11 rows of kind
`asm`, whether `cselib` counts, unit borders from `tools/refs.py --units`); fill the `unit` column for the boot ELF as far as the
evidence goes. Notes: the goal in numbers
(distinct game functions and bytes, boot ELF and modules apart), the list of units with size,
the biggest clusters, the 20 largest functions, functions with vector-unit code.
Done: the progress total is fixed and explained; the main session writes it into `STATE.md`.

### Part F2: the compiler and its flags
Needs the compiler downloads listed in `STATE.md` (allowed? else the main session asks first).
Start from the list "What the first real compiler run has to confirm" in
`process/notes/setup_tools_harness.md`. Candidates: every Sony ee-gcc 2.9x / 2.96 and every SN ProDG 2.95.x build. Evidence in the ELF:
section names (`.sndata`, `.mdebug.eabi64`, `.gcc_except_table`), name mangling, `move` encoding,
how saved registers are stored, loop alignment. Then `tools/bakeoff.py`: 30–50 small and middle
functions of different units and of two modules, written in C++ from their asm, over all
compilers and flags (`-O1/-O2/-O3`, `-G`, exceptions, rtti, alignment, `-fno-…`). C library code
(`cselib`) apart: it may use other flags.
Done: one compiler id and flag set that matches clearly more than any other, with the samples
that decide it; `config/compiler.json`; `process/guide.md` "The game's build" written.

### Part F3: split and byte-identical rebuild of the boot ELF
splat config with the ELF's real section table, names from the symbol table, `configure.py` +
ninja, everything still asm. Output `build/out/SLUS_211.34`, compared through
`config/checksums.sha1` (`tools/verify.sh` names the contract). The `.DVP.overlay` sections, the
symbol table `.sndata` and the bytes after the last section belong to the file too, and so do the 1,523 leftovers of
removed functions in `.text` (`Image.residue`): find out how the original linker made them, so that
C units produce them too. One object
per unit as soon as F1 knows the units. ninja must rebuild when a header changes; a full build
from nothing should stay under a minute.
Done: `tools/verify.sh --clean` passes with the hash check on.

### Part F4: the modules
The same for `disc/modules/*.rel` (format: `process/notes/setup_tools_analysis.md`): a tool that
takes a module apart into asm with symbolic relocations and one that builds the `.rel` again from
an object. All 135 byte-identical in `build/out/modules/`. Find out which modules are one source
built with other defines and write the groups to `config/modules.csv`.
Done: `tools/verify.sh --clean` passes for all 136 files.

### Part F5: card.py
`tools/card.py FUNC`: size, unit, class and signature; asm; m2c draft; callees with their
declarations from `include/`; data and strings it uses; callers; the three nearest finished
functions **with their source**; a parked version's head comment. One call, under 400 lines of
output, `--skip` for parts. Measure it on five functions: under 5 seconds a call.

### Part F6: C in the build, pilot of one plain unit
`INCLUDE_ASM` for functions not written yet (empty under `-DSKIP_ASM`), C units in `configure.py`,
`build/manifest.json` for `tools/progress.py` (format: `process/notes/setup_tools_harness.md`), `tools/verify.sh` complete. Then match one plain unit of 15–30 small
functions completely, and land it. Measure how long one landing takes; above 90 seconds, find
out why and fix that first: everything later pays for it.

### Part F7: pilot of a C++ unit
A unit with a class, virtual functions, a static object and floats. Solve what comes from the
class definition: virtual table, destructors, static initialiser, inline members. Write the
pattern into `process/guide.md` as the model for all later units.

### Part F8: pilot of a module
One small module (`wep…` or `pl…`) completely, then its near-copies from the same source.

## Gate before the mass work

All of F1–F8 done, `tools/verify.sh --clean` passes, one landing under 90 seconds, three lanes
landed at the same time without trouble. Then `process/playbook.md` §3: go up to 8 lanes.

## Phase 1 and later

Written by the main session after the gate: units and clusters by `process/playbook.md` §4. Boot
ELF units and module groups from the beginning in parallel, because they share classes.
