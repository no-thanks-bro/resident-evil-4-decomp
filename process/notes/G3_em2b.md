# G3: `em2b`, the giant

One source, `src/modules/em2b.cpp` (module em2b, `-O1`), class and work in `include/em2b.h` (`EM2B_WORK` at 0x4D0 of the enemy, size 0x780).
125 functions, 71624 bytes; 115 are C++ (66040 bytes, `*` in the table). All names of functions without a symbol are ours, given from what they do.

## What is known

- `cEm2b` = `cEm` + work. Tables in `.data`: 0x17080 `Em2b_R0_tbl`, 0x17090 `Em2b_R1_tbl` (24 states, `r_no[1]`), 0x170F0 `Em2b_R1_Dm_tbl` (7), 0x17110 `Em2b_R1_Die_tbl` (4): in the source.
  0x17120 `Em2b_parts_tbl`, 0x171D8 `Em2b_atk` [6], 0x17238 `Em2b_rock_atk`, 0x17250 `R224CenterPos`, 0x17260 `Em2b_pl_wep`, then the tables of the cloth, the rope and the chains: in the source.
- `foot` (0 or 1) chooses the mirrored motion: `switch (wk->foot) { case 0: default: flag = 5; break; case 1: flag = 0x45; break; }`, `flag` a `u32`. With two motions: `mot` and `seq` in variables and one
  `MotionSetCore` behind the `switch` (R1_00), or a call in each branch (R1_03): the place of the two `addu` tells which (in each branch / behind the join).
- `em->atari_info.flag &= ~0x100;` written out here, not `offSca()` (one `addiu 0x320` too many); `on()` is right where the `addiu 0x320` stands.
- `lw pPL` once, both constants loaded, then four `sb` = `pPL->setRno(1, 0, 10, 0)` (`model.h`). The states set their own `r_no` in four statements.
- `Vec` for `PSMTXMultVec`: three assignments, no initialiser. `cEmTree* tree` is a variable of the block.
- `wk->parasite` is let go in five states with the same lines: `Em2bParasiteFree(wk)`, an inline of the file, takes `wk` (with `em` the registers change).
- Kinds (`field_0x11d`): 1 has cloth, 0 ropes, 3 chains. `eff_no` 0x23, in room 0x224 it is 1. The dog (enemy 0x21) draws it away: `dog`, `dog_time`, `dog_wait`, flag 0x80.
- Work: 0x450-0x468 motions of the walk (`Em2bWalkMotionSet`), `aim_ang` -255..255 how much of the side motion is mixed in, `camera` at 0x5F0.
  `tree` (in the hand), `near_tree`, `lost_tree`, `rock`, `rock_point`, `house_point` (an `EMI_POINT`, type 3), `yagura` (tower).

## What is left

1. `Em2bHouseBreak`, `Em2bPlHouseBreak`, `Em2bHouseRush`, `Em2bBreakCk`, `Em2bTreeHitHouse`: loops over the room's points (`process/parked/em2b/`), all wait for "one constant, two widths" in `process/leads.md`.
2. `Em2b_R1_05` (99.14%) and `Em2bWalkMotionSet` (97.30%): registers and order, parked.
3. Three `create__t8cManager1Z6cLight..`: from the template of `cManager`, nothing in the source asks for them yet.
4. Fields of `EM2B_WORK` without a name; the data (`.data`, `.rodata`) is in the source but not compared as a whole.

## Forms that matched

- `fabsf` of the game is `ABSF` everywhere here. One `if (..) { return 0; }` or `continue;` for each condition.
- `float dist = SQ_DIST_XZ(..); if (dist < ..)` gives `f2`, the same written into the `if` gives `f1`: try both.
- `Flg_on(pG->room_flag, 2)`, `Flg_ck(pG->room_flag, 3)`: the constant is loaded in front of the word. `pG->room_flag[0] |= ..`: behind it.
- `pPL->pos.y > em->pos.y + 2000.0f` and the same turned round differ in the order of the loads.
- `u32` for the number of a `switch` with the cases 0 to 3: `beqz` for the 0, no `slti`.
- A `switch` with an empty last case (`case 4: break;`) is what makes a table out of 0 to 3; a table that goes on to 45 has those cases written out in the group of the `default`.
- Shared ends: `r_no[2] = 0; r_no[3] = 0;` once behind the `if` chain (R1_02), or all four in each branch (the others).
- `return (flag & x) != 0;` gives `sra; andi 1`; `if (flag & x) { return 1; } return 0;` gives `sltu`.
- `LIMIT_ANGLE(pl->ang.y);` with the result not used stands in the partner functions.

## Stretches

| no | from .. to | bytes |
| --- | --- | --- |
| 1 | 0x100 .. 0x5FA7 (`_prolog` .. `Em2b_R1_12`) | 24.2 KB |
| 2 | 0x5FA8 .. 0xB19F (0x5FA8 .. `Em2b_R1_Die_03`) | 21.0 KB |
| 3 | 0xB1A0 .. the end (`Em2bRouteCk` ..) | 26.4 KB |

## The functions

Address, bytes, name; `*` = C++.

