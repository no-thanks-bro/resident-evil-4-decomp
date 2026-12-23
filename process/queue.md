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
| F7 | done | F6 | pilot of one C++ unit with virtual functions and static objects |
| F8 | done | F6, F11 | pilot of one module and its near-copies |
| F9 | done | F2 | how the vector-unit code was written |
| F10 | done | F2 | the class map |
| F11 | done | F4, F6 | modules partly in C++ |
| T1 | done | F11 | landing time |
| S1 | done | C1 | why globals are loaded late |
| T2 | done (`process/notes/T2_store.md`) | T1 | one store of finished compile results for all lanes: the PC is at full load |
| T3 | done (`process/notes/T3_hang.md`) | - | why the assembler (a Windows program under `wibo`) hangs without using any time: `run_limited` in `tools/cc.py` starts it again after 60, 120, 300 s, but three landings (`light08`, `wep47`, `cloth`) hung several times in a row. Find the cause (many starts at the same time under load, `/proc/PID` of a hanging one), cure it, measure before and after; objects stay the same bytes |
| W1 | done | F8 | the other weapon files (`pl_handgun` `pl_machine` `pl_adabow` `pl_rifle` `pl_shotgun` `pl_rocket` done) |
| A1 | done | - | the six allowed asm helpers |
| M1 | done | F9 | the math units; the second progress number |
| M2 | done | F6 | the sound engine `cselib` (C) |
| M3 | done | F6 | the PS2 system units |

F1, F2 and F3 start together (three lanes). The checks themselves are still being finished in this
phase, so parts F2, F3, F4 and F6 may change protected files: they land with `ALLOW_PROTECTED=1`,
run `tools/selftest.py` (must end `SELFTEST OK`) and say in the report what they changed. Never
`config/checksums.sha1`.

### Part A3 (shared out: `eff_sys` `esp_sub` with D3, `cloth` with D13, all others with D2; the texts are in, 20 functions of `ABSF` / `LIMIT_ANGLE` done; left: the users of `AddST`, list in `process/leads.md`): two corrected helper texts and the texture coordinate helper
Allowed by the user on 2026-12-23 (`STATE.md`, "Decisions"). Build them in, then finish the functions that waited: first those parked with
`ABSF` / `LIMIT_ANGLE`, then the 21 users of the texture coordinate helper in units no lane holds.

### Parts E1 to E9: the stretches of `em10`
`em10` is one source file, linked into 31 modules, 805 distinct functions, 803 KB, 17% of the game. All stretches are worked through. The table is in `process/notes/E1_em10.md` ("Stretches", and "What every lane must know"); part En = stretch n. Every function at
both levels. First take the drafts from the `-O0` code (`tools/draft0.py`). Land after every few functions; other lanes
write in other stretches of the same file at the same time. A stretch is more than one session.

| part | E1 | E2 | E3 | E4 | E5 | E6 | E7 | E8 | E9 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| state | done | done | done | done | done | done | done (`Em10DoorCk` parked) | done | done (`Em10AimAngSet` `Em10TurnSet` `Em10JumpPointCk` parked) |

## Gate before the mass work

All of F1–F11 done, `tools/verify.sh --clean` passes, one landing under 90 seconds, three lanes
landed at the same time without trouble. Then `process/playbook.md` §3: go up to 8 lanes.

## Phase 1: the units of the boot ELF

Every part: whole units, with their own data, in the order given; when the session ends (about 70 turns), say which
units are left. Members of a list are often near-copies: solve one, then the siblings
(`tools/similar.py`). The unit is finished when no `INCLUDE_ASM` / `INCLUDE_DATA` is left; a function that stalls is
parked and the unit goes on.

