# G2: `em2c` and `em2d`

Two source files, `src/modules/em2c.cpp` and `src/modules/em2d.cpp`, not one compiled twice: only 16 functions of the 117 of `em2c` have the
same code in `em2d`, and most of these stand in `em10` too. The programmers copied a file and went on: the order of the states, their number (38
and 42), the numbers of motions, effects and sounds and the size of the work (wk: `em2c` up to 0x829, `em2d` up to 0x68B) differ, and only
`em2d` has virtual functions of its own (`ckFindPL`, `ckReset`, `setReset`). Nothing in the symbol tables points to a shared file. So: match a
function in one file, copy it to the other and change what differs.

- Names as in `em10` (`Em2c_R1_1B` = `r_no[1]` 0x1B, `_Dm_`, `_Die_` = the tables for damage and death); a helper with the same work has the same
  name. Helper names are guesses from what they call.
- The class: `include/em2c.h`, `include/em2d.h`; `EM2C_WORK` at 0x4D0 of the enemy, so an offset `0x6A0($s1)` behind `addiu $s1, $a0, 0x4D0` is
  `wk->field_0x6a0`. Same meaning in both: `flag` 0x00, 0x04 and 0x08 timers, `YARARE_INFO` from 0x30, 0x3F0 to 0x460 route.
- The state is set byte by byte here (`em->r_no[0] = 1; ...`), not with one word as in `em10`.
- `field_0x11d` 1 of `em2c` is a second, hidden object with its own damage check (`Em2cDamageCk2`), states 0x24 and 0x25.
- First draft of a function: `tools/dk.sh python3 process/notes/G2_draft.py em2d em2d:0x1c08` (m2c on the `-O1` code with the names of the headers).
  Of 45 helpers written from it 29 matched at the first compile, 41 at the second. About 1 s each when several are asked for at once.
- What m2c does not show: vector unit blocks (`lqc2` ...) = the functions of `vu0math.h`; `abs.s` with two different registers = `ABSF`, not `fabsf`;
  `if (door) { if (n < 4) continue; }` stays two tests, `&&` becomes one; an unused `Vec` still takes its place in the frame (`Em2cSideCk`, `Em2cCk_00`);
  `x = em->pos; y = x;` when the second copy is read from the stack; a new variable for each `getPartsPtr` whose result is used directly.
- Two loops begin at an odd place in the game: `Em2cShutterCk` looks at its second shutter only (`i = 1`).

## State

`em2d`: 126 functions done. Open: `Em2dInit` (parked, 47.4%) and the six at the end that belong to the class itself (`beginEvent`, `endEvent`, the
destructors, `__tf...`, `__dl__5cUnit`).

`em2c`: 108 functions done. Open:
- not begun: `Em2cPlAvoid2` (1732 bytes), `Em2cPlAvoid3`, `Em2cPlAvoid4` (560 each, probably twins of each other), `Em2cPlActCamera` (660);
- parked in `process/parked/em2c/`: `Em2cInit` (same problem as `Em2dInit`), `Em2c_R1_Die_00`, `Em2cDoorShockCk`, `Em2cAimMotionSet`, `Em2cAimMotionSet2`,
  `Em2cTexBlendSet`;
- the seven at the end that belong to the class itself.

`Em2cInit` / `Em2dInit`: `EmMgr.cknew<...>`, placement `new` with 7 forms of the pointer and 5 forms of the constructor all give the same 47.4%. Solve it once
for all enemies with a file of their own.

What helped, beyond `process/idioms.md`:
- Two attacks in one state: `float ang` / `max` are declared in the block of each attack, not once at the top (`R1_08`).
- An argument register set before a call whose callee ignores it: the function has an unused parameter (`Em2cCk_00`, `Em2cCk_01` take the enemy).
- `slti` against `sltiu` tells whether a counter of the work is `s32` or `u32` (`field_0x68c`).
- The bounds of a jump table come from cases without code (`case 23: case 42: break;` in the damage checks): compare the table's entries, not only the code.

## `em2c`: stretches

| no | from .. to | number | bytes |
| --- | --- | --- | --- |
| 1 | `_prolog` .. `Em2c_R1_09` | 21 | 18920 |
| 2 | `Em2c_R1_0A` .. `Em2c_R1_1E` | 22 | 17588 |
| 3 | `Em2c_R1_1F` .. `Em2c_R1_Die_02` | 23 | 18424 |
| 4 | `Em2c_R1_Die_03` .. `Em2cSeMove` | 49 | 18020 |

Address, bytes, name:

