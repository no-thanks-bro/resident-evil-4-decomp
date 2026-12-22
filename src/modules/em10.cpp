#include "include_asm.h"
#include "em10.h"
#include "atari.h"
#include "ctrl12.h"
#include "eff_sys.h"
#include "em25.h"
#include "em_atck.h"
#include "em_shield.h"
#include "em_wep.h"
#include "est.h"
#include "global.h"
#include "motion.h"
#include "obj.h"
#include "obj12.h"
#include "obj15.h"
#include "obj16.h"
#include "obj1d.h"
#include "player.h"
#include "ps2snd.h"
#include "ps2mtx.h"
#include "route.h"
#include "sub.h"
#include "vu0math.h"

/* The states: r_no[0] and r_no[1] of the enemy. */
void Em10_R0_Init(cEm10* em);
void Em10_R0_Move(cEm10* em);
void Em10_R1_ck_none(cEm10* em);
void Em10_R1_ck_00(cEm10* em);
void Em10_R1_00(cEm10* em);
void Em10_R1_01(cEm10* em);
void Em10_R1_02(cEm10* em);
void Em10_R1_03(cEm10* em);
void Em10_R1_04(cEm10* em);
void Em10_R1_4A(cEm10* em);
void Em10_R1_4B(cEm10* em);
void Em10_R1_51(cEm10* em);
void Em10_R1_52(cEm10* em);
void Em10_R1_53(cEm10* em);
void Em10_R1_54(cEm10* em);
void Em10_R1_55(cEm10* em);
void Em10_R1_61(cEm10* em);
void Em10_R1_62(cEm10* em);
void Em10_R1_63(cEm10* em);
void Em10_R1_56(cEm10* em);
void Em10_R1_57(cEm10* em);
void Em10_R1_58(cEm10* em);
void Em10_R1_59(cEm10* em);
void Em10_R1_5A(cEm10* em);
void Em10_R1_5B(cEm10* em);
void Em10_R1_5C(cEm10* em);
void Em10_R1_5F(cEm10* em);
void Em10_R1_5E(cEm10* em);
void Em10_R1_5D(cEm10* em);
void Em10_R1_4C(cEm10* em);
void Em10_R1_4D(cEm10* em);
void Em10_R1_4E(cEm10* em);
void Em10_R1_4F(cEm10* em);
void Em10_R1_05(cEm10* em);
void Em10_R1_06(cEm10* em);
void Em10_R1_07(cEm10* em);
void Em10_R1_08(cEm10* em);
void Em10_R1_64(cEm10* em);
void Em10_R1_65(cEm10* em);
void Em10_R1_66(cEm10* em);
void Em10_R1_67(cEm10* em);
void Em10_R1_68(cEm10* em);
void Em10_R1_6B(cEm10* em);
void Em10_R1_69(cEm10* em);
void Em10_R1_6E(cEm10* em);
void Em10_R1_09(cEm10* em);
void Em10_R1_ck_0A(cEm10* em);
void Em10_R1_0A(cEm10* em);
void Em10_R1_ck_0B(cEm10* em);
void Em10_R1_0B(cEm10* em);
void Em10_R1_0C(cEm10* em);
void Em10_R1_0D(cEm10* em);
void Em10_R1_0E(cEm10* em);
void Em10_R1_0F(cEm10* em);
void Em10_R1_ck_10(cEm10* em);
void Em10_R1_10(cEm10* em);
void Em10_R1_ck_11(cEm10* em);
void Em10_R1_11(cEm10* em);
void Em10_R1_ck_12(cEm10* em);
void Em10_R1_12(cEm10* em);
void Em10_R1_ck_13(cEm10* em);
void Em10_R1_13(cEm10* em);
void Em10_R1_14(cEm10* em);
void Em10_R1_15(cEm10* em);
void Em10_R1_16(cEm10* em);
void Em10_R1_17(cEm10* em);
void Em10_R1_18(cEm10* em);
void Em10_R1_19(cEm10* em);
void Em10_R1_1A(cEm10* em);
void Em10_R1_1B(cEm10* em);
void Em10_R1_1C(cEm10* em);
void Em10_R1_1D(cEm10* em);
void Em10_R1_1E(cEm10* em);
void Em10_R1_1F(cEm10* em);
void Em10_R1_3B(cEm10* em);
void Em10_R1_3C(cEm10* em);
void Em10_R1_3D(cEm10* em);
void Em10_R1_3E(cEm10* em);
void Em10_R1_3F(cEm10* em);
void Em10_R1_40(cEm10* em);
void Em10_R1_41(cEm10* em);
void Em10_R1_42(cEm10* em);
void Em10_R1_43(cEm10* em);
void Em10_R1_44(cEm10* em);
void Em10_R1_45(cEm10* em);
void Em10_R1_46(cEm10* em);
void Em10_R1_47(cEm10* em);
void Em10_R1_48(cEm10* em);
void Em10_R1_49(cEm10* em);
void Em10_R1_20(cEm10* em);
void Em10_R1_21(cEm10* em);
void Em10_R1_22(cEm10* em);
void Em10_R1_23(cEm10* em);
void Em10_R1_24(cEm10* em);
void Em10_R1_25(cEm10* em);
void Em10_R1_50(cEm10* em);
void Em10_R1_6A(cEm10* em);
void Em10_R1_6C(cEm10* em);
void Em10_R1_60(cEm10* em);
void Em10_R1_26(cEm10* em);
void Em10_R1_27(cEm10* em);
void Em10_R1_28(cEm10* em);
void Em10_R1_29(cEm10* em);
void Em10_R1_2A(cEm10* em);
void Em10_R1_2B(cEm10* em);
void Em10_R1_ck_6D(cEm10* em);
void Em10_R1_6D(cEm10* em);
void Em10_R1_2C(cEm10* em);
void Em10_R1_ck_2D(cEm10* em);
void Em10_R1_2D(cEm10* em);
void Em10_R1_2E(cEm10* em);
void Em10_R1_ck_2F(cEm10* em);
void Em10_R1_2F(cEm10* em);
void Em10_R1_30(cEm10* em);
void Em10_R1_ck_31(cEm10* em);
void Em10_R1_31(cEm10* em);
void Em10_R1_32(cEm10* em);
void Em10_R1_ck_33(cEm10* em);
void Em10_R1_33(cEm10* em);
void Em10_R1_34(cEm10* em);
void Em10_R1_35(cEm10* em);
void Em10_R1_36(cEm10* em);
void Em10_R1_37(cEm10* em);
void Em10_R1_38(cEm10* em);
void Em10_R1_ck_39(cEm10* em);
void Em10_R1_39(cEm10* em);
void Em10_R1_3A(cEm10* em);
void Em10_R0_Damage(cEm10* em);
void Em10_R1_Dm_00(cEm10* em);
void Em10_R1_Dm_01(cEm10* em);
void Em10_R1_Dm_0D(cEm10* em);
void Em10_R1_Dm_0E(cEm10* em);
void Em10_R1_Dm_0F(cEm10* em);
void Em10_R1_Dm_11(cEm10* em);
void Em10_R1_Dm_10(cEm10* em);
void Em10_R1_Dm_14(cEm10* em);
void Em10_R1_Dm_15(cEm10* em);
void Em10_R1_Dm_12(cEm10* em);
void Em10_R1_Dm_13(cEm10* em);
void Em10_R1_Dm_02(cEm10* em);
void Em10_R1_Dm_03(cEm10* em);
void Em10_R1_Dm_04(cEm10* em);
void Em10_R1_Dm_05(cEm10* em);
void Em10_R1_Dm_06(cEm10* em);
void Em10_R1_Dm_07(cEm10* em);
void Em10_R1_Dm_08(cEm10* em);
void Em10_R1_Dm_09(cEm10* em);
void Em10_R1_Dm_0A(cEm10* em);
void Em10_R1_Dm_0B(cEm10* em);
void Em10_R1_Dm_0C(cEm10* em);
void Em10_R0_Die(cEm10* em);
void Em10_R1_Die_00(cEm10* em);
void Em10_R1_Die_03(cEm10* em);
void Em10_R1_Die_01(cEm10* em);
void Em10_R1_Die_02(cEm10* em);
void Em10_R1_Die_04(cEm10* em);
void Em10_R1_Die_05(cEm10* em);