| part | state | units |
| --- | --- | --- |
| C1 | done | effects, small: `esp00` `esp11` `esp4b` `esp4f` `esp1b` `esp46` `esp17` `esp` `esp44` `esp4a` `esp48` `esp10` `esp05` `esp49` `esp41` `esp4d` `esp3f` `esp40` `esp4c` `esp0c` |
| C2 | done (6 functions open or parked, data of `esp45`) | effects, middle: `esp14` `esp47` `esp45` `esp02` `esp1a` `esp15` `esp0b` `esp19` `esp07` `esp0a` `esp06` `esp0e` `esp12` `esp18` |
| C3 | done (for the tail: one leftover of a removed function each in `espgen42` `43` `44`) | effect generators: `espgen44` `espgen10` `espgen43` `espgen45` `espgen00` `espgen01` `espgen42` `espgen02` `espgen` |
| C4 | done | lights and filters: `light01` `light02` `light03` `light05` `light06` `light07` `light10` `filter0d` `filter09` `filter0c` `filter06` `filter00` |
| C5 | done (left: `obj04` `obj_gon`, with C6) | objects, small: `obj06` `obj03` `obj19` `obj02` `obj_yagura` `obj20` `obj26` `obj` `obj04` `obj14` `obj1c` `obj_gon` |
| C6 | done (left: `obj_wep`, data of `obj18`, `cObj05` move; with D4) | objects, middle: `obj1d` `obj18` `obj08` `obj05` `obj00` `obj10` `obj_missile` `obj_wep` |
| C7 | done (left: `dmg`, with D15) | game system, small: `item_model` `data_swap` `eprintf` `cons` `ssprim` `hermite` `quake` `ctrl` `ctrl12` `cdataswap` `se_at` `flr_at` `fade` `cinesco` `atari_info` `dmg` `area` `TexRender` `TexSys` `shape` |
| C8 | done (9 functions parked) | enemy parts, small: `em_obj` `em_bar` `em_hit` `em_set` `em_switch` `em` `em_torch` `em_item` |
| C9 | done | player: `pl_leon` `pl_ashley` `pl_push` `pl_damage` `pl_event` |
| C10 | done (3 parked) | game system, middle: `sce_cable` `sce_sys` `est`, `DrawTexture` in `main_sub` (`stage` `roomdata` done; `act_btn` `scr_smd` `main_sub` but for parked functions) |
| C11 | done (left: `movie_browser` `foot_shadow` `tv_mode` and parked ones, with D12) | view and input: `camera` `view` `pad` `light_area` `movie_browser` `foot_shadow` `tv_mode` `ctrl14` |
| C12 | done | the base classes: `model` (51 functions), then `atari_info` if C7 has left it |
| C13 | done | `ps2pad` `ps2dvd`, the data of `ps2scheduler`, then `ps2sofdec` `ps2card` |

Larger units, each part 15 to 40 KB: more than one session. Start with the unit that has the most finished
relatives; the next agent goes on where the last one stopped.