```
100 20 _prolog
118 8 _epilog
120 8 _unresolved
128 76 Em2cInit
178 3084 Em2cDamageCk
d88 764 Em2cDamageCk2
1088 1036 cEm2c::move
1498 548 Em2cSetInit
16c0 1388 Em2c_R0_Init
1c30 100 Em2c_R0_Move
1c98 8 Em2c_R1_ck_none
1ca0 904 Em2c_R1_00
2028 2136 Em2c_R1_01
2880 1868 Em2c_R1_02
2fd0 976 Em2c_R1_03
33a0 616 Em2c_R1_04
3608 1592 Em2c_R1_05
3c40 736 Em2c_R1_06
3f20 904 Em2c_R1_07
42a8 1256 Em2c_R1_08
4790 892 Em2c_R1_09
4b10 1108 Em2c_R1_0A
4f68 732 Em2c_R1_0B
5248 1016 Em2c_R1_0C
5640 188 Em2cPlDie_00
5700 972 Em2c_R1_0D
5ad0 236 Em2c_R1_0E
5bc0 612 Em2c_R1_0F
5e28 756 Em2c_R1_10
6120 788 Em2c_R1_11
6438 840 Em2c_R1_12
6780 652 Em2c_R1_13
6a10 1776 Em2c_R1_14
7100 1380 Em2c_R1_15
7668 864 Em2c_R1_16
79c8 680 Em2c_R1_1B
7c70 328 Em2c_R1_17
7db8 808 Em2c_R1_18
80e0 716 Em2c_R1_19
83b0 424 Em2c_R1_1A
8558 296 Em2c_R1_1C
8680 1696 Em2c_R1_1D
8d20 720 Em2c_R1_1E
8ff0 312 Em2c_R1_1F
9128 1280 Em2c_R1_20
9628 2416 Em2c_R1_21
9f98 468 Em2c_R1_22
a170 1024 Em2c_R1_23
a570 2580 Em2c_R1_24
af88 812 Em2c_R1_25
b2b8 64 Em2c_R0_Damage
b2f8 948 Em2c_R1_Dm_00
b6b0 356 Em2c_R1_Dm_01
b818 1188 Em2c_R1_Dm_02
bcc0 856 Em2c_R1_Dm_03
c018 1032 Em2c_R1_Dm_04
c420 500 Em2c_R1_Dm_05
c618 1080 Em2c_R1_Dm_06
ca50 136 Em2cActKick
cad8 852 Em2cPlKick
ce30 688 Em2c_R1_Dm_07
d0e0 808 Em2c_R1_Dm_08
d408 64 Em2c_R0_Die
d448 272 Em2c_R1_Die_00
d558 272 Em2c_R1_Die_01
d668 416 Em2c_R1_Die_02
d808 280 Em2c_R1_Die_03
d920 776 Em2c_R1_Die_04
dc28 624 Em2cRouteCk
de98 128 Em2cGetDmVal
df18 1428 Em2cAtkHitCk
e4b0 200 Em2cScaleMove
e578 540 Em2cAimedCk
e798 1768 Em2cWallMove
ee80 440 Em2cFloorMove
f038 820 Em2cPlHeadBreak
f370 72 Em2cGetAngle
f3b8 304 Em2cThrowLineCk
f4e8 880 Em2cDoorShockCk
f858 660 Em2cDoorCk
faf0 228 Em2cClothSet
fbd8 216 Em2cClothMove
fcb0 284 Em2cFootMove
fdd0 116 Em2cFootEffSet
fe48 68 Em2cHandSeCall
fe90 68 Em2cBodySeCall
fed8 176 Em2cFallCk
ff88 80 Em2cSideCk
ffd8 276 Em2cBackJumpCk
100f0 16 Em2cCk_00
10100 16 Em2cCk_01
10110 288 Em2cNeckMove
10230 216 Em2cPlDamage_00
10308 352 Em2cPlDamage_01
10468 60 Em2cActAvoid
104a8 212 Em2cPlAvoid
10580 60 Em2cActAvoid2
105c0 1732 Em2cPlAvoid2
10c88 660 Em2cPlActCamera
10f20 60 Em2cActAvoid3
10f60 560 Em2cPlAvoid3
11190 60 Em2cActAvoid4
111d0 560 Em2cPlAvoid4
11400 292 Em2cAimMotionSet
11528 236 Em2cAimMotionSet2
11618 132 Em2cTexInit
116a0 140 Em2cTexBlendSet
11730 196 Em2cFieldCk
117f8 152 Em2cHideOn
11890 204 Em2cHideCk
11960 272 Em2cAreaCk
11a70 468 Em2cShutterCk
11c48 448 Em2cLiftCk
11e08 96 Em2cFindSet
11e68 100 Em2cSeMove
```

## `em2d`: stretches

| no | from .. to | number | bytes |
| --- | --- | --- | --- |
| 1 | `_prolog` .. `Em2dPlCatch_00` | 25 | 20164 |
| 2 | `Em2d_R1_0C` .. `Em2d_R1_20` | 26 | 18384 |
| 3 | `Em2d_R1_21` .. `Em2dAtkHitCk` | 28 | 19104 |
| 4 | `Em2dScaleMove` .. `Em2dFieldCk` | 45 | 19112 |

Address, bytes, name:

