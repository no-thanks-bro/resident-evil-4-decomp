# G8: `em3f`

One source, `src/modules/em3f.cpp` (module em3f, `-O1`), class and work in `include/em3f.h` (`EM3F_WORK` at 0x4D0 of the enemy, size 0x570).
137 functions, 50128 bytes; 135 are C++ (49260 bytes, `*` in the table). All names of functions without a symbol are ours, given from what they do.

## What is known

- `cEm3f` = `cEm` + work. The two arms are `obj41` (`arm[2]`, moved with `MotSetObj41`), they hit through `Obj41CatchCk` and `Obj41_AtkCk`.
- `r_no[1]` = the state; `Em3fSetMode(em, mode, flag)` changes it: 0 to 0x1B `Em3f_R1_tbl` (pairs: check, state), 0x1C to 0x24 `Em3f_R1_Dm_tbl`, 0x25 it dies.
- Two bytes read as one number, `*(u16*)em->r_no == 0x1501`: `r_no[0]` = 1, `r_no[1]` = 0x15.
- `Em3fNextAct` chooses what comes next, `Em3fAttackCk` the attack by `dist_kind` (0 near to 5 far). `atk_gauge` full = it may attack, `atk_wait` = pause after it, `range` = how near it goes.
- `gun_hit` >= 40 (shots that have hit it): state 0x11, the answer to it. `head_damage`, `damage`: gauges for falling and flinching.
- The player's side: `SetPlDamage(em, Em3fPl...)`, `Em3fAct...` are what the button calls. `Em3f_pl_wep` = the knife in his hand while he counters.
- Sounds: `Em3fSeSet(em, no, frame, flag, kind)` puts one on the list, `Em3fSeMove` plays the list. The player's sounds are the tables `Em3f_pl_se_...`: number, then (frame, bank, sound).

## What is left

1. `Em3fSeMove` (67.09%): one constant in two registers. `Em3fNextAct` (91.37%): `wk` and `ret` have each other's register. Both in `process/parked/em3f/`.
2. Fields of `EM3F_WORK` without a name. The data is compared as a whole and equal.

## Forms that matched

- `disp = 3; if (wk->side) { disp = 4; }` (`movz`, the 3 loaded in front of `side`); a ternary and `if / else` give `movn`. The same for every "one of two values".
- `ld` and one test of 0x100001: `(wk->flag & 0x100000) && (wk->flag & 1)`; with `& 1` first the two tests stay apart.
- `if (!(attr & X)) { return 0; }` in place of a block: then `&hit` is made anew for each call and not kept in a register.
- `ATK_INFO` and `Vec` in the block that uses them: they share the stack. `Vec` member by member with `w = 1.0f` where the constants stay in `$f20`, `$f21`.
- `end = 0; if (MotionMove(..)) { end = 1; } if (r_no ..) { end = 1; } if (end == 1)`: two `movn`.
- `MOTION_INFO* motion = &pl->motion;` in front of two tests of `motion->data`.
- `flag = 2; if (combo) { flag |= 4; }` for a branch. `case 10: default:` in the switches by rank. Button test: `default: return 0` as the first case.
- A `case` that only returns shows in the jump table alone: compare with `--data`.

## Functions (address, bytes, name)

