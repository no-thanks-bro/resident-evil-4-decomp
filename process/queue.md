# Queue

Written by the main session. State: `open`, `lane N` (running), `done`. Delete done parts at each checkpoint. An agent finds its part with
`grep -n "| K1 |" process/queue.md`.

The foundation, all units of the boot ELF and all module files are worked through (what was learned per part: `process/notes/`). What is left:
the functions of "The tail", the forced places (H6) and the names of members.

## The tail

Functions that stalled once. A fresh agent each, whole small groups; read the parked text's head and `process/leads.md`, then write the function new against the
unit as it is now. New causes have been found since most were parked (`process/idioms.md`: read it once here). Two approaches failed = leave it, with what was learned.

**How the K parts go** (each function has failed at least twice): first write the function new from the game's code, without opening the parked text; compare; only then read the
parked head and join the two. Look at all the compiler's passes (`tools/lreg.py`, `tools/gcse.py`) for the *first* difference, not at the register that is wrong. Then let `tools/permute.py` run on the
better text in the background, ten minutes per function, while you work on the next. Stop at 45 turns with what is known.

| part | state | functions |
| --- | --- | --- |
| H3 | open, 4th session | system (`pad` `cons` `cstring` complete). `drawFrame` of `ps2sofdec` 75.8%, `draw` of `fade` 70.1% (48.7% without an unnatural volatile store: look for the natural cause first), then the data of `ps2_dealtim2` (worked out in `process/parked/ps2_dealtim2/data.cpp`; what is missing: the texts behind it, probably of two removed files). In P1: `tvModeWide` 98.7%, `main` 98.9%, `SndCall` 99.7% |
| H11 | lane 1 | the two helpers allowed on 2026-12-23: `PutClt` with `InsCLT`, `InsCLTNonTexture` (`process/parked/ps2otw/PutClt.cpp`; `ps2otw` is complete then, with its data); `AddST` / `AppendST` with the register number as the last operand and `Esp04_Trans` (98.29%, `process/parked/esp04/`). Exact texts into the checker, `README.md` counts the helpers |
| K5 | lane 5 | `getKeySS` of `motion` (94.1%), `PenClothMove3` of `pen_cloth` (99.1%) (`getKeyFF` with its helper: lane 1) |
| K6 | lane 7 | `At_em_sphere_sphere_ck` of `at_check` (91.9%, a variant 92.6%), `roomInit` of `game` (99.9%), `movePath` of `light_area` (88%) |
| K1 | lane 12 | `drawFrame` of `ps2sofdec` (75.8%), `draw` of `fade` (70.1%, unnatural store; 48.7% without) |
| K2 | lane 10 | `r1_fly` (97.42%) and `setBomb` (97.20%) of `em_mine`, `Em3fNextAct` of `em3f` (97.84%, one wrong register) |
| K3 | lane 6 | `EspCommonTrans` (97.14%) and `EspCalcVertexScissor` (98.02%) of `esp_sub`, `SetFreeWork` of `esp1a` (98.4%; the file should not include `light.h`) |
| K4 | lane 3 | `keyTask` of `r306` (70.4%), `MercSysMoveStart` of `mercenaries` (94.4%), `PlWepHitCheck2` of `pl_wep` (97.2%) |
| P1 | lane 4 | a tool: an automatic search for the source form of a nearly finished C++ function (`decomp-permuter` reads only C). It changes the parked text by itself in small, natural steps (order of statements that do not depend on each other, order and place of declarations, a value in a local or not, `if`/`else` turned round, `a + b` turned round, widths and signs of locals, `for`/`while`, index or pointer), compiles many at the same time with the build's own compiler and flags, keeps the better ones and goes on from there; same score for `tools/cc.py`'s output as the compare tool. At most 10 cores, a time limit per function, results as a readable difference. No unnatural steps (no empty loops, no dead tests) unless asked for by a switch. First a test: spoil two matched functions a little, it must find them again. Then run it over the parked functions above 96% that no other lane holds: `Esp08_Trans` 98.78, `Esp18_Trans` 98.55, `IdScope::move` 99.53, `roomInit` 99.88, `main` 98.90, `PenClothMove3` 99.14, `SndCall` 99.69, `tvModeWide` 98.7, `filter0a_bokashi` 97.8, `HermiteExport` 97.0. A function whose lane is running gets only its result sent into `process/leads.md`. If the tool brings nothing after the first five, stop and say so |
| H6c | done | module files, second round: 20 marks stay, what failed is in `process/leads.md`; not tried by compiling: the three of `em10` (a second `break` fits `Em10ThrowAtkCk`) |
| H6 | two halves: H6a done = `src/modules/`, but for files another lane holds; H6b open, 2nd session = the files of the boot ELF; not tried yet: `ps2gx` (2), `filter09`, `found = pSceAtSys->corner` in `sce_at`, the marks in `include/global.h` and `include/model.h`, `searchEm`, `combine`, `PutInCase`, `SubScreenExit`, and 17 `goto` lines without a mark in files that lanes held; 17 others were tried twice: leave them | every `FAKE` place (`python tools/check_rules.py --list`): look for the natural form with what is known now; begin with `itemCreate` of `sce_at` (`on++`) and the three `while` for `if` of `r30d`; then `0.69f - 1.42f` in `r506` (only the sum is known, the two numbers are invented: look at the sister rooms, else say so in the code); then every `goto` without a mark (54 lines on 2026-12-23): it stays plain where a programmer would write it (a common end, a way out of nested loops), it becomes structured code where that matches too, else it gets its `FAKE` |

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
| N3 | open | `EM10_WORK`, the rest |
| N4 | open | `EM39_WORK` `EM32_WORK` `EM38_WORK` `EM31_WORK` |
| N5 | open | `EM2C_WORK` `EM2D_WORK` `EM2B_WORK` |
| N6 | open | `EM35_WORK` `EM36_WORK` `EM3C_WORK` `EM3F_WORK` `EM_SHIELD_WORK`, the other `cEm..` and `EM.._WORK` |
| N7 | open | `SUB_SCREEN` `ID_UNIT` (rest) `IDSystem` `ID_DATA_1` `ID_DATA_2` `OptionScreen` `Message`, the `ss_...` classes |
| N8 | open | `GLOBAL_WORK` `SYSTEM_SAVE` `SAVE_ITEM` `RESET_KEEP` `EMI_POINT` `cSceSys` `SCE_AT_...` |
| N9 | open | `cModel` (first split `field_0x15c_b`: it is four members) `cModelInfo` `cModelData` `cPlayer` `cSubChar` `cPl...` `cObjWep` `cLight...` `AtEffInfo` `TEX...`, cameras, effects |