/* The functions the states share. */
void Em10DamageCk(cEm10* em);
void Em10DmgSet_00(cEm10* em);
void Em10DmgSet_01(cEm10* em);
void Em10DmgSet_02(cEm10* em);
void Em10DmgSet_03(cEm10* em);
void Em10DmgSet_04(cEm10* em);
void Em10DmgSet_05(cEm10* em);
void Em10BloodSet(cEm10* em, u32 type);
void Em10BloodSet2(cEm10* em, u32 type);
void Em10HitEffSet(cEm10* em);
void Em10SetInit(cEm10* em);
void Em10PlCatch_00(cPlayer* pl);
void Em10PlCatch_01(cPlayer* pl);
void Em10PlCatch_02(cPlayer* pl);
void Em10PlCatch_03(cPlayer* pl);
void Em10SubCatch_00();
void Em10PlCatch_04(cPlayer* pl);
void Em10PlCatch_05(cPlayer* pl);
void Em10PlCatch_06(cPlayer* pl);
void Em10SubCarry();
void Em10SubCarryCamera(cEm10* em);
void Em10RouteCk(cEm10* em);
int Em10GetActiveNum(cEm10* em);
bool Em10ActiveCk(cEm10* em);
int Em10GetRndPoint(cEm10* em);
int Em10GetNextPoint(cEm10* em);
void Em10GetPointPos(cEm10* em, Vec* pos);
int Em10NextPointCk(cEm10* em, int no);
bool Em10PointMove(cEm10* em);
bool Em10AttackCk(cEm10* em, u32 mode);
bool Em10ReadyCk(cEm10* em);
bool Em10FireThrowCk(cEm10* em);
bool Em10CatchPLCk(cEm10* em);
bool Em10CatchSubCk(cEm10* em);
bool Em10RushHitCk(cEm10* em);
bool Em10EyeEffCk(cEm10* em);
bool Em10HeadBreak(cEm10* em, u32 type, u32 eff);
void Em10SetVoice(cEm10* em, u8 no);
void Em10CallVoice(cEm10* em, u8 no, u16 prio);
void Em10SetVoiceRnd(cEm10* em);
void Em10CallVoiceRnd(cEm10* em);
bool Em10ModelInit(cEm10* em);
void Em10WeaponInit(cEm10* em);
void Em10PartsInit(cEm10* em);
cEmWep* Em10CreateWeapon(cEm10* em, u8 type);
void Em10WeaponParent(cEm10* em);
void Em10Weapon2Init(cEm10* em);
void Em10WeaponSeSet(cEm10* em, cEmWep* wep, u8 type);
void Em10ShieldInit(cEm10* em);
void Em10SetHandModel(cEm10* em, u32 type);
void Em10SetFaceModel(cEm10* em, u32 type);
void Em10SetBodyModel(cEm10* em, u32 type);
void Em10DispSubModel(cEm10* em, u32 disp);
void Em10HeadModelInit(cEm10* em);
int Em10GetFenceType(cEm10* em);
bool Em10FenceCk(cEm10* em);
int Em10GetWindowType(cEm10* em);
bool Em10WindowCk(cEm10* em);
bool Em10DoorCk(cEm10* em, u32 mode);
bool Em10DoorAtkCk(cEm10* em);
bool Em10DoorHitCk(cEm10* em, u32 power);
bool Em10RackCk(cEm10* em);
bool Em10RackAtkCk(cEm10* em);
void Em10RackHitCk(cEm10* em, u32 power);
bool Em10LadderClimbCk(cEm10* em);
bool Em10LadderCk(cEm10* em);
bool Em10LadderResetCk(cEm10* em);
int Em10GetDropType(cEm10* em);
bool Em10DropCk(cEm10* em);
bool Em10JumpCk(cEm10* em);
bool Em10BullCk(cEm10* em);
void Em10HidePointCk(cEm10* em);
bool Em10ParasiteAtkCk(cEm10* em);
bool Em10BowgunAtkCk(cEm10* em);
bool Em10RocketAtkCk(cEm10* em);
bool Em10GatlingAtkCk(cEm10* em);
bool Em10ThrowAtkCk(cEm10* em);
bool Em10BombAtkCk(cEm10* em);
bool Em10WepAtkCk_00(cEm10* em);
bool Em10WepAtkCk_01(cEm10* em);
bool Em10WepAtkCk_02(cEm10* em);
bool Em10WepAtkCk_03(cEm10* em);
bool Em10ChainsawAtkCk(cEm10* em);
bool Em10ChainsawAtkCk2(cEm10* em);
bool Em10TorchAtkCk(cEm10* em);
bool Em10TurnCk(cEm10* em);
bool Em10FrontCk(cEm10* em);
bool Em10AimedCk(cEm10* em);
void Em10NeckMove(cEm10* em);
void Em10WaistMove(cEm10* em);
void Em10ScaleMove(cEm10* em);
bool Em10FindCk(cEm10* em, u32 mode);
bool Em10BattleCk(cEm10* em);
bool Em10OtherWalkCk(cEm10* em);
bool Em10TeleportCk(cEm10* em);
bool Em10OtherFindCk(cEm10* em);
bool Em10NearCk(cEm10* em);
void Em10FindCall(cEm10* em);
void Em10NextAct(cEm10* em);
bool Em10LostCk(cEm10* em);
bool Em10WaitCk(cEm10* em);
void Em10SlopeMove(cEm10* em);
void Em10CatchCamera(cEm10* em, u32 no0, float dist, u32 no1);
void Em10WaterCamera(cEm10* em);
void Em10HoldCamera(cEm10* em);
void Em10DieCamera(cEm10* em, u32 no0, u32 no1);
void Em10DieCamera2(cEm10* em, u32 no);
void Em10ParasiteInit(cEm10* em);
void Em10SetStandMotion(cEm10* em, u32 hokan);
void Em10SetWalkMotion(cEm10* em, u32 hokan);
void Em10SetRunMotion(cEm10* em);
bool Em10RunCk(cEm10* em);
bool Em10DashCk(cEm10* em);
bool Em10OtherDashCk(cEm10* em);
void Em10FuseMove(cEm10* em);
bool Em10AtkHitCk(cEm10* em, Vec* pos0, Vec* pos1, u32 type, u32 flag);
bool Em10GatlingShoot(cEm10* em);
void Em10BellHitCk(cEm10* em, Vec* pos0, Vec* pos1);
bool Em10PushPLCk(cEm10* em);
bool Em10RushPLCk(cEm10* em);
void Em10DownPLCk(cEm10* em);
void Em10PlDamage_00(cPlayer* pl);
void Em10PlDamage_01(cPlayer* pl);
void Em10SubDamage();
void Em10PlDamage_02(cPlayer* pl);
void Em10PlDamage_03(cPlayer* pl);
void Em10FindAct(cEm10* em);
void Em10ActBtnCk(cEm10* em);
void Em10ActKick(cEm* em);
void Em10ActSuplex(cEm* em);
void Em10PlKick(cPlayer* pl);
void Em10PlRoundKick(cPlayer* pl);
void Em10ActBtnCk2(cEm10* em);
void Em10ActKnife(cEm* em);
void Em10PlAct_00(cPlayer* pl);
void Em10PlAct_01(cPlayer* pl);
void Em10PlAct_02(cPlayer* pl);
void Em10PlActCamera(cPlayer* pl, u8 type);
void Em10PlAct_03(cPlayer* pl);
void Em10ActBtnCk3(cEm10* em);
void Em10ActShop(cEm* em);
void Em10PlDamageCamera(cPlayer* pl, u32 type);
void Em10DmgAreaSet(cEm10* em, float r);
bool Em10LadderDownCk(cEm10* em);
void Em10HandAngReset(cEm10* em);
bool Em10DownWallCk(cEm10* em, float ang, u32 attr);
bool Em10DownAngSet(cEm10* em);
void Em10FootSe(cEm10* em);
bool Em10OtherWaitCk(cEm10* em);
bool Em10LineCk(cEm10* em);
void Em10AimMotionSet(cEm10* em, void* mot0, void* mot1, void* mot2, void* mot3, u32 hokan, u32 flag, u16 frame);
bool Em10AimAngSet(cEm10* em);
bool Em10TurnSet(cEm10* em);
bool Em10BackCk(cEm10* em, u8 type);
void Em10ArrowDisp(cEm10* em);
void Em10BattleVoice(cEm10* em);
int Em10GetDamage(cEm10* em);
bool Em10RobotCk(cEm10* em);
bool Em10ParasiteEmCk(cEm10* em);
void Em10ParasiteEmFree(cEm10* em);
void Em10DamageVoice(cEm10* em, u8 no, u8 die_no);
bool Em10HeadBreakCk(cEm10* em);
void Em10DownEffSet(cEm10* em, u32 no);
void Em10RouteAngSet(cEm10* em);
void Em10JumpPointCk(cEm10* em);
bool Em10HidePointSet(cEm10* em);
bool Em10AreaOutCk(cEm10* em);
void Em10WaterEffSet(cEm10* em);
bool Em10ReturnCk(cEm10* em);
void Em10BreathMove(cEm10* em);
bool Em10DispCk(cEm10* em);
bool Em10ShotLineCk(cEm10* em);
bool Em10ThrowLineCk(cEm10* em);
void Em10AtkWaitSet(cEm10* em, u32 flag);
bool Em10BombAct(cEm10* em);
bool Em10ChainsawAct(cEm10* em);
bool Em10ChainsawWaitCk(cEm10* em);
void Em10PlHeadBreak();
void Em10BombThrow(cEm10* em);
cObj* Em10GetGondola(cEm10* em);
void Em10ChainInit(cEm10* em);
void Em10ChainInit2(cEm10* em);
void Em10ChainMove(cEm10* em);
bool Em10HeadShotCk(cEm10* em, u32 no);
void Em10ParasiteLost(cEm10* em, u32 type, u32 flag);
void Em10ParasiteFree(cEm10* em);
void Em10LandEffSet(cEm10* em);
float Em10GetDamageRate(cEm10* em);
void Em10SawMove(cEm10* em);
void Em10MercPointSet(cEm10* em);

typedef void (*Em10Func)(cEm10* em);

Em10Func Em10_set_func;

/* By r_no[0]. */
static Em10Func Em10_R0_tbl[] = {
    Em10_R0_Init, Em10_R0_Move, Em10_R0_Damage, Em10_R0_Die, (Em10Func)Em_R0_Scenario,
};

