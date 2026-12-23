# Queue

Written by the main session. State: `open`, `lane N` (running), `done`. Delete done parts at each checkpoint. An agent finds its part with
`grep -n "^| H6 |" process/queue.md` (with the name of its part).

The foundation, all units of the boot ELF and all module files are worked through (what was learned per part: `process/notes/`). What is left:
the functions of "The tail", the forced places (H6) and the names of members.

## The tail

Functions that stalled once. A fresh agent each, whole small groups; read the parked text's head and `process/leads.md`, then write the function new against the
unit as it is now. New causes have been found since most were parked (`process/idioms.md`: read it once here). Two approaches failed = leave it, with what was learned.

**How the K parts go** (each function has failed at least twice): first write the function new from the game's code, without opening the parked text; compare; only then read the
parked head and join the two. Look at all the compiler's passes (`tools/lreg.py`, `tools/gcse.py`) for the *first* difference, not at the register that is wrong. Then let `tools/permute.py` run on the
better text in the background, ten minutes per function, while you work on the next. `-j 5` at most.
Where the tool finds nothing, the cause is usually not in the function but in a helper, a type or a header. Stop at 45 turns with what is known.

| part | state | functions |
| --- | --- | --- |
| K6 | lane 7, 2nd session | `roomInit` of `game` (99.88%, one word: a jump goes two instructions too far). No more variations of the condition: about 300 have failed. Cut the function down to its last thirty lines first and look whether the difference stays; then find by the dumps of the last passes (jump2, sched2, dbr) which state of the compiler gives the game's jump, and only then which source gives that state |
| K9 | lane 6 | `draw` of `fade` (82% with an unnatural volatile store, 48.7% without; left: a load the compiler drops only after it has given the registers) |
| K4 | lane 3, 2nd session | `MercSysMoveStart` of `mercenaries` (97.0%): ours keeps the address of `pSys` in `$fp` over the loop, the game does not; the conditions for that are calculated in the parked head |
| K8 | lane 1, 2nd session | `tvModeWide` of `tv_mode`: all 533 instructions right, `$s7` and `$fp` swapped; the first loop needs about 10 more instructions that vanish. `MercSysMoveStart` (K4) needs about 21 in its loop: both show messages, look for the common helper |
| K12 | lane 12 | `main` (99.73%; `light.h` belongs before the filter headers) |
| H6d | lane 13 | the marks in `src/modules/` once more, with the causes found on the evening of 2026-12-23 (last twenty entries of `process/idioms.md`: a block that stands twice, a value written out in place of a variable, a local pointer set in front of an `if`, a local that is only stored, an out parameter of a small inline, order of operands). First the newest marks (`em31` `em3f` `r502` `r209` `r20d`), then `em10` (3, never compiled in another form), then the others; for each at most ten forms and one run of `tools/permute.py` (`-j 4`, five minutes) |
| H6 | two halves: H6a done = `src/modules/`, but for files another lane holds; H6b lane 2, 2nd session = the files of the boot ELF; not tried yet: `ps2gx` (2), `filter09`, `found = pSceAtSys->corner` in `sce_at`, the marks in `include/global.h` and `include/model.h`, `searchEm`, `combine`, `PutInCase`, `SubScreenExit`, and 17 `goto` lines without a mark in files that lanes held; 17 others were tried twice: leave them | every `FAKE` place (`python tools/check_rules.py --list`): look for the natural form with what is known now; begin with `itemCreate` of `sce_at` (`on++`) and the three `while` for `if` of `r30d`; then `0.69f - 1.42f` in `r506` (only the sum is known, the two numbers are invented: look at the sister rooms, else say so in the code); then every `goto` without a mark (54 lines on 2026-12-23): it stays plain where a programmer would write it (a common end, a way out of nested loops), it becomes structured code where that matches too, else it gets its `FAKE` |

## Names of members

The symbol table names functions and classes, not members: 2,629 members in `include/` are still called by their offset, used in 44,446 places
(`em10` 4,640, `em39` 1,794, `em32`, `em2c`, `em2d` about 1,100 each). A name is given only where the use shows what the member is; else `field_0x...` stays.

| part | state | what |
| --- | --- | --- |
| N1 | done | `tools/members.py`, about 185 members of 17 shared classes; uses without a name: 41,600 before, 19,800 after |