```
100 20 _prolog
118 8 _epilog
120 8 _unresolved
128 76 Em2dInit
178 2752 Em2dDamageCk
c38 1224 cEm2d::move
1100 1256 Em2dSetInit
15e8 1456 Em2d_R0_Init
1b98 100 Em2d_R0_Move
1c00 8 Em2d_R1_ck_none
1c08 528 Em2d_R1_00
1e18 624 Em2d_R1_01
2088 2424 Em2d_R1_02
2a00 824 Em2d_R1_03
2d38 1088 Em2d_R1_04
3178 440 Em2d_R1_05
3330 936 Em2d_R1_06
36d8 868 Em2d_R1_07
3a40 816 Em2d_R1_08
3d70 188 Em2dPlDie_00
3e30 208 Em2d_R1_09
3f00 128 Em2d_R1_ck_0A
3f80 652 Em2d_R1_0A
4210 1596 Em2d_R1_0B
4850 1936 Em2dPlCatch_00
4fe0 1292 Em2d_R1_0C
54f0 332 Em2dPlCatch_01
5640 924 Em2d_R1_0D
59e0 208 Em2dKickBtnSet
5ab0 188 Em2dActKick
5b70 576 Em2dPlKick
5db0 212 Em2d_R1_0E
5e88 320 Em2d_R1_0F
5fc8 768 Em2d_R1_10
62c8 756 Em2d_R1_11
65c0 904 Em2d_R1_12
6948 656 Em2d_R1_13
6bd8 344 Em2d_R1_14
6d30 1884 Em2d_R1_15
7490 168 Em2d_R1_29
7538 668 Em2d_R1_16
77d8 812 Em2d_R1_17
7b08 304 Em2d_R1_18
7c38 1600 Em2d_R1_19
8278 208 Em2d_R1_1A
8348 568 Em2d_R1_1B
8580 1980 Em2d_R1_1C
8d40 720 Em2d_R1_1D
9010 608 Em2d_R1_1E
9270 796 Em2d_R1_1F
9590 588 Em2d_R1_20
97e0 540 Em2d_R1_21
9a00 664 Em2d_R1_22
9c98 636 Em2d_R1_23
9f18 88 Em2d_R1_ck_24
9f70 484 Em2d_R1_24
a158 548 Em2d_R1_25
a380 1504 Em2d_R1_26
a960 1936 Em2dPlCatch_02
b0f0 276 Em2d_R1_27
b208 892 Em2d_R1_28
b588 64 Em2d_R0_Damage
b5c8 592 Em2d_R1_Dm_00
b818 820 Em2d_R1_Dm_01
bb50 268 Em2d_R1_Dm_02
bc60 1232 Em2d_R1_Dm_03
c130 848 Em2d_R1_Dm_04
c480 744 Em2d_R1_Dm_05
c768 1076 Em2d_R1_Dm_06
cba0 68 Em2d_R0_Die
cbe8 644 Em2d_R1_Die_00
ce70 324 Em2d_R1_Die_01
cfb8 384 Em2d_R1_Die_02
d138 720 Em2d_R1_Die_03
d408 1032 Em2d_R1_Die_04
d810 664 Em2d_R1_Die_05
daa8 1012 Em2dRouteCk
dea0 272 Em2dGetDmVal
dfb0 772 Em2dAtkHitCk
e2b8 200 Em2dScaleMove
e380 460 Em2dAimedCk
e550 564 Em2dCeilingMove
e788 1688 Em2dWallMove
ee20 440 Em2dFloorMove
efd8 912 Em2dWaitMove
f368 432 Em2dCatchCk
f518 420 Em2dFlyCatchCk
f6c0 324 Em2dLandHitCk
f808 1440 Em2dCatchCamera
fda8 376 Em2dDieCamera
ff20 304 Em2dFlyNearCk
10050 60 Em2dDmgSet
10090 200 Em2dDmgHitCk
10158 820 Em2dPlHeadBreak
10490 88 Em2dPlVoiceStop
104e8 424 Em2dAcidSet
10690 72 Em2dGetAngle
106d8 604 Em2dJumpLineCk
10938 304 Em2dThrowLineCk
10a68 44 Em2dPlDieCk
10a98 700 Em2dDoorCk
10d58 664 Em2dFootMove
10ff0 568 Em2dFootEffSet
11228 284 Em2dHandEffSet
11348 284 Em2dBodyEffSet
11468 176 Em2dFallCk
11518 276 Em2dSideCk
11630 280 Em2dBackJumpCk
11748 88 Em2dRndCk
117a0 208 Em2dFlyCk
11870 76 cEm2d::ckFindPL
118c0 448 Em2dEffMove
11a80 352 Em2dScreenCk
11be0 380 Em2dWallCkL
11d60 392 Em2dWallCkR
11ee8 1028 Em2dFlyMove
122f0 452 Em2dAttackCk
124b8 356 Em2dAttackNumCk
12620 12 cEm2d::ckReset
12630 740 cEm2d::setReset
12918 168 Em2dGetCeiling
129c0 256 Em2dAreaCk
12ac0 552 Em2dWingSeMove
12ce8 196 Em2dFieldCk
```