| part | state | units |
| --- | --- | --- |
| D1 | done (`filter0a_bokashi`, `FilterInit`, float `draw_scrn` parked) | the other filters: `filter0a` `filter01` `filter03` `filter07` `filter` |
| D2 | open, for the tail (left: `Esp04_Trans` `Esp16_Trans` see D3; `DrawTexture` of `main_sub` 91.5%; `Esp08_Trans`, `func_00289970` not begun) | effects, large: `esp03` `esp04` `esp01` `esp16` `esp09` `esp08` `esp4e` `esp42` `esp43` |
| D3 | open, for the tail (`esp_sub` 32 of 43: parked `EspCalcVertexScissor` 98.0% `EspTransDivided` 98.8% `EspCalcVertexScr` `EspCommonTrans` `EspEstSetSelect`; not begun `EspCommonTransVu1` `EspTransType` `EspSeqSet`; `Esp16_Trans` 98.9% `Esp04_Trans` 82.6%; wait for the user, `STATE.md`: `CommonMove` `EspCalcVertex2D` `EspCalcVertex3D` `create_screen_tex` `_sci`) | the effect system: `esp_array` `esp_call` `esp_efm` `eff_sys` `esp_sub` |
| D4 | done | objects: `obj41` `obj1b` `obj09` (`obj01` `obj15` `obj12` done) |
| D5 | done | objects: `obj_gondola` `obj_rocket` `obj_battery` `obj_pillar` `obj_trolley` `obj_robo` |
| D6 | done | objects: `obj_subwep` `obj_bull` `obj16` `obj13` |
| D7 | done (`SetRack` of `em_rack` parked at 97.9%) | enemy parts: `em_cloth` `em_box` `em_rack` `em_tree` `em_barrel` `em_shield` |
| D8 | done (for the tail: `r1_fly` 97.1%, `setBomb` 94.3% of `em_mine`, `openWay` 96.1% of `em_rock`; their helpers get `static` back then) | enemy parts: `em_barred` `em_window` `em_mine` `em_rock` |
| D9 | done (for the tail: `setBomb` 97.2%, `r1_fly` 97.1% of `em_mine`) | enemy parts: `em_door` `em_wep` `em_atck` `em_rack` `em_switch` |
| D10 | done (`pl_class` `player` `pl_sub` complete; for the tail: `PlWepHitCheck2` `searchEm` `PlSetLockPitch` of `pl_wep`, the data of `pl_sub`) | player: `pl_wep` `pl_sub` `pl_class` `player` |
| D11 | done | `pl_npc` |
| D12 | done (for the tail: `HermiteExport` 97.0%, `IdScope::move` 99.5%; the data of `cam_app`) | camera: `cam_ctrl` `cam_app`, two functions of `cam_qfps` (`movie_browser` done; `tv_mode`, `foot_shadow` but for parked ones) |
| D13 | done (`cloth` `route` `ik` complete; for the tail: `MotionHokan` 97.5%, `getKeySS` 94%, `PenClothMove3`, `PathGetMatEm`, `HermiteInterpolation` not tried; `MotionMove`, `getKeyFF`: `process/leads.md`) | ways and bones: `motion`, the rest of `cloth`, `pen_cloth` (`ik` done; `path` `route` but for 4 parked) |
| D14 | done (for the tail: `At_em_sphere_sphere_ck` of `at_check` 91.9%, `hitCheckSphere` of `atari` not begun; the data of `sce_at`, `process/leads.md`) | hits: `atari` `at_check` `sce_at` |
| D15 | done (for the tail: `roomInit` 99.9%, `main` 98.9%) | `dmg`, then loading: `datactrl` `read` `dvd` `main` `game` |
| D16 | for the tail (`ps2trans`: `InsertPacket` 52% `specular_trans` 46% `InsertPacketSCR` parked with notes, `InsertPacketThermo` `InsertPacketSSThermo` `MakeWeightPalette`; wait for the user: `InsCLT` `InsCLTNonTexture`) | drawing: `ps2trans` |
| D17 | done (for the tail: `move` 99.4% `idSet` 89.0% of `examine`, `SubScreenExec` 99.2% `SubScreenExit` 91.6% of `sscrn`; `ssprim` is really the end of `sscrn`: join them, `process/leads.md`) | screens: `id_tex` `examine` `sscrn` (`ssprim` is really its end: join them, `process/leads.md`) `cockpit` `option` `title` |
| D18 | done (for the tail: `IdShimmerTrans` of `id_sys`) | screens: `mes` `id_sys` `mc` `card` |
| D19 | done (for the tail, registers: `combine` 98.6% `load` 97.3% of `item`, `pieceNum` 81.3% `PutInCase` 97.6% of `pzl`) | items: `item` `pzl` |
| D21 | done (for the tail: `buyupPrice` of `merchant` 61%, `MercSysMoveStart` of `mercenaries` 94.4%, both: what is moved out of a loop) | trade and modes: `merchant` (60 functions) `mercenaries` (33) `eye_of_ada` (28) |
| D20 | done (left: the `.rodata` of `event` is still `INCLUDE_DATA`: try `noname.h`, `fade_white.h`, `vector_at.h`; with D22) | scenario: `sce_com` `event` `EtcModel` |
| D22 | done (for the tail: `SndCall` of `ps2snd` 99.7%, two instructions) | sound: `ps2snd`; the data of `event`; the class copies of `game` |

### Module files (290 open, `config/module_units.csv`; sizes in KB)

`em10` has its own table above. A part is more than one session where it is over 30 KB. Near-copies go together: write once, adapt.