```
00158   604 move__5cEm3f *
003B8  1152 Em3f_R0_Init *
00838   100 Em3f_R0_Move *
008A0     8 Em3f_R1_ck_none *
008A8   432 Em3f_R1_00 *
00A58   256 Em3f_R1_01 *
00B58   284 Em3f_R1_02 *
00C78   396 Em3f_R1_03 *
00E08   396 Em3f_R1_04 *
00F98   280 Em3f_R1_05 *
010B0  1260 Em3f_R1_06 *
015A0   224 Em3f_R1_07 *
01680   448 Em3f_R1_08 *
01840   456 Em3f_R1_09 *
01A08   480 Em3f_R1_0A *
01BE8    64 Em3f_R1_ck_0B *
01C28   824 Em3f_R1_0B *
01F60   684 Em3f_R1_0C *
02210  1408 Em3f_R1_0D *
02790   964 Em3f_R1_0E *
02B58   964 Em3f_R1_0F *
02F20  1228 Em3f_R1_11 *
033F0   380 Em3f_R1_12 *
03570   456 Em3f_R1_13 *
03738  1468 Em3f_R1_10 *
03CF8   216 Em3f_R1_ck_14 *
03DD0  1344 Em3f_R1_14 *
04310   748 Em3f_R1_15 *
04600   604 Em3f_R1_16 *
04860   812 Em3f_R1_ck_17 *
04B90   516 Em3f_R1_17 *
04D98   864 Em3f_R1_18 *
050F8   748 Em3f_R1_19 *
053E8   484 Em3f_R1_1A *
055D0   276 Em3f_R1_1B *
056E8    64 Em3f_R0_Damage *
05728   192 Em3f_R1_Dm_00 *
057E8   192 Em3f_R1_Dm_01 *
058A8   192 Em3f_R1_Dm_02 *
05968   192 Em3f_R1_Dm_03 *
05A28   176 Em3f_R1_Dm_04 *
05AD8   176 Em3f_R1_Dm_05 *
05B88   872 Em3f_R1_Dm_06 *
05EF0   200 Em3f_R1_Dm_07 *
05FB8   488 Em3f_R1_Dm_08 *
061A0    56 Em3f_R0_Die *
061D8   472 Em3f_R1_Die_00 *
063B0   896 Em3fRouteCk *
06730   248 Em3fModelSet *
06828  2144 Em3fDamageCk *
07088   556 Em3fNextAct
072B8  1172 Em3fAttackCk *
07750   212 Em3fComboCk *
07828    68 Em3fDieCk *
07870   676 Em3fAtkGaugeUp *
07B18    20 Em3fAtkGaugeAdd *
07B30     8 Em3fAtkGaugeClear *
07B38     8 Em3fAtkWaitClear *
07B40   136 Em3fAtkWaitSet *
07BC8   220 Em3fAtkWaitMove *
07CA8    56 Em3fAtkWaitSub *
07CE0    40 Em3fAtkWaitCk *
07D08    68 Em3fAtkModeCk *
07D50   204 Em3fAimOtherCk *
07E20   344 Em3fSetMode *
07F78    76 Em3fPlHitCk *
07FC8   752 Em3fUpAtkCk *
082B8   752 Em3fDownAtkCk *
085A8   196 Em3fLowerCk *
08670   644 Em3fJumpUpCk *
088F8   200 Em3fWallCk *
089C0   684 Em3fJumpDownCk *
08C70   240 Em3fBehindCk *
08D60    52 Em3fSetTurnPos *
08D98     8 Em3fSetTurnAng *
08DA0     8 Em3fSetTurnTime *
08DA8   240 Em3fTurnMove *
08E98   224 Em3fNeckMove *
08F78   236 Em3fWaistMove *
09068    56 Em3fWaistReset *
090A0   516 Em3fAimAngSet *
092A8   304 Em3fAimMotionSet *
093D8   364 Em3fRushHitCk *
09548   948 Em3fGunShoot *
09900   704 Em3fJumpHitCk *
09BC0   216 Em3fBlendMove *
09C98    20 Em3fHeadDamageAdd *
09CB0     8 Em3fHeadDamageClear *
09CB8   184 Em3fHeadDamageCk *
09D70    20 Em3fDamageAdd *
09D88     8 Em3fDamageClear *
09D90    40 Em3fDamageFullCk *
09DB8    88 Em3fDamageMove *
09E10   672 Em3fDispCk *
0A0B0    80 Em3fPlAboveCk *
0A100    80 Em3fPlBelowCk *
0A150   352 Em3fHeightCk *
0A2B0   312 Em3fPlPosSet *
0A3E8   124 Em3fSpeedMove *
0A468   140 Em3fSpeedMove2 *
0A4F8    40 Em3fSpeedUp *
0A520    40 Em3fSpeedDown *
0A548     8 Em3fSpeedClear *
0A550   152 Em3fSpeedPos *
0A5E8     8 Em3fRangeNear *
0A5F0    12 Em3fRangeMiddle *
0A600   380 Em3fRangeRnd *
0A780   112 Em3fSeClear *
0A7F0   112 Em3fSeSet *
0A860   312 Em3fSeMove
0A998    88 Em3fBloodSet *
0A9F0   412 Em3fAtkTimeSet *
0AB90   124 Em3fAtkStartGet *
0AC10   120 Em3fAtkStartGet2 *
0AC88   704 Em3fButtonCk *
0AF48    52 Em3fAvoidSet *
0AF80    68 Em3fPlPosFix *
0AFC8    60 Em3fPlEmPosSet *
0B008    52 Em3fActAvoid_00 *
0B040   388 Em3fPlAvoid_00 *
0B1C8    52 Em3fActAvoid_01 *
0B200   340 Em3fPlAvoid_01 *
0B358    52 Em3fActAvoid_02 *
0B390   356 Em3fPlAvoid_02 *
0B4F8    52 Em3fActAvoid_03 *
0B530   268 Em3fPlAvoid_03 *
0B640   136 Em3fActCounter *
0B6C8   504 Em3fPlCounter *
0B8C0   484 Em3fPlDamage_00 *
0BAA8   424 Em3fPlDamage_01 *
0BC50   348 Em3fPlDamage_02 *
0BDB0   452 Em3fPlDamage_03 *
0BF78   424 Em3fPlDamage_04 *
0C120   668 Em3fPlDamage_05 *
0C3C0   336 Em3fPlWepSet *
0C510   188 Em3fPlWepDelete *
0C5D0    76 Em3fWepLight *
```
