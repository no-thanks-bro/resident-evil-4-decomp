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
| F6 | lane 3 | F2, F3, F5 | C in the build; pilot of one plain unit |
| F7 | open | F6 | pilot of one C++ unit with virtual functions and static objects |
| F8 | open | F6, F11 | pilot of one module and its near-copies |
| F9 | lane 1 | F2 | how the vector-unit code was written |
| F10 | lane 2 | F2 | the class map |
| F11 | lane 4 | F4, F6 | modules partly in C++ |

F1, F2 and F3 start together (three lanes). The checks themselves are still being finished in this
phase, so parts F2, F3, F4 and F6 may change protected files: they land with `ALLOW_PROTECTED=1`,
run `tools/selftest.py` (must end `SELFTEST OK`) and say in the report what they changed. Never
`config/checksums.sha1`.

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

### Part F9: how the vector-unit code was written
18% of the game's bytes use vector-unit (VU0 macro mode) or 128-bit instructions, which this compiler
does not produce from plain C++. Find out what the source looked like: sort all such places in the boot
ELF and the modules by their instruction sequence (registers and offsets as wildcards) and find the
recurring blocks = inline helpers of a math header. For each: name (from the symbol table or the plain
meaning), signature, operands, which units use it, how often. Prove the form by matching at least ten
functions of different units that contain them, ordinary C++ around the helpers.
The rule: `asm` statements are allowed only for instructions the compiler cannot produce, inside a small
named inline function of one shared math header, with C++ operands. Ordinary code around them is C++. A
function that is as a whole such a block (`PSMTXConcat` and its like) is written that way too, but is
listed apart, so that its number and bytes can be reported. `tools/check_rules.py` enforces exactly this.
Done: the header, the rule in the checker, the list with counts, a section in `process/guide.md`; what
share of the 18% the found helpers explain, and what is left.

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



All of F1–F11 done, `tools/verify.sh --clean` passes, one landing under 90 seconds, three lanes
landed at the same time without trouble. Then `process/playbook.md` §3: go up to 8 lanes.

## Phase 1 and later

Written by the main session after the gate: units and clusters by `process/playbook.md` §4. Boot
ELF units and module groups from the beginning in parallel, because they share classes.