| part | state | files |
| --- | --- | --- |
| G1 | done (left for the tail: `Em39WarpCk` parked at 98.5%, three `cManager<cLight>::create` copies at the end of the file) | `em39` 106 (writes `process/notes/G1_em39.md`: read it before G2 to G9) |
| G2 | done (for the tail, `process/notes/G2_em2c.md`: `Em2cInit` `Em2dInit` 47% (a new guess from `em36` in `process/leads.md`: try it first), five more parked in `em2c`, `Em2cPlAvoid2` to `4`, `Em2cPlActCamera`, 13 made by the classes) | `em2d` 76, `em2c` 72 (76% alike) |
| G3 | done (for the tail, `process/notes/G3_em2b.md`: 7 parked, 5 of them "One constant, two widths" in `process/leads.md`) | `em2b` 70 |
| G4 | done (for the tail: `Em32JumpPosCk` 89.6%; `process/notes/G4_em32.md`) | `em32` 63 |
| G5 | done (for the tail: `Em31DamageCk2`, registers; `process/notes/G5_em31.md`) | `em31` 58 |
| G6 | done | `em36` 58 |
| G7 | done | `em35` 57 |
| G8 | done (for the tail: `Em3fSeMove` 67%, one constant in two registers; `Em3fNextAct` 91.4%; `process/notes/G8_em3f.md`) | `em3f` 50 |
| G9 | done | `em38` 31, `em22` 31, `em3c` 26 |
| G10 | done (`em2d` complete; `Em2cDoorShockCk` and `Em21EscapeCall` wait, see the tail) | `em3a` `em25` `em2f` `em4e` `em21`, the tail of `em2c` `em2d` |
| G11 | done (`process/notes/G11_enemies.md`) | `em29` `em3d` `em23` `em2a` `em27` `em3b` `em28` `em24` `em09` `emmark` `em18` `em26` `em34` `em30` `em2e` (each 5 to 13) |
| G12 | done (4 of `em_wrap` parked) | `em40_set` to `em4f_set` (almost all copies of `em4f_set`), `em_wrap` 9 |
| G13 | done | players of the modules: `pl0e` 18, `pl_ada`, `pl_wesker` |
| G14 | done | screens: `ss_map` 43 |
| G20 | done (for the tail: two parked functions of `ss_shop`) | screens: `ss_shop` |
| G21 | done | screens: `ss_pzzl` `ss_term` `ss_model` |
| G15 | done | screens: `ss_main` `ss_item` `ss_file` `ss_cap` `ss_lib` |
| G16 | done | rooms of the village, all but the four of G27 |
| G27 | done | the big rooms of the village |
| G29 | done | the room `r209` |
| G30 | done | the room `r318` |
| G32 | done (`keyTask` of `r306`: four approaches failed, 70.4%, left with its cause) | parked room functions |
| G31 | done | the room `r513` |
| G17 | done | rooms of the castle, first half (`throwLantern` of `r20d` is in G32) |
| G22 | done | rooms of the castle, second half, all but the three of G28 |
| G28 | done | rooms `r22c` `r221` `r226` |
| G18 | done | rooms of the island, first half (`mirror0Task` of `r300` waits for part S4, `keyTask` of `r306` is in G32) |
| G23 | done | rooms of the island, second half |
| G19 | done | rooms `r400` to `r40f` |
| G25 | done | files no part had named: the `emNN_set` files, `st2` to `st5`, `r410` `r411`, four players, seven small units of the main file |
| G24 | done | stage 5, all but the big rooms of G26 |
| G26 | done | the big rooms of stage 5 (`itemTask` of `r502` is in G33) |
| G33 | done | `itemTask` of `r502`; the room is complete |

## The tail

Functions that stalled once. A fresh agent each, whole small groups; read the parked text's head and `process/leads.md`, then write the function new against the
unit as it is now. New causes have been found since most were parked (`process/idioms.md`: read it once here). Two approaches failed = leave it, with what was learned.