/* By r_no[1]: two functions for every state, a check and an action. Most need no check. */
static Em10Func Em10_R1_tbl[] = {
    /* 00 */ Em10_R1_ck_00, Em10_R1_00,
    /* 01 */ Em10_R1_ck_none, Em10_R1_01,
    /* 02 */ Em10_R1_ck_none, Em10_R1_02,
    /* 03 */ Em10_R1_ck_none, Em10_R1_03,
    /* 04 */ Em10_R1_ck_none, Em10_R1_04,
    /* 05 */ Em10_R1_ck_none, Em10_R1_05,
    /* 06 */ Em10_R1_ck_none, Em10_R1_06,
    /* 07 */ Em10_R1_ck_none, Em10_R1_07,
    /* 08 */ Em10_R1_ck_none, Em10_R1_08,
    /* 09 */ Em10_R1_ck_none, Em10_R1_09,
    /* 0A */ Em10_R1_ck_0A, Em10_R1_0A,
    /* 0B */ Em10_R1_ck_0B, Em10_R1_0B,
    /* 0C */ Em10_R1_ck_none, Em10_R1_0C,
    /* 0D */ Em10_R1_ck_none, Em10_R1_0D,
    /* 0E */ Em10_R1_ck_none, Em10_R1_0E,
    /* 0F */ Em10_R1_ck_none, Em10_R1_0F,
    /* 10 */ Em10_R1_ck_10, Em10_R1_10,
    /* 11 */ Em10_R1_ck_11, Em10_R1_11,
    /* 12 */ Em10_R1_ck_12, Em10_R1_12,
    /* 13 */ Em10_R1_ck_13, Em10_R1_13,
    /* 14 */ Em10_R1_ck_none, Em10_R1_14,
    /* 15 */ Em10_R1_ck_none, Em10_R1_15,
    /* 16 */ Em10_R1_ck_none, Em10_R1_16,
    /* 17 */ Em10_R1_ck_none, Em10_R1_17,
    /* 18 */ Em10_R1_ck_none, Em10_R1_18,
    /* 19 */ Em10_R1_ck_none, Em10_R1_19,
    /* 1A */ Em10_R1_ck_none, Em10_R1_1A,
    /* 1B */ Em10_R1_ck_none, Em10_R1_1B,
    /* 1C */ Em10_R1_ck_none, Em10_R1_1C,
    /* 1D */ Em10_R1_ck_none, Em10_R1_1D,
    /* 1E */ Em10_R1_ck_none, Em10_R1_1E,
    /* 1F */ Em10_R1_ck_none, Em10_R1_1F,
    /* 20 */ Em10_R1_ck_none, Em10_R1_20,
    /* 21 */ Em10_R1_ck_none, Em10_R1_21,
    /* 22 */ Em10_R1_ck_none, Em10_R1_22,
    /* 23 */ Em10_R1_ck_none, Em10_R1_23,
    /* 24 */ Em10_R1_ck_none, Em10_R1_24,
    /* 25 */ Em10_R1_ck_none, Em10_R1_25,
    /* 26 */ Em10_R1_ck_none, Em10_R1_26,
    /* 27 */ Em10_R1_ck_none, Em10_R1_27,
    /* 28 */ Em10_R1_ck_none, Em10_R1_28,
    /* 29 */ Em10_R1_ck_none, Em10_R1_29,
    /* 2A */ Em10_R1_ck_none, Em10_R1_2A,
    /* 2B */ Em10_R1_ck_none, Em10_R1_2B,
    /* 2C */ Em10_R1_ck_none, Em10_R1_2C,
    /* 2D */ Em10_R1_ck_2D, Em10_R1_2D,
    /* 2E */ Em10_R1_ck_none, Em10_R1_2E,
    /* 2F */ Em10_R1_ck_2F, Em10_R1_2F,
    /* 30 */ Em10_R1_ck_none, Em10_R1_30,
    /* 31 */ Em10_R1_ck_31, Em10_R1_31,
    /* 32 */ Em10_R1_ck_none, Em10_R1_32,
    /* 33 */ Em10_R1_ck_33, Em10_R1_33,
    /* 34 */ Em10_R1_ck_none, Em10_R1_34,
    /* 35 */ Em10_R1_ck_none, Em10_R1_35,
    /* 36 */ Em10_R1_ck_none, Em10_R1_36,
    /* 37 */ Em10_R1_ck_none, Em10_R1_37,
    /* 38 */ Em10_R1_ck_none, Em10_R1_38,
    /* 39 */ Em10_R1_ck_39, Em10_R1_39,
    /* 3A */ Em10_R1_ck_none, Em10_R1_3A,
    /* 3B */ Em10_R1_ck_none, Em10_R1_3B,
    /* 3C */ Em10_R1_ck_none, Em10_R1_3C,
    /* 3D */ Em10_R1_ck_none, Em10_R1_3D,
    /* 3E */ Em10_R1_ck_none, Em10_R1_3E,
    /* 3F */ Em10_R1_ck_none, Em10_R1_3F,
    /* 40 */ Em10_R1_ck_none, Em10_R1_40,
    /* 41 */ Em10_R1_ck_none, Em10_R1_41,
    /* 42 */ Em10_R1_ck_none, Em10_R1_42,
    /* 43 */ Em10_R1_ck_none, Em10_R1_43,
    /* 44 */ Em10_R1_ck_none, Em10_R1_44,
    /* 45 */ Em10_R1_ck_none, Em10_R1_45,
    /* 46 */ Em10_R1_ck_none, Em10_R1_46,
    /* 47 */ Em10_R1_ck_none, Em10_R1_47,
    /* 48 */ Em10_R1_ck_none, Em10_R1_48,
    /* 49 */ Em10_R1_ck_none, Em10_R1_49,
    /* 4A */ Em10_R1_ck_none, Em10_R1_4A,
    /* 4B */ Em10_R1_ck_none, Em10_R1_4B,
    /* 4C */ Em10_R1_ck_none, Em10_R1_4C,
    /* 4D */ Em10_R1_ck_none, Em10_R1_4D,
    /* 4E */ Em10_R1_ck_none, Em10_R1_4E,
    /* 4F */ Em10_R1_ck_none, Em10_R1_4F,
    /* 50 */ Em10_R1_ck_none, Em10_R1_50,
    /* 51 */ Em10_R1_ck_none, Em10_R1_51,
    /* 52 */ Em10_R1_ck_none, Em10_R1_52,
    /* 53 */ Em10_R1_ck_none, Em10_R1_53,
    /* 54 */ Em10_R1_ck_none, Em10_R1_54,
    /* 55 */ Em10_R1_ck_none, Em10_R1_55,
    /* 56 */ Em10_R1_ck_none, Em10_R1_56,
    /* 57 */ Em10_R1_ck_none, Em10_R1_57,
    /* 58 */ Em10_R1_ck_none, Em10_R1_58,
    /* 59 */ Em10_R1_ck_none, Em10_R1_59,
    /* 5A */ Em10_R1_ck_none, Em10_R1_5A,
    /* 5B */ Em10_R1_ck_none, Em10_R1_5B,
    /* 5C */ Em10_R1_ck_none, Em10_R1_5C,
    /* 5D */ Em10_R1_ck_none, Em10_R1_5D,
    /* 5E */ Em10_R1_ck_none, Em10_R1_5E,
    /* 5F */ Em10_R1_ck_none, Em10_R1_5F,
    /* 60 */ Em10_R1_ck_none, Em10_R1_60,
    /* 61 */ Em10_R1_ck_none, Em10_R1_61,
    /* 62 */ Em10_R1_ck_none, Em10_R1_62,
    /* 63 */ Em10_R1_ck_none, Em10_R1_63,
    /* 64 */ Em10_R1_ck_none, Em10_R1_64,
    /* 65 */ Em10_R1_ck_none, Em10_R1_65,
    /* 66 */ Em10_R1_ck_none, Em10_R1_66,
    /* 67 */ Em10_R1_ck_none, Em10_R1_67,
    /* 68 */ Em10_R1_ck_none, Em10_R1_68,
    /* 69 */ Em10_R1_ck_none, Em10_R1_69,
    /* 6A */ Em10_R1_ck_none, Em10_R1_6A,
    /* 6B */ Em10_R1_ck_none, Em10_R1_6B,
    /* 6C */ Em10_R1_ck_none, Em10_R1_6C,
    /* 6D */ Em10_R1_ck_6D, Em10_R1_6D,
    /* 6E */ Em10_R1_ck_none, Em10_R1_6E,
};

/* By r_no[1] when it is hit. */
static Em10Func Em10_R1_Dm_tbl[] = {
    Em10_R1_Dm_00, Em10_R1_Dm_01, Em10_R1_Dm_02, Em10_R1_Dm_03,
    Em10_R1_Dm_04, Em10_R1_Dm_05, Em10_R1_Dm_06, Em10_R1_Dm_07,
    Em10_R1_Dm_08, Em10_R1_Dm_09, Em10_R1_Dm_0A, Em10_R1_Dm_0B,
    Em10_R1_Dm_0C, Em10_R1_Dm_0D, Em10_R1_Dm_0E, Em10_R1_Dm_0F,
    Em10_R1_Dm_10, Em10_R1_Dm_11, Em10_R1_Dm_12, Em10_R1_Dm_13,
    Em10_R1_Dm_14, Em10_R1_Dm_15,
};

/* By r_no[1] when it dies. */
static Em10Func Em10_R1_Die_tbl[] = {
    Em10_R1_Die_00, Em10_R1_Die_01, Em10_R1_Die_02, Em10_R1_Die_03,
    Em10_R1_Die_04, Em10_R1_Die_05,
};

/* By the weapon that hits it. */
static Em10Func Em10_DmgSet_tbl[] = {
    Em10DmgSet_00, Em10DmgSet_01, Em10DmgSet_01, Em10DmgSet_01,
    Em10DmgSet_01, Em10DmgSet_03, Em10DmgSet_03, Em10DmgSet_02,
    Em10DmgSet_02, Em10DmgSet_01, Em10DmgSet_01, Em10DmgSet_01,
    Em10DmgSet_01, Em10DmgSet_03, Em10DmgSet_01, Em10DmgSet_03,
    Em10DmgSet_01, Em10DmgSet_01, Em10DmgSet_03, Em10DmgSet_03,
    Em10DmgSet_00, Em10DmgSet_01, Em10DmgSet_01, Em10DmgSet_04,
    Em10DmgSet_01, Em10DmgSet_01, Em10DmgSet_01, Em10DmgSet_01,
    Em10DmgSet_03, Em10DmgSet_01, Em10DmgSet_01, Em10DmgSet_01,
    Em10DmgSet_01, Em10DmgSet_02, Em10DmgSet_00, Em10DmgSet_00,
    Em10DmgSet_00, Em10DmgSet_00, Em10DmgSet_01, Em10DmgSet_01,
    Em10DmgSet_01, Em10DmgSet_03, Em10DmgSet_04, Em10DmgSet_01,
    Em10DmgSet_03, Em10DmgSet_03, Em10DmgSet_05, Em10DmgSet_05,
    Em10DmgSet_03,
};

cEm10::~cEm10()
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    if (wk->wep) {
        if (wk->wep->isAlive()) {
            EmMgr.destroy(wk->wep);
        }
        wk->wep = NULL;
        wk->wep_type = 0;
    }
    if (wk->wep2) {
        if (wk->wep2->isAlive()) {
            EmMgr.destroy(wk->wep2);
        }
        wk->wep2 = NULL;
        wk->wep2_type = 0;
    }
    if (wk->field_0x24c) {
        if (wk->field_0x24c->isAlive()) {
            ObjMgr.destroy(wk->field_0x24c);
        }
        wk->field_0x24c = NULL;
    }
    if (wk->field_0x250) {
        if (wk->field_0x250->isAlive()) {
            ObjMgr.destroy(wk->field_0x250);
        }
        wk->field_0x250 = NULL;
    }
    if (wk->shield) {
        if (wk->shield->isAlive()) {
            EmMgr.destroy(wk->shield);
        }
        wk->shield = NULL;
    }
    if (wk->field_0x254 && wk->field_0x1d0) {
        MotionSetCore(wk->field_0x254, &wk->field_0x254->motion, (void*)wk->field_0x1d0, NULL, 0, 0, 0);
        wk->field_0x254->atari_info.init(0.0f, 150.0f, -300.0f, 300.0f, 300.0f, 300.0f, 150.0f, 1, 0x2000, 10);
        wk->field_0x254->atari_info.flag &= ~0x100;
        wk->field_0x254->atari_info.flag |= 0x200;
        wk->field_0x254->atari_info.flag |= 0x8;
        wk->field_0x254 = NULL;
    }
    if (wk->wep_type == 4) {
        SndStop(wk->field_0x38c, 0);
    }
    SndStop(wk->field_0x398, 0);
    if (wk->chain) {
        if (wk->chain->isAlive()) {
            ObjMgr.destroy(wk->chain);
        }
        wk->chain = NULL;
    }
    if (wk->chain2) {
        if (wk->chain2->isAlive()) {
            ObjMgr.destroy(wk->chain2);
        }
        wk->chain2 = NULL;
    }
    if (wk->parasite) {
        if (wk->parasite->isAlive()) {
            ObjMgr.destroy(wk->parasite);
        }
        wk->parasite = NULL;
    }
    if (wk->parasite_em) {
        if (wk->parasite_em->isAlive()) {
            wk->parasite_em->setHide();
        }
        wk->parasite_em = NULL;
    }
    for (u32 i = 0; i < 5; i++) {
        if (wk->parasite_parts[i]) {
            if (wk->parasite_parts[i]->isAlive()) {
                ObjMgr.destroy(wk->parasite_parts[i]);
            }
            wk->parasite_parts[i] = NULL;
        }
    }
}