How a part goes, the tool, and what was left out on purpose: `process/notes/N1_names.md`. Land once per class or two, with all names that are clear. One lane per row. The functions that are left go first: these parts get the lanes that are over.

| part | state | classes |
| --- | --- | --- |
| N2 | done | `EM10_WORK` below 0x300: 129 members named, 4 left on purpose. For N3 to N6: `..._ang_dir` carries the sign, `..._ang` does not (`em30` `em34` have it the other way round: do not swap them); `_bin` model, `_tpl` textures, `_mot` motion; work space with changing meaning is `work0`, `work_f0`, `work_vec0` |
| N3 | done | `EM10_WORK` from 0x300 on; 164 uses without a name left in the class |
| N4 | done | `em39` `em32` `em38` `em31`: 14 uses without a name left; hit areas are arrays `yarare[n]` |
| N5 | done | `em2b` `em2c` `em2d`: 16 uses without a name left |
| N6 | done | the other enemies: 40 uses without a name left |
| N7 | done | the screens: 41 uses without a name left |
| N8 | done | the state of the game, the save data, the scenes: 34 uses without a name left |
| N9 | lane 14 | `cModel` (first split `field_0x15c_b`: it is four members) `cModelInfo` `cModelData` `cPlayer` `cSubChar` `cPl...` `cObjWep`, the other `cObj...` |
| N10 | done | lights, textures, cameras, effects, cloth, sound: 282 uses without a name left (only set and never read, or two meanings) |

## The finish

At the end `process/`, `CLAUDE.md`, `STATE.md` and `.claude/` are deleted; then the repository must stand on its own.

| part | state | what |
| --- | --- | --- |
| Z1 | lane 16 | (a) every reference to the process outside those four: `src/`, `include/`, `docs/`, `config/`, `tools/`, `README.md`, `.gitignore`, hooks (lanes, parts, parked, agents, notes, `process/`, dates of sessions, "the user"): corrected so that it speaks only about the game and its source. (b) a list of the tools that only serve the process (`land.sh`, `lane.sh`, `push.sh`, `agent_cost.py`, ...) and what the others need from them, so that they can go in one step at the end; what is useful to a later contributor stays and says so. Nothing is deleted yet: lanes still use them. (c) the way of a stranger: a fresh clone in a temporary folder, only `README.md` as guide, the disc image given: does it build and verify? What is missing or wrong is corrected. (d) knowledge in `process/notes/` that explains the source or the compiler and is worth keeping: a short `docs/` text from it. The final steps as a checklist in `process/notes/Z1_finish.md` |
| Z2 | done | `process/notes/Z2_review.md`: the list the R parts come from |

## Names for the numbers (R parts)

From `process/notes/Z2_review.md` (read its row for your part first). A name needs evidence in the code or on the disc; without it the
number stays. Bytes never change. R1 lands its script first (commit "Named constants ..."); the others read until it is on main, then sync.
Prefer a script over the whole tree to editing by hand; land after each kind.

| part | state | what |
| --- | --- | --- |
| R1 | lane 4 | at once: `python3 process/notes/Z2_constants.py` over all of `src/` except files with open edits in lanes 2, 13, 14 (`git -C .lanes/N status`), land; the left out files later. Then the other casts of a number to an enum (about 1,700), enum by enum; `openBox` / `setOpenedBox` for the five names; `(Vec*)` on a `tagVec*`; `float` for `f32` in the 21 mixed files; `EstSet(x, -1` |
| R2 | lane 8 | `enum WEP_NO` and `enum ITEM_ID`: weapon and item numbers everywhere (about 400 + 170), from `weaponTbl`, the `pl_wepNN` classes and the message files of the disc |
| R3 | lane 9 | the bits of `be_flag` (2,157 in 251 files): an enum beside the class, a script by class |
| R4a | lane 10 | the flags of the rooms `r1*` and `r2*` (`RSF_...`, `RMF_...`): an enum at the head of each room, named after what sets and tests the flag; a line at the top that says what the room is. Flags of one room tested in another file get the same name |
| R4b | lane 11 | the same for `r3*`, `r4*`, `r5*` |
| R5 | open | `docs/`: one table of the modules and numbered files (`emNN`, `rNNN`, `pl_wepNN`, `objNN`, `espNN`: number, what it is, evidence) and one line at the top of each of the about 160 files without a comment; states of `r_no` where the functions of the table have names |