| part | state | functions |
| --- | --- | --- |
| H1 | done (`Em31DamageCk2`, `Em3fNextAct` are in H9) | enemies |
| H2 | open, 4th session, only with a new idea | effects: `Esp04_Trans` 98.29% waits for the user (`STATE.md`); `SetFreeWork` of `esp1a` 98.4% (`esp1a` should not include `light.h`, `process/leads.md`; one placement left: for the tool of P1). `Esp08_Trans`, `Esp18_Trans`: in P1 |
| H8 | open, 3rd session, only with a new idea | `esp_sub`, two left: `EspCalcVertexScissor` 98.02%, `EspCommonTrans` 97.14%; by hand and with the tool of P1 (36,000 forms) nothing better; causes in their heads |
| H3 | open, 4th session | system (`pad` `cons` `cstring` complete). `drawFrame` of `ps2sofdec` 75.8%, `draw` of `fade` 70.1% (48.7% without an unnatural volatile store: look for the natural cause first), then the data of `ps2_dealtim2` (worked out in `process/parked/ps2_dealtim2/data.cpp`; what is missing: the texts behind it, probably of two removed files). In P1: `tvModeWide` 98.7%, `main` 98.9%, `SndCall` 99.7% |
| H9 | open, 2nd session, only after the tool of P1 is done | `r1_fly` 97.42%, `setBomb` 97.20% of `em_mine`, `Em3fNextAct` 97.84% (one wrong register). `Em31DamageCk2` is matched with a `FAKE` (two equal arms): look for the real condition in H6. `InsCLT`, `InsCLTNonTexture` wait for the user (`STATE.md`) |
| H11 | lane 1 | the two helpers allowed on 2026-12-23: `PutClt` with `InsCLT`, `InsCLTNonTexture` (`process/parked/ps2otw/PutClt.cpp`; `ps2otw` is complete then, with its data); `AddST` / `AppendST` with the register number as the last operand and `Esp04_Trans` (98.29%, `process/parked/esp04/`). Exact texts into the checker, `README.md` counts the helpers |
| H10 | lane 7 | `main_sub` only: `UpdateNearClipDist` (56%, an early draft: write it new), then `DrawTexture` (91.5%, the use counts it needs are worked out in its parked head); with both the file is complete with its data |
| H7 | done | `ps2trans` complete with its data; one `FAKE` left in `MakeWeightPalette` (60 forms tried) |
| H4 | lane 5, 2nd session | view, ways, hits (`atari` `path` `filter` complete, `checkArea` `HermiteInterpolation` matched). First those without a fresh attempt: `At_em_sphere_sphere_ck` of `at_check` 91.9%, `CamPos2ScrnVec` of `camera` 85.9%, `PenClothMove3` 99.1%, `IdScope::move` of `cam_app` 99.5%, `HermiteExport` of `cam_ctrl` 97.0%, `roomInit` of `game` 99.9%. Then write out the exact helper text for `getKeyFF` (`lwl/lwr` x4, `sw` x4) with the proof of a try into `process/parked/motion/`, for the user to decide. Only with a new idea: `movePath` 88%, `filter0a_bokashi` 97.8%, `getKeySS` 94.1% |
| H5 | open, 4th session, only with a new idea or the tool of P1 | two left: `PlWepHitCheck2` of `pl_wep` (97.2%), `MercSysMoveStart` of `mercenaries` (94.4%). New `FAKE` for H6: `searchEm` (a loop that runs once), `combine` (the same statement in both arms, twice) |
| P1 | lane 4 | a tool: an automatic search for the source form of a nearly finished C++ function (`decomp-permuter` reads only C). It changes the parked text by itself in small, natural steps (order of statements that do not depend on each other, order and place of declarations, a value in a local or not, `if`/`else` turned round, `a + b` turned round, widths and signs of locals, `for`/`while`, index or pointer), compiles many at the same time with the build's own compiler and flags, keeps the better ones and goes on from there; same score for `tools/cc.py`'s output as the compare tool. At most 10 cores, a time limit per function, results as a readable difference. No unnatural steps (no empty loops, no dead tests) unless asked for by a switch. First a test: spoil two matched functions a little, it must find them again. Then run it over the parked functions above 96% that no other lane holds: `Esp08_Trans` 98.78, `Esp18_Trans` 98.55, `IdScope::move` 99.53, `roomInit` 99.88, `main` 98.90, `PenClothMove3` 99.14, `SndCall` 99.69, `tvModeWide` 98.7, `filter0a_bokashi` 97.8, `HermiteExport` 97.0. A function whose lane is running gets only its result sent into `process/leads.md`. If the tool brings nothing after the first five, stop and say so |
| H6c | lane 13 | the module files H6a left because lanes held them, all free now: marks in `em10` (3) `em21` `em31` (two equal arms) `r206` `r209` (3; line 1378: the loop entry in `process/idioms.md`) `r20d` `r513`, `goto` in `r206` (3) `r20d`; then those of H6a where few or no other forms were tried: `pl_wep17` `em29` `r10c` `r30d` (3) `r31c` `r320` (2) `ss_pzzl` |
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