void cEm10::setNoSuspend(int flag)
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    cModel::setNoSuspend(flag);
    if (wk->wep) {
        if (wk->wep->isAlive()) {
            wk->wep->setNoSuspend(flag);
        } else {
            wk->wep = NULL;
        }
    }
    if (wk->wep2) {
        if (wk->wep2->isAlive()) {
            wk->wep2->setNoSuspend(flag);
        } else {
            wk->wep2 = NULL;
        }
    }
    if (wk->field_0x24c) {
        if (wk->field_0x24c->isAlive()) {
            wk->field_0x24c->setNoSuspend(flag);
        } else {
            wk->field_0x24c = NULL;
        }
    }
    if (wk->field_0x250) {
        if (wk->field_0x250->isAlive()) {
            wk->field_0x250->setNoSuspend(flag);
        } else {
            wk->field_0x250 = NULL;
        }
    }
    if (wk->field_0x254) {
        if (wk->field_0x254->isAlive()) {
            wk->field_0x254->setNoSuspend(flag);
        } else {
            wk->field_0x254 = NULL;
        }
    }
    if (wk->shield) {
        if (wk->shield->isAlive()) {
            wk->shield->setNoSuspend(flag);
        } else {
            wk->shield = NULL;
        }
    }
    if (wk->chain) {
        if (wk->chain->isAlive()) {
            wk->chain->setNoSuspend(flag);
        } else {
            wk->chain = NULL;
        }
    }
    if (wk->chain2) {
        if (wk->chain2->isAlive()) {
            wk->chain2->setNoSuspend(flag);
        } else {
            wk->chain2 = NULL;
        }
    }
    if (wk->parasite_em) {
        if (wk->parasite_em->isAlive()) {
            wk->parasite_em->setNoSuspend(flag);
        } else {
            wk->parasite_em = NULL;
        }
    }
    if (wk->parasite) {
        if (wk->parasite->isAlive()) {
            wk->parasite->setNoSuspend(flag);
        } else {
            wk->parasite = NULL;
        }
    }
    for (u32 i = 0; i < 5; i++) {
        if (wk->parasite_parts[i]) {
            if (wk->parasite_parts[i]->isAlive()) {
                wk->parasite_parts[i]->setNoSuspend(flag);
            } else {
                wk->parasite_parts[i] = NULL;
            }
        }
    }
}

INCLUDE_ASM(Em10DamageCk__FP5cEm10); HAS_SWITCH(Em10DamageCk__FP5cEm10)