```
100 20 _prolog *
118 8 _epilog *
120 8 _unresolved *
128 48 Em2bInit *
158 368 _$_5cEm2b *
2c8 464 setNoSuspend *
498 1344 Em2bDamageCk *
9d8 1112 move *
e30 2064 Em2b_R0_Init *
1640 52 Em2b_R0_Move *
1678 544 Em2b_R1_00 *
1898 208 Em2b_R1_01 *
1968 184 Em2b_R1_14 *
1a20 180 Em2b_R1_17 *
1ad8 1656 Em2b_R1_02 *
2150 288 Em2b_R1_03 *
2270 200 Em2b_R1_04 *
2338 1396 Em2b_R1_05
28b0 732 Em2b_R1_06 *
2b90 788 Em2b_R1_07 *
2ea8 848 Em2b_R1_08 *
31f8 1488 Em2b_R1_09 *
37c8 1660 Em2b_R1_0A *
3e48 2604 Em2b_R1_0B *
4878 668 Em2b_R1_0C *
4b18 856 Em2b_R1_0D *
4e70 1024 Em2b_R1_0E *
5270 360 Em2b_R1_0F *
53d8 588 Em2b_R1_10 *
5628 1148 Em2b_R1_11 *
5aa8 1276 Em2b_R1_12 *
5fa8 800 Em2bPlCatch *
62c8 1832 Em2bPlSqueeze *
69f0 756 Em2b_R1_13 *
6ce8 584 Em2bSubCatch *
6f30 756 Em2bSubSqueeze *
7228 640 Em2bSubDrop *
74a8 508 Em2b_R1_15 *
76a8 1220 Em2b_R1_16 *
7b70 196 Em2bYaguraShake *
7c38 888 Em2bPlYaguraFall *
7fb0 64 Em2b_R0_Damage *
7ff0 1392 Em2b_R1_Dm_00 *
8560 668 Em2b_R1_Dm_01 *
8800 80 Em2bActClimb *
8850 2452 Em2b_R1_Dm_02 *
91e8 400 Em2b_R1_Dm_03 *
9378 3952 Em2bPlClimb *
a2e8 412 Em2bClimbCamera *
a488 260 Em2b_R1_Dm_04 *
a590 356 Em2b_R1_Dm_05 *
a6f8 356 Em2b_R1_Dm_06 *
a860 64 Em2b_R0_Die *
a8a0 784 Em2b_R1_Die_00 *
abb0 536 Em2b_R1_Die_01 *
adc8 560 Em2b_R1_Die_02 *
aff8 420 Em2b_R1_Die_03 *
b1a0 1660 Em2bRouteCk *
b820 348 Em2bNeckMove *
b980 292 Em2bWalkMotionSet
baa8 268 Em2bClothSet *
bbb8 52 Em2bClothMove *
bbf0 664 Em2bAtkHitCk *
be88 308 Em2bPlDamage_00 *
bfc0 172 Em2bSubDamage *
c070 168 Em2bPlDamage_01 *
c118 396 Em2bPlDamage_02 *
c2a8 40 Em2bActEscape *
c2d0 872 Em2bPlEscape *
c638 660 Em2bEscapeCamera *
c8d0 404 Em2bFootSe *
ca68 56 Em2bFootCk *
caa0 264 Em2bQuake *
cba8 424 Em2bRopeSet *
cd50 832 Em2bChainSet *
d090 256 Em2bHouseCk *
d190 612 Em2bTreeCk *
d3f8 272 Em2bTreeGetCk *
d508 608 Em2bRockCk *
d768 268 Em2bRockGetCk *
d878 780 Em2bTreeHitPl *
db88 848 Em2bTreeHitHouse
ded8 984 Em2bBreakCk
e2b0 620 Em2bHouseRush
e520 308 Em2bHouseBreak
e658 660 Em2bPlHouseBreak
e8f0 40 Em2bActEscape2 *
e918 368 Em2bPlEscape2 *
ea88 760 Em2bPlBlown *
ed80 256 Em2bCameraInit *
ee80 660 Em2bPlDamageCamera *
f118 316 setPos *
f258 224 Em2bPlMotionSet *
f338 164 setEventDie *
f3e0 8 Em2bDummyCk *
f3e8 168 Em2bDogCk *
f490 2260 Em2bAttackCk *
fd68 312 Em2bNextAct *
fea0 232 Em2bScreenCk *
ff88 256 Em2bFootHitCk *
10088 300 Em2bBehindCk *
101b8 332 Em2bDownHitCk *
10308 348 Em2bDownHitCkSub *
10468 624 Em2bCatchPos *
106d8 1608 Em2bBloodSet *
10d20 212 Em2bGetDamage *
10df8 388 Em2bNearCk *
10f80 396 Em2bPushOther *
11110 12 ckParasite *
11120 200 Em2bScaleMove *
111e8 200 Em2bOtherCk *
112b0 448 ckR224Drop *
11470 192 Em2bYaguraCk *
11530 152 Em2bTexRenderSet *
115c8 16 ckSit *
115d8 240 create__t8cManager1Z6cLightUi
116c8 28 create__t8cManager1Z6cLight
116e8 208 create__t8cManager1Z6cLightUiUi
117b8 240 create__t8cManager1Z4cObjUi *
118a8 60 __tf5cUnit *
118e8 68 _$_5cUnit *
11930 8 beginEvent__5cUnitUi *
11938 8 endEvent__5cUnitUi *
11940 88 __tf5cEm2b *
11998 8 __dl__5cUnitPvUi *
```
