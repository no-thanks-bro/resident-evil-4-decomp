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

### Part T4 (lane 5): functions that are not compared, and data that is still asm
(1) A static C++ function without a line in `config/symbols.csv` is not compared by name (`tools/objcmp.py`: "is not compared: no original known for it"), and
`verify.sh` says only PASS. Find out what that means: is such a function still covered by the hash of the whole file, is it counted in the progress, and how many
are there now? List and fix them all (a line in `symbols.csv` each). Then let `verify.sh` and so `land.sh` refuse new ones with a clear message; a test for it in `tools/selftest.py`.
(2) A landing checks only its last commit: 3599e43 does not build alone. Say in `process/agent_brief.md` that commits which need each other are joined before landing.
(3) The units that still have `INCLUDE_DATA` (`grep -rl INCLUDE_DATA src`): make their data C++. Common causes: the white fade of `fade.h`, an unknown header with `""`,
leftovers of `light.h` / `filter.h` (`process/leads.md`). A shared header lands at once and alone.

### Part S3 (lane 16): a test, nothing of it goes into the build
"One constant, two widths" in `process/leads.md`: a separate copy of the compiler without the join of a QImode with an SImode constant (`combine_movables`, loop.c).
Made like `tools/late_loads.py`, in `scratch/` only, never the default. Measure: do the waiting functions match from plain source (`em2b` 5, `em10` 3, `Em39WarpCk`,
`Em3fSeMove`), and does every function that matches now still match? Try first whether an ordinary source form explains them. Result in `process/notes/S3_widths.md`:
numbers, the exact bytes changed, for the question to the user. `src/` and `tools/` stay as they are, except functions that match with the present compiler.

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
| C3 | lane 10, 2nd session (left: `espgen00` `espgen01` `espgen02`, 7 parked, one leftover of a removed function each in 42, 43, 44; first: why the game reads `gen->id` twice) | effect generators: `espgen44` `espgen10` `espgen43` `espgen45` `espgen00` `espgen01` `espgen42` `espgen02` `espgen` |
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
| D9 | lane 3, 2nd session (`em_wep` whole, `em_door` but for `SetDoor` 90%, `em_atck` 30 of 50) | enemy parts: the 19 untried functions of `em_atck`, `EmGetDmPos` to `EmYarareContactCk` (18 KB); then the parked `LifeDownSet2` 97% and `SetDoor`; 32 bytes at 0x3a87b0 counted to `em_wep` belong to `eye_of_ada` |
| D10 | done (`pl_class` `player` `pl_sub` complete; for the tail: `PlWepHitCheck2` `searchEm` `PlSetLockPitch` of `pl_wep`, the data of `pl_sub`) | player: `pl_wep` `pl_sub` `pl_class` `player` |
| D11 | done | `pl_npc` |
| D12 | done (for the tail: `HermiteExport` 97.0%, `IdScope::move` 99.5%; the data of `cam_app`) | camera: `cam_ctrl` `cam_app`, two functions of `cam_qfps` (`movie_browser` done; `tv_mode`, `foot_shadow` but for parked ones) |
| D13 | done (`cloth` `route` `ik` complete; for the tail: `MotionHokan` 97.5%, `getKeySS` 94%, `PenClothMove3`, `PathGetMatEm`, `HermiteInterpolation` not tried; `MotionMove`, `getKeyFF`: `process/leads.md`) | ways and bones: `motion`, the rest of `cloth`, `pen_cloth` (`ik` done; `path` `route` but for 4 parked) |
| D14 | done (for the tail: `At_em_sphere_sphere_ck` of `at_check` 91.9%, `hitCheckSphere` of `atari` not begun; the data of `sce_at`, `process/leads.md`) | hits: `atari` `at_check` `sce_at` |
| D15 | done (for the tail: `roomInit` 99.9%, `main` 98.9%) | `dmg`, then loading: `datactrl` `read` `dvd` `main` `game` |
| D16 | lane 15, 3rd session (`ps2trans` 13 of 19: parked `InsertPacket` 52% `specular_trans` 46%, start there; not begun `InsertPacketSCR` `InsertPacketThermo` `InsertPacketSSThermo` `MakeWeightPalette`; vector instructions go into small named helpers, `process/leads.md`; then the data of `light`; wait for the user: `InsCLT` `InsCLTNonTexture`) | the users of `AddTag` that wait (`process/leads.md`), then drawing: `trans` `trans_light` `ps2otw` `ps2_dealtim2` `ps2trans` `light` |
| D17 | done (for the tail: `move` 99.4% `idSet` 89.0% of `examine`, `SubScreenExec` 99.2% `SubScreenExit` 91.6% of `sscrn`; `ssprim` is really the end of `sscrn`: join them, `process/leads.md`) | screens: `id_tex` `examine` `sscrn` (`ssprim` is really its end: join them, `process/leads.md`) `cockpit` `option` `title` |
| D18 | lane 6, 2nd session (`mc` `mes` complete, `id_sys` 29 of 32) | screens: `card` (65 functions, none begun), then `IdCommonTrans` `IdNegativeTrans` `IdShimmerTrans` of `id_sys` |
| D19 | done (for the tail, registers: `combine` 98.6% `load` 97.3% of `item`, `pieceNum` 81.3% `PutInCase` 97.6% of `pzl`) | items: `item` `pzl` |
| D21 | done (for the tail: `buyupPrice` of `merchant` 61%, `MercSysMoveStart` of `mercenaries` 94.4%, both: what is moved out of a loop) | trade and modes: `merchant` (60 functions) `mercenaries` (33) `eye_of_ada` (28) |
| D20 | lane 9, 2nd session (`sce_com` `EtcModel` complete; `event` 106 of 137, the long ones are open; parked `construct` 84.9% `SetEvt(u32)` 72.9%) | scenario: `event` |
| D22 | lane 11 | sound: `ps2snd` (108 functions, 26 KB) |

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
| G10 | lane 12, 2nd session (`em3a` `em25` `em2f` complete) | `em4e` 17 (`-O0`), `em21` 15 |
| G11 | done (`process/notes/G11_enemies.md`) | `em29` `em3d` `em23` `em2a` `em27` `em3b` `em28` `em24` `em09` `emmark` `em18` `em26` `em34` `em30` `em2e` (each 5 to 13) |
| G12 | done (4 of `em_wrap` parked) | `em40_set` to `em4f_set` (almost all copies of `em4f_set`), `em_wrap` 9 |
| G13 | lane 14, 2nd session (`pl_luis` `pl_subleon` complete, `pl0f` but for `Pl0fHitCk` 87.7% and `Pl0fCamMove` 99.7%, for the tail) | players of the modules: `pl0e` 18, `pl_ada`, `pl_wesker` |
| G14 | lane 1 | screens: `ss_map` 43 |
| G20 | lane 8 | screens: `ss_shop` 39 |
| G21 | lane 7 | screens: `ss_pzzl` 33 |
| G15 | lane 2 | screens: `ss_model` 26, `ss_main` `ss_item` `ss_file` `ss_term` `ss_cap` `ss_lib` |
| G16 | lane 4 | `sce_obj` 13, then rooms of the village `r100` to `r11f`, small ones first |
| G17 | lane 13 | rooms of the castle, first half: `r200` to `r215`, small ones first |
| G22 | open | rooms of the castle, second half: `r216` to `r22c`, small ones first |
| G18 | open | rooms of the island `r300` to `r334`, small ones first (`r30f` and `r334` are 95% alike) |
| G19 | open | rooms `r400` to `r40f`, `r500` to `r532` |