void Em10DmgSet_00(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    YARARE_INFO* yarare = em->dmg_info.yarare;

    em->dmg_info.set(0, 8);
    if ((yarare->field_0x2e == 5 || yarare->field_0x2e == 0x25) && wk->parasite) {
        SndCall(8, 0x83, &em->pos, em->id, 0, em);
    } else {
        SndCall(8, 0xC, &em->pos, em->id, 0, em);
    }
    if (em->dmg_info.kind == 0x25) {
        em->r_no[0] = 2;
        em->r_no[1] = 0x12;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em10HitEffSet(em);
    if (wk->field_0x3c6 != 0) {
        wk->field_0x390 = 0x78;
        em->r_no[0] = 2;
        em->r_no[1] = 0xB;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x4000) {
        em->r_no[0] = 2;
        em->r_no[1] = 0xC;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x20000) {
        if (em->hp > 0 && em->field_0x11d == 0x16) {
            return;
        }
        em->r_no[0] = 2;
        em->r_no[1] = 5;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x10000) {
        if (em->hp > 0 && em->field_0x11d == 0x16) {
            return;
        }
        em->r_no[0] = 2;
        em->r_no[1] = 6;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x10000000) {
        if (em->hp > 0 && em->field_0x11d == 0x16) {
            return;
        }
        if (em->hp <= 0) {
            em->r_no[0] = 2;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    if (wk->flag & 0x100000) {
        em->r_no[0] = 2;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x40000000) {
        if (pG->field_0x7eea == 5) {
            em->r_no[0] = 2;
            em->r_no[1] = 0x13;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        em->r_no[0] = 2;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        return;
    }
    if (em->hp <= 0) {
        Em10HeadBreak(em, 0, 0);
        if (wk->flag & 0x40) {
            if (yarare->field_0x2e == 0x13 || yarare->field_0x2e == 0x17 || yarare->field_0x2e == 0x14 || yarare->field_0x2e == 0x18) {
                em->r_no[0] = 2;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
        }
        em->r_no[0] = 2;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        return;
    }
    if (wk->flag & 8) {
        wk->field_0x3be = 0;
        return;
    }
    if (wk->flag & 0x10) {
        wk->field_0x3be = 0;
        em->r_no[0] = 2;
        em->r_no[1] = 0xA;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (em->dmg_info.kind == 0x24) {
        em->r_no[0] = 2;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (pG->field_0x7eea == 5) {
        em->r_no[0] = 2;
        em->r_no[1] = 0x13;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    em->r_no[0] = 2;
    em->r_no[1] = 4;
    em->r_no[2] = 0;
    em->r_no[3] = 1;
}

INCLUDE_ASM(Em10DmgSet_01__FP5cEm10);

INCLUDE_ASM(Em10DmgSet_02__FP5cEm10);

INCLUDE_ASM(Em10DmgSet_03__FP5cEm10);

void Em10DmgSet_04(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    YARARE_INFO* yarare;

    em->dmg_info.time = 1;
    yarare = em->dmg_info.yarare;
    if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
        return;
    }
    if (em->field_0x4bd == 0x19) {
        return;
    }
    if (wk->gatling) {
        return;
    }
    if (wk->shield) {
        return;
    }
    if (wk->parasite || wk->parasite_em) {
        em->hp = 0;
        EmSetDie(em);
        EmReserveDropItem(em);
        Em10MercPointSet(em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x56, 0, 0, em, NULL);
        Em10ParasiteLost(em, 0, 0);
        if (wk->flag & 0x10) {
            em->r_no[0] = 3;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (Em10DownAngSet(em)) {
            return;
        }
        if (wk->field_0x3c6 != 0) {
            wk->field_0x390 = 0x78;
            em->r_no[0] = 2;
            em->r_no[1] = 0xB;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->flag & 0x4000) {
            em->r_no[0] = 2;
            em->r_no[1] = 0xC;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->flag & 0x20000) {
            em->r_no[0] = 2;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->flag & 0x10000) {
            em->r_no[0] = 2;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->flag & 0x10000000) {
            em->r_no[0] = 2;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->flag & 0x100000) {
            em->r_no[0] = 2;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        em->r_no[0] = 3;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->field_0x3c6 != 0) {
        wk->field_0x390 = 0x78;
        em->r_no[0] = 2;
        em->r_no[1] = 0xB;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x4000) {
        em->r_no[0] = 2;
        em->r_no[1] = 0xC;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x20000) {
        em->r_no[0] = 2;
        em->r_no[1] = 5;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x10000) {
        em->r_no[0] = 2;
        em->r_no[1] = 6;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x10000000) {
        if (em->hp <= 0) {
            em->r_no[0] = 2;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    if (wk->flag & 0x100000) {
        em->r_no[0] = 2;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (em->hp <= 0) {
        EmSetDie(em);
        EmReserveDropItem(em);
        Em10MercPointSet(em);
        if (wk->flag & 0x10) {
            em->r_no[0] = 3;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (Em10DownAngSet(em)) {
            return;
        }
        em->r_no[0] = 3;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 8) {
        wk->field_0x3be = 0;
        return;
    }
    if (wk->flag & 0x10) {
        em->r_no[0] = 2;
        em->r_no[1] = 0xA;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (Em10DownAngSet(em)) {
        return;
    }
    em->r_no[0] = 2;
    em->r_no[1] = 0xD;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return;
}

void Em10DmgSet_05(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    YARARE_INFO* yarare;

    em->dmg_info.time = 1;
    yarare = em->dmg_info.yarare;
    if (wk->parasite || wk->parasite_em) {
        em->hp = 0;
        EmSetDie(em);
        EmReserveDropItem(em);
        Em10MercPointSet(em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x56, 0, 0, em, NULL);
        Em10ParasiteLost(em, 0, 0);
        if (wk->flag & 0x10) {
            em->r_no[0] = 3;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (Em10DownAngSet(em)) {
            return;
        }
        if (wk->field_0x3c6 != 0) {
            wk->field_0x390 = 0x78;
            em->r_no[0] = 2;
            em->r_no[1] = 0xB;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->flag & 0x4000) {
            em->r_no[0] = 2;
            em->r_no[1] = 0xC;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->flag & 0x20000) {
            em->r_no[0] = 2;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->flag & 0x10000) {
            em->r_no[0] = 2;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->flag & 0x10000000) {
            em->r_no[0] = 2;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->flag & 0x100000) {
            em->r_no[0] = 2;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        em->r_no[0] = 3;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->field_0x3c6 != 0) {
        wk->field_0x390 = 0x78;
        em->r_no[0] = 2;
        em->r_no[1] = 0xB;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x4000) {
        em->r_no[0] = 2;
        em->r_no[1] = 0xC;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x20000) {
        em->r_no[0] = 2;
        em->r_no[1] = 5;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x10000) {
        em->r_no[0] = 2;
        em->r_no[1] = 6;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x10000000) {
        if (em->hp <= 0) {
            em->r_no[0] = 2;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    if (wk->flag & 0x100000) {
        em->r_no[0] = 2;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (em->hp <= 0) {
        EmSetDie(em);
        EmReserveDropItem(em);
        Em10MercPointSet(em);
        if (wk->flag & 0x10) {
            em->r_no[0] = 3;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (Em10DownAngSet(em)) {
            return;
        }
        em->r_no[0] = 3;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        Em10BloodSet(em, 0);
        if (Em10DownAngSet(em)) {
            return;
        }
        em->r_no[0] = 2;
        em->r_no[1] = 9;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 8) {
        wk->field_0x3be = 0;
        return;
    }
    if (wk->flag & 0x10) {
        em->r_no[0] = 2;
        em->r_no[1] = 0xA;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (Em10DownAngSet(em)) {
        return;
    }
    Em10BloodSet(em, 0);
    cPlayer* pl = pPL;
    if (pl->field_0x990 == 1) {
        em->r_no[0] = 2;
        em->r_no[1] = 9;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    } else {
        em->r_no[0] = 2;
        em->r_no[1] = 0xD;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
    return;
}

INCLUDE_ASM(Em10BloodSet__FP5cEm10Ui);

INCLUDE_ASM(Em10BloodSet2__FP5cEm10Ui);

/* Sparks where a hit does no damage. */
void Em10HitEffSet(cEm10* em)
{
    cParts* parts = em->getPartsPtr(4);
    Vec ang;

    ang.x = 0.0f;
    ang.y = GetXZAngle(&em->dmg_info.pos, &em->pos);
    ang.z = 0.0f;
    if (ChkWaterEffectEnable(em->pos)) {
        EstSet(NULL, 0xFFFFFFFF, &parts->world, &ang, 0x10, 0x38, 0, 0, NULL, NULL);
    } else {
        EstSet(NULL, 0xFFFFFFFF, &parts->world, &ang, 0x10, 0x25, 0, 0, NULL, NULL);
    }
}

INCLUDE_ASM(move__5cEm10);

INCLUDE_ASM(Em10SetInit__FP5cEm10);

INCLUDE_ASM(Em10_R0_Init__FP5cEm10);

void Em10_R0_Move(cEm10* em)
{
    Em10_R1_tbl[em->r_no[1] * 2](em);
    Em10_R1_tbl[em->r_no[1] * 2 + 1](em);
}

void Em10_R1_ck_none(cEm10* em)
{
}

void Em10_R1_ck_00(cEm10* em)
{
}

void Em10_R1_00(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0xA);
        if ((wk->parasite) || (wk->parasite_em)) {
            em->setWeaponFall();
            if (wk->shield) {
                wk->shield->setFall(NULL, 20.0f);
                wk->shield = NULL;
            }
        }
        em->r_no[2]++;
    case 1:
        if (em->field_0x4ac & 8) {
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 3.1415927f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        int end = MotionMove(em, NULL);
        if (Em10LostCk(em) != 0) {
            break;
        }
        if (em->field_0x11d == 6) {
            em->setFindPL();
            wk->flag |= 0x40000;
            break;
        }
        if (pG->pl_life <= 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1B;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (pSUB && pG->sub_life <= 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1B;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (Em10FindCk(em, 0)) {
            break;
        }
        if (em->field_0x4ac & 1) {
            em->setFindPL();
        }
        if (wk->flag & 0x100) {
            Em10FindCall(em);
            Em10NextAct(em);
            break;
        }
        if (0) {
            if (Em10TeleportCk(em)) {
                break;
            }
        }
        break;
    }
    Em10SetHandModel(em, 0);
    Em10ActBtnCk3(em);
}

INCLUDE_ASM(Em10_R1_01__FP5cEm10);

void Em10_R1_02(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        Em10SetWalkMotion(em, 0);
        MotionMove(em, NULL);
        em->be_flag &= ~0x2;
        em->field_0x188 = 0.0f;
        em->dmg_info.time = 0x80;
        wk->flag |= 0x400000;
        em->atari_info.flag &= ~0x300;
        wk->field_0x3eb = 1;
        em->r_no[2]++;
    case 1:
        if (!(em->field_0x4ac & 1)) {
            break;
        }
        wk->flag |= 4;
        Em10RouteCk(em);
        em->r_no[2]++;
    case 2:
        Em10SetWalkMotion(em, 0);
        MotionMove(em, NULL);
        em->be_flag |= 2;
        em->atari_info.flag |= 0x300;
        MotionMove(em, NULL);
        em->field_0x188 = 1.0f;
        wk->field_0x3eb = 0;
        em->setFindPL();
        em->setStatus(EM_STATUS_5);
        em->dmg_info.time = 0;
        em->field_0x4bd = 0;
        wk->flag &= ~0x400000;
        if (wk->wep_type == 7) {
            wk->wep->setEffAlways(0x10, 0x14);
            wk->wep->setEffFall(0x10, 0x1C);
        }
        if ((wk->wep_type == 8) && (wk->wep)) {
            EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1F, 0, wk->field_0x3d9, wk->wep, NULL);
        }
        if ((pG->stage == 1) && (pG->room == 0)) {
            wk->field_0x388 = 0x96;
        }
        Em10NextAct(em);
        break;
    }
    Em10SetHandModel(em, 0);
}

void Em10_R1_03(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float floor;

    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0);
        MotionMove(em, NULL);
        em->be_flag &= ~0x2;
        em->field_0x188 = 0.0f;
        em->dmg_info.time = 0x80;
        wk->flag |= 0x400000;
        em->atari_info.flag &= ~0x300;
        wk->field_0x3eb = 1;
        em->r_no[2]++;
    case 1:
        if (!(em->field_0x4ac & 1)) {
            break;
        }
        em->r_no[2]++;
    case 2:
        em->be_flag |= 2;
        em->atari_info.flag |= 0x300;
        MotionMove(em, NULL);
        em->field_0x188 = 1.0f;
        wk->field_0x3eb = 0;
        em->setFindPL();
        em->setStatus(EM_STATUS_5);
        em->dmg_info.time = 0;
        em->field_0x4bd = 0;
        wk->flag &= ~0x400000;
        if (wk->wep_type == 7) {
            wk->wep->setEffAlways(0x10, 0x14);
            wk->wep->setEffFall(0x10, 0x1C);
        }
        if ((wk->wep_type == 8) && (wk->wep)) {
            EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1F, 0, wk->field_0x3d9, wk->wep, NULL);
        }
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        wk->field_0x20 = em->pos;
        wk->field_0x20.y = floor;
        if (pG->room_no == 0x227) {
            wk->field_0x3ed = 1;
        }
        wk->field_0xa0 = em->pos;
        em->r_no[0] = 1;
        em->r_no[1] = 0x43;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
    Em10SetHandModel(em, 0);
}

void Em10_R1_04(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec v;
    float floor;

    switch (em->r_no[2]) {
    case 0:
        Em10SetWalkMotion(em, 0);
        MotionMove(em, NULL);
        em->be_flag &= ~0x2;
        em->field_0x188 = 0.0f;
        em->dmg_info.time = 0x80;
        wk->flag |= 0x400000;
        em->atari_info.flag &= ~0x300;
        wk->field_0x3eb = 1;
        em->r_no[2]++;
    case 1:
        if (!(em->field_0x4ac & 1)) {
            break;
        }
        em->r_no[2]++;
    case 2:
        em->be_flag |= 2;
        em->atari_info.flag |= 0x300;
        MotionMove(em, NULL);
        em->field_0x188 = 1.0f;
        wk->field_0x3eb = 0;
        em->setFindPL();
        em->setStatus(EM_STATUS_5);
        em->dmg_info.time = 0;
        em->field_0x4bd = 0;
        wk->flag &= ~0x400000;
        if (wk->wep_type == 7) {
            wk->wep->setEffAlways(0x10, 0x14);
            wk->wep->setEffFall(0x10, 0x1C);
        }
        if ((wk->wep_type == 8) && (wk->wep)) {
            EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1F, 0, wk->field_0x3d9, wk->wep, NULL);
        }
        em->r_no[3] = 0;
        Em10SetRunMotion(em);
        wk->field_0x3e1 = 0;
        RouteCkToPos(em, &pPL->pos, &wk->field_0x50, 0, NULL);
        wk->field_0x2a4 = Muku(&em->pos, &wk->field_0x50, em->ang.y, 3.1415927f);
        wk->pl_ang = ABSF(wk->field_0x2a4);
        wk->field_0x70 = wk->field_0x50;
        wk->field_0x2b8 = wk->field_0x2a4;
        wk->field_0x2bc = wk->pl_ang;
        wk->field_0x2c0 = em->pl_dist;
        em->r_no[2]++;
    case 3:
        em->dmg_info.time = 0xA;
        wk->flag |= 0x1000;
        em->ang.y += Muku(&em->pos, &wk->field_0x70, em->ang.y, 0.15707964f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 200.0f;
        PSMTXMultVec(em->field_0x10, &v, &v);
        floor = SatMgr.getFloor(&v, NULL, 600.0f, 100000.0f, 0);
        if (floor < (em->pos.y - 350.0f)) {
            wk->field_0x20 = em->pos;
            wk->field_0x20.y = floor;
            em->dmg_info.time = 0xA;
            wk->field_0xa0 = em->pos;
            em->r_no[0] = 1;
            em->r_no[1] = 0x43;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
    }
    Em10SetHandModel(em, 0);
}

void Em10_R1_4A(cEm10* em)
{
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->field_0x4ac & 1) {
            em->r_no[2]++;
            break;
        }
        break;
    case 2:
        if (MotionMove(em, NULL) != 0) {
            em->r_no[2]++;
            break;
        }
        if ((em->motion.field_0xd4 > 200.7f) && (em->motion.field_0xd4 < 201.3f)) {
            em->field_0x4ac |= 0x100000;
            Em10HeadBreak(em, 2, 0);
        }
        break;
    case 3:
        Em10SetWalkMotion(em, 7);
        em->r_no[2]++;
    case 4:
        MotionMove(em, NULL);
        break;
    }
    Em10SetHandModel(em, 0);
}

void Em10_R1_4B(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        wk->flag |= 0x80;
        wk->field_0x3e3 = 1;
        Ctrl12CntAdd(wk->ctrl12, CTRL12_ID_CNT_4, -1);
        Ctrl12CntAdd(wk->ctrl12, CTRL12_ID_CNT_4, 1);
        Em10ParasiteInit(em);
        Em10SetFaceModel(em, 1);
        EffectEspDelete(0, wk->field_0x3d7, em, NULL);
        EffectEspgenDelete(0, wk->field_0x3d7, em);
        EffectEfmDelete(0, wk->field_0x3d7, em);
        if (wk->field_0x274) {
            wk->field_0x274->be_flag &= ~0x8;
        }
        if (wk->field_0x278) {
            wk->field_0x278->be_flag &= ~0x8;
        }
        if (wk->field_0x27c) {
            wk->field_0x27c->be_flag &= ~0x8;
        }
        if (wk->field_0x280) {
            wk->field_0x280->be_flag &= ~0x8;
        }
        if (wk->field_0x288) {
            wk->field_0x288->be_flag &= ~0x8;
        }
        if (wk->field_0x28c) {
            wk->field_0x28c->be_flag &= ~0x8;
        }
        if (wk->field_0x290) {
            wk->field_0x290->be_flag &= ~0x8;
        }
        em->field_0x4ac |= 0x100000;
        em->setFindPL();
        Em10NextAct(em);
        break;
    }
    Em10SetHandModel(em, 0);
}

INCLUDE_ASM(Em10_R1_51__FP5cEm10);

INCLUDE_ASM(Em10_R1_52__FP5cEm10);

INCLUDE_ASM(Em10_R1_53__FP5cEm10);

INCLUDE_ASM(Em10_R1_54__FP5cEm10);

INCLUDE_ASM(Em10_R1_55__FP5cEm10);

INCLUDE_ASM(Em10_R1_61__FP5cEm10);

INCLUDE_ASM(Em10_R1_62__FP5cEm10);

INCLUDE_ASM(Em10_R1_63__FP5cEm10);

INCLUDE_ASM(Em10_R1_56__FP5cEm10);

INCLUDE_ASM(Em10_R1_57__FP5cEm10);

INCLUDE_ASM(Em10_R1_58__FP5cEm10);

INCLUDE_ASM(Em10_R1_59__FP5cEm10);

INCLUDE_ASM(Em10_R1_5A__FP5cEm10);

INCLUDE_ASM(Em10_R1_5B__FP5cEm10);

INCLUDE_ASM(Em10_R1_5C__FP5cEm10);

INCLUDE_ASM(Em10_R1_5F__FP5cEm10);

INCLUDE_ASM(Em10_R1_5E__FP5cEm10);

INCLUDE_ASM(Em10_R1_5D__FP5cEm10);

INCLUDE_ASM(Em10_R1_4C__FP5cEm10);

INCLUDE_ASM(Em10_R1_4D__FP5cEm10);

INCLUDE_ASM(Em10_R1_4E__FP5cEm10);

INCLUDE_ASM(Em10_R1_4F__FP5cEm10);

INCLUDE_ASM(Em10_R1_05__FP5cEm10);

INCLUDE_ASM(Em10_R1_06__FP5cEm10);

INCLUDE_ASM(Em10_R1_07__FP5cEm10);

INCLUDE_ASM(Em10_R1_08__FP5cEm10);

INCLUDE_ASM(Em10_R1_64__FP5cEm10);

INCLUDE_ASM(Em10_R1_65__FP5cEm10);

INCLUDE_ASM(Em10_R1_66__FP5cEm10);

INCLUDE_ASM(Em10_R1_67__FP5cEm10);

INCLUDE_ASM(Em10_R1_68__FP5cEm10);

INCLUDE_ASM(Em10_R1_6B__FP5cEm10);

INCLUDE_ASM(Em10_R1_69__FP5cEm10);

INCLUDE_ASM(Em10_R1_6E__FP5cEm10);

INCLUDE_ASM(Em10_R1_09__FP5cEm10);

INCLUDE_ASM(Em10_R1_ck_0A__FP5cEm10);

INCLUDE_ASM(Em10_R1_0A__FP5cEm10);

INCLUDE_ASM(Em10_R1_ck_0B__FP5cEm10);

INCLUDE_ASM(Em10_R1_0B__FP5cEm10);

INCLUDE_ASM(Em10_R1_0C__FP5cEm10);

INCLUDE_ASM(Em10_R1_0D__FP5cEm10);

INCLUDE_ASM(Em10_R1_0E__FP5cEm10);

INCLUDE_ASM(Em10_R1_0F__FP5cEm10);

INCLUDE_ASM(Em10_R1_ck_10__FP5cEm10);

INCLUDE_ASM(Em10_R1_10__FP5cEm10);

INCLUDE_ASM(Em10_R1_ck_11__FP5cEm10);

INCLUDE_ASM(Em10_R1_11__FP5cEm10);

INCLUDE_ASM(Em10_R1_ck_12__FP5cEm10);

INCLUDE_ASM(Em10_R1_12__FP5cEm10);

INCLUDE_ASM(Em10_R1_ck_13__FP5cEm10);

INCLUDE_ASM(Em10_R1_13__FP5cEm10);

INCLUDE_ASM(Em10_R1_14__FP5cEm10);

INCLUDE_ASM(Em10_R1_15__FP5cEm10);

INCLUDE_ASM(Em10_R1_16__FP5cEm10);

INCLUDE_ASM(Em10_R1_17__FP5cEm10);

INCLUDE_ASM(Em10_R1_18__FP5cEm10);

INCLUDE_ASM(Em10_R1_19__FP5cEm10);

INCLUDE_ASM(Em10_R1_1A__FP5cEm10);

INCLUDE_ASM(Em10_R1_1B__FP5cEm10);

INCLUDE_ASM(Em10_R1_1C__FP5cEm10);

INCLUDE_ASM(Em10_R1_1D__FP5cEm10);

INCLUDE_ASM(Em10_R1_1E__FP5cEm10);

INCLUDE_ASM(Em10_R1_1F__FP5cEm10);

INCLUDE_ASM(Em10_R1_3B__FP5cEm10);

INCLUDE_ASM(Em10_R1_3C__FP5cEm10);

INCLUDE_ASM(Em10_R1_3D__FP5cEm10);

INCLUDE_ASM(Em10_R1_3E__FP5cEm10);

INCLUDE_ASM(Em10_R1_3F__FP5cEm10);

INCLUDE_ASM(Em10_R1_40__FP5cEm10);

INCLUDE_ASM(Em10_R1_41__FP5cEm10);

INCLUDE_ASM(Em10_R1_42__FP5cEm10);

INCLUDE_ASM(Em10_R1_43__FP5cEm10);

INCLUDE_ASM(Em10_R1_44__FP5cEm10);

INCLUDE_ASM(Em10_R1_45__FP5cEm10);

INCLUDE_ASM(Em10_R1_46__FP5cEm10);

INCLUDE_ASM(Em10_R1_47__FP5cEm10);

INCLUDE_ASM(Em10_R1_48__FP5cEm10);

INCLUDE_ASM(Em10_R1_49__FP5cEm10);

INCLUDE_ASM(Em10_R1_20__FP5cEm10);

INCLUDE_ASM(Em10_R1_21__FP5cEm10);

INCLUDE_ASM(Em10_R1_22__FP5cEm10);

INCLUDE_ASM(Em10_R1_23__FP5cEm10);

INCLUDE_ASM(Em10_R1_24__FP5cEm10);

INCLUDE_ASM(Em10_R1_25__FP5cEm10);

INCLUDE_ASM(Em10_R1_50__FP5cEm10);

INCLUDE_ASM(Em10_R1_6A__FP5cEm10);

INCLUDE_ASM(Em10_R1_6C__FP5cEm10);

INCLUDE_ASM(Em10_R1_60__FP5cEm10);

INCLUDE_ASM(Em10_R1_26__FP5cEm10);

INCLUDE_ASM(Em10_R1_27__FP5cEm10);

INCLUDE_ASM(Em10_R1_28__FP5cEm10);

INCLUDE_ASM(Em10_R1_29__FP5cEm10);

INCLUDE_ASM(Em10_R1_2A__FP5cEm10);

INCLUDE_ASM(Em10_R1_2B__FP5cEm10);

INCLUDE_ASM(Em10_R1_ck_6D__FP5cEm10);

INCLUDE_ASM(Em10_R1_6D__FP5cEm10);

INCLUDE_ASM(Em10_R1_2C__FP5cEm10);

INCLUDE_ASM(Em10_R1_ck_2D__FP5cEm10);

INCLUDE_ASM(Em10_R1_2D__FP5cEm10);

INCLUDE_ASM(Em10_R1_2E__FP5cEm10);

INCLUDE_ASM(Em10PlCatch_00__FP7cPlayer);

INCLUDE_ASM(Em10_R1_ck_2F__FP5cEm10);

INCLUDE_ASM(Em10_R1_2F__FP5cEm10);

INCLUDE_ASM(Em10_R1_30__FP5cEm10);

INCLUDE_ASM(Em10PlCatch_01__FP7cPlayer);

INCLUDE_ASM(Em10_R1_ck_31__FP5cEm10);

INCLUDE_ASM(Em10_R1_31__FP5cEm10);

INCLUDE_ASM(Em10_R1_32__FP5cEm10);

INCLUDE_ASM(Em10PlCatch_02__FP7cPlayer);

INCLUDE_ASM(Em10_R1_ck_33__FP5cEm10);

INCLUDE_ASM(Em10_R1_33__FP5cEm10);

INCLUDE_ASM(Em10_R1_34__FP5cEm10);

INCLUDE_ASM(Em10PlCatch_03__FP7cPlayer);

INCLUDE_ASM(Em10_R1_35__FP5cEm10);

INCLUDE_ASM(Em10SubCatch_00__Fv);

INCLUDE_ASM(Em10_R1_36__FP5cEm10);

INCLUDE_ASM(Em10PlCatch_04__FP7cPlayer);

INCLUDE_ASM(Em10_R1_37__FP5cEm10);

INCLUDE_ASM(Em10PlCatch_05__FP7cPlayer);

INCLUDE_ASM(Em10_R1_38__FP5cEm10);

INCLUDE_ASM(Em10PlCatch_06__FP7cPlayer);

INCLUDE_ASM(Em10_R1_ck_39__FP5cEm10);

INCLUDE_ASM(Em10_R1_39__FP5cEm10);

INCLUDE_ASM(Em10_R1_3A__FP5cEm10);

INCLUDE_ASM(Em10SubCarry__Fv);

INCLUDE_ASM(Em10SubCarryCamera__FP5cEm10);

INCLUDE_ASM(Em10_R0_Damage__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_00__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_01__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_0D__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_0E__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_0F__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_11__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_10__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_14__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_15__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_12__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_13__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_02__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_03__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_04__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_05__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_06__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_07__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_08__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_09__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_0A__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_0B__FP5cEm10);

INCLUDE_ASM(Em10_R1_Dm_0C__FP5cEm10);

INCLUDE_ASM(Em10_R0_Die__FP5cEm10);

INCLUDE_ASM(Em10_R1_Die_00__FP5cEm10);

INCLUDE_ASM(Em10_R1_Die_03__FP5cEm10);

INCLUDE_ASM(Em10_R1_Die_01__FP5cEm10);

INCLUDE_ASM(Em10_R1_Die_02__FP5cEm10);

INCLUDE_ASM(Em10_R1_Die_04__FP5cEm10);

INCLUDE_ASM(Em10_R1_Die_05__FP5cEm10);

INCLUDE_ASM(Em10RouteCk__FP5cEm10);

INCLUDE_ASM(Em10GetActiveNum__FP5cEm10); RETURNS_LOCAL(Em10GetActiveNum__FP5cEm10)

INCLUDE_ASM(Em10ActiveCk__FP5cEm10);

INCLUDE_ASM(Em10GetRndPoint__FP5cEm10);

INCLUDE_ASM(Em10GetNextPoint__FP5cEm10);

INCLUDE_ASM(Em10GetPointPos__FP5cEm10P6tagVec);

INCLUDE_ASM(Em10NextPointCk__FP5cEm10i);

INCLUDE_ASM(Em10PointMove__FP5cEm10);

INCLUDE_ASM(Em10AttackCk__FP5cEm10Ui); HAS_SWITCH(Em10AttackCk__FP5cEm10Ui)

INCLUDE_ASM(Em10ReadyCk__FP5cEm10);

INCLUDE_ASM(Em10FireThrowCk__FP5cEm10);

INCLUDE_ASM(Em10CatchPLCk__FP5cEm10);

INCLUDE_ASM(Em10CatchSubCk__FP5cEm10);

INCLUDE_ASM(Em10RushHitCk__FP5cEm10);

INCLUDE_ASM(Em10EyeEffCk__FP5cEm10);

INCLUDE_ASM(Em10HeadBreak__FP5cEm10UiUi);

INCLUDE_ASM(Em10SetVoice__FP5cEm10Uc);

INCLUDE_ASM(Em10CallVoice__FP5cEm10UcUs);

INCLUDE_ASM(Em10SetVoiceRnd__FP5cEm10);

INCLUDE_ASM(Em10CallVoiceRnd__FP5cEm10);

INCLUDE_ASM(Em10ModelInit__FP5cEm10);

INCLUDE_ASM(Em10SetSeTbl__FP3cEmUi);

INCLUDE_ASM(Em10WeaponInit__FP5cEm10);

INCLUDE_ASM(Em10PartsInit__FP5cEm10);

INCLUDE_ASM(Em10CreateWeapon__FP5cEm10Uc); RETURNS_LOCAL(Em10CreateWeapon__FP5cEm10Uc)

INCLUDE_ASM(Em10WeaponParent__FP5cEm10); HAS_SWITCH(Em10WeaponParent__FP5cEm10)

INCLUDE_ASM(Em10Weapon2Init__FP5cEm10);

INCLUDE_ASM(Em10WeaponSeSet__FP5cEm10P6cEmWepUc);

INCLUDE_ASM(Em10ShieldInit__FP5cEm10);

INCLUDE_ASM(Em10SetHandModel__FP5cEm10Ui);

INCLUDE_ASM(setHand__5cEm10UiUi);

INCLUDE_ASM(Em10SetFaceModel__FP5cEm10Ui);

INCLUDE_ASM(Em10SetBodyModel__FP5cEm10Ui);

INCLUDE_ASM(Em10DispSubModel__FP5cEm10Ui);

INCLUDE_ASM(Em10HeadModelInit__FP5cEm10);

INCLUDE_ASM(Em10GetFenceType__FP5cEm10);

INCLUDE_ASM(Em10FenceCk__FP5cEm10);

INCLUDE_ASM(Em10GetWindowType__FP5cEm10);

INCLUDE_ASM(Em10WindowCk__FP5cEm10);

INCLUDE_ASM(Em10DoorCk__FP5cEm10Ui);

INCLUDE_ASM(Em10DoorAtkCk__FP5cEm10);

INCLUDE_ASM(Em10DoorHitCk__FP5cEm10Ui); RETURNS_LOCAL(Em10DoorHitCk__FP5cEm10Ui)

INCLUDE_ASM(Em10RackCk__FP5cEm10);

INCLUDE_ASM(Em10RackAtkCk__FP5cEm10);

INCLUDE_ASM(Em10RackHitCk__FP5cEm10Ui); HAS_SWITCH(Em10RackHitCk__FP5cEm10Ui)

INCLUDE_ASM(Em10LadderClimbCk__FP5cEm10);

INCLUDE_ASM(Em10LadderCk__FP5cEm10);

INCLUDE_ASM(Em10LadderResetCk__FP5cEm10);

INCLUDE_ASM(Em10GetDropType__FP5cEm10);

INCLUDE_ASM(Em10DropCk__FP5cEm10);

INCLUDE_ASM(Em10JumpCk__FP5cEm10);

INCLUDE_ASM(Em10BullCk__FP5cEm10);

INCLUDE_ASM(Em10HidePointCk__FP5cEm10);

INCLUDE_ASM(Em10ParasiteAtkCk__FP5cEm10);

INCLUDE_ASM(Em10BowgunAtkCk__FP5cEm10);

INCLUDE_ASM(Em10RocketAtkCk__FP5cEm10);

INCLUDE_ASM(Em10GatlingAtkCk__FP5cEm10);

INCLUDE_ASM(Em10ThrowAtkCk__FP5cEm10);

INCLUDE_ASM(Em10BombAtkCk__FP5cEm10);

INCLUDE_ASM(Em10WepAtkCk_00__FP5cEm10);

INCLUDE_ASM(Em10WepAtkCk_01__FP5cEm10);

INCLUDE_ASM(Em10WepAtkCk_02__FP5cEm10);

INCLUDE_ASM(Em10WepAtkCk_03__FP5cEm10);

INCLUDE_ASM(Em10ChainsawAtkCk__FP5cEm10);

INCLUDE_ASM(Em10ChainsawAtkCk2__FP5cEm10);

INCLUDE_ASM(Em10TorchAtkCk__FP5cEm10);

INCLUDE_ASM(Em10TurnCk__FP5cEm10);

INCLUDE_ASM(Em10FrontCk__FP5cEm10);

INCLUDE_ASM(Em10AimedCk__FP5cEm10);

INCLUDE_ASM(Em10NeckMove__FP5cEm10);

INCLUDE_ASM(Em10WaistMove__FP5cEm10);

INCLUDE_ASM(Em10ScaleMove__FP5cEm10);

INCLUDE_ASM(Em10FindCk__FP5cEm10Ui);

INCLUDE_ASM(Em10BattleCk__FP5cEm10);

INCLUDE_ASM(Em10OtherWalkCk__FP5cEm10);

INCLUDE_ASM(Em10TeleportCk__FP5cEm10);

INCLUDE_ASM(Em10OtherFindCk__FP5cEm10);

INCLUDE_ASM(Em10NearCk__FP5cEm10);

INCLUDE_ASM(Em10FindCall__FP5cEm10);

INCLUDE_ASM(Em10NextAct__FP5cEm10);

INCLUDE_ASM(Em10LostCk__FP5cEm10);

INCLUDE_ASM(Em10WaitCk__FP5cEm10);

INCLUDE_ASM(Em10SlopeMove__FP5cEm10);

INCLUDE_ASM(Em10CatchCamera__FP5cEm10UifUi);

INCLUDE_ASM(Em10WaterCamera__FP5cEm10);

INCLUDE_ASM(Em10HoldCamera__FP5cEm10);

INCLUDE_ASM(Em10DieCamera__FP5cEm10UiUi);

INCLUDE_ASM(Em10DieCamera2__FP5cEm10Ui);

INCLUDE_ASM(Em10ParasiteInit__FP5cEm10);

INCLUDE_ASM(Em10SetStandMotion__FP5cEm10Ui);

INCLUDE_ASM(Em10SetWalkMotion__FP5cEm10Ui);

INCLUDE_ASM(Em10SetRunMotion__FP5cEm10);

INCLUDE_ASM(Em10RunCk__FP5cEm10);

INCLUDE_ASM(Em10DashCk__FP5cEm10);

INCLUDE_ASM(Em10OtherDashCk__FP5cEm10);

INCLUDE_ASM(Em10FuseMove__FP5cEm10);

INCLUDE_ASM(Em10AtkHitCk__FP5cEm10P6tagVecT1UiUi);

INCLUDE_ASM(Em10GatlingShoot__FP5cEm10);

INCLUDE_ASM(Em10BellHitCk__FP5cEm10P6tagVecT1);

INCLUDE_ASM(Em10PushPLCk__FP5cEm10);

INCLUDE_ASM(Em10RushPLCk__FP5cEm10);

INCLUDE_ASM(Em10DownPLCk__FP5cEm10);

INCLUDE_ASM(Em10PlDamage_00__FP7cPlayer);

INCLUDE_ASM(Em10PlDamage_01__FP7cPlayer);

INCLUDE_ASM(Em10SubDamage__Fv);

INCLUDE_ASM(Em10PlDamage_02__FP7cPlayer);

INCLUDE_ASM(Em10PlDamage_03__FP7cPlayer);

INCLUDE_ASM(Em10FindAct__FP5cEm10);

INCLUDE_ASM(setWeaponFall__5cEm10);

INCLUDE_ASM(ckFindPL__5cEm10);

INCLUDE_ASM(setFindPL__5cEm10);

INCLUDE_ASM(clearFindPL__5cEm10);

INCLUDE_ASM(ckParasite__5cEm10);

INCLUDE_ASM(ckBombFire__5cEm10);

INCLUDE_ASM(ckShiled__5cEm10);

INCLUDE_ASM(ckBowgunFire__5cEm10);

INCLUDE_ASM(ckGoto__5cEm10);

INCLUDE_ASM(setGoto__5cEm10P6tagVecUi);

INCLUDE_ASM(setGotoSwitch__5cEm10P9cEmSwitchUiP6tagVec);

INCLUDE_ASM(setSwitch__5cEm10P9cEmSwitch);

INCLUDE_ASM(Em10ActBtnCk__FP5cEm10);

INCLUDE_ASM(Em10ActKick__FP3cEm);

INCLUDE_ASM(Em10ActSuplex__FP3cEm);

INCLUDE_ASM(Em10PlKick__FP7cPlayer);

INCLUDE_ASM(Em10PlRoundKick__FP7cPlayer);

INCLUDE_ASM(Em10ActBtnCk2__FP5cEm10);

INCLUDE_ASM(Em10ActKnife__FP3cEm);

INCLUDE_ASM(Em10PlAct_00__FP7cPlayer);

INCLUDE_ASM(Em10PlAct_01__FP7cPlayer);

INCLUDE_ASM(Em10PlAct_02__FP7cPlayer);

INCLUDE_ASM(Em10PlActCamera__FP7cPlayerUc);

INCLUDE_ASM(Em10PlAct_03__FP7cPlayer);

INCLUDE_ASM(Em10ActBtnCk3__FP5cEm10);

INCLUDE_ASM(Em10ActShop__FP3cEm);

INCLUDE_ASM(Em10PlDamageCamera__FP7cPlayerUi);

INCLUDE_ASM(Em10DmgAreaSet__FP5cEm10f);

INCLUDE_ASM(Em10LadderDownCk__FP5cEm10);

INCLUDE_ASM(Em10HandAngReset__FP5cEm10);

INCLUDE_ASM(Em10DownWallCk__FP5cEm10fUi);

INCLUDE_ASM(Em10DownAngSet__FP5cEm10);

INCLUDE_ASM(Em10FootSe__FP5cEm10);

INCLUDE_ASM(Em10OtherWaitCk__FP5cEm10);

INCLUDE_ASM(Em10LineCk__FP5cEm10);

INCLUDE_ASM(checkThrow__5cEm10);

INCLUDE_ASM(ckResetEnable__5cEm10);

INCLUDE_ASM(chgSet__5cEm10Uc);

INCLUDE_ASM(setReset__5cEm10);

INCLUDE_ASM(setEvtMotion__5cEm10UiUiUiUi);

INCLUDE_ASM(setGondolaMotion__5cEm10UiUiUiUi);

INCLUDE_ASM(setR11DMotion__5cEm10Ui);

INCLUDE_ASM(setDrill__5cEm10UiUiP4cObjUi);

INCLUDE_ASM(setGatling__5cEm10P11cObjGatlingUiUiUiUi);

INCLUDE_ASM(setGatlingMode__5cEm10Uc);

INCLUDE_ASM(setUFOCatch__5cEm10UiUi);

INCLUDE_ASM(setLost__5cEm10);

INCLUDE_ASM(Em10AimMotionSet__FP5cEm10PvN31UiUiUs);

INCLUDE_ASM(Em10AimAngSet__FP5cEm10);

INCLUDE_ASM(Em10TurnSet__FP5cEm10);

INCLUDE_ASM(Em10BackCk__FP5cEm10Uc);

INCLUDE_ASM(Em10ArrowDisp__FP5cEm10);

INCLUDE_ASM(Em10BattleVoice__FP5cEm10);

INCLUDE_ASM(Em10GetDamage__FP5cEm10); RETURNS_LOCAL(Em10GetDamage__FP5cEm10)

INCLUDE_ASM(Em10RobotCk__FP5cEm10);

INCLUDE_ASM(Em10ParasiteEmCk__FP5cEm10);

INCLUDE_ASM(Em10ParasiteEmFree__FP5cEm10);

INCLUDE_ASM(Em10DamageVoice__FP5cEm10UcUc); HAS_SWITCH(Em10DamageVoice__FP5cEm10UcUc)

INCLUDE_ASM(Em10HeadBreakCk__FP5cEm10); RETURNS_LOCAL(Em10HeadBreakCk__FP5cEm10)

INCLUDE_ASM(Em10DownEffSet__FP5cEm10Ui); HAS_SWITCH(Em10DownEffSet__FP5cEm10Ui)

INCLUDE_ASM(Em10RouteAngSet__FP5cEm10);

INCLUDE_ASM(Em10JumpPointCk__FP5cEm10);

INCLUDE_ASM(Em10HidePointSet__FP5cEm10);

INCLUDE_ASM(Em10AreaOutCk__FP5cEm10);

INCLUDE_ASM(Em10WaterEffSet__FP5cEm10);

INCLUDE_ASM(Em10ReturnCk__FP5cEm10);

INCLUDE_ASM(Em10BreathMove__FP5cEm10);

INCLUDE_ASM(Em10DispCk__FP5cEm10);

INCLUDE_ASM(Em10ShotLineCk__FP5cEm10);

INCLUDE_ASM(Em10ThrowLineCk__FP5cEm10);

INCLUDE_ASM(Em10AtkWaitSet__FP5cEm10Ui);

INCLUDE_ASM(Em10BombAct__FP5cEm10);

INCLUDE_ASM(Em10ChainsawAct__FP5cEm10);

INCLUDE_ASM(Em10ChainsawWaitCk__FP5cEm10);

INCLUDE_ASM(Em10PlHeadBreak__Fv);

INCLUDE_ASM(Em10BombThrow__FP5cEm10);

INCLUDE_ASM(Em10GetGondola__FP5cEm10);

INCLUDE_ASM(Em10ChainInit__FP5cEm10);

INCLUDE_ASM(Em10ChainInit2__FP5cEm10);

INCLUDE_ASM(Em10ChainMove__FP5cEm10);

INCLUDE_ASM(Em10HeadShotCk__FP5cEm10Ui);

INCLUDE_ASM(Em10ParasiteLost__FP5cEm10UiUi);

INCLUDE_ASM(Em10ParasiteFree__FP5cEm10);

INCLUDE_ASM(setWeapon__5cEm10UiUiUi);

INCLUDE_ASM(ckWeapon__5cEm10);

INCLUDE_ASM(ckTakeAway__5cEm10);

INCLUDE_ASM(ckR305BomberEnable__5cEm10);

INCLUDE_ASM(Em10LandEffSet__FP5cEm10);

INCLUDE_ASM(Em10GetDamageRate__FP5cEm10); RETURNS_LOCAL(Em10GetDamageRate__FP5cEm10)

INCLUDE_ASM(Em10SawMove__FP5cEm10);

INCLUDE_ASM(Em1fClothSet__FP3cEmP10CLOTH_INFO);

INCLUDE_ASM(Em1fClothMove__FP3cEmP10CLOTH_INFO);

INCLUDE_ASM(Em10MercPointSet__FP5cEm10); HAS_SWITCH(Em10MercPointSet__FP5cEm10)

#ifdef __OPTIMIZE__

INCLUDE_ASM(create__t8cManager1Z6cLightUi);

INCLUDE_ASM(create__t8cManager1Z6cLight);

INCLUDE_ASM(create__t8cManager1Z6cLightUiUi);

INCLUDE_ASM(func_0004B010);

INCLUDE_ASM(func_0004B100);

INCLUDE_ASM(func_0004B120);

#else

INCLUDE_ASM(fastAt__t8cManager1Z6cLightUi);

INCLUDE_ASM(getActiveWork__t8cManager1Z6cLight);

INCLUDE_ASM(addListFront__t8cManager1Z6cLightP6cLight);

INCLUDE_ASM(create__t8cManager1Z6cLightUi);

INCLUDE_ASM(create__t8cManager1Z6cLight);

INCLUDE_ASM(create__t8cManager1Z6cLightUiUi); RETURNS_LOCAL(create__t8cManager1Z6cLightUiUi)

INCLUDE_ASM(PSMTXIdentity);

INCLUDE_ASM(PSVECAdd);

INCLUDE_ASM(PSVECSubtract);

INCLUDE_ASM(PSVECScale);

INCLUDE_ASM(PSVECMag);

INCLUDE_ASM(isEffJpn__Fv);

INCLUDE_ASM(LogErr__Fe);

INCLUDE_ASM(getNext__5cUnit);

INCLUDE_ASM(setNext__5cUnitP5cUnit);

INCLUDE_ASM(isEmpty__5cUnit);

INCLUDE_ASM(TransMatrix__FPA3_fRC6tagVec);

INCLUDE_ASM(on__10cAtariInfo);

INCLUDE_ASM(off__10cAtariInfo);

INCLUDE_ASM(onSca__10cAtariInfo);

INCLUDE_ASM(offSca__10cAtariInfo);

INCLUDE_ASM(offOba__10cAtariInfo);

INCLUDE_ASM(SetLightIgnore__11cModelStatei);

INCLUDE_ASM(isDamage__8cDmgInfo);

INCLUDE_ASM(SYS_CK__F11SYSTEM_FLAG);

INCLUDE_ASM(STA_ON__F11STATUS_FLAG);

INCLUDE_ASM(STA_CK__F11STATUS_FLAG);

INCLUDE_ASM(SPF_OFF__F9STOP_FLAG);

INCLUDE_ASM(DPF_ON__F9DISP_FLAG);

INCLUDE_ASM(DBG_OFF__F10DEBUG_FLAG);

INCLUDE_ASM(DBG_CK__F10DEBUG_FLAG);

INCLUDE_ASM(SetExtraCamera__13CameraControlP6CAMERA);

INCLUDE_ASM(RMF_CK__FUi);

INCLUDE_ASM(getArrayNum__t8cManager1Z3cEm);

INCLUDE_ASM(fastAt__t8cManager1Z3cEmUi);

INCLUDE_ASM(getArrayNum__t8cManager1Z4cObj);

INCLUDE_ASM(fastAt__t8cManager1Z4cObjUi);

INCLUDE_ASM(getActiveWork__t8cManager1Z4cObj);

INCLUDE_ASM(getNext__t8cManager1Z4cObjP4cObj);

INCLUDE_ASM(Flg_on__FPUiUi);

INCLUDE_ASM(Flg_off__FPUiUi);

INCLUDE_ASM(Flg_ck__FPCUiUi);

INCLUDE_ASM(func_0007EEF8);

INCLUDE_ASM(func_0007EF40);

INCLUDE_ASM(func_0007EF78);

INCLUDE_ASM(func_0007F020);

INCLUDE_ASM(func_0007F158);

INCLUDE_ASM(func_0007F1B0);

INCLUDE_ASM(func_0007F2C0);

INCLUDE_ASM(func_0007F2F8);

INCLUDE_ASM(func_0007F328);

#endif
