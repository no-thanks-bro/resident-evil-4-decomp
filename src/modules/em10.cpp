#include "vu0vec.h"
#include "eff_sys.h"
#include "debug.h"
#include "unit.h"
#include "vu0math.h"
#include "atari_info.h"
#include "model.h"
#include "dmg.h"
#include "em10.h"
#include "global.h"
#include "cam_ctrl.h"
#include "roomdata.h"
#include "est.h"
#include "light_const.h"
#include "light_rate.h"
#include "em_const.h"
#include "light.h"
#include "em10_const.h"
#include "flag.h"
#include "act_btn.h"
#include "atari.h"
#include "ctrl11.h"
#include "ctrl12.h"
#include "ctrl14.h"
#include "EtcModel.h"
#include "em25.h"
#include "em3b.h"
#include "em_atck.h"
#include "em_cloth.h"
#include "em_set.h"
#include "em_door.h"
#include "em_rack.h"
#include "em_shield.h"
#include "em_switch.h"
#include "em_wep.h"
#include "em_window.h"
#include "esp_array.h"
#include "esp_call.h"
#include "esp_sub.h"
#include "espgen.h"
#include "espgen42.h"
#include "foot_shadow.h"
#include "game.h"
#include "geometry.h"
#include "item.h"
#include "math.h"
#include "mercenaries.h"
#include "motion.h"
#include "new.h"
#include "obj.h"
#include "pad.h"
#include "pen_cloth.h"
#include "pl_wep.h"
#include "obj01.h"
#include "obj12.h"
#include "obj13.h"
#include "obj14.h"
#include "obj15.h"
#include "obj16.h"
#include "obj1d.h"
#include "obj_bull.h"
#include "obj_gondola.h"
#include "pl_sub.h"
#include "player.h"
#include "pl_npc.h"
#include "sce_com.h"
#include "ps2snd.h"
#include "ps2mtx.h"
#include "quake.h"
#include "rnd.h"
#include "route.h"
#include "sscrn.h"
#include "sce_at.h"
#include "sub.h"

/* The states: r_no[0] and r_no[1] of the enemy. */
static void Em10_R0_Init(cEm10* em);
static void Em10_R0_Move(cEm10* em);
static void Em10_R1_ck_none(cEm10* em);
static void Em10_R1_ck_00(cEm10* em);
static void Em10_R1_00(cEm10* em);
static void Em10_R1_01(cEm10* em);
static void Em10_R1_02(cEm10* em);
static void Em10_R1_03(cEm10* em);
static void Em10_R1_04(cEm10* em);
static void Em10_R1_4A(cEm10* em);
static void Em10_R1_4B(cEm10* em);
static void Em10_R1_51(cEm10* em);
static void Em10_R1_52(cEm10* em);
static void Em10_R1_53(cEm10* em);
static void Em10_R1_54(cEm10* em);
static void Em10_R1_55(cEm10* em);
static void Em10_R1_61(cEm10* em);
static void Em10_R1_62(cEm10* em);
static void Em10_R1_63(cEm10* em);
static void Em10_R1_56(cEm10* em);
static void Em10_R1_57(cEm10* em);
static void Em10_R1_58(cEm10* em);
static void Em10_R1_59(cEm10* em);
static void Em10_R1_5A(cEm10* em);
static void Em10_R1_5B(cEm10* em);
static void Em10_R1_5C(cEm10* em);
static void Em10_R1_5F(cEm10* em);
static void Em10_R1_5E(cEm10* em);
static void Em10_R1_5D(cEm10* em);
static void Em10_R1_4C(cEm10* em);
static void Em10_R1_4D(cEm10* em);
static void Em10_R1_4E(cEm10* em);
static void Em10_R1_4F(cEm10* em);
static void Em10_R1_05(cEm10* em);
static void Em10_R1_06(cEm10* em);
static void Em10_R1_07(cEm10* em);
static void Em10_R1_08(cEm10* em);
static void Em10_R1_64(cEm10* em);
static void Em10_R1_65(cEm10* em);
static void Em10_R1_66(cEm10* em);
static void Em10_R1_67(cEm10* em);
static void Em10_R1_68(cEm10* em);
static void Em10_R1_6B(cEm10* em);
static void Em10_R1_69(cEm10* em);
static void Em10_R1_6E(cEm10* em);
static void Em10_R1_09(cEm10* em);
static void Em10_R1_ck_0A(cEm10* em);
static void Em10_R1_0A(cEm10* em);
static void Em10_R1_ck_0B(cEm10* em);
static void Em10_R1_0B(cEm10* em);
static void Em10_R1_0C(cEm10* em);
static void Em10_R1_0D(cEm10* em);
static void Em10_R1_0E(cEm10* em);
static void Em10_R1_0F(cEm10* em);
static void Em10_R1_ck_10(cEm10* em);
static void Em10_R1_10(cEm10* em);
static void Em10_R1_ck_11(cEm10* em);
static void Em10_R1_11(cEm10* em);
static void Em10_R1_ck_12(cEm10* em);
static void Em10_R1_12(cEm10* em);
static void Em10_R1_ck_13(cEm10* em);
static void Em10_R1_13(cEm10* em);
static void Em10_R1_14(cEm10* em);
static void Em10_R1_15(cEm10* em);
static void Em10_R1_16(cEm10* em);
static void Em10_R1_17(cEm10* em);
static void Em10_R1_18(cEm10* em);
static void Em10_R1_19(cEm10* em);
static void Em10_R1_1A(cEm10* em);
static void Em10_R1_1B(cEm10* em);
static void Em10_R1_1C(cEm10* em);
static void Em10_R1_1D(cEm10* em);
static void Em10_R1_1E(cEm10* em);
static void Em10_R1_1F(cEm10* em);
static void Em10_R1_3B(cEm10* em);
static void Em10_R1_3C(cEm10* em);
static void Em10_R1_3D(cEm10* em);
static void Em10_R1_3E(cEm10* em);
static void Em10_R1_3F(cEm10* em);
static void Em10_R1_40(cEm10* em);
static void Em10_R1_41(cEm10* em);
static void Em10_R1_42(cEm10* em);
static void Em10_R1_43(cEm10* em);
static void Em10_R1_44(cEm10* em);
static void Em10_R1_45(cEm10* em);
static void Em10_R1_46(cEm10* em);
static void Em10_R1_47(cEm10* em);
static void Em10_R1_48(cEm10* em);
static void Em10_R1_49(cEm10* em);
static void Em10_R1_20(cEm10* em);
static void Em10_R1_21(cEm10* em);
static void Em10_R1_22(cEm10* em);
static void Em10_R1_23(cEm10* em);
static void Em10_R1_24(cEm10* em);
static void Em10_R1_25(cEm10* em);
static void Em10_R1_50(cEm10* em);
static void Em10_R1_6A(cEm10* em);
static void Em10_R1_6C(cEm10* em);
static void Em10_R1_60(cEm10* em);
static void Em10_R1_26(cEm10* em);
static void Em10_R1_27(cEm10* em);
static void Em10_R1_28(cEm10* em);
static void Em10_R1_29(cEm10* em);
static void Em10_R1_2A(cEm10* em);
static void Em10_R1_2B(cEm10* em);
static void Em10_R1_ck_6D(cEm10* em);
static void Em10_R1_6D(cEm10* em);
static void Em10_R1_2C(cEm10* em);
static void Em10_R1_ck_2D(cEm10* em);
static void Em10_R1_2D(cEm10* em);
static void Em10_R1_2E(cEm10* em);
static void Em10_R1_ck_2F(cEm10* em);
static void Em10_R1_2F(cEm10* em);
static void Em10_R1_30(cEm10* em);
static void Em10_R1_ck_31(cEm10* em);
static void Em10_R1_31(cEm10* em);
static void Em10_R1_32(cEm10* em);
static void Em10_R1_ck_33(cEm10* em);
static void Em10_R1_33(cEm10* em);
static void Em10_R1_34(cEm10* em);
static void Em10_R1_35(cEm10* em);
static void Em10_R1_36(cEm10* em);
static void Em10_R1_37(cEm10* em);
static void Em10_R1_38(cEm10* em);
static void Em10_R1_ck_39(cEm10* em);
static void Em10_R1_39(cEm10* em);
static void Em10_R1_3A(cEm10* em);
static void Em10_R0_Damage(cEm10* em);
static void Em10_R1_Dm_00(cEm10* em);
static void Em10_R1_Dm_01(cEm10* em);
static void Em10_R1_Dm_0D(cEm10* em);
static void Em10_R1_Dm_0E(cEm10* em);
static void Em10_R1_Dm_0F(cEm10* em);
static void Em10_R1_Dm_11(cEm10* em);
static void Em10_R1_Dm_10(cEm10* em);
static void Em10_R1_Dm_14(cEm10* em);
static void Em10_R1_Dm_15(cEm10* em);
static void Em10_R1_Dm_12(cEm10* em);
static void Em10_R1_Dm_13(cEm10* em);
static void Em10_R1_Dm_02(cEm10* em);
static void Em10_R1_Dm_03(cEm10* em);
static void Em10_R1_Dm_04(cEm10* em);
static void Em10_R1_Dm_05(cEm10* em);
static void Em10_R1_Dm_06(cEm10* em);
static void Em10_R1_Dm_07(cEm10* em);
static void Em10_R1_Dm_08(cEm10* em);
static void Em10_R1_Dm_09(cEm10* em);
static void Em10_R1_Dm_0A(cEm10* em);
static void Em10_R1_Dm_0B(cEm10* em);
static void Em10_R1_Dm_0C(cEm10* em);
static void Em10_R0_Die(cEm10* em);
static void Em10_R1_Die_00(cEm10* em);
static void Em10_R1_Die_03(cEm10* em);
static void Em10_R1_Die_01(cEm10* em);
static void Em10_R1_Die_02(cEm10* em);
static void Em10_R1_Die_04(cEm10* em);
static void Em10_R1_Die_05(cEm10* em);

/* The functions the states share. */
static void Em10DamageCk(cEm10* em);
static void Em10DmgSet_00(cEm10* em);
static void Em10DmgSet_01(cEm10* em);
static void Em10DmgSet_02(cEm10* em);
static void Em10DmgSet_03(cEm10* em);
static void Em10DmgSet_04(cEm10* em);
static void Em10DmgSet_05(cEm10* em);
static void Em10BloodSet(cEm10* em, u32 type);
static void Em10BloodSet2(cEm10* em, u32 type);
static void Em10HitEffSet(cEm10* em);
static void Em10SetInit(cEm10* em);
static void Em10PlCatch_00(cPlayer* pl);
static void Em10PlCatch_01(cPlayer* pl);
static void Em10PlCatch_02(cPlayer* pl);
static void Em10PlCatch_03(cPlayer* pl);
static void Em10SubCatch_00();
static void Em10PlCatch_04(cPlayer* pl);
static void Em10PlCatch_05(cPlayer* pl);
static void Em10PlCatch_06(cPlayer* pl);
static void Em10SubCarry();
static void Em10SubCarryCamera(cEm10* em);
static void Em10RouteCk(cEm10* em);
static u32 Em10GetActiveNum(cEm10* em);
static bool Em10ActiveCk(cEm10* em);
static int Em10GetRndPoint(cEm10* em);
static int Em10GetNextPoint(cEm10* em);
static void Em10GetPointPos(cEm10* em, Vec* pos);
static int Em10NextPointCk(cEm10* em, int no);
static bool Em10PointMove(cEm10* em);
static bool Em10AttackCk(cEm10* em, u32 mode);
static bool Em10ReadyCk(cEm10* em);
static bool Em10FireThrowCk(cEm10* em);
static bool Em10CatchPLCk(cEm10* em);
static bool Em10CatchSubCk(cEm10* em);
static bool Em10RushHitCk(cEm10* em);
static bool Em10EyeEffCk(cEm10* em);
static bool Em10HeadBreak(cEm10* em, u32 type, u32 eff);
static void Em10SetVoice(cEm10* em, u8 no);
static void Em10CallVoice(cEm10* em, u8 no, u16 prio);
static void Em10SetVoiceRnd(cEm10* em);
static void Em10CallVoiceRnd(cEm10* em);
static bool Em10ModelInit(cEm10* em);
static void Em10WeaponInit(cEm10* em);
static void Em10PartsInit(cEm10* em);
static cEmWep* Em10CreateWeapon(cEm10* em, u8 type);
static void Em10WeaponParent(cEm10* em);
static void Em10Weapon2Init(cEm10* em);
static void Em10WeaponSeSet(cEm10* em, cEmWep* wep, u8 type);
static void Em10ShieldInit(cEm10* em);
static void Em10SetHandModel(cEm10* em, u32 type);
static void Em10SetFaceModel(cEm10* em, u32 type);
static void Em10SetBodyModel(cEm10* em, u32 type);
static void Em10DispSubModel(cEm10* em, u32 disp);
static void Em10HeadModelInit(cEm10* em);
static u32 Em10GetFenceType(cEm10* em);
static bool Em10FenceCk(cEm10* em);
static u32 Em10GetWindowType(cEm10* em);
static bool Em10WindowCk(cEm10* em);
static bool Em10DoorCk(cEm10* em, u32 mode);
static bool Em10DoorAtkCk(cEm10* em);
static int Em10DoorHitCk(cEm10* em, u32 power);
static bool Em10RackCk(cEm10* em);
static bool Em10RackAtkCk(cEm10* em);
static void Em10RackHitCk(cEm10* em, u32 power);
static bool Em10LadderClimbCk(cEm10* em);
static bool Em10LadderCk(cEm10* em);
static bool Em10LadderResetCk(cEm10* em);
static u32 Em10GetDropType(cEm10* em);
static bool Em10DropCk(cEm10* em);
static bool Em10JumpCk(cEm10* em);
static bool Em10BullCk(cEm10* em);
static void Em10HidePointCk(cEm10* em);
static bool Em10ParasiteAtkCk(cEm10* em);
static bool Em10BowgunAtkCk(cEm10* em);
static bool Em10RocketAtkCk(cEm10* em);
static bool Em10GatlingAtkCk(cEm10* em);
static bool Em10ThrowAtkCk(cEm10* em);
static bool Em10BombAtkCk(cEm10* em);
static bool Em10WepAtkCk_00(cEm10* em);
static bool Em10WepAtkCk_01(cEm10* em);
static bool Em10WepAtkCk_02(cEm10* em);
static bool Em10WepAtkCk_03(cEm10* em);
static bool Em10ChainsawAtkCk(cEm10* em);
static bool Em10ChainsawAtkCk2(cEm10* em);
static bool Em10TorchAtkCk(cEm10* em);
static bool Em10TurnCk(cEm10* em);
static bool Em10FrontCk(cEm10* em);
static bool Em10AimedCk(cEm10* em);
static void Em10NeckMove(cEm10* em);
static void Em10WaistMove(cEm10* em);
static void Em10ScaleMove(cEm10* em);
static bool Em10FindCk(cEm10* em, u32 mode);
static bool Em10BattleCk(cEm10* em);
static bool Em10OtherWalkCk(cEm10* em);
static bool Em10TeleportCk(cEm10* em);
static bool Em10OtherFindCk(cEm10* em);
static bool Em10NearCk(cEm10* em);
static void Em10FindCall(cEm10* em);
static void Em10NextAct(cEm10* em);
static bool Em10LostCk(cEm10* em);
static bool Em10WaitCk(cEm10* em);
static void Em10SlopeMove(cEm10* em);
static void Em10CatchCamera(cEm10* em, u32 no0, float dist, u32 no1);
static void Em10WaterCamera(cEm10* em);
static void Em10HoldCamera(cEm10* em);
static void Em10DieCamera(cEm10* em, u32 no0, u32 no1);
static void Em10DieCamera2(cEm10* em, u32 no);
static void Em10ParasiteInit(cEm10* em);
static void Em10SetStandMotion(cEm10* em, u32 hokan);
static void Em10SetWalkMotion(cEm10* em, u32 hokan);
static void Em10SetRunMotion(cEm10* em);
static bool Em10RunCk(cEm10* em);
static bool Em10DashCk(cEm10* em);
static bool Em10OtherDashCk(cEm10* em);
static void Em10FuseMove(cEm10* em);
static bool Em10AtkHitCk(cEm10* em, Vec* pos0, Vec* pos1, u32 type, u32 flag);
static bool Em10GatlingShoot(cEm10* em);
static void Em10BellHitCk(cEm10* em, Vec* pos, u32 type);
static bool Em10PushPLCk(cEm10* em);
static bool Em10RushPLCk(cEm10* em);
static void Em10DownPLCk(cEm10* em);
static void Em10PlDamage_00(cPlayer* pl);
static void Em10PlDamage_01(cPlayer* pl);
static void Em10SubDamage();
static void Em10PlDamage_02(cPlayer* pl);
static void Em10PlDamage_03(cPlayer* pl);
static void Em10FindAct(cEm10* em);
static void Em10ActBtnCk(cEm10* em);
static void Em10ActKick(cEm* em);
static void Em10ActSuplex(cEm* em);
static void Em10PlKick(cPlayer* pl);
static void Em10PlRoundKick(cPlayer* pl);
static void Em10ActBtnCk2(cEm10* em);
static void Em10ActKnife(cEm* em);
static void Em10PlAct_00(cPlayer* pl);
static void Em10PlAct_01(cPlayer* pl);
static void Em10PlAct_02(cPlayer* pl);
static void Em10PlActCamera(cEm10* em, u8 type);
static void Em10PlAct_03(cPlayer* pl);
static void Em10ActBtnCk3(cEm10* em);
static void Em10ActShop(cEm* em);
static void Em10PlDamageCamera(cPlayer* pl, u32 type);
static void Em10DmgAreaSet(cEm10* em, float r);
static bool Em10LadderDownCk(cEm10* em);
static void Em10HandAngReset(cEm10* em);
static bool Em10DownWallCk(cEm10* em, float ang, u32 attr);
static bool Em10DownAngSet(cEm10* em);
static void Em10FootSe(cEm10* em);
static bool Em10OtherWaitCk(cEm10* em);
static bool Em10LineCk(cEm10* em);
static void Em10AimMotionSet(cEm10* em, void* mot, void* mot_l, void* mot_r, void* seq, void* seq_l, void* seq_r, u32 flag);
static bool Em10AimAngSet(cEm10* em);
static bool Em10TurnSet(cEm10* em);
static bool Em10BackCk(cEm10* em, u8 type);
static void Em10ArrowDisp(cEm10* em);
static void Em10BattleVoice(cEm10* em);
static int Em10GetDamage(cEm10* em);
static bool Em10RobotCk(cEm10* em);
static bool Em10ParasiteEmCk(cEm10* em);
static void Em10ParasiteEmFree(cEm10* em);
static void Em10DamageVoice(cEm10* em, u8 no, u8 die_no);
static bool Em10HeadBreakCk(cEm10* em);
static void Em10DownEffSet(cEm10* em, u32 no);
static void Em10RouteAngSet(cEm10* em);
static void Em10JumpPointCk(cEm10* em);
static bool Em10HidePointSet(cEm10* em);
static bool Em10AreaOutCk(cEm10* em);
static void Em10WaterEffSet(cEm10* em);
static bool Em10ReturnCk(cEm10* em);
static void Em10BreathMove(cEm10* em);
static bool Em10DispCk(cEm10* em);
static bool Em10ShotLineCk(cEm10* em);
static bool Em10ThrowLineCk(cEm10* em);
static void Em10AtkWaitSet(cEm10* em, u32 flag);
static bool Em10BombAct(cEm10* em);
static bool Em10ChainsawAct(cEm10* em);
static bool Em10ChainsawWaitCk(cEm10* em);
static void Em10PlHeadBreak();
static void Em10BombThrow(cEm10* em);
static cObjGondola* Em10GetGondola(cEm10* em);
static void Em10ChainInit(cEm10* em);
static void Em10ChainInit2(cEm10* em);
static void Em10ChainMove(cEm10* em);
static bool Em10HeadShotCk(cEm10* em, u32 no);
static void Em10ParasiteLost(cEm10* em, u32 type, u32 flag);
static void Em10ParasiteFree(cEm10* em);
static void Em10LandEffSet(cEm10* em);
static float Em10GetDamageRate(cEm10* em);
static void Em10SawMove(cEm10* em);
static void Em10MercPointSet(cEm10* em);

typedef void (*Em10Func)(cEm10* em);

extern CLOTH_AT em10ChainAt[];
extern CLOTH_AT em1fClothAt[];

void (*Em10_set_func)(cEm*) = NULL;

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

/* The order of the parts. */
static u16 Em10_parts_tbl[] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x05, 0x06, 0x07, 0x08, 0x09,
    0x0A, 0x11, 0x16, 0x17, 0x18, 0x19, 0x12, 0x13, 0x14, 0x15, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
    0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F,
    0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F,
    0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F,
};

/* What a blow does, by its number (Em10AtkHitCk); 5 = a thrown axe or knife, 6 = a thrown scythe, 7 = an arrow or a
   rocket, 0x0C = running at the player with the weapon. */
static ATK_INFO Em10_atk[] = {
    /* 00 */ { 250.0f, 8, 380, 0, 10 },
    /* 01 */ { 250.0f, 8, 380, 0, 10 },
    /* 02 */ { 500.0f, 8, 480, 0, 10 },
    /* 03 */ { 350.0f, 8, 480, 0, 10 },
    /* 04 */ { 350.0f, 8, 480, 0, 10 },
    /* 05 */ { 250.0f, 8, 380, 0, 10 },
    /* 06 */ { 750.0f, 8, 700, 0, 10 },
    /* 07 */ { 250.0f, 8, 400, 0, 10 },
    /* 08 */ { 250.0f, 8, 380, 0, 10 },
    /* 09 */ { 250.0f, 8, 700, 0, 10 },
    /* 0A */ { 250.0f, 8, 700, 0, 10 },
    /* 0B */ { 500.0f, 8, 10, 0, 10 },
    /* 0C */ { 500.0f, 8, 9999, 8, 10 },
    /* 0D */ { 400.0f, 8, 640, 0, 10 },
    /* 0E */ { 400.0f, 8, 1400, 0, 10 },
    /* 0F */ { 400.0f, 8, 900, 0, 10 },
    /* 10 */ { 400.0f, 8, 800, 0, 10 },
    /* 11 */ { 400.0f, 8, 0, 0, 10 },
    /* 12 */ { 250.0f, 8, 570, 0, 10 },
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

/* Looks for damage that has reached it, and begins the state for it. */
static void Em10DamageCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (Em10LadderDownCk(em)) {
        return;
    }
    if ((em->be_flag & 2) && !em->dmg_info.isDamage() && em->hp > 0) {
        int kind = DmgMgr.hitCheck(&em->pos, NULL);
        switch (kind) {
        default:
            break;
        case 1:
        case 4:
        case 5:
        case 7:
            if (wk->field_0x390 == 0) {
                if (wk->gatling) {
                    wk->field_0x390 = 120;
                    EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1E, 0, 0, em, NULL);
                    LifeDownSet(em, 1200, 0);
                    if (em->hp > 0) {
                        if (wk->field_0x3f8 == 0) {
                            em->r_no[2] = 4;
                        }
                        return;
                    }
                    em->r_no[2] = 6;
                    return;
                }
                if (em->r_no[0] == 1 && em->r_no[1] == 0x5E && (wk->flag & 8)) {
                    wk->field_0x390 = 120;
                    EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1E, 0, 0, em, NULL);
                    return;
                }
                wk->field_0x390 = 120;
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1E, 0, 0, em, NULL);
                if (wk->flag & 0x4000) {
                    LifeDownSet(em, 1200, 0);
                    em->r_no[0] = 2;
                    em->r_no[1] = 0xC;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                if (wk->flag & 0x20000) {
                    LifeDownSet(em, 1200, 0);
                    em->r_no[0] = 2;
                    em->r_no[1] = 5;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                if (wk->flag & 0x10000) {
                    LifeDownSet(em, 1200, 0);
                    em->r_no[0] = 2;
                    em->r_no[1] = 6;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                if (wk->flag & 0x10000000) {
                    LifeDownSet(em, 1200, 0);
                    if (em->hp <= 0) {
                        em->r_no[0] = 2;
                        em->r_no[1] = 4;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    }
                    return;
                }
                if (wk->flag & 0x100000) {
                    LifeDownSet(em, 1200, 0);
                    em->r_no[0] = 2;
                    em->r_no[1] = 4;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
                    LifeDownSet(em, 200, 0);
                    if (em->hp <= 0) {
                        em->r_no[0] = 2;
                        em->r_no[1] = 0xB;
                        em->r_no[2] = 0;
                        em->r_no[3] = 1;
                    } else {
                        em->dmg_info.pos = pPL->pos;
                        em->r_no[0] = 2;
                        em->r_no[1] = 0xE;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    }
                    return;
                }
                if (em->field_0x11d == 2) {
                    LifeDownSet(em, 200, 0);
                    if (em->hp <= 0) {
                        em->r_no[0] = 2;
                        em->r_no[1] = 0xB;
                        em->r_no[2] = 0;
                        em->r_no[3] = 1;
                    } else {
                        em->r_no[0] = 2;
                        em->r_no[1] = 0x11;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    }
                    return;
                }
                if (wk->flag & 0x10) {
                    LifeDownSet(em, 1200, 0);
                    if (em->hp <= 0) {
                        em->r_no[0] = 3;
                        em->r_no[1] = 1;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else {
                        wk->field_0x3be = 0;
                        em->r_no[0] = 2;
                        em->r_no[1] = 0xA;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    }
                    return;
                }
                em->r_no[0] = 2;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                return;
            }
            break;
        }
    }
    if (!em->dmg_info.flag) {
        return;
    }
    if ((wk->flag & 0x200000) && wk->ladder) {
        wk->ladder->setDown2();
        wk->ladder = NULL;
    }
    if (wk->field_0x2d8) {
        em->dmg_info.flag = 0;
        if (em->hp > 0) {
            switch (em->dmg_info.kind) {
            default:
                Em10HeadBreak(em, 0, 0);
                break;
            case 0xE:
            case 0x17:
            case 0x19:
            case 0x1F:
            case 0x20:
                break;
            }
            em->hp = 0;
            GameAddPoint(LVADD_9);
        }
        return;
    }
    if (wk->field_0x2e0) {
        em->dmg_info.flag = 0;
        if (em->hp > 0) {
            YARARE_INFO* yarare = em->dmg_info.yarare;
            if (yarare->field_0x2e == 5) {
                Em10HeadBreak(em, 0, 0);
            } else {
                Em10BloodSet(em, 0);
            }
            em->hp = 0;
            GameAddPoint(LVADD_9);
        }
        return;
    }
    if (em->r_no[0] == 1 && em->r_no[1] == 0x5E && (wk->flag & 8)) {
        Em10BloodSet(em, 0);
        if (!STA_CK(STATUS_FLAG_22)) {
            STA_ON(STATUS_FLAG_22);
            pG->sound_pos = em->pos;
            pG->sound_kind = 0;
        }
        em->dmg_info.flag = 0;
        return;
    }
    int damage = Em10GetDamage(em);
    LifeDownSet2(em, damage, 0, 0);
    wk->field_0x3ca -= damage;
    if (wk->field_0x3ca < 0) {
        wk->field_0x3ca = 0;
    }
    if (em->r_no[0] == 1 && em->r_no[1] == 0x5F) {
        em->dmg_info.flag = 0;
        Em10BloodSet(em, 0);
        if (em->hp > 0) {
            if (wk->field_0x3f8 == 0) {
                em->r_no[2] = 4;
            }
            return;
        }
        em->r_no[2] = 6;
        return;
    }
    if (em->field_0x11d == 6) {
        if (em->dmg_info.kind == 0x14) {
            return;
        }
        if (em->dmg_info.kind == 0x16) {
            return;
        }
        if (em->dmg_info.kind == 0x17) {
            return;
        }
        if (em->dmg_info.kind == 0x2A) {
            return;
        }
        if (em->dmg_info.kind == 0xE) {
            return;
        }
        if (em->dmg_info.kind == 0x19) {
            return;
        }
        if (em->dmg_info.kind == 0x1F) {
            return;
        }
        if (em->dmg_info.kind == 0x20) {
            return;
        }
        em->hp = 0;
        EmSetDie(em);
        EmReserveDropItem(em);
        Em10MercPointSet(em);
        em->r_no[0] = 3;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (em->hp <= 0) {
        Em10ParasiteLost(em, 0, 0);
    }
    if (em->dmg_info.kind < 0x31) {
        u32 no = em->dmg_info.kind;
        if ((em->dmg_info.kind == 9 || em->dmg_info.kind == 0xA) && wk->wep_type == 4) {
            no = 5;
        }
        Em10_DmgSet_tbl[no](em);
    } else {
        LogErr(0, 0, "em10DmCk() -> Wep no over max!!!");
    }
    if (em->dmg_info.kind == 0x10) {
        em->dmg_info.time = 0x11;
    }
    if (em->field_0x11d != 0xA || em->field_0x11d != 0xD) {
        if (Em10BattleCk(em)) {
            wk->flag &= ~0x20000000;
            em->setFindPL();
        }
    } else {
        wk->flag &= ~0x20000000;
        em->setFindPL();
    }
    if (wk->field_0x3b6 < 300) {
        wk->field_0x3b6 = 300;
    }
    switch (wk->field_0x340) {
    default:
        break;
    case 6:
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
    case 15:
        if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
            if (Em10BattleCk(em)) {
                wk->flag &= ~0x20000000;
                em->setFindPL();
            }
        } else {
            em->setFindPL();
            wk->field_0x340 = 0;
        }
    }
    switch (em->field_0x4ca) {
    default:
        break;
    case 0:
    case 2:
    case 6:
    case 7:
        wk->field_0x3ed = 1;
        break;
    }
    switch (em->dmg_info.kind) {
    default:
        if (wk->wep_type == 9) {
            YARARE_INFO* yarare = em->dmg_info.yarare;
            int parts_no;
            if (em->field_0x4ac & 0x1000000) {
                parts_no = 0xF;
            } else {
                parts_no = 9;
            }
            if (yarare->field_0x2e == parts_no) {
                wk->field_0x370 = 3;
                GameAddPoint(LVADD_9);
            }
        }
        break;
    case 0:
    case 0x10:
    case 0x14:
    case 0x15:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1F:
    case 0x20:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x2A:
        break;
    }
    if (!STA_CK(STATUS_FLAG_22)) {
        STA_ON(STATUS_FLAG_22);
        pG->sound_pos = em->pos;
        pG->sound_kind = 0;
    }
    em->dmg_info.flag = 0;
}

static void Em10DmgSet_00(cEm10* em)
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

static void Em10DmgSet_01(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    YARARE_INFO* yarare;

    em->dmg_info.time = 1;
    yarare = em->dmg_info.yarare;
    if ((yarare->field_0x2e == 5 || yarare->field_0x2e == 0x25) && wk->parasite) {
        SndCall(8, 0x83, &em->pos, em->id, 0, em);
    } else if (Em10HeadShotCk(em, yarare->field_0x2e)) {
        SndCall(8, 0xD, &em->pos, em->id, 0, em);
    } else {
        SndCall(8, 0xC, &em->pos, em->id, 0, em);
    }
    int react = 1;
    if (Em10HeadShotCk(em, yarare->field_0x2e)) {
        react = 0;
    }
    if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
        if (Rnd() & 3) {
            react = 0;
        }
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
        if (em->hp <= 0 && yarare->field_0x2e == 5 && em->dmg_info.kind != 0x10) {
            Em10HeadBreak(em, 1, 0);
            GameAddPoint(LVADD_9);
        } else {
            Em10BloodSet(em, 0);
            if (wk->wep_type == 4 || wk->parasite || wk->parasite_em) {
                if (wk->field_0x3f0) {
                    wk->field_0x3f0--;
                    return;
                }
                wk->field_0x3f0 = Rnd() % 3 + 2;
            }
        }
        if (react) {
            em->r_no[0] = 2;
            em->r_no[1] = 0xC;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    if (wk->flag & 0x20000) {
        if (em->hp <= 0 && yarare->field_0x2e == 5 && em->dmg_info.kind != 0x10) {
            Em10HeadBreak(em, 1, 0);
            GameAddPoint(LVADD_9);
        } else {
            Em10BloodSet(em, 0);
            if (em->field_0x11d == 0x16) {
                return;
            }
            if (wk->wep_type == 4 || wk->parasite || wk->parasite_em) {
                if (wk->field_0x3f0) {
                    wk->field_0x3f0--;
                    return;
                }
                wk->field_0x3f0 = Rnd() % 3 + 2;
            }
        }
        if (react) {
            em->r_no[0] = 2;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    if (wk->flag & 0x10000) {
        if (em->hp <= 0 && yarare->field_0x2e == 5 && em->dmg_info.kind != 0x10) {
            Em10HeadBreak(em, 1, 0);
            GameAddPoint(LVADD_9);
        } else {
            Em10BloodSet(em, 0);
            if (em->field_0x11d == 0x16) {
                return;
            }
            if (wk->wep_type == 4 || wk->parasite || wk->parasite_em) {
                if (wk->field_0x3f0) {
                    wk->field_0x3f0--;
                    return;
                }
                wk->field_0x3f0 = Rnd() % 3 + 2;
            }
        }
        if (react) {
            em->r_no[0] = 2;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    if (wk->flag & 0x10000000) {
        Em10BloodSet(em, 0);
        if (em->hp <= 0) {
            em->r_no[0] = 2;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (em->field_0x11d == 0x16) {
            return;
        }
        return;
    }
    if (wk->flag & 0x100000) {
        if (em->hp <= 0 && yarare->field_0x2e == 5 && em->dmg_info.kind != 0x10) {
            Em10HeadBreak(em, 1, 0);
            GameAddPoint(LVADD_9);
        } else {
            Em10BloodSet(em, 0);
        }
        if (react) {
            em->r_no[0] = 2;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    if (wk->flag & 0x40000000) {
        if (em->hp <= 0 && yarare->field_0x2e == 5 && em->dmg_info.kind != 0x10) {
            Em10HeadBreak(em, 1, 0);
            GameAddPoint(LVADD_9);
        } else {
            Em10BloodSet(em, 0);
            if (em->field_0x11d == 0x16) {
                return;
            }
            if (wk->wep_type == 4 || wk->parasite || wk->parasite_em) {
                if (wk->field_0x3f0) {
                    wk->field_0x3f0--;
                    return;
                }
                wk->field_0x3f0 = Rnd() % 3 + 2;
            }
        }
        if (react) {
            em->r_no[0] = 2;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    if (Em10HeadBreakCk(em)) {
        return;
    }
    if (em->hp <= 0) {
        EmSetDie(em);
        EmReserveDropItem(em);
        Em10MercPointSet(em);
        if (em->field_0x11d == 0xA || em->field_0x11d == 0xD || em->field_0x11d == 2 || em->field_0x11d == 0x16) {
            Em10BloodSet(em, 0);
            em->r_no[0] = 3;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->flag & 0x10) {
            if (yarare->field_0x2e == 5 && em->dmg_info.kind != 0x10) {
                Em10HeadBreak(em, 1, 0);
                GameAddPoint(LVADD_9);
            } else {
                Em10BloodSet(em, 0);
            }
            em->r_no[0] = 3;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->flag & 0x40) {
            if (yarare->field_0x2e == 0x13 || yarare->field_0x2e == 0x17 || yarare->field_0x2e == 0x14 || yarare->field_0x2e == 0x18) {
                em->r_no[0] = 2;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
        }
        if (Em10DownAngSet(em)) {
            Em10BloodSet(em, 0);
            return;
        }
        if (yarare->field_0x2e == 5 && em->dmg_info.kind != 0x10) {
            Em10HeadBreak(em, 0, 0);
            GameAddPoint(LVADD_9);
            if (Rnd() % 3 == 0 || !Em10EyeEffCk(em)) {
                em->r_no[0] = 2;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
            if (em->r_no[0] == 1) {
                if (em->r_no[1] == 0x10 || em->r_no[1] == 0x39 || em->r_no[1] == 0x33) {
                    if ((wk->flag & 0x80) && Em10EyeEffCk(em) && wk->wep_type != 4) {
                        if ((pG->stage == 1 && pG->room == 0) || em->field_0x4bd == 0x19) {
                            em->r_no[0] = 2;
                            em->r_no[1] = 9;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                        }
                        if ((Rnd() & 0xF) == 5) {
                            wk->field_0x3f6 = 0x5A;
                            em->hp = 1;
                        }
                        return;
                    }
                }
            }
            em->r_no[0] = 2;
            em->r_no[1] = 9;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (yarare->field_0x2e == 8 || yarare->field_0x2e == 0xE) {
            if (Rnd() % 3) {
                em->r_no[0] = 2;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                STA_ON(STATUS_FLAG_2E);
                return;
            }
        }
        em->r_no[0] = 3;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        Em10BloodSet(em, 0);
        return;
    }
    if (wk->flag & 8) {
        wk->field_0x3be = 0;
        Em10BloodSet(em, 0);
        return;
    }
    if (wk->flag & 0x10) {
        wk->field_0x3be = 0;
        Em10BloodSet(em, 0);
        if (react) {
            em->r_no[0] = 2;
            em->r_no[1] = 0xA;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    Em10BloodSet(em, 0);
    if (Em10DownAngSet(em)) {
        return;
    }
    if (em->field_0x11d == 6) {
        em->r_no[0] = 2;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (em->field_0x11d == 2) {
        switch (em->dmg_info.kind) {
        default:
            if (yarare->field_0x2e == 5) {
                if (Rnd() % 10 == 0) {
                    em->r_no[0] = 2;
                    em->r_no[1] = 1;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
            }
            return;
        case 9:
        case 0xA:
            if (yarare->field_0x2e == 5) {
                em->r_no[0] = 2;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
            if (Rnd() % 10 >= 5) {
                em->r_no[0] = 2;
                em->r_no[1] = 0x11;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
            return;
        }
    }
    if (yarare->field_0x2e == 5 && !wk->shield) {
        if (wk->wep_type == 4) {
            if (wk->field_0x3f0) {
                wk->field_0x3f0--;
                return;
            }
            wk->field_0x3f0 = Rnd() % 3 + 2;
        }
        if (react) {
            if (wk->parasite && wk->field_0x3fb == 1) {
                if (Rnd() & 3) {
                    em->r_no[0] = 2;
                    em->r_no[1] = 0;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                return;
            }
            em->r_no[0] = 2;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    if (yarare->field_0x2e == 0x25) {
        em->r_no[0] = 2;
        em->r_no[1] = 0xF;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x40) {
        if (wk->wep_type == 4 || wk->parasite || wk->parasite_em) {
            if (wk->field_0x3f0) {
                wk->field_0x3f0--;
                return;
            }
            wk->field_0x3f0 = Rnd() % 3 + 2;
        }
        if (react) {
            if (yarare->field_0x2e == 0x13 || yarare->field_0x2e == 0x17 || yarare->field_0x2e == 0x14 || yarare->field_0x2e == 0x18) {
                em->r_no[0] = 2;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 2;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        return;
    }
    if (em->dmg_info.kind == 0x10 && pG->field_0x7eea != 4) {
        if (Rnd() % 3 == 0) {
            return;
        }
        if (!react) {
            return;
        }
    }
    if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
        return;
    }
    if (wk->wep_type == 4 || wk->parasite || wk->parasite_em) {
        if (wk->field_0x3f0) {
            wk->field_0x3f0--;
            return;
        }
        wk->field_0x3f0 = Rnd() % 3 + 2;
    }
    if (em->field_0x11d == 0x16) {
        return;
    }
    if (react) {
        em->r_no[0] = 2;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
    return;
}

static void Em10DmgSet_02(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    YARARE_INFO* yarare = em->dmg_info.yarare;

    em->dmg_info.time = 1;
    u8 near = 0;
    if (yarare->field_0x30 < 36000000.0f) {
        near = 1;
    }
    int react = 1;
    if (Em10HeadShotCk(em, yarare->field_0x2e)) {
        react = 0;
    }
    if (em->field_0x11d == 0xA || em->field_0x11d == 0xD || em->field_0x11d == 2 || em->field_0x11d == 0x16) {
        if (Rnd() & 3) {
            react = 0;
        }
    }
    if ((yarare->field_0x2e == 5 || yarare->field_0x2e == 0x25) && wk->parasite) {
        SndCall(8, 0x83, &em->pos, em->id, 0, em);
    } else if (Em10HeadShotCk(em, yarare->field_0x2e)) {
        SndCall(8, 0xD, &em->pos, em->id, 0, em);
    } else if (near) {
        SndCall(8, 0x7A, &em->pos, em->id, 0, em);
    } else {
        SndCall(8, 0xC, &em->pos, em->id, 0, em);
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
        if (em->hp <= 0 && yarare->field_0x2e == 5) {
            Em10HeadBreak(em, 1, 0);
            GameAddPoint(LVADD_9);
        } else {
            Em10BloodSet(em, near);
            if (em->field_0x11d == 0x16) {
                return;
            }
        }
        em->r_no[0] = 2;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x10000) {
        if (em->hp <= 0 && yarare->field_0x2e == 5) {
            Em10HeadBreak(em, 1, 0);
            GameAddPoint(LVADD_9);
        } else {
            Em10BloodSet(em, near);
            if (em->field_0x11d == 0x16) {
                return;
            }
        }
        em->r_no[0] = 2;
        em->r_no[1] = 6;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x10000000) {
        Em10BloodSet(em, 0);
        if (em->hp <= 0) {
            em->r_no[0] = 2;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (em->field_0x11d == 0x16) {
            return;
        }
        return;
    }
    if (wk->flag & 0x100000) {
        if (em->hp <= 0 && yarare->field_0x2e == 5) {
            Em10HeadBreak(em, 1, 0);
            GameAddPoint(LVADD_9);
        } else {
            Em10BloodSet(em, near);
        }
        em->r_no[0] = 2;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x40000000) {
        if (em->hp <= 0 && yarare->field_0x2e == 5) {
            Em10HeadBreak(em, 1, 0);
            GameAddPoint(LVADD_9);
        } else {
            Em10BloodSet(em, near);
            if (em->field_0x11d == 0x16) {
                return;
            }
        }
        em->r_no[0] = 2;
        em->r_no[1] = 8;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (Em10HeadBreakCk(em)) {
        return;
    }
    if (em->hp <= 0) {
        Em10BloodSet(em, near);
        if (em->field_0x11d == 0xA || em->field_0x11d == 0xD || em->field_0x11d == 2 || em->field_0x11d == 0x16) {
            em->r_no[0] = 3;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->flag & 0x10) {
            if (yarare->field_0x2e == 5 && near) {
                Em10HeadBreak(em, 1, 0);
                GameAddPoint(LVADD_9);
            } else {
                Em10BloodSet(em, near);
            }
            em->r_no[0] = 3;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (yarare->field_0x2e == 5 && near) {
            Em10HeadBreak(em, 0, 0);
            GameAddPoint(LVADD_9);
            if (em->r_no[0] == 1) {
                if (em->r_no[1] == 0x10 || em->r_no[1] == 0x39 || em->r_no[1] == 0x33) {
                    if ((wk->flag & 0x80) && Em10EyeEffCk(em) && wk->wep_type != 4) {
                        if ((pG->stage == 1 && pG->room == 0) || em->field_0x4bd == 0x19) {
                            em->r_no[0] = 2;
                            em->r_no[1] = 4;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                        }
                        if ((Rnd() & 0xF) == 5) {
                            wk->field_0x3f6 = 0x5A;
                            em->hp = 1;
                        }
                        return;
                    }
                }
            }
            em->r_no[0] = 2;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        Em10BloodSet(em, near);
        if (Em10DownAngSet(em)) {
            return;
        }
        em->r_no[0] = 2;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 8) {
        wk->field_0x3be = 0;
        Em10BloodSet(em, near);
        return;
    }
    if (wk->flag & 0x10) {
        wk->field_0x3be = 0;
        Em10BloodSet(em, near);
        em->r_no[0] = 2;
        em->r_no[1] = 0xA;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->shield) {
        Em10BloodSet(em, near);
        em->r_no[0] = 2;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em10BloodSet(em, near);
    if (Em10DownAngSet(em)) {
        return;
    }
    if (yarare->field_0x2e == 0x25) {
        em->r_no[0] = 2;
        em->r_no[1] = 0xF;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (near && em->field_0x11d == 2) {
        if (yarare->field_0x2e == 5) {
            em->r_no[0] = 2;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (Rnd() % 10 >= 5) {
            em->r_no[0] = 2;
            em->r_no[1] = 0x11;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (em->field_0x11d == 0xA || em->field_0x11d == 0xD || em->field_0x11d == 2) {
        return;
    }
    if (near) {
        if (em->field_0x11d == 0x16) {
            if (Rnd() % 10 >= 5 || yarare->field_0x2e == 5) {
                em->r_no[0] = 2;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            return;
        }
        em->r_no[0] = 2;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (em->field_0x11d == 0x16) {
        return;
    }
    if (wk->flag & 0x40) {
        if (yarare->field_0x2e == 0x13 || yarare->field_0x2e == 0x17 || yarare->field_0x2e == 0x14 || yarare->field_0x2e == 0x18) {
            em->r_no[0] = 2;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            em->r_no[0] = 2;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    em->r_no[0] = 2;
    em->r_no[1] = 0;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return;
}

static void Em10DmgSet_03(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    YARARE_INFO* yarare = em->dmg_info.yarare;
    int burst = 0;

    switch (em->dmg_info.kind) {
    default:
        burst = 0;
        em->dmg_info.set(0, 5);
        break;
    case 0xD:
    case 0x12:
    case 0x13:
    case 0x29:
    case 0x2D:
        burst = 1;
        em->dmg_info.set(0, 0x1E);
        break;
    }
    if (em->dmg_info.kind == 0x2D) {
        em->hp = 0;
        em->r_no[0] = 3;
        em->r_no[1] = 5;
        em->r_no[2] = 0;
        em->r_no[3] = 2;
        return;
    }
    cParts* parts = em->getPartsPtr(yarare->field_0x2e - 1);
    if ((yarare->field_0x2e == 5 || yarare->field_0x2e == 0x25) && wk->parasite) {
        SndCall(8, 0x83, &parts->world, em->id, 0, em);
    } else if (Em10HeadShotCk(em, yarare->field_0x2e)) {
        SndCall(8, 0xD, &parts->world, em->id, 0, em);
    } else if (em->dmg_info.kind == 0x1C) {
        SndCall(8, 0x81, &parts->world, em->id, 0, em);
    } else {
        SndCall(8, 0xC, &parts->world, em->id, 0, em);
    }
    if (wk->wep_type == 9) {
        switch (em->dmg_info.kind) {
        default:
            break;
        case 0xD:
        case 0x12:
        case 0x13:
        case 0x29:
            em->hp = 0;
            em->r_no[0] = 3;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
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
        Em10BloodSet(em, 0);
        em->r_no[0] = 2;
        em->r_no[1] = 0xC;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x20000) {
        if (em->hp <= 0 && yarare->field_0x2e == 5 && !burst) {
            Em10HeadBreak(em, 1, 0);
            GameAddPoint(LVADD_9);
        } else {
            Em10BloodSet(em, 0);
            if (em->field_0x11d == 0x16) {
                return;
            }
        }
        em->r_no[0] = 2;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x10000) {
        if (em->hp <= 0 && yarare->field_0x2e == 5 && !burst) {
            Em10HeadBreak(em, 1, 0);
            GameAddPoint(LVADD_9);
        } else {
            Em10BloodSet(em, 0);
            if (em->field_0x11d == 0x16) {
                return;
            }
        }
        em->r_no[0] = 2;
        em->r_no[1] = 6;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x10000000) {
        Em10BloodSet(em, 0);
        if (em->hp <= 0) {
            em->r_no[0] = 2;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    if (wk->flag & 0x100000) {
        if (em->hp <= 0 && yarare->field_0x2e == 5 && !burst) {
            Em10HeadBreak(em, 1, 0);
            GameAddPoint(LVADD_9);
        } else {
            Em10BloodSet(em, 0);
        }
        em->r_no[0] = 2;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x40000000) {
        if (em->hp <= 0 && yarare->field_0x2e == 5 && !burst) {
            Em10HeadBreak(em, 1, 0);
            GameAddPoint(LVADD_9);
        } else {
            Em10BloodSet(em, 0);
            if (em->field_0x11d == 0x16) {
                return;
            }
        }
        em->r_no[0] = 2;
        em->r_no[1] = 8;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (!burst && Em10HeadBreakCk(em)) {
        return;
    }
    if (em->hp <= 0) {
        if (em->field_0x11d == 0xA || em->field_0x11d == 0xD || em->field_0x11d == 2) {
            Em10BloodSet(em, 0);
            em->r_no[0] = 3;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (yarare->field_0x30 < 1000000.0f && wk->wep_type != 4 && em->field_0x11d != 0xA && em->field_0x11d != 0xD && pG->room_no != 0x100 &&
            em->field_0x4bd != 0x39 && em->field_0x11d != 0x1A && em->field_0x11d != 2) {
            switch (em->dmg_info.kind) {
            case 0xD:
            case 0x13:
            case 0x29:
                em->r_no[0] = 3;
                em->r_no[1] = 5;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                return;
            }
        }
        if (em->hp <= 0 && yarare->field_0x2e == 5 && !burst) {
            Em10HeadBreak(em, 1, 0);
            GameAddPoint(LVADD_9);
        } else {
            Em10BloodSet(em, 0);
        }
        if (pG->room_no == 0x513 && wk->wep_type != 4 && em->field_0x11d != 0xA && em->field_0x11d != 0xD && pG->room_no != 0x100 &&
            em->field_0x4bd != 0x39 && em->field_0x11d != 0x1A && em->field_0x11d != 2) {
            switch (em->dmg_info.kind) {
            case 0xD:
                em->r_no[0] = 3;
                em->r_no[1] = 5;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                return;
            }
        }
        em->r_no[0] = 2;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 8) {
        wk->field_0x3be = 0;
        Em10BloodSet(em, 0);
        return;
    }
    if (wk->flag & 0x10) {
        wk->field_0x3be = 0;
        Em10BloodSet(em, 0);
        em->r_no[0] = 2;
        em->r_no[1] = 0xA;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (yarare->field_0x2e == 0x25) {
        Em10BloodSet(em, 0);
        em->r_no[0] = 2;
        em->r_no[1] = 0xF;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
        Em10BloodSet(em, 0);
        em->r_no[0] = 2;
        em->r_no[1] = 0xE;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if ((em->dmg_info.kind != 0x13 || em->dmg_info.kind != 0x29) && em->field_0x11d == 2) {
        Em10BloodSet(em, 0);
        if (yarare->field_0x2e == 5) {
            em->r_no[0] = 2;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        em->r_no[0] = 2;
        em->r_no[1] = 0x11;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (em->field_0x11d == 0x16) {
        Em10BloodSet(em, 0);
        if (Rnd() % 10 >= 5 || yarare->field_0x2e == 5) {
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    if (em->dmg_info.kind == 0x1C) {
        Em10BloodSet(em, 0);
        if (yarare->field_0x2e == 5 && !wk->shield) {
            if (wk->parasite && wk->field_0x3fb == 1) {
                if (Rnd() & 3) {
                    em->r_no[0] = 2;
                    em->r_no[1] = 4;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                return;
            }
            em->r_no[0] = 2;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (yarare->field_0x2e == 0x13 || yarare->field_0x2e == 0x17 || yarare->field_0x2e == 0x14 || yarare->field_0x2e == 0x18) {
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    Em10BloodSet(em, 0);
    em->r_no[0] = 2;
    em->r_no[1] = 4;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
}

static void Em10DmgSet_04(cEm10* em)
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

static void Em10DmgSet_05(cEm10* em)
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

/* Blood where a shot has hit, by the kind of the weapon. type 1 = from near. */
static void Em10BloodSet(cEm10* em, u32 type)
{
    EM10_WORK* wk = &em->wk;
    YARARE_INFO* yarare;
    CAMERA* cam = &pG->camera;

    switch (em->dmg_info.kind) {
    case 25:
    case 31:
    case 32:
        return;
    }
    if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
        Em10BloodSet2(em, type);
        return;
    }
    cParts* parts = em->getPartsPtr(0);
    float dist = SQ_DIST(&cam->pos, &parts->world);
    yarare = em->dmg_info.yarare;
    if (!yarare) {
        return;
    }
    Vec pos;
    Vec nrm;
    if (Em10HeadShotCk(em, yarare->field_0x2e)) {
        switch (em->dmg_info.kind) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 17:
        case 25:
        case 28:
        case 31:
        case 32:
        case 38:
        case 43:
            EmDmBloodSet2(em, 0x10, 0x64, 0, 0, 0);
            break;
        case 16:
        case 26:
            EmDmBloodSet2(em, 0x10, 0x64, 0, 0, 0);
            break;
        case 11:
        case 12:
        case 27:
        case 29:
        case 39:
            EmDmBloodSet2(em, 0x10, 0x64, 0, 0, 0);
            break;
        case 7:
        case 8:
        case 33:
            if (type) {
                EmDmBloodSet2(em, 0x10, 0x65, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x10, 0x64, 0, 0, 0);
            }
            break;
        case 45:
        default:
            EmDmBloodSet2(em, 0x10, 0x64, 0, 0, 0);
            break;
        case 0:
        case 20:
        case 23:
        case 34:
        case 35:
        case 36:
        case 37:
        case 42:
            break;
        }
        return;
    }
    if (yarare->field_0x2e == 5 && (wk->parasite || wk->parasite_em)) {
        EmDmBloodSet2(em, 0x10, 0x26, 0, 0, 0);
        return;
    }
    switch (em->dmg_info.kind) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 17:
    case 25:
    case 28:
    case 31:
    case 32:
    case 38:
    case 43:
        if (ChkWaterEffectEnable(em->pos)) {
            EmDmBloodSet2(em, 0x10, 0x3B, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, 0x10, 1, 0, 0, 0);
        }
        break;
    case 16:
    case 26:
        EmDmBloodSet2(em, 0x10, 0x29, 0, 0, 0);
        break;
    case 11:
    case 12:
    case 27:
    case 29:
    case 39:
        if (ChkWaterEffectEnable(em->pos)) {
            EmDmBloodSet2(em, 0x10, 0x3D, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, 0x10, 0xC, 0, 0, 0);
        }
        if ((Rnd() & 3) == 0) {
            if (EmGetDmPos(em, &pos, &nrm)) {
                EstSet(NULL, 0xFFFFFFFF, &pos, NULL, 0x10, 0xD, 0, 0, NULL, NULL);
            }
        }
        break;
    case 7:
    case 8:
    case 33:
        if (type) {
            if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_B)) {
                if (dist < 16000000.0f) {
                    if (ChkWaterEffectEnable(em->pos)) {
                        EmDmBloodSet2(em, 0x10, 0x40, 0, 0, 0);
                    } else {
                        EmDmBloodSet2(em, 0x10, 0x37, 0, 0, 0);
                    }
                } else {
                    if (ChkWaterEffectEnable(em->pos)) {
                        EmDmBloodSet2(em, 0x10, 0x3E, 0, 0, 0);
                    } else {
                        EmDmBloodSet2(em, 0x10, 0x35, 0, 0, 0);
                    }
                }
            } else {
                if (dist < 16000000.0f) {
                    if (ChkWaterEffectEnable(em->pos)) {
                        EmDmBloodSet2(em, 0x10, 0x3F, 0, 0, 0);
                    } else {
                        EmDmBloodSet2(em, 0x10, 0x36, 0, 0, 0);
                    }
                } else {
                    if (ChkWaterEffectEnable(em->pos)) {
                        EmDmBloodSet2(em, 0x10, 0x3C, 0, 0, 0);
                    } else {
                        EmDmBloodSet2(em, 0x10, 2, 0, 0, 0);
                    }
                }
                Ctrl12Set(wk->ctrl12, CTRL12_ID_B, 45);
            }
        } else {
            if (ChkWaterEffectEnable(em->pos)) {
                EmDmBloodSet2(em, 0x10, 0x3B, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x10, 1, 0, 0, 0);
            }
        }
        break;
    case 9:
    case 10:
    case 40:
        EmDmBloodSet2(em, 0x10, 0x87, 0, 0, 0);
        if (EmGetDmPos(em, &pos, &nrm)) {
            cEsp* esp;
            cEspSeqHead* head = EspGetEstAddr(0x10, 0x88, 1);
            if (head) {
                for (u32 i = 0; i < head->num; i++) {
                    if (EspEstSetSelect(0x10, 0x88, i, &esp, 0)) {
                        Mtx inv;
                        esp->pos = pos;
                        esp->parent = em->getPartsPtr(yarare->field_0x2e - 1);
                        PSMTXInverse(esp->parent->field_0x10, inv);
                        PSMTXMultVec(inv, &esp->pos, &esp->pos);
                        esp->parts_no = yarare->field_0x2e - 1;
                    }
                }
            }
        }
        break;
    case 45:
    default:
        if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_B)) {
            if (dist < 16000000.0f) {
                if (ChkWaterEffectEnable(em->pos)) {
                    EmDmBloodSet2(em, 0x10, 0x40, 0, 0, 0);
                } else {
                    EmDmBloodSet2(em, 0x10, 0x37, 0, 0, 0);
                }
            } else {
                if (ChkWaterEffectEnable(em->pos)) {
                    EmDmBloodSet2(em, 0x10, 0x3E, 0, 0, 0);
                } else {
                    EmDmBloodSet2(em, 0x10, 0x35, 0, 0, 0);
                }
            }
        } else {
            if (dist < 16000000.0f) {
                if (ChkWaterEffectEnable(em->pos)) {
                    EmDmBloodSet2(em, 0x10, 0x3F, 0, 0, 0);
                } else {
                    EmDmBloodSet2(em, 0x10, 0x36, 0, 0, 0);
                }
            } else {
                if (ChkWaterEffectEnable(em->pos)) {
                    EmDmBloodSet2(em, 0x10, 0x3C, 0, 0, 0);
                } else {
                    EmDmBloodSet2(em, 0x10, 2, 0, 0, 0);
                }
            }
            Ctrl12Set(wk->ctrl12, CTRL12_ID_B, 45);
        }
        break;
    case 0:
    case 20:
    case 34:
    case 35:
    case 36:
    case 37:
    case 42:
        break;
    }
}

/* The same for the ones with armour. */
static void Em10BloodSet2(cEm10* em, u32 type)
{
    EM10_WORK* wk = &em->wk;
    YARARE_INFO* yarare;
    CAMERA* cam = &pG->camera;
    cParts* parts = em->getPartsPtr(0);
    float dist = SQ_DIST(&cam->pos, &parts->world);
    yarare = em->dmg_info.yarare;
    if (yarare->field_0x2e == 0x25) {
        switch (em->dmg_info.kind) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 9:
        case 10:
        case 17:
        case 25:
        case 28:
        case 31:
        case 32:
        case 38:
        case 40:
        case 43:
            EmDmBloodSet2(em, 0x10, 0x26, 0, 0, 0);
            break;
        case 16:
        case 26:
            EmDmBloodSet2(em, 0x10, 0x26, 0, 0, 0);
            break;
        case 11:
        case 12:
        case 27:
        case 29:
        case 39:
            EmDmBloodSet2(em, 0x10, 0x26, 0, 0, 0);
            break;
        case 7:
        case 8:
        case 33:
            if (type) {
                EmDmBloodSet2(em, 0x10, 0x27, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x10, 0x26, 0, 0, 0);
            }
            break;
        case 45:
        default:
            EmDmBloodSet2(em, 0x10, 0x27, 0, 0, 0);
            break;
        case 0:
        case 20:
        case 34:
        case 35:
        case 36:
        case 37:
            break;
        }
        return;
    }
    int head = 0;
    if (Em10HeadShotCk(em, yarare->field_0x2e)) {
        head = 1;
    }
    Vec pos;
    Vec nrm;
    switch (em->dmg_info.kind) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
    case 10:
    case 17:
    case 25:
    case 28:
    case 31:
    case 32:
    case 38:
    case 40:
    case 43:
        if (head) {
            EmDmBloodSet2(em, 0x10, 0x64, 0, 0, 0);
        } else if (ChkWaterEffectEnable(em->pos)) {
            EmDmBloodSet2(em, 0x10, 0x3B, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, 0x10, 1, 0, 0, 0);
        }
        break;
    case 16:
    case 26:
        if (head) {
            EmDmBloodSet2(em, 0x10, 0x64, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, 0x10, 0x29, 0, 0, 0);
        }
        break;
    case 11:
    case 12:
    case 27:
    case 29:
    case 39:
        if (head) {
            EmDmBloodSet2(em, 0x10, 0x64, 0, 0, 0);
        } else {
            if (ChkWaterEffectEnable(em->pos)) {
                EmDmBloodSet2(em, 0x10, 0x3D, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x10, 0xC, 0, 0, 0);
            }
            if ((Rnd() & 3) == 0) {
                if (EmGetDmPos(em, &pos, &nrm)) {
                    EstSet(NULL, 0xFFFFFFFF, &pos, NULL, 0x10, 0xD, 0, 0, NULL, NULL);
                }
            }
        }
        break;
    case 7:
    case 8:
    case 33:
        if (type) {
            if (head) {
                EmDmBloodSet2(em, 0x10, 0x65, 0, 0, 0);
            } else if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_B)) {
                if (dist < 16000000.0f) {
                    if (ChkWaterEffectEnable(em->pos)) {
                        EmDmBloodSet2(em, 0x10, 0x40, 0, 0, 0);
                    } else {
                        EmDmBloodSet2(em, 0x10, 0x37, 0, 0, 0);
                    }
                } else {
                    if (ChkWaterEffectEnable(em->pos)) {
                        EmDmBloodSet2(em, 0x10, 0x3E, 0, 0, 0);
                    } else {
                        EmDmBloodSet2(em, 0x10, 0x35, 0, 0, 0);
                    }
                }
            } else {
                if (dist < 16000000.0f) {
                    if (ChkWaterEffectEnable(em->pos)) {
                        EmDmBloodSet2(em, 0x10, 0x3F, 0, 0, 0);
                    } else {
                        EmDmBloodSet2(em, 0x10, 0x36, 0, 0, 0);
                    }
                } else {
                    if (ChkWaterEffectEnable(em->pos)) {
                        EmDmBloodSet2(em, 0x10, 0x3C, 0, 0, 0);
                    } else {
                        EmDmBloodSet2(em, 0x10, 2, 0, 0, 0);
                    }
                }
                Ctrl12Set(wk->ctrl12, CTRL12_ID_B, 45);
            }
        } else {
            if (head) {
                EmDmBloodSet2(em, 0x10, 0x64, 0, 0, 0);
            } else if (ChkWaterEffectEnable(em->pos)) {
                EmDmBloodSet2(em, 0x10, 0x3B, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x10, 1, 0, 0, 0);
            }
        }
        break;
    case 45:
    default:
        if (head) {
            EmDmBloodSet2(em, 0x10, 0x64, 0, 0, 0);
        } else if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_B)) {
            if (dist < 16000000.0f) {
                if (ChkWaterEffectEnable(em->pos)) {
                    EmDmBloodSet2(em, 0x10, 0x40, 0, 0, 0);
                } else {
                    EmDmBloodSet2(em, 0x10, 0x37, 0, 0, 0);
                }
            } else {
                if (ChkWaterEffectEnable(em->pos)) {
                    EmDmBloodSet2(em, 0x10, 0x3E, 0, 0, 0);
                } else {
                    EmDmBloodSet2(em, 0x10, 0x35, 0, 0, 0);
                }
            }
        } else {
            if (dist < 16000000.0f) {
                if (ChkWaterEffectEnable(em->pos)) {
                    EmDmBloodSet2(em, 0x10, 0x3F, 0, 0, 0);
                } else {
                    EmDmBloodSet2(em, 0x10, 0x36, 0, 0, 0);
                }
            } else {
                if (ChkWaterEffectEnable(em->pos)) {
                    EmDmBloodSet2(em, 0x10, 0x3C, 0, 0, 0);
                } else {
                    EmDmBloodSet2(em, 0x10, 2, 0, 0, 0);
                }
            }
            Ctrl12Set(wk->ctrl12, CTRL12_ID_B, 45);
        }
        break;
    case 0:
    case 20:
        break;
    }
}

/* Sparks where a hit does no damage. */
static void Em10HitEffSet(cEm10* em)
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

/* Every frame: the damage, the timers, the state, the ground and what it carries. */
void cEm10::move()
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;
    float old_dist;
    float dist;

    if (em->r_no[0] != 0) {
        Em10DamageCk(em);
    }
    wk->flag &= 0xACC0C1A7;
    em->clearStatus(EM_STATUS_3);
    em->yarare.field_0x2c |= 1;
    if ((wk->flag & 0x80) && !wk->parasite && !wk->parasite_em) {
        em->yarare.field_0x2c &= ~1;
    }
    Em10RouteCk(em);
    wk->flag &= ~0x4004004;
    if (wk->flag & 0x800000) {
        wk->field_0x3b0++;
    } else {
        wk->field_0x3b0 = 0;
    }
    if (wk->field_0x3c0) {
        wk->field_0x3c0--;
    }
    if (pPL->r_no[0] == 1 || STA_CK(STATUS_FLAG_30)) {
        if (wk->field_0x3c0 < 5) {
            wk->field_0x3c0 = 5;
        }
    }
    if (STA_CK(STATUS_FLAG_32)) {
        wk->field_0x3c0 = 0;
    }
    if (wk->field_0x388) {
        wk->field_0x388--;
    }
    if (pG->rank >= 7 && wk->field_0x388) {
        wk->field_0x388--;
    }
    if (pG->rank >= 10 && wk->field_0x388) {
        wk->field_0x388--;
    }
    if (wk->field_0x3b6) {
        wk->field_0x3b6--;
    }
    if (wk->field_0x390) {
        wk->field_0x390--;
    }
    if (wk->flag & 1) {
        wk->field_0x368 = 0;
    } else {
        wk->field_0x368++;
    }
    if (wk->field_0x380) {
        wk->field_0x380--;
    }
    if (wk->field_0x3ba) {
        wk->field_0x3ba--;
    }
    if (wk->field_0x3d0) {
        wk->field_0x3d0--;
    }
    if (wk->field_0x3c6) {
        wk->field_0x3c6--;
    }
    if (wk->field_0x3dd) {
        wk->field_0x3dd--;
    }
    if (wk->field_0x3a8) {
        wk->field_0x3a8--;
    }
    if (wk->field_0x3b4) {
        wk->field_0x3b4--;
    }
    if (wk->field_0x3f8) {
        wk->field_0x3f8--;
    }
    if (wk->field_0x3f1) {
        wk->field_0x3f1--;
        if (wk->field_0x3f1 == 0) {
            em->atari_info.flag &= ~4;
        }
    }
    if (wk->field_0x3f6) {
        wk->field_0x3f6--;
    }
    if ((wk->flag & 1) && wk->field_0x3aa) {
        wk->field_0x3aa--;
    }
    if (wk->field_0x3ac) {
        wk->field_0x3ac--;
    }
    wk->field_0x3f7 = 0;
    if (wk->field_0x3fa) {
        wk->field_0x3fa--;
    }
    Em10_R0_tbl[em->r_no[0]](em);
    if (em->r_no[0] == 0xFF) {
        EmMgr.destroy(em);
        return;
    }
    if (em->motion.field_0xcc & 0x80) {
        wk->flag |= 0x10;
        wk->flag |= 0x1000000;
        em->setStatus(EM_STATUS_3);
    }
    if (wk->flag & 0x800) {
        em->sca.x = 1.0f;
        em->sca.y = 1.0f;
        em->sca.z = 1.0f;
    } else {
        em->sca.x = em->sca.x * 0.9f + wk->field_0xc0.x * 0.1f;
        em->sca.y = em->sca.y * 0.9f + wk->field_0xc0.y * 0.1f;
        em->sca.z = em->sca.z * 0.9f + wk->field_0xc0.z * 0.1f;
    }
    Em10ChainMove(em);
    if (!(wk->flag & 0x400000)) {
        Em10NeckMove(em);
        Em10WaistMove(em);
        Em10SlopeMove(em);
        em->partsWorldCalc();
        Em10ScaleMove(em);
        Em10BreathMove(em);
        partsFixAdjust();
        PartsWorldPosCalc(this);
    }
    if (!(wk->flag & 0x400000)) {
        old_dist = SQRTF(SQ_DIST_XZ(&em->old_pos, &em->pos));
        if ((em->motion.field_0xcc & 0x40) || (wk->flag & 0x10091000)) {
            em->atari_info.flag |= 8;
        } else {
            em->atari_info.flag &= ~8;
        }
        u32 flag = em->atari_info.flag;
        if ((em->motion.field_0xcc & 0x40) || (wk->flag & 0x11000)) {
            em->atari_info.flag &= ~0x100;
        }
        EmAtCheck(em);
        em->atari_info.move();
        if (wk->flag & 0x80000) {
            SatMgr.checkAir(em, 0x1C2810);
        } else {
            SatMgr.check(em, 0);
        }
        em->atari_info.flag = flag;
        dist = SQRTF(SQ_DIST_XZ(&em->pos, &em->old_pos));
        if (dist < old_dist * 0.5f) {
            wk->field_0x364++;
        } else {
            if (wk->field_0x364 > 60) {
                wk->field_0x364 = 60;
            }
            if (wk->field_0x364) {
                wk->field_0x364--;
            }
        }
    }
    CAMERA* cam = &pG->camera;
    int fade = 0;
    if (em->field_0x150) {
        if (em->field_0x150->y < 0.8f) {
            fade = 1;
        }
    } else {
        fade = 1;
    }
    if (cam->pos.y < em->pos.y) {
        fade = 1;
    }
    if ((wk->flag & 0x101B0000) || fade) {
        if (em->field_0x15c_b[0] < 0xF7) {
            em->field_0x15c_b[0] += 8;
        } else {
            em->field_0x15c_b[0] = 0xFF;
        }
    } else {
        if (em->field_0x15c_b[0] > 8) {
            em->field_0x15c_b[0] -= 8;
        } else {
            em->field_0x15c_b[0] = 0;
        }
    }
    switch (em->field_0x4bd) {
    default:
        break;
    case 5:
    case 6:
    case 26:
        if (em->r_no[0] != 1 || em->r_no[1] != 7) {
            EffectEspDelete(0, wk->field_0x3d8, em, NULL);
            EffectEspgenDelete(0, wk->field_0x3d8, em);
            EffectEfmDelete(0, wk->field_0x3d8, em);
        }
        break;
    case 7:
    case 8:
    case 9:
        if (em->r_no[0] != 1 || em->r_no[1] != 8) {
            EffectEspDelete(0, wk->field_0x3d8, em, NULL);
            EffectEspgenDelete(0, wk->field_0x3d8, em);
            EffectEfmDelete(0, wk->field_0x3d8, em);
        }
        break;
    case 10:
    case 11:
        break;
    }
    Em10FuseMove(em);
    if (em->field_0x11d == 6) {
        Em18ClothMove(em, &wk->cloth);
    }
    if (em->field_0x11d == 0x16) {
        Em1fClothMove(em, &wk->cloth);
    }
    if (wk->wep && wk->wep_type == 4 && (wk->flag & 0x80000000) && em->hp > 0 && pG->pl_life > 0) {
        if (wk->field_0x3c8) {
            wk->field_0x3c8--;
            if (wk->field_0x3c8 == 0) {
                wk->field_0x3c8 = 60;
                wk->field_0x38c = SndCall(6, 0x4D, &em->pos, 0, 0, em);
            }
        }
    } else {
        if (wk->field_0x38c) {
            SndStop(wk->field_0x38c, 0);
            wk->field_0x38c = 0;
        }
    }
    if (wk->field_0x254) {
        if (em->r_no[0] != 1 || em->r_no[1] != 9) {
            if (wk->field_0x1d0) {
                MotionSetCore(wk->field_0x254, &wk->field_0x254->motion, (void*)wk->field_0x1d0, NULL, 0, 0, 0);
            }
            wk->field_0x254->atari_info.init(0.0f, 150.0f, -300.0f, 300.0f, 300.0f, 300.0f, 150.0f, 1, 0x2000, 10);
            wk->field_0x254->atari_info.flag &= ~0x100;
            wk->field_0x254->atari_info.flag |= 0x200;
            wk->field_0x254->atari_info.flag |= 0x8;
            EstSet(wk->field_0x254, 0xFFFFFFFF, NULL, NULL, 0x10, 0x16, 0, 0, wk->field_0x254, NULL);
            EstSet(wk->field_0x254, 0xFFFFFFFF, NULL, NULL, 0x10, 0x16, 0, 0, wk->field_0x254, NULL);
            EstSet(wk->field_0x254, 0xFFFFFFFF, NULL, NULL, 0x10, 0x16, 0, 0, wk->field_0x254, NULL);
            wk->field_0x254 = NULL;
        }
    }
    Em10ArrowDisp(em);
    if (wk->field_0x37c) {
        wk->field_0x37c--;
        if (wk->field_0x37c == 0) {
            Em10ParasiteInit(em);
        }
    }
    Em10WaterEffSet(em);
    if (wk->parasite_em && em->hp > 0) {
        if (wk->field_0x3ce) {
            wk->field_0x3ce--;
        } else {
            wk->field_0x3ce = 29;
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x33, 0, 0, em, NULL);
        }
    }
    Em10FootSe(em);
    if (wk->wep_type == 9 && wk->field_0x370 && wk->wep && em->hp > 0) {
        if (wk->field_0x370 < 1000) {
            wk->field_0x370--;
        }
        wk->field_0x3de++;
        if (wk->field_0x3de % 6 == 0) {
            SndCall(8, 0x95, &em->pos, em->id, 0, em);
        }
        if (wk->field_0x370 == 0) {
            wk->field_0x370 = 0;
            cParts* parts = wk->wep->getPartsPtr(0);
            wk->wep->setLost();
            wk->wep = NULL;
            wk->wep_type = 0;
            if (em->hp > 0) {
                em->hp = 0;
                em->r_no[0] = 3;
                em->r_no[1] = 5;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                if ((wk->flag & 0x1000000) || (wk->flag & 0x400000)) {
                    EstSet(NULL, 0xFFFFFFFF, &parts->world, NULL, 0x10, 0x2A, 0, 0, NULL, NULL);
                } else {
                    EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x30, 0, 0, em, NULL);
                }
                SndCall(8, 0x96, &em->pos, em->id, 0, em);
                SndCall(8, 8, &em->pos, em->id, 0, em);
                em->be_flag &= ~0x2;
            }
            em->dmg_info.time = 0;
            PlWepHitCheck2(NULL, &em->pos, &em->pos, 0x13, 2, 6000.0f);
        }
    }
    switch (em->field_0x11d) {
    default:
        wk->field_0x650.field_0x2c &= ~1;
        if (wk->parasite && wk->parasite->parts && wk->parasite->isAlive()) {
            Mtx inv;
            Vec pos;
            cParts* parts = em->getPartsPtr(4);
            PSMTXInverse(parts->field_0x10, inv);
            if (wk->field_0x3fb == 1) {
                parts = wk->parasite->getPartsPtr(9);
            } else {
                parts = wk->parasite->getPartsPtr(0x15);
            }
            PSMTXMultVec(inv, &parts->world, &pos);
            wk->field_0x650.field_0x00 = pos;
            wk->field_0x650.field_0x2c |= 1;
        }
        if (wk->parasite_em && wk->parasite_em->parts && wk->parasite_em->isAlive()) {
            Mtx inv;
            Vec pos;
            cParts* parts = em->getPartsPtr(4);
            PSMTXInverse(parts->field_0x10, inv);
            parts = wk->parasite_em->getPartsPtr(2);
            PSMTXMultVec(inv, &parts->world, &pos);
            wk->field_0x650.field_0x00 = pos;
            wk->field_0x650.field_0x2c |= 1;
        }
        break;
    case 0xA:
    case 0xD:
        wk->field_0x650.field_0x2c |= 1;
        break;
    }
    if (wk->shield) {
        if (em->field_0x4ac & 0x1000000) {
            wk->field_0x4d0.field_0x2c &= ~1;
            wk->field_0x5d0.field_0x2c &= ~1;
        } else {
            wk->field_0x510.field_0x2c &= ~1;
            wk->field_0x610.field_0x2c &= ~1;
        }
    } else {
        wk->field_0x4d0.field_0x2c |= 1;
        wk->field_0x5d0.field_0x2c |= 1;
        wk->field_0x510.field_0x2c |= 1;
        wk->field_0x610.field_0x2c |= 1;
    }
    if (wk->shield && wk->shield->hp <= 0) {
        wk->shield = NULL;
    }
    Em10SawMove(em);
    if ((em->field_0x4ac & 0x40) && !(wk->flag & 0x100) && pG->room_no == 0x206) {
        em->setFindPL();
    }
    if (wk->field_0x24c) {
        if (STA_CK(STATUS_FLAG_25)) {
            wk->field_0x24c->field_0x156 = 0;
        } else {
            wk->field_0x24c->field_0x156 = 1;
        }
    }
}

/* Sets everything of its own work, and the first state by its number in the list. */
static void Em10SetInit(cEm10* em)
{
    if (em->field_0x11d != 6) {
        em->field_0x4c7 = 1;
    }
    EM10_WORK* wk = &em->wk;
    switch (em->field_0x11d) {
    case 2:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 13:
        wk->field_0x3d4 = 2;
        break;
    default:
        wk->field_0x3d4 = Rnd() & 1;
        break;
    }
    wk->field_0x3e1 = em->list_no % 7;
    if (em->field_0x4a4 <= 0.0f) {
        em->field_0x4a4 = 20000.0f;
    }
    wk->flag = 0;
    wk->field_0x3d5 = Rnd() % 5 + 5;
    wk->field_0x3c0 = 0;
    wk->field_0x318 = NULL;
    wk->field_0x31c = NULL;
    wk->field_0x324 = 0;
    wk->field_0x328 = 0.0f;
    wk->field_0x32c = 0.0f;
    wk->field_0x330 = 0.0f;
    wk->field_0x388 = Rnd() % 450 + 150;
    wk->field_0x3c2 = Rnd() % 90 + 90;
    wk->field_0x3c4 = 0;
    wk->field_0x80.x = 0.0f;
    wk->field_0x80.y = 0.0f;
    wk->field_0x80.z = 0.0f;
    wk->field_0x2c4 = 100000000.0f;
    wk->field_0x2cc = 100000000.0f;
    wk->field_0x2d0 = 100000000.0f;
    wk->field_0x2c8 = 100000000.0f;
    wk->field_0x364 = 0;
    wk->field_0x390 = 0;
    wk->field_0x3e2 = 0xFF;
    wk->field_0x3b8 = 0;
    wk->field_0x384 = 0.0f;
    wk->field_0x380 = Rnd() % 150;
    wk->field_0x338 = 1.0f;
    wk->field_0x3b6 = 0;
    wk->field_0x38c = 0;
    wk->field_0x3ba = 0;
    wk->field_0x3d0 = 0;
    wk->field_0x3ea = 2;
    wk->field_0x3eb = 0;
    wk->field_0x340 = 0;
    wk->field_0x3c6 = 0;
    wk->parasite = NULL;
    wk->parasite_em = NULL;
    u32 i;
    for (i = 0; i < 5; i++) {
        wk->parasite_parts[i] = NULL;
    }
    wk->field_0x2d8 = NULL;
    wk->field_0x37c = 0;
    wk->field_0x3ec = 0;
    wk->field_0x3e3 = 0;
    wk->field_0x374 = 0.0f;
    wk->field_0x3ed = 0;
    wk->field_0x3ee = 0;
    wk->field_0x3ef = 0;
    wk->field_0x3f0 = Rnd() % 3 + 2;
    wk->field_0x3dd = 0;
    wk->field_0x370 = 0;
    wk->field_0x3ce = 0;
    wk->field_0x3b4 = 0;
    wk->field_0x3f1 = 0;
    wk->goto_switch = NULL;
    wk->ctrl14 = NULL;
    wk->gondola = NULL;
    wk->field_0x3f3 = 0;
    wk->field_0x3f4 = 0;
    wk->field_0x3aa = 450;
    wk->field_0x3ca = Rnd() % 150 + 150;
    wk->field_0x3f5 = 0;
    wk->field_0x2e0 = NULL;
    wk->gatling = NULL;
    wk->field_0x3ae = 0;
    wk->field_0x3b0 = 0;
    wk->field_0x3f6 = 0;
    wk->field_0x3f8 = 0;
    wk->field_0x3e0 = 0;
    wk->field_0x398 = 0;
    wk->point_set = 0;
    wk->chain = NULL;
    wk->chain2 = NULL;
    for (i = 0; i < 3; i++) {
        wk->evt_mot[i] = 0;
        wk->evt_seq[i] = 0;
    }
    if (em->field_0x11d == 0x17 || em->field_0x11d == 0x19) {
        if (em->field_0x11d == 0x17) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x8E, 0x800, wk->field_0x3d7, em, NULL);
        } else {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x8F, 0x800, wk->field_0x3d7, em, NULL);
        }
    } else {
        if (GetEm10EyeEffectEnable()) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0, 0x35, 0x800, wk->field_0x3d7, em, NULL);
        }
    }
    if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
        Vec pos;
        Vec ang;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        wk->parasite = (cObj16*)SetObj16((u32)EmMotion(em, 551), (u32)EmMotion(em, 552), em, em, 0x24, 4, &pos, &ang);
        if (wk->parasite) {
            wk->parasite->setMotData((u32)EmMotion(em, 553), (u32)EmMotion(em, 553), (u32)EmMotion(em, 553), (u32)EmMotion(em, 553),
                                     (u32)EmMotion(em, 553), (u32)EmMotion(em, 553), (u32)EmMotion(em, 553), (u32)EmMotion(em, 554),
                                     (u32)EmMotion(em, 554), (u32)EmMotion(em, 553), (u32)EmMotion(em, 553));
        }
    }
    switch (em->field_0x4bd) {
    case 0x14:
    case 0x15:
        break;
    default:
        if (wk->wep_type == 7) {
            wk->wep->setEffAlways(0x10, 0x14);
            wk->wep->setEffFall(0x10, 0x1C);
        }
        if (wk->wep_type == 8 && wk->wep) {
            EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1F, 0, wk->field_0x3d9, wk->wep, NULL);
        }
    }
    if (em->field_0x4bd == 0x1D) {
        wk->field_0x3ee = 1;
    }
    if (em->field_0x4bd == 0x21) {
        wk->field_0x3ef = 1;
    }
    if ((em->field_0x4ac & 0x40) && pG->room_no == 0x206) {
        em->setFindPL();
    }
    switch (em->field_0x4bd) {
    case 0:
    default:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        if (em->field_0x11d == 6) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        switch (em->field_0x4ca) {
        default:
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        case 1:
        case 3:
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    case 0xE:
    case 0x1D:
    case 0x21:
        Em10SetWalkMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->setFindPL();
        wk->field_0x3e1 = Rnd() % 11;
        em->r_no[0] = 1;
        em->r_no[1] = 0x10;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x1B:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 5;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x2:
    case 0x3:
    case 0x4:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 6;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x5:
    case 0x6:
    case 0x1A:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x7:
    case 0x8:
    case 0x9:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 8;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0xA:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 8;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0xB:
        if (wk->field_0x1c4 && wk->field_0x1c8) {
            wk->field_0x254 = SetObj12(wk->field_0x1c4, wk->field_0x1c8, &em->pos, &em->ang);
        }
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 9;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0xC:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0xA;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x2F:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0xA;
        em->r_no[2] = 2;
        em->r_no[3] = 0;
        break;
    case 0xD:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0xB;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0xF:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x18;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x10:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x18;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        break;
    case 0x11:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x1A;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        break;
    case 0x13:
        Em10SetStandMotion(em, 0);
        em->clearStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x14:
        Em10SetStandMotion(em, 0);
        em->clearStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 3;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x15:
        Em10SetStandMotion(em, 0);
        em->clearStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x16:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x19;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x17:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x19;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        break;
    case 0x18:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x47;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x19:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x48;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x1C:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x49;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x1E:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x4A;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x30:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x4B;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x1F:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x4C;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x20:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x4D;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x22:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x4E;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x23:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x4F;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x24:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x50;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x25:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x50;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        break;
    case 0x2B:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x50;
        em->r_no[2] = 0;
        em->r_no[3] = 2;
        break;
    case 0x26:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x51;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x27:
        wk->ctrl14 = (cCtrl14*)GetCtrlDragon(0);
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->atari_info.offOba();
        em->atari_info.offSca();
        em->r_no[0] = 1;
        em->r_no[1] = 0x52;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x28:
        wk->ctrl14 = (cCtrl14*)GetCtrlDragon(1);
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->atari_info.offOba();
        em->atari_info.offSca();
        em->r_no[0] = 1;
        em->r_no[1] = 0x53;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x29:
        wk->ctrl14 = (cCtrl14*)GetCtrlDragon(2);
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->atari_info.offOba();
        em->atari_info.offSca();
        em->r_no[0] = 1;
        em->r_no[1] = 0x54;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x2A:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x55;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x2C:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x56;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x31:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x56;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        break;
    case 0x2D:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x57;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x2E:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x58;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x32:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x5A;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x33:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x5B;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x34:
        Em10SetStandMotion(em, 0);
        em->clearStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x5C;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x35:
        Em10SetStandMotion(em, 0);
        em->clearStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x5E;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x36:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x60;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x37:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x61;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x38:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x62;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x39:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x63;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x3A:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x64;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x3B:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->sca.x = 1.0f;
        em->sca.y = 1.0f;
        em->sca.z = 1.0f;
        wk->field_0xc0.x = 1.0f;
        wk->field_0xc0.y = 1.0f;
        wk->field_0xc0.z = 1.0f;
        em->r_no[0] = 1;
        em->r_no[1] = 0x66;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x3C:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x68;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x3D:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x69;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x41:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x6E;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x3E:
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x6A;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 0x3F: {
        int frame = (*(u16*)EmMotion(em, 103) & 0x3FFF) - 1;
        MotionSetCore(em, &em->motion, EmMotion(em, 103), NULL, 0, 1, frame);
        em->hp = 0;
        em->clearStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x6B;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
    case 0x40:
        wk->flag |= 0x100;
        Em10SetStandMotion(em, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0x6C;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
    if (em->field_0x11d == 6) {
        em->clearStatus(EM_STATUS_5);
    }
    switch (em->field_0x11d) {
    default:
        break;
        break; /* FAKE: without optimisation the game leaves the switch twice here */
    case 2:
        Em10ChainInit2(em);
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
        break;
    case 10:
    case 13:
        Em10ChainInit(em);
        break;
        break; /* FAKE: without optimisation the game leaves the switch twice here */
    }
}

static void Em10_R0_Init(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float scale;

    if (!Em10_set_func) {
        em->r_no[0] = 0xFF;
        return;
    }
    Em10_set_func(em);
    EspDataLoad((u32)EmMotion(em, 4), 0x10, ESP_DATALOAD_FLG_0);
    if (!Em10ModelInit(em)) {
        em->r_no[0] = 0xFF;
        return;
    }
    switch (em->list_no & 0xF) {
    default:
        scale = fRand1_1() * 0.01f + 1.03f;
        break;
    case 0:
        scale = fRand1_1() * 0.01f + 1.01f;
        break;
    case 4:
        scale = fRand1_1() * 0.01f + 1.01f;
        break;
    case 7:
        scale = 1.1f;
        break;
    case 9:
        scale = fRand1_1() * 0.01f + 1.01f;
        break;
    case 11:
        scale = fRand1_1() * 0.01f + 1.01f;
        break;
    }
    if (em->field_0x11d == 6) {
        scale = 1.05f;
    }
    if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
        scale = 1.25f;
    }
    if (em->field_0x11d == 2) {
        scale = 1.25f;
    }
    if (em->field_0x11d == 0x16) {
        scale = 1.3f;
    }
    if (em->field_0x11d == 0x18) {
        scale = 1.2f;
    }
    switch (em->field_0x11d) {
    case 0xB:
    case 0xC:
        scale = 1.0f;
        break;
    }
    em->sca.x = scale;
    em->sca.y = scale;
    em->sca.z = scale;
    wk->field_0xc0 = em->sca;
    em->field_0x314 = (s32)Em10_parts_tbl;
    switch (em->field_0x11d) {
    default:
        break;
    case 6:
        Em18ClothSet(em, &wk->cloth, 0);
        break;
    case 2:
        break;
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 23:
    case 24:
    case 25:
        break;
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
        break;
    case 22:
        Em1fClothSet(em, &wk->cloth);
        break;
    }
    wk->ctrl11 = GetCtrlCtrl11();
    wk->ctrl12 = GetCtrlCtrl12();
    wk->field_0x10 = em->pos;
    wk->field_0x298 = em->ang.y;
    if (pG->room_no == 0x301 && em->list_no == 0x12) {
        wk->field_0x20.x = 0.0f;
        wk->field_0x20.y = 0.0f;
        wk->field_0x20.z = 0.0f;
    } else {
        wk->field_0x20 = wk->field_0x10;
    }
    wk->field_0x3cc = em->field_0x4bd;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 2);
    em->setTarget(2, 0.0f, 0.0f, 0.0f);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 400.0f, 250.0f, 250.0f, 800.0f, 1, 0x2000, 10);
    if (em->field_0x11d == 6) {
        em->atari_info.flag |= 4;
        em->setStatus(EM_STATUS_B);
    }
    em->state.SetLightIgnore(1);
    if (em->field_0x11d == 6) {
        em->setStatus(EM_STATUS_1);
    }
    if (em->field_0x11d == 6) {
        em->hp = 1;
    }
    if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
        YarareInit(em, 0.0f, 300.0f, 50.0f, 150.0f, 110.0f, 3, 5);
    } else {
        YarareInit(em, 0.0f, 0.0f, 0.0f, 160.0f, 110.0f, 5, 1);
    }
    YarareAdd(em, &wk->field_0x410, 0.0f, -30.0f, 0.0f, 210.0f, 290.0f, 2, 1);
    switch (em->field_0x11d) {
    case 7:
    case 8:
    case 9:
    case 11:
    case 12:
        YarareAdd(em, &wk->field_0x450, -20.0f, -400.0f, 0.0f, 180.0f, 400.0f, 0x14, 1);
        YarareAdd(em, &wk->field_0x490, 20.0f, -400.0f, 0.0f, 180.0f, 400.0f, 0x18, 1);
        break;
    default:
        YarareAdd(em, &wk->field_0x450, -20.0f, -400.0f, 0.0f, 150.0f, 400.0f, 0x14, 1);
        YarareAdd(em, &wk->field_0x490, 20.0f, -400.0f, 0.0f, 150.0f, 400.0f, 0x18, 1);
    }
    if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
        YarareAdd(em, &wk->field_0x4d0, -300.0f, 0.0f, 0.0f, 100.0f, 250.0f, 9, 3);
        YarareAdd(em, &wk->field_0x510, 50.0f, 0.0f, 0.0f, 100.0f, 250.0f, 0xF, 3);
    } else {
        YarareAdd(em, &wk->field_0x4d0, -350.0f, 0.0f, 0.0f, 100.0f, 350.0f, 9, 3);
        YarareAdd(em, &wk->field_0x510, 0.0f, 0.0f, 0.0f, 100.0f, 350.0f, 0xF, 3);
    }
    switch (em->field_0x11d) {
    case 7:
    case 8:
    case 9:
    case 11:
    case 12:
        YarareAdd(em, &wk->field_0x550, -20.0f, -300.0f, 0.0f, 200.0f, 300.0f, 0x13, 1);
        YarareAdd(em, &wk->field_0x590, 20.0f, -300.0f, 0.0f, 200.0f, 300.0f, 0x17, 1);
        break;
    default:
        YarareAdd(em, &wk->field_0x550, -20.0f, -300.0f, 0.0f, 170.0f, 300.0f, 0x13, 1);
        YarareAdd(em, &wk->field_0x590, 20.0f, -300.0f, 0.0f, 170.0f, 300.0f, 0x17, 1);
    }
    YarareAdd(em, &wk->field_0x5d0, -300.0f, 0.0f, 0.0f, 120.0f, 300.0f, 8, 3);
    YarareAdd(em, &wk->field_0x610, 0.0f, 0.0f, 0.0f, 120.0f, 300.0f, 0xE, 3);
    if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
        YarareAdd(em, &wk->field_0x650, 0.0f, 50.0f, 0.0f, 200.0f, 0.0f, 0x25, 1);
    } else {
        YarareAdd(em, &wk->field_0x650, 0.0f, 0.0f, 0.0f, 300.0f, 0.0f, 5, 0);
    }
    wk->field_0x3d6 = 0x2C;
    wk->field_0x3d7 = 0x2D;
    wk->field_0x3d8 = 0x2E;
    wk->field_0x3d9 = 0x2F;
    wk->field_0x3da = 0x30;
    if (pG->stage == 1 && pG->room == 0 && em->list_no == 0) {
        em->be_flag |= 0x10000;
    }
    switch (em->field_0x4bd) {
    default:
        break;
    case 2:
    case 3:
    case 4:
    case 0x18:
    case 0x19:
    case 0x1C:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2C:
    case 0x2D:
    case 0x31:
    case 0x34:
        em->be_flag |= 0x10000;
        break;
    }
    Em10SetInit(em);
    if (em->field_0x11d == 6) {
        em->be_flag |= 0x10000;
    }
    if (pG->room_no == 0x208 && (em->field_0x4ac & 0x40)) {
        em->be_flag |= 0x10000;
    }
    if (DBG_CK(DEBUG_FLAG_76)) {
        em->field_0x4ac &= ~0x100000;
    }
    switch (em->field_0x4bd) {
    default:
        em->motion.state |= 0x2200000;
        break;
    case 2:
    case 3:
    case 4:
        em->motion.state |= 0x2000000;
        break;
    }
    em->field_0x3b4 = 1;
    MotionMove(em, NULL);
    Em10_R0_Move(em);
}

static void Em10_R0_Move(cEm10* em)
{
    Em10_R1_tbl[em->r_no[1] * 2](em);
    Em10_R1_tbl[em->r_no[1] * 2 + 1](em);
}

static void Em10_R1_ck_none(cEm10* em)
{
}

static void Em10_R1_ck_00(cEm10* em)
{
}

static void Em10_R1_00(cEm10* em)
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

static void Em10_R1_01(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;
    void* mot0;
    void* mot1;
    u32 flag;

    if ((wk->flag & 0x100) && em->r_no[2] == 0 && wk->pl_ang > 1.5707964f) {
        em->r_no[2] = 2;
    }
    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0xA);
        em->r_no[2]++;
    case 1:
        if (wk->flag & 0x100) {
            wk->flag |= 0x40000;
        }
        if (wk->flag & 0x100) {
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 0.024543693f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        } else if (em->field_0x4ac & 8) {
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 3.1415927f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->pl_dist < 2.5e9f || (em->field_0x4ac & 0x40) || pG->room_no == 0x320) {
            wk->flag &= ~0x400000;
            if (!(em->be_flag & 2)) {
                em->dmg_info.time = 0;
                em->be_flag |= 2;
            }
            em->field_0x188 = 1.0f;
            em->atari_info.flag |= 0x300;
            MotionMove(em, NULL);
            if (Em10LostCk(em)) {
                return;
            }
            if (wk->flag & 0x100) {
                if (wk->field_0x2cc < em->field_0x4a4) {
                    Em10NextAct(em);
                    break;
                }
                if (em->field_0x4ac & 0x40) {
                    Em10NextAct(em);
                    break;
                }
                if (wk->flag & 0x08000000) {
                    Em10NextAct(em);
                    break;
                }
            } else if (Em10FindCk(em, 0)) {
                break;
            }
            if (em->field_0x4ac & 1) {
                em->setFindPL();
            }
        } else {
            if (em->field_0x188 > 0.0f) {
                em->field_0x188 -= 0.1f;
            } else {
                wk->flag |= 0x400000;
                em->be_flag &= ~0x2;
                em->field_0x188 = 0.0f;
                em->dmg_info.time = 0x80;
                em->atari_info.flag &= ~0x300;
            }
        }
        if (em->field_0x11d == 6) {
            em->setFindPL();
            wk->flag |= 0x40000;
            break;
        }
        break;
    case 2:
        mot0 = EmMotion(em, 24);
        mot1 = EmMotion(em, 25);
        flag = 1;
        if (wk->field_0x2b8 < 0.0f) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        if (wk->shield) {
            mot0 = EmMotion(em, 364);
            mot1 = EmMotion(em, 365);
            if (em->field_0x4ac & 0x01000000) {
                flag = 0x41;
            } else {
                flag = 1;
            }
        }
        if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
            mot0 = EmMotion(em, 278);
            mot1 = EmMotion(em, 279);
        }
        MotionSetCore(em, &em->motion, mot0, mot1, 0xA, flag, 0);
        wk->field_0xf8 = em->ang.y + 3.1415927f;
        wk->timer = 0x3C;
        em->r_no[2]++;
    case 3:
        if (em->motion.field_0xcc & 8) {
            ang = Muku(&em->pos, &pPL->pos, wk->field_0xf8, 0.09817477f);
            wk->field_0xf8 += ang;
            wk->field_0xf8 = LIMIT_ANGLE(wk->field_0xf8);
            em->ang.y += ang;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL) != 0) {
            em->r_no[2] = 0;
            break;
        }
        if (Em10AttackCk(em, 0)) {
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
    Em10ActBtnCk3(em);
}

static void Em10_R1_02(cEm10* em)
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

static void Em10_R1_03(cEm10* em)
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

static void Em10_R1_04(cEm10* em)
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

static void Em10_R1_4A(cEm10* em)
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

static void Em10_R1_4B(cEm10* em)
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

static void Em10_R1_51(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0);
        wk->timer = 10;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (Em10FindCk(em, 1)) {
            break;
        }
        if (!(wk->flag & 0x100) && wk->field_0x340 == 0) {
            break;
        }
        if (wk->timer) {
            wk->timer--;
            break;
        }
        if (Em10LostCk(em)) {
            break;
        }
        Em10NextAct(em);
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_52(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Mtx mat;
    Mtx inv;
    Vec pos;
    Vec seat;
    float add;
    float ang;
    float dir;
    float height;

    em->atari_info.offOba();
    em->atari_info.offSca();
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        wk->ctrl14->getBaseMtx(mat, 1);
        seat.x = 0.0f;
        seat.y = -1000.0f;
        seat.z = -1000.0f;
        PSMTXMultVec(mat, &seat, &em->pos);
        em->dmg_info.time = 30;
        MotionSetCore(em, &em->motion, EmMotion(em, 174), EmMotion(em, 175), 3, 5, 0);
        wk->timer = 90;
        wk->field_0x100 = 0;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->ctrl14) {
            wk->ctrl14->getBaseMtx(mat, 1);
            seat.x = 0.0f;
            seat.y = -1000.0f;
            seat.z = 2000.0f;
            PSMTXMultVec(mat, &seat, &seat);
            if (wk->field_0x100) {
                if (wk->timer) {
                    wk->timer--;
                    PosToPos(&em->pos, &seat, &em->pos, 0.1f);
                } else {
                    em->r_no[2]++;
                    break;
                }
            } else {
                float dis = SQ_DIST_XZ(&em->pos, &seat);
                if (dis < 10000.0f) {
                    Em10SetStandMotion(em, 10);
                    wk->field_0x100 = 1;
                    if (wk->ctrl14) {
                        wk->ctrl14->setFire();
                    }
                }
            }
        }
        break;
    case 2:
        Em10SetStandMotion(em, 10);
        wk->timer = 90;
        em->r_no[2]++;
    case 3:
        if (wk->ctrl14) {
            wk->ctrl14->getBaseMtx(mat, 1);
            seat.x = 0.0f;
            seat.y = -1000.0f;
            seat.z = 2000.0f;
            PSMTXMultVec(mat, &seat, &em->pos);
            wk->ctrl14->getBaseMtx(mat, 0);
            PSMTXInverse(mat, inv);
            PSMTXMultVec(inv, &pPL->pos, &pos);
            add = pos.x;
            if (add > 50.0f) {
                add = 50.0f;
            }
            if (add < -50.0f) {
                add = -50.0f;
            }
            wk->ctrl14->addWidth(add);
            pos.y += 2000.0f;
            add = pos.y;
            height = ABSF(add);
            if (pG->rank < 4) {
                if (add > 25.0f) {
                    add = 25.0f;
                }
                if (add < -25.0f) {
                    add = -25.0f;
                }
            } else {
                if (add > 50.0f) {
                    add = 50.0f;
                }
                if (add < -50.0f) {
                    add = -50.0f;
                }
            }
            wk->ctrl14->addHeight(add);
            wk->ctrl14->getPos(&pos);
            ang = wk->ctrl14->getDir();
            if (pG->rank < 4) {
                dir = Muku(&pos, &pPL->pos, ang, 0.0007669904f);
            } else {
                dir = Muku(&pos, &pPL->pos, ang, 0.0015339808f);
            }
            wk->ctrl14->addDir(dir);
            if (wk->timer) {
                wk->timer--;
            } else if (height < 150.0f) {
                ang = Muku(&em->pos, &pPL->pos, em->ang.y, 3.1415927f);
                dir = ABSF(ang);
                if (dir < 0.5235988f) {
                    float dis = SQ_DIST(&em->pos, &pPL->pos);
                    if (dis < 4e8f) {
                        em->r_no[2]++;
                        break;
                    }
                }
            }
        }
        MotionMove(em, NULL);
        break;
    case 4:
        Em10SetStandMotion(em, 0);
        wk->timer = 150;
        wk->field_0x100 = 0;
        wk->ctrl14->setFire();
        wk->field_0xf8 = 0.0f;
        wk->field_0xfc = wk->ctrl14->getDir2();
        wk->field_0xe8 = 30;
        wk->field_0xec = 15;
        em->r_no[2]++;
    case 5:
        if (wk->ctrl14) {
            wk->ctrl14->getBaseMtx(mat, 1);
            seat.x = 0.0f;
            seat.y = -1000.0f;
            seat.z = 2000.0f;
            PSMTXMultVec(mat, &seat, &em->pos);
            if (wk->timer > 30) {
                if (wk->field_0xe8) {
                    wk->field_0xe8--;
                } else {
                    dir = SINF(wk->field_0xf8) * 0.19634955f;
                    wk->ctrl14->setDir(wk->field_0xfc + dir);
                    wk->field_0xf8 += 0.06981317f;
                    if (wk->field_0xec) {
                        wk->field_0xec--;
                    } else {
                        Em10DownPLCk(em);
                    }
                }
            }
        }
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[2] = 2;
        }
        break;
    }
    if (em->hp <= 0) {
        wk->field_0x33c = em->ang.y;
        if (Rnd() & 1) {
            wk->field_0x33c += 1.5707964f;
        } else {
            wk->field_0x33c -= 1.5707964f;
        }
        wk->field_0x33c = LIMIT_ANGLE(wk->field_0x33c);
        em->r_no[0] = 2;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        return;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_53(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Mtx mat;
    Mtx inv;
    Vec pos;
    Vec seat;
    float add;
    float ang;
    float dir;
    float height;

    em->atari_info.offOba();
    em->atari_info.offSca();
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        wk->ctrl14->getBaseMtx(mat, 1);
        seat.x = 0.0f;
        seat.y = -1000.0f;
        seat.z = -1000.0f;
        PSMTXMultVec(mat, &seat, &em->pos);
        em->dmg_info.time = 30;
        MotionSetCore(em, &em->motion, EmMotion(em, 174), EmMotion(em, 175), 3, 5, 0);
        wk->timer = 90;
        wk->field_0x100 = 0;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->ctrl14) {
            wk->ctrl14->getBaseMtx(mat, 1);
            seat.x = 0.0f;
            seat.y = -1000.0f;
            seat.z = 2000.0f;
            PSMTXMultVec(mat, &seat, &seat);
            if (wk->field_0x100) {
                if (wk->timer) {
                    wk->timer--;
                    PosToPos(&em->pos, &seat, &em->pos, 0.1f);
                } else {
                    em->r_no[2]++;
                    break;
                }
            } else {
                float dis = SQ_DIST_XZ(&em->pos, &seat);
                if (dis < 10000.0f) {
                    Em10SetStandMotion(em, 10);
                    wk->field_0x100 = 1;
                    if (wk->ctrl14) {
                        wk->ctrl14->setFire();
                    }
                }
            }
        }
        break;
    case 2:
        Em10SetStandMotion(em, 10);
        wk->timer = 90;
        em->r_no[2]++;
    case 3:
        if (wk->ctrl14) {
            wk->ctrl14->getBaseMtx(mat, 1);
            seat.x = 0.0f;
            seat.y = -1000.0f;
            seat.z = 2000.0f;
            PSMTXMultVec(mat, &seat, &em->pos);
            wk->ctrl14->getBaseMtx(mat, 0);
            PSMTXInverse(mat, inv);
            PSMTXMultVec(inv, &pPL->pos, &pos);
            add = pos.x;
            if (add > 50.0f) {
                add = 50.0f;
            }
            if (add < -50.0f) {
                add = -50.0f;
            }
            wk->ctrl14->addWidth(add);
            pos.y += 2000.0f;
            add = pos.y;
            height = ABSF(add);
            if (pG->rank < 4) {
                if (add > 25.0f) {
                    add = 25.0f;
                }
                if (add < -25.0f) {
                    add = -25.0f;
                }
            } else {
                if (add > 50.0f) {
                    add = 50.0f;
                }
                if (add < -50.0f) {
                    add = -50.0f;
                }
            }
            if (pPL->pos.x > -32000.0f) {
                add = 50.0f;
                if (wk->timer < 30) {
                    wk->timer = 30;
                }
            }
            wk->ctrl14->addHeight(add);
            wk->ctrl14->getPos(&pos);
            ang = wk->ctrl14->getDir();
            if (pG->rank < 4) {
                dir = Muku(&pos, &pPL->pos, ang, 0.0007669904f);
            } else {
                dir = Muku(&pos, &pPL->pos, ang, 0.0015339808f);
            }
            wk->ctrl14->addDir(dir);
            if (wk->timer) {
                wk->timer--;
            } else if (height < 150.0f) {
                ang = Muku(&em->pos, &pPL->pos, em->ang.y, 3.1415927f);
                dir = ABSF(ang);
                if (dir < 0.5235988f) {
                    float dis = SQ_DIST(&em->pos, &pPL->pos);
                    if (dis < 4e8f) {
                        em->r_no[2]++;
                        break;
                    }
                }
            }
        }
        MotionMove(em, NULL);
        break;
    case 4:
        Em10SetStandMotion(em, 0);
        wk->timer = 150;
        wk->field_0x100 = 0;
        wk->ctrl14->setFire();
        wk->field_0xf8 = 0.0f;
        wk->field_0xfc = wk->ctrl14->getDir2();
        wk->field_0xe8 = 30;
        wk->field_0xec = 15;
        em->r_no[2]++;
    case 5:
        if (wk->ctrl14) {
            wk->ctrl14->getBaseMtx(mat, 1);
            seat.x = 0.0f;
            seat.y = -1000.0f;
            seat.z = 2000.0f;
            PSMTXMultVec(mat, &seat, &em->pos);
            if (wk->timer > 30) {
                if (wk->field_0xe8) {
                    wk->field_0xe8--;
                } else {
                    dir = SINF(wk->field_0xf8) * 0.19634955f;
                    wk->ctrl14->setDir(wk->field_0xfc + dir);
                    wk->field_0xf8 += 0.06981317f;
                    if (wk->field_0xec) {
                        wk->field_0xec--;
                    } else {
                        Em10DownPLCk(em);
                    }
                }
            }
        }
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[2] = 2;
        }
        break;
    }
    if (em->hp <= 0) {
        wk->field_0x33c = em->ang.y;
        if (Rnd() & 1) {
            wk->field_0x33c += 1.5707964f;
        } else {
            wk->field_0x33c -= 1.5707964f;
        }
        wk->field_0x33c = LIMIT_ANGLE(wk->field_0x33c);
        em->r_no[0] = 2;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        return;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_54(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Mtx mat;
    Mtx inv;
    Vec pos;
    Vec seat;
    float add;
    float ang;
    float dir;
    float height;

    em->atari_info.offOba();
    em->atari_info.offSca();
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0);
        wk->timer = 90;
        em->r_no[2]++;
    case 1:
        if (wk->ctrl14) {
            wk->ctrl14->getBaseMtx(mat, 1);
            seat.x = 0.0f;
            seat.y = -1000.0f;
            seat.z = 2000.0f;
            PSMTXMultVec(mat, &seat, &em->pos);
            wk->ctrl14->getBaseMtx(mat, 0);
            PSMTXInverse(mat, inv);
            PSMTXMultVec(inv, &pPL->pos, &pos);
            pos.y += 2000.0f;
            add = pos.y;
            height = ABSF(add);
            if (add > 200.0f) {
                add = 200.0f;
            }
            if (add < -200.0f) {
                add = -200.0f;
            }
            if (pPL->pos.x > -53000.0f && RMF_CK(0) == 0) {
                add = 200.0f;
                if (wk->timer < 100) {
                    wk->timer = 100;
                }
                wk->ctrl14->resetDir();
            } else if (pPL->pos.x > -31000.0f) {
                em->dmg_info.time = 2;
                add = 200.0f;
                if (wk->timer < 100) {
                    wk->timer = 100;
                }
                wk->ctrl14->resetDir();
            } else {
                wk->ctrl14->getPos(&pos);
                ang = wk->ctrl14->getDir();
                dir = Muku(&pos, &pPL->pos, ang, 0.0061359233f);
                wk->ctrl14->addDir(dir);
            }
            wk->ctrl14->addHeight(add);
            if (wk->timer) {
                wk->timer--;
            } else if (height < 150.0f) {
                ang = Muku(&em->pos, &pPL->pos, em->ang.y, 3.1415927f);
                dir = ABSF(ang);
                if (dir < 1.1170107f) {
                    float dis = SQ_DIST(&em->pos, &pPL->pos);
                    if (dis < 4e8f) {
                        em->r_no[2]++;
                        break;
                    }
                }
            }
        }
        MotionMove(em, NULL);
        break;
    case 2:
        Em10SetStandMotion(em, 0);
        wk->timer = 150;
        wk->field_0x100 = 0;
        wk->ctrl14->setFire();
        wk->field_0xf8 = 0.0f;
        wk->field_0xfc = wk->ctrl14->getDir2();
        wk->field_0xe8 = 30;
        wk->field_0xec = 15;
        em->r_no[2]++;
    case 3:
        if (wk->ctrl14) {
            wk->ctrl14->getBaseMtx(mat, 1);
            seat.x = 0.0f;
            seat.y = -1000.0f;
            seat.z = 2000.0f;
            PSMTXMultVec(mat, &seat, &em->pos);
            if (wk->timer > 30) {
                if (wk->field_0xe8) {
                    wk->field_0xe8--;
                } else {
                    dir = SINF(wk->field_0xf8) * 0.19634955f;
                    wk->ctrl14->setDir(wk->field_0xfc + dir);
                    wk->field_0xf8 += 0.06981317f;
                    if (wk->field_0xec) {
                        wk->field_0xec--;
                    } else {
                        Em10DownPLCk(em);
                    }
                }
            }
        }
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[2] = 0;
        }
        break;
    }
    if (em->hp <= 0) {
        wk->field_0x33c = em->ang.y;
        if (Rnd() & 1) {
            wk->field_0x33c += 1.5707964f;
        } else {
            wk->field_0x33c -= 1.5707964f;
        }
        wk->field_0x33c = LIMIT_ANGLE(wk->field_0x33c);
        em->r_no[0] = 2;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        return;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_55(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0);
        wk->timer = 150;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->pos.y < pPL->pos.y + 2000.0f) {
            Em10NextAct(em);
            break;
        }
        if (!(em->field_0x4ac & 1)) {
            wk->timer = 0;
            break;
        }
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[2]++;
            break;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 156), EmMotion(em, 157), 30, 1, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
            break;
        }
        if ((em->motion.field_0xcc & 1) && wk->goto_switch) {
            wk->goto_switch->setClose();
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_61(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->field_0x4ac & 1) {
            wk->field_0xa0 = em->pos;
            em->field_0x4bd = 0;
            wk->flag |= 0x10080000;
            em->r_no[0] = 1;
            em->r_no[1] = 0x43;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_62(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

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
        em->r_no[2]++;
    case 3:
        em->dmg_info.time = 10;
        MotionMove(em, NULL);
        if (Em10DropCk(em)) {
            wk->field_0xa0 = em->pos;
            em->field_0x4bd = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_63(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cModelInfo* info;

    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0);
        em->be_flag &= ~0x2;
        em->hp = 0;
        for (info = em->model_info; info; info = info->next_info) {
            info->color.r = 0x80;
            info->color.g = 0x30;
            info->color.b = 0x30;
        }
        if (wk->field_0x24c) {
            wk->field_0x24c->setBurn();
        }
        wk->field_0xe8 = 10;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->field_0x4ac & 1) {
            em->be_flag |= 2;
            em->hp = em->max_hp;
            SndCall(6, 3, &em->pos, 0, 0, em);
            if (wk->timer) {
                wk->timer--;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x39;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_56(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cObjGondola* gondola;
    float frame;
    cParts* parts;
    Vec pos;
    Vec dir;

    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0);
        wk->timer = 90;
        em->atari_info.offOba();
        em->atari_info.offSca();
        em->hp = 1;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->field_0x344 == 0) {
            break;
        }
        if (wk->field_0x348 == 0) {
            break;
        }
        if (wk->field_0x34c == 0) {
            break;
        }
        gondola = Em10GetGondola(em);
        if (gondola == NULL) {
            break;
        }
        if (em->field_0x4bd == 0x2C) {
            frame = 682.0f;
        } else {
            frame = 1286.0f;
        }
        if (gondola->motion.field_0xd4 == frame) {
            wk->gondola = gondola;
            em->r_no[2]++;
            break;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, (void*)wk->field_0x344, NULL, 3, 1, 0);
        wk->timer = 10;
        em->r_no[2]++;
    case 3:
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->flag |= 0x100000;
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            break;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, (void*)wk->field_0x348, NULL, 3, 1, 0);
        if (wk->gondola) {
            wk->gondola->setVib();
            if (pG->pl_life > 0 && pG->sub_life > 0) {
                SetPlDamage(em, Em10PlDamage_01);
            }
            if (pSUB && pSUB->hp > 0) {
                SetSubDamage(em, Em10SubDamage);
            }
        }
        SndCall(6, 0xC, &em->pos, 0, 0, em);
        em->r_no[2]++;
    case 5:
        wk->flag |= 0x100000;
        if (wk->gondola) {
            parts = wk->gondola->getPartsPtr(1);
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(parts->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            pos.x = 51.9f;
            pos.y = -2757.56f;
            pos.z = -1419.8f;
            PSMTXMultVec(parts->field_0x10, &pos, &em->pos);
            if (em->motion.field_0xd4 > 41.7f && em->motion.field_0xd4 < 42.3f) {
                SndCall(6, 0xD, &em->pos, 0, 0, em);
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 1, 2, 0, 0, em, NULL);
            }
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            break;
        }
        break;
    case 6:
        MotionSetCore(em, &em->motion, (void*)wk->field_0x34c, NULL, 3, 5, 0);
        wk->timer = 5;
        em->r_no[2]++;
    case 7:
        wk->flag |= 0x100000;
        if (wk->gondola) {
            parts = wk->gondola->getPartsPtr(1);
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(parts->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            pos.x = 51.9f;
            pos.y = -2757.56f;
            pos.z = -1419.8f;
            PSMTXMultVec(parts->field_0x10, &pos, &em->pos);
        }
        MotionMove(em, NULL);
        if (em->motion.field_0xd4 > 32.7f && em->motion.field_0xd4 < 33.3f) {
            if (pG->pl_life > 0) {
                SndCall(6, 0xD, &em->pos, 0, 0, em);
            }
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 1, 2, 0, 0, em, NULL);
        }
        if (wk->timer && em->motion.field_0xd4 > 32.7f && em->motion.field_0xd4 < 33.3f && wk->gondola) {
            wk->timer--;
            if (wk->timer > 0) {
                wk->gondola->setDamage();
                wk->gondola->setVib();
            } else {
                wk->gondola->setBreak();
                wk->gondola->setVib();
                if (pG->pl_life > 0) {
                    SetPlDamage(em, Em10PlDamage_01);
                    pPL->r_no[3] = 1;
                }
                if (pSUB && pSUB->hp > 0) {
                    SetSubDamage(em, Em10SubDamage);
                    pSUB->r_no[3] = 1;
                }
                em->dmg_info.time = 0x80;
            }
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_57(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec tower = { 26400.0f, 10279.0f, -32116.0f };
    cParts* parts;
    Vec target;
    float len;
    float rate;
    Vec vec;
    float dis;
    u32 flag;

    parts = pPL->getPartsPtr(0);
    PSVECSubtract(&parts->world, &parts->field_0xb0, &vec);
    len = SQRTF(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
    rate = len / 350.0f + 10.0f;
    PSVECScale(&vec, &vec, rate);
    PSVECAdd(&pPL->pos, &vec, &target);
    target.y += 1300.0f;
    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0);
        em->motion.flag &= ~0x1;
        em->atari_info.offOba();
        em->atari_info.offSca();
        wk->timer = 90;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &target, em->ang.y, 3.1415927f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        dis = SQ_DIST(&em->pos, &tower);
        if (dis < 6.4e7f) {
            em->r_no[0] = 3;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->wep == NULL) {
            em->r_no[2] = 4;
            break;
        }
        switch (em->list_no % 3) {
        default:
            dis = 4e8f;
            break;
        case 1:
            dis = 3.24e8f;
            break;
        case 2:
            dis = 2.56e8f;
            break;
        }
        if (pG->rank < 4 && em->pos.y > pPL->pos.y - 5000.0f) {
            break;
        }
        if (em->pl_dist < dis && em->pos.y < pPL->pos.y) {
            em->r_no[2] = 2;
            break;
        }
        break;
    case 2:
        if (em->field_0x4ac & 0x01000000) {
            flag = 0x40;
        } else {
            flag = 0;
        }
        switch (wk->wep_type) {
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 130), EmMotion(em, 131), 10, flag, 0x10);
            break;
        case 6:
            MotionSetCore(em, &em->motion, EmMotion(em, 317), EmMotion(em, 319), 10, flag, 0);
            break;
        }
        wk->timer = 10;
        Em10CallVoice(em, wk->field_0x408, 8);
        em->r_no[2]++;
    case 3:
        em->ang.y += Muku(&em->pos, &target, em->ang.y, 3.1415927f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            break;
        }
        if (em->motion.field_0xcc & 4) {
            wk->field_0x3ba = 2;
        }
        if ((em->motion.field_0xcc & 1) && wk->wep) {
            Mtx mat;
            Vec pos;
            Vec speed;
            Vec dir;
            float ang;
            float dist;
            float time;
            float fall;
            float up;

            pos.x = wk->wep->field_0x10[3][0];
            pos.y = wk->wep->field_0x10[3][1];
            pos.z = wk->wep->field_0x10[3][2];
            PSVECSubtract(&target, &pos, &dir);
            dist = SQRTF(dir.x * dir.x + dir.z * dir.z);
            time = dist * (1.0f / 350.0f);
            fall = (time + 1.0f) * 0.5f * time;
            up = dir.y / fall;
            speed.y = up * time;
            switch (Rnd() % 5) {
            case 0:
            default:
                speed.x = fRand1_1() * 10.0f;
                break;
            case 1:
                speed.x = 5.0f;
                break;
            case 2:
                speed.x = -5.0f;
                break;
            case 3:
                speed.x = 10.0f;
                break;
            case 4:
                speed.x = -10.0f;
                break;
            }
            if (pG->rank < 4) {
                speed.x = fRand1_1() * 20.0f;
            }
            speed.z = 350.0f;
            ang = Vu0Atan2f(dir.x, dir.z);
            PSMTXRotRad(mat, 'y', ang);
            PSMTXMultVecSR(mat, &speed, &speed);
            switch (wk->wep_type) {
            default:
                wk->wep->setThrow(&speed, &Em10_atk[5], up);
                break;
            case 6: {
                Vec to = pPL->pos;
                Vec from;

                to.y += 1500.0f;
                from.x = wk->wep->field_0x10[3][0];
                from.y = wk->wep->field_0x10[3][1];
                from.z = wk->wep->field_0x10[3][2];
                PSVECSubtract(&to, &from, &speed);
                if (speed.x == 0.0f && speed.y == 0.0f && speed.z == 0.0f) {
                    speed.x = speed.y = speed.z = 0.0f;
                } else {
                    PSVECNormalize(&speed, &speed);
                }
                PSVECScale(&speed, &speed, 250.0f);
                wk->wep->setThrowScythe(&speed, &Em10_atk[6]);
                break;
            }
            }
            wk->wep = NULL;
            wk->wep_type = 0;
            wk->field_0x3ba = 10;
        }
        break;
    case 4: {
        u32 no = 0; /* never used */

        if (em->field_0x4ac & 0x01000000) {
            flag = 0x40;
        } else {
            flag = 0;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 118), EmMotion(em, 119), 10, flag, 0);
        em->r_no[2]++;
    }
    case 5:
        em->ang.y += Muku(&em->pos, &target, em->ang.y, 3.1415927f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if ((em->motion.field_0xcc & 4) && wk->wep2) {
            wk->wep = Em10CreateWeapon(em, wk->wep2_type);
            if (wk->wep) {
                wk->wep_type = wk->wep2_type;
            } else {
                wk->wep_type = 0;
            }
            Em10WeaponParent(em);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_58(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 174), EmMotion(em, 175), 0, 5, 0);
        wk->timer = 70;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1A;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_59(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (em->r_no[2] == 0) {
        float ang = Muku(&em->pos, &pPL->pos, em->ang.y, 3.1415927f);
        ang = ABSF(ang);
        if (ang > 1.9198622f) {
            em->r_no[2] = 2;
        }
    }
    if (Em10BattleCk(em)) {
        wk->field_0x3ae = 150;
    }
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 277), NULL, 3, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x76, 0, 0, em, NULL);
        wk->timer = 25;
        wk->field_0xe8 = 46;
        if (em->r_no[3] == 0) {
            Em10CallVoice(em, 0x71, 6);
        }
        if (wk->field_0x340 == 0) {
            if (Rnd() % 10 >= 5) {
                wk->field_0xb0 = pPL->pos;
            }
            wk->field_0x3ae = 150;
        }
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xd4 > 9.7f && em->motion.field_0xd4 < 10.3f) {
            wk->field_0x3f3 = 1;
            wk->field_0x3f4 = 1;
        }
        if (MotionMove(em, NULL)) {
            if (Em10AttackCk(em, 0)) {
                break;
            }
            if (!(wk->flag & 0x08000000)) {
                float dis = SQ_DIST_XZ(&em->pos, &wk->field_0x50);
                if (dis > 9e6f) {
                    wk->field_0x3e1 = 0;
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x11;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            Em10NextAct(em);
            break;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 278), EmMotion(em, 279), 10, 1, 0);
        Em10CallVoice(em, 0x71, 6);
        em->r_no[3] = 1;
        if (wk->field_0x340 == 0) {
            if (Rnd() % 10 >= 5) {
                wk->field_0xb0 = pPL->pos;
            }
            wk->field_0x3ae = 150;
        }
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL) || (em->motion.field_0xcc & 1)) {
            if (Em10AttackCk(em, 0)) {
                break;
            }
            if (!(wk->flag & 0x08000000)) {
                float dis = SQ_DIST_XZ(&em->pos, &wk->field_0x50);
                if (dis > 9e6f) {
                    wk->field_0x3e1 = 0;
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x11;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            Em10NextAct(em);
            break;
        }
        if (em->motion.field_0xd4 > 9.7f && em->motion.field_0xd4 < 10.3f) {
            wk->field_0x3f3 = 1;
            wk->field_0x3f4 = 1;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_5A(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x4ac & 0x01000000) {
            MotionSetCore(em, &em->motion, EmMotion(em, 231), EmMotion(em, 232), 10, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 231), EmMotion(em, 232), 10, 1, 0);
        }
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x2B, 0, 0, em, NULL);
        wk->timer = 30;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 4) {
            if (em->field_0x11d == 0x16) {
                EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x96, 0, wk->field_0x3d6, wk->wep, NULL);
            } else {
                EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 9, 0, wk->field_0x3d6, wk->wep, NULL);
            }
            wk->flag |= 0x80000000;
            wk->field_0x3b2 = Rnd() % 150 + 150;
            SndCall(6, 0x4C, &em->pos, 0, 0, em);
            wk->field_0x3c8 = 60;
            Em10FindCall(em);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            break;
        }
        break;
    case 2:
        Em10SetRunMotion(em);
        em->r_no[2]++;
    case 3:
        MotionMove(em, NULL);
        wk->field_0x378 = 2000.0f;
        if (Em10DropCk(em)) {
            break;
        }
        if (Em10FenceCk(em)) {
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_5B(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0);
        wk->flag |= 0x80000000;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->field_0x344 == 0) {
            break;
        }
        em->r_no[2]++;
    case 2:
        MotionSetCore(em, &em->motion, (void*)wk->field_0x344, NULL, 0, 1, 0);
        SndStop(wk->field_0x324, 0);
        wk->field_0x324 = SndCall(6, 0x50, &em->pos, 0, 0, em);
        SndStop(wk->field_0x318, 0);
        SndStop(wk->field_0x31c, 0);
        wk->flag |= 0x80000000;
        EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 9, 0, wk->field_0x3d6, wk->wep, NULL);
        wk->flag |= 0x80000000;
        wk->field_0x3b2 = Rnd() % 150 + 150;
        wk->field_0x3c8 = 60;
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            Em10NextAct(em);
            break;
        }
        if (em->motion.field_0xd4 > 39.7f && em->motion.field_0xd4 < 40.3f) {
            SndStop(wk->field_0x318, 0);
            SndStop(wk->field_0x31c, 0);
            wk->field_0x318 = SndCall(6, 0x3D, &em->pos, 0, 0, em);
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_5C(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cParts* parts;
    Vec seat;

    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0);
        em->atari_info.off();
        wk->field_0xc0.x = 1.0f;
        wk->field_0xc0.y = 1.0f;
        wk->field_0xc0.z = 1.0f;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->field_0x2e0 == NULL) {
            break;
        }
        if (wk->field_0x344 == 0) {
            break;
        }
        if (wk->field_0x348 == 0) {
            break;
        }
        em->setStatus(EM_STATUS_5);
        em->r_no[2]++;
    case 2:
        MotionSetCore(em, &em->motion, (void*)wk->field_0x344, NULL, 0, 5, 0);
        em->r_no[2]++;
    case 3:
        if (wk->field_0x100) {
            seat.x = 465.71f;
            seat.y = 550.9f;
            seat.z = -1243.91f;
        } else {
            seat.x = -604.1f;
            seat.y = 550.9f;
            seat.z = -1243.91f;
        }
        parts = wk->field_0x2e0->getPartsPtr(0);
        PSMTXMultVec(parts->field_0x10, &seat, &em->pos);
        em->ang.y = wk->field_0x2e0->ang.y;
        MotionMove(em, NULL);
        if (em->hp <= 0) {
            em->r_no[2]++;
            break;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, (void*)wk->field_0x348, NULL, 3, 1, 0);
        Em10DamageVoice(em, wk->field_0x404, wk->field_0x3fc);
        em->r_no[2]++;
    case 5:
        if (wk->field_0x100) {
            seat.x = 465.71f;
            seat.y = 550.9f;
            seat.z = -1243.91f;
        } else {
            seat.x = -604.1f;
            seat.y = 550.9f;
            seat.z = -1243.91f;
        }
        parts = wk->field_0x2e0->getPartsPtr(0);
        PSMTXMultVec(parts->field_0x10, &seat, &em->pos);
        em->ang.y = wk->field_0x2e0->ang.y;
        if (MotionMove(em, NULL)) {
            EmSetDie(em);
            EmReserveDropItem(em);
            Em10MercPointSet(em);
            em->clearStatus(EM_STATUS_5);
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_5F(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cObjGatling* obj = wk->gatling;
    Vec seat;

    if (obj) {
        seat.x = 8.46f;
        seat.y = 63.6f;
        seat.z = -778.04f;
        PSMTXMultVec(obj->field_0x10, &seat, &em->pos);
        em->ang.y = obj->ang.y;
    }
    switch (em->r_no[2]) {
    case 0:
        if (wk->field_0x344) {
            MotionSetCore(em, &em->motion, (void*)wk->field_0x344, NULL, 5, 5, 0);
        } else {
            Em10SetStandMotion(em, 0);
        }
        em->atari_info.off();
        wk->field_0xc0.x = 1.0f;
        wk->field_0xc0.y = 1.0f;
        wk->field_0xc0.z = 1.0f;
        if (!(em->field_0x4ac & 1)) {
            MotionMove(em, NULL);
            break;
        }
        if (wk->field_0x3cd == 0) {
            MotionMove(em, NULL);
            break;
        }
        if (wk->gatling) {
            wk->gatling->setFire();
        }
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->gatling && wk->gatling->ckReload()) {
            em->r_no[2]++;
            break;
        }
        if (wk->gatling && wk->gatling->ckBreak()) {
            em->r_no[2] = 6;
            break;
        }
        break;
    case 2:
        if (wk->field_0x348) {
            MotionSetCore(em, &em->motion, (void*)wk->field_0x348, NULL, 5, 1, 0);
        } else {
            Em10SetStandMotion(em, 0);
        }
        wk->gatling->stopFire();
        wk->gatling->setReload();
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL) && wk->gatling) {
            em->r_no[2] = 0;
            break;
        }
        if (wk->gatling && wk->gatling->ckBreak()) {
            em->r_no[2] = 6;
            break;
        }
        break;
    case 4:
        if (wk->field_0x34c) {
            MotionSetCore(em, &em->motion, (void*)wk->field_0x34c, NULL, 5, 1, 0);
        } else {
            Em10SetStandMotion(em, 0);
        }
        wk->gatling->stopFire();
        Em10DamageVoice(em, wk->field_0x404, wk->field_0x3fc);
        wk->field_0x3f8 = 90;
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
            break;
        }
        if (wk->gatling && wk->gatling->ckBreak()) {
            em->r_no[2] = 6;
            break;
        }
        break;
    case 6:
        if (wk->field_0x350) {
            MotionSetCore(em, &em->motion, (void*)wk->field_0x350, NULL, 5, 1, 0);
        } else {
            Em10SetStandMotion(em, 0);
        }
        em->hp = 0;
        Em10DamageVoice(em, wk->field_0x404, wk->field_0x3fc);
        if (wk->field_0x3e3) {
            wk->field_0x3e3 = 0;
            Ctrl12CntAdd(wk->ctrl12, CTRL12_ID_CNT_4, -1);
        }
        Em10ParasiteLost(em, 0, 0);
        wk->gatling->stopFire();
        em->r_no[2]++;
        em->motion.state &= ~0x2000000;
    case 7:
        if (MotionMove(em, NULL)) {
            EmSetDie(em);
            Em10MercPointSet(em);
            em->clearStatus(EM_STATUS_5);
            em->r_no[2]++;
            break;
        }
        if (em->motion.field_0xd4 > 17.7f && em->motion.field_0xd4 < 18.3f) {
            SndCall(8, 4, &em->pos, em->id, 0, em);
        }
        if (em->motion.field_0xd4 > 50.7f && em->motion.field_0xd4 < 51.3f) {
            SndCall(8, 5, &em->pos, em->id, 0, em);
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_5E(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 264), NULL, 0, 5, 0);
        em->atari_info.offSca();
        em->r_no[2]++;
    case 1:
        em->atari_info.flag |= 4;
        wk->field_0x3f1 = 2;
        wk->flag |= 8;
        MotionMove(em, NULL);
        if (wk->field_0x344 == 0) {
            break;
        }
        if (wk->field_0x348 == 0) {
            break;
        }
        MotionMove(em, NULL);
        em->r_no[2]++;
    case 2:
        em->pos.x = 34588.95f;
        em->pos.y = -2003.77f;
        em->pos.z = -41650.69f;
        em->ang.y = -1.5707964f;
        MotionSetCore(em, &em->motion, (void*)wk->field_0x344, NULL, 0, 5, 0);
        em->r_no[2]++;
    case 3:
        em->atari_info.flag |= 4;
        wk->field_0x3f1 = 2;
        wk->flag |= 8;
        MotionMove(em, NULL);
        if (em->field_0x4ac & 1) {
            em->r_no[2]++;
            break;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, (void*)wk->field_0x348, NULL, 0, 5, 0);
        em->setStatus(EM_STATUS_5);
        em->setFindPL();
        wk->field_0xb0 = pPL->pos;
        wk->timer = 30;
        Em10CallVoice(em, wk->field_0x400, 8);
        em->r_no[2]++;
    case 5:
        if (wk->timer) {
            wk->timer--;
            wk->flag |= 8;
            if (wk->timer == 0) {
                em->atari_info.onSca();
            }
        }
        if (MotionMove(em, NULL)) {
            em->atari_info.onSca();
            em->r_no[0] = 1;
            em->r_no[1] = 0x59;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.field_0xd4 > 14.7f && em->motion.field_0xd4 < 15.3f) {
            SndCall(6, 0x11, &em->pos, 0, 0, em);
        }
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_5D(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 10);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->flag |= 0x800000;
            wk->flag &= ~0x100;
            wk->field_0x36c = Em10GetNextPoint(em);
            wk->field_0x3b0 = 0;
            if (wk->field_0x3f3 != 4) {
                wk->field_0x3f3 = 3;
            }
            if (wk->field_0x3f4 != 4) {
                wk->field_0x3f4 = 3;
            }
            Em10NextAct(em);
        }
        if (Em10BattleCk(em)) {
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_4C(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        Em10SetWalkMotion(em, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            break;
        }
        break;
    case 2:
        Em10SetStandMotion(em, 10);
        em->r_no[2]++;
    case 3:
        MotionMove(em, NULL);
        if (em->field_0x4ac & 1) {
            em->field_0x4ac &= ~0x1;
            wk->flag &= ~0x100;
            switch (em->field_0x4ca) {
            default:
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 1:
            case 3:
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_4D(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    void* mot;
    void* seq;
    u32 flag;

    wk->flag |= 0x8000;
    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0);
        em->r_no[2]++;
    case 1:
        em->dmg_info.time = 2;
        MotionMove(em, NULL);
        if (em->field_0x4ac & 1) {
            em->r_no[2]++;
            break;
        }
        break;
    case 2:
        mot = EmMotion(em, 115);
        seq = EmMotion(em, 116);
        if (em->field_0x4ac & 0x01000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(em, &em->motion, mot, seq, 10, flag, 0);
        em->r_no[2]++;
    case 3:
        em->dmg_info.time = 2;
        if (em->motion.field_0xcc & 8) {
            wk->flag |= 0x02000000;
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            break;
        }
        break;
    case 4:
        Em10SetStandMotion(em, 10);
        em->r_no[2]++;
    case 5:
        MotionMove(em, NULL);
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_4E(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0);
        wk->timer = 600;
        if (wk->wep_type == 4) {
            if (em->field_0x11d == 0x16) {
                EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x96, 0, wk->field_0x3d6, wk->wep, NULL);
            } else {
                EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 9, 0, wk->field_0x3d6, wk->wep, NULL);
            }
            wk->flag |= 0x80000000;
            wk->field_0x3b2 = Rnd() % 150 + 150;
            wk->field_0x3c8 = 60;
        }
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (Em10LostCk(em)) {
            break;
        }
        if (wk->flag & 1) {
            wk->timer = 0;
        }
        if (em->field_0x4ac & 1) {
            wk->timer = 0;
        }
        if (wk->timer) {
            wk->timer--;
        } else {
            em->setFindPL();
            Em10NextAct(em);
            break;
        }
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_4F(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cParts* parts;
    Vec vec;
    Vec pl;
    Vec front;
    float dis;
    float height;

    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 10);
        wk->timer = 600;
        if (wk->wep_type == 4) {
            if (em->field_0x11d == 0x16) {
                EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x96, 0, wk->field_0x3d6, wk->wep, NULL);
            } else {
                EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 9, 0, wk->field_0x3d6, wk->wep, NULL);
            }
            wk->flag |= 0x80000000;
            wk->field_0x3b2 = Rnd() % 150 + 150;
            wk->field_0x3c8 = 60;
        }
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (Em10LostCk(em)) {
            return;
        }
        if ((wk->flag & 1) && wk->pl_ang > 1.5707964f) {
            em->setFindPL();
            Em10NextAct(em);
            break;
        }
        parts = pPL->getPartsPtr(0);
        PSVECSubtract(&parts->world, &parts->field_0xb0, &vec);
        PSVECScale(&vec, &vec, 30.0f);
        PSVECAdd(&pPL->pos, &vec, &pl);
        vec.x = 0.0f;
        vec.y = 0.0f;
        vec.z = 1000.0f;
        PSMTXMultVec(em->field_0x10, &vec, &front);
        dis = SQ_DIST_XZ(&pl, &front);
        height = pl.y - front.y;
        height = ABSF(height);
        if (dis < 1000000.0f && height < 1000.0f) {
            em->field_0x4bd = 0;
            if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x2B;
                em->r_no[2] = 0;
                em->r_no[3] = 10;
                return;
            }
            if (em->field_0x11d == 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x23;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
            switch (wk->wep_type) {
            case 0:
            default:
                if (wk->shield) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x27;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            case 9:
                em->r_no[0] = 1;
                em->r_no[1] = 0x33;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 1:
                em->r_no[0] = 1;
                em->r_no[1] = 0x29;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 2:
            case 3:
            case 7:
            case 10:
            case 11:
            case 15:
            case 16:
                em->r_no[0] = 1;
                em->r_no[1] = 0x26;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 4:
                em->r_no[0] = 1;
                em->r_no[1] = 0x2F;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 6:
                em->r_no[0] = 1;
                em->r_no[1] = 0x2A;
                em->r_no[2] = 0;
                em->r_no[3] = 10;
                break;
            case 8:
                em->r_no[0] = 1;
                em->r_no[1] = 0x21;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 12:
                em->r_no[0] = 1;
                em->r_no[1] = 0x22;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            break;
        }
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_05(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    void* mot;
    void* seq;
    u32 flag;

    em->dmg_info.time = 0x80;
    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0);
        wk->timer = 90;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
            break;
        }
        em->r_no[2]++;
    case 2:
        mot = EmMotion(em, 24);
        seq = EmMotion(em, 25);
        flag = 1;
        if (wk->field_0x2b8 < 0.0f) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        if (wk->shield) {
            mot = EmMotion(em, 364);
            seq = EmMotion(em, 365);
            if (em->field_0x4ac & 0x01000000) {
                flag = 0x41;
            } else {
                flag = 1;
            }
        }
        if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
            mot = EmMotion(em, 278);
            seq = EmMotion(em, 279);
        }
        MotionSetCore(em, &em->motion, mot, seq, 10, flag, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            break;
        }
        break;
    case 4:
        Em10SetWalkMotion(em, 7);
        em->r_no[2]++;
    case 5:
        MotionMove(em, NULL);
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_06(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    void* mot;
    void* seq;
    cEm* e;

    em->dmg_info.time = 0x80;
    switch (em->r_no[2]) {
    case 0:
        if (wk->field_0x344) {
            mot = (void*)wk->field_0x344;
            seq = (void*)wk->field_0x354;
        } else {
            mot = EmMotion(em, 5);
            seq = NULL;
        }
        MotionSetCore(em, &em->motion, mot, seq, 0, 5, 0);
        MotionMove(em, NULL);
        em->hp = 0;
        em->atari_info.flag &= ~0x200;
        em->r_no[2]++;
        break;
    case 1:
        if (wk->field_0x344) {
            mot = (void*)wk->field_0x344;
            seq = (void*)wk->field_0x354;
        } else {
            mot = EmMotion(em, 5);
            seq = NULL;
        }
        MotionSetCore(em, &em->motion, mot, seq, 0, 5, 0);
        MotionMove(em, NULL);
        wk->timer = (*(u16*)mot & 0x3FFF) - 10;
        if (em->pl_dist < 7.84e8f || (em->field_0x4ac & 1)) {
            em->r_no[2]++;
            em->field_0x4ac |= 1;
            if (em->field_0x4bd == 2) {
                SndCall(6, 4, &em->pos, 0, 0, em);
            }
            for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
                e = EmMgr.fastAt(i);
                if (!e->isAlive()) {
                    continue;
                }
                if (!IsGanado(e->id)) {
                    continue;
                }
                if (e->hp <= 0) {
                    continue;
                }
                if (e == em) {
                    continue;
                }
                switch (e->field_0x4bd) {
                case 2:
                case 3:
                case 4:
                    e->field_0x4ac |= 1;
                    break;
                }
            }
        }
        break;
    case 2:
        EmSetDie(em);
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->field_0x188 -= 0.1f;
            if (em->field_0x188 <= 0.0f) {
                em->field_0x188 = 0.0f;
                em->atari_info.flag &= ~0x300;
                em->be_flag &= ~0x2;
                em->clearStatus(EM_STATUS_5);
                em->r_no[2]++;
                break;
            }
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_07(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    static Vec put_pos[] = {
        { -7540.0f, 0.0f, 600.0f },
        { -6340.0f, 0.0f, -900.0f },
        { -40240.0f, 0.0f, -32290.0f },
    };
    static Vec take_pos[] = {
        { -4971.0f, 141.0f, 8452.0f },
        { 15502.0f, 1456.0f, 12082.0f },
        { -33010.0f, 0.0f, -22460.0f },
    };
    u32 no = 0;
    float dis;
    cParts* parts;

    if (em->field_0x4bd == 6) {
        no = 1;
    }
    if (em->field_0x4bd == 0x1A) {
        no = 2;
    }
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 431), EmMotion(em, 432), 3, 1, 0);
        if (wk->wep_type == 5 && wk->wep && wk->field_0x1b8) {
            wk->wep->ang.x = 0.0f;
            wk->wep->ang.y = 0.0f;
            wk->wep->ang.z = 0.0f;
            MotionSetCore(wk->wep, &wk->wep->motion, (void*)wk->field_0x1b8, NULL, 0, 0, 0);
        }
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x12, 0, wk->field_0x3d8, em, NULL);
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 0x20) {
            SndCall(6, 0xF, &em->pos, 0, 0, em);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            break;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 433), EmMotion(em, 434), 3, 5, 0);
        if (wk->wep_type == 5 && wk->wep && wk->field_0x1bc) {
            MotionSetCore(wk->wep, &wk->wep->motion, (void*)wk->field_0x1bc, NULL, 0, 4, 0);
        }
        wk->field_0xa0 = take_pos[no];
        em->r_no[2]++;
    case 3:
        if ((pG->field_0x8240[0] & 7) == (em->list_no & 7)) {
            RouteCkToPos(em, &take_pos[no], &wk->field_0xa0, 0, NULL);
        }
        em->ang.y += Muku(&em->pos, &wk->field_0xa0, em->ang.y, 0.09817477f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        dis = SQ_DIST_XZ(&em->pos, &take_pos[no]);
        if (dis < 250000.0f) {
            em->r_no[2]++;
            break;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 435), EmMotion(em, 436), 10, 1, 0);
        if (wk->wep_type == 5 && wk->wep && wk->field_0x1bc) {
            MotionSetCore(wk->wep, &wk->wep->motion, (void*)wk->field_0x1c0, NULL, 0, 0, 0);
        }
        EffectEspDelete(0, wk->field_0x3d8, em, NULL);
        EffectEspgenDelete(0, wk->field_0x3d8, em);
        EffectEfmDelete(0, wk->field_0x3d8, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x13, 0, wk->field_0x3d8, em, NULL);
        em->r_no[2]++;
    case 5:
        if (em->motion.field_0xcc & 0x20) {
            SndCall(6, 0xF, &em->pos, 0, 0, em);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            break;
        }
        break;
    case 6:
        EffectEspDelete(0, wk->field_0x3d8, em, NULL);
        EffectEspgenDelete(0, wk->field_0x3d8, em);
        EffectEfmDelete(0, wk->field_0x3d8, em);
        MotionSetCore(em, &em->motion, EmMotion(em, 8), EmMotion(em, 11), 5, 5, 0);
        wk->field_0xa0 = put_pos[no];
        em->r_no[2]++;
    case 7:
        if ((pG->field_0x8240[0] & 7) == (em->list_no & 7)) {
            RouteCkToPos(em, &put_pos[no], &wk->field_0xa0, 0, NULL);
        }
        em->ang.y += Muku(&em->pos, &wk->field_0xa0, em->ang.y, 0.09817477f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        parts = em->getPartsPtr(10);
        parts->ang.x = 0.017601645f;
        parts->ang.y = 0.05197416f;
        parts->ang.z = 0.04245688f;
        RotMatrix(parts->field_0x50, parts->ang);
        TransMatrix(parts->field_0x50, parts->pos);
        ScaleMatrix(parts->field_0x50, parts->sca);
        dis = SQ_DIST_XZ(&em->pos, &put_pos[no]);
        if (dis < 90000.0f) {
            em->r_no[2] = 0;
            break;
        }
        break;
    }
    if (Em10FindCk(em, 0)) {
        return;
    }
    if (wk->flag & 0x100) {
        Em10NextAct(em);
        return;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_08(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 437), EmMotion(em, 438), 3, 5, 0);
        wk->timer = Rnd() % 5 + 5;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x15, 0, wk->field_0x3d8, em, NULL);
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 0x20) {
            SndCall(6, 0x10, &em->pos, 0, 0, em);
        }
        if (em->motion.field_0xcc & 1) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0xF, 0, 0, em, NULL);
        }
        if (em->motion.field_0xcc & 4) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x11, 0, 0, em, NULL);
        }
        if (MotionMove(em, NULL)) {
            if (wk->timer) {
                wk->timer--;
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x15, 0, wk->field_0x3d8, em, NULL);
            } else {
                em->r_no[2]++;
                break;
            }
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 439), NULL, 3, 1, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
            break;
        }
        break;
    }
    if (Em10FindCk(em, 0)) {
        return;
    }
    if (wk->flag & 0x100) {
        Em10NextAct(em);
        return;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_64(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        break;
    }
    if (Em10FindCk(em, 0)) {
        return;
    }
    if (wk->flag & 0x100) {
        Em10NextAct(em);
        return;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_65(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        if (wk->field_0x344) {
            MotionSetCore(em, &em->motion, (void*)wk->field_0x344, NULL, 10, 5, 0);
        } else {
            Em10SetStandMotion(em, 0);
        }
        em->field_0x4ac &= ~0x1;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->field_0x4ac & 1) {
            em->r_no[2]++;
            break;
        }
        break;
    case 2:
        if (wk->field_0x348) {
            MotionSetCore(em, &em->motion, (void*)wk->field_0x348, NULL, 3, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 33), NULL, 3, 1, 0);
        }
        Em10DamageVoice(em, wk->field_0x40a, wk->field_0x40a);
        em->field_0x4ac &= ~0x1;
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->setLost();
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_66(cEm10* em)
{
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 672), EmMotion(em, 678), 0, 5, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_67(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec pos;
    float floor;
    int end;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, (void*)DataAdr(pG->room_data, 30), (void*)DataAdr(pG->room_data, 31), 3, 1, 0);
        Em10CallVoice(em, wk->field_0x40d, 8);
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x10080000;
        em->setStatus(EM_STATUS_3);
        end = MotionMove(em, NULL);
        if (!(em->motion.field_0xcc & 4)) {
            break;
        }
        pos = em->pos;
        pos.y = em->old_pos.y;
        floor = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            wk->field_0x90.y = 0.0f;
            SndCall(8, 5, &em->pos, em->id, 0, em);
            MotionSetCore(em, &em->motion, EmMotion(em, 37), NULL, 3, 1, 0);
            MotionMove(em, NULL);
            em->r_no[2] = 2;
            break;
        }
        if (end) {
            MotionSetCore(em, &em->motion, EmMotion(em, 37), NULL, 3, 1, 0);
            MotionMove(em, NULL);
            em->r_no[2] = 2;
            break;
        }
        break;
    case 2:
        if (ChkWaterEffectEnable(em->pos)) {
            EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, 0x10, 0x31, 0, 0, em, NULL);
        } else {
            EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, 0x10, 0x17, 0, 0, em, NULL);
        }
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            wk->field_0x3c0 = 15;
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_68(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 10);
        wk->flag |= 0x100;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 3.1415927f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        int end = MotionMove(em, NULL); /* never used */
        if (Em10LostCk(em)) {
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
        if (em->pl_dist < 9e6f) {
            em->field_0x4bd = 0;
            Em10NextAct(em);
            break;
        }
        if (Em10AttackCk(em, 0)) {
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_6B(cEm10* em)
{
    em->r_no[0] = 3;
    em->r_no[1] = 0;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
}

static void Em10_R1_69(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->field_0x344 == 0) {
            break;
        }
        if (wk->field_0x354 == 0) {
            break;
        }
        em->r_no[2]++;
    case 2:
        MotionSetCore(em, &em->motion, (void*)wk->field_0x344, (void*)wk->field_0x354, 0, 1, 0);
        Em10CallVoice(em, wk->field_0x408, 8);
        SndCall(8, 0xB3, &em->pos, em->id, 0, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 1, 0x11, 0, 0, em, NULL);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            Em10NextAct(em);
            break;
        }
        if (em->motion.field_0xcc & 1) {
            SndCall(6, 9, &em->pos, 0, 0, NULL);
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_6E(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->field_0x344 == 0) {
            break;
        }
        if (wk->field_0x354 == 0) {
            break;
        }
        em->r_no[2]++;
    case 2:
        MotionSetCore(em, &em->motion, (void*)wk->field_0x344, (void*)wk->field_0x354, 0, 1, 0);
        Em10CallVoice(em, wk->field_0x408, 8);
        SndCall(8, 0xB3, &em->pos, em->id, 0, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 1, 0x11, 0, 0, em, NULL);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            if (Em10LostCk(em)) {
                break;
            }
            Em10NextAct(em);
            break;
        }
        if (em->motion.field_0xcc & 1) {
            SndCall(6, 9, &em->pos, 0, 0, NULL);
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_09(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    static Vec route[] = {
        { -11340.0f, 0.0f, 2630.0f },
        { -4020.0f, 0.0f, -550.0f },
        { -3680.0f, 0.0f, -960.0f },
        { 1100.0f, 0.0f, -1590.0f },
        { 1240.0f, 0.0f, 2700.0f },
        { -8420.0f, 0.0f, 6720.0f },
        { -15600.0f, 0.0f, -6190.0f },
    };

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 440), EmMotion(em, 441), 3, 5, 0);
        if (wk->field_0x254 && wk->field_0x1cc) {
            MotionSetCore(wk->field_0x254, &wk->field_0x254->motion, (void*)wk->field_0x1cc, NULL, 0, 4, 0);
        }
        wk->timer = 0;
        wk->field_0xe8 = Rnd() % 15 + 5;
        em->r_no[2]++;
    case 1:
        RouteCkToPos(em, &route[wk->timer], &wk->field_0x70, 0, NULL);
        wk->field_0x2b8 = Muku(&em->pos, &wk->field_0x70, em->ang.y, 3.1415927f);
        wk->field_0x2bc = ABSF(wk->field_0x2b8);
        wk->field_0x2c0 = SQ_DIST_XZ(&em->pos, &route[wk->timer]);
        em->ang.y += Muku(&em->pos, &wk->field_0x70, em->ang.y, 0.012271847f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (wk->field_0x2c0 < 1000000.0f) {
            wk->timer++;
            if (wk->timer >= 7) {
                wk->timer = 0;
            }
        }
        MotionMove(em, NULL);
        break;
    }
    if (Em10FindCk(em, 0)) {
        return;
    }
    if (wk->flag & 0x100) {
        Em10NextAct(em);
        return;
    }
    Em10SetHandModel(em, 0);
    if (wk->field_0x254) {
        Vec front;

        front.x = 0.0f;
        front.y = 0.0f;
        front.z = 1700.0f;
        PSMTXMultVec(em->field_0x10, &front, &wk->field_0x254->pos);
        wk->field_0x254->ang = em->ang;
    }
    if (wk->field_0xe8) {
        wk->field_0xe8--;
    } else {
        wk->field_0xe8 = Rnd() % 30 + 15;
        EstSet(wk->field_0x254, 0xFFFFFFFF, NULL, NULL, 0x10, 0x16, 0, 0, wk->field_0x254, NULL);
    }
}

static void Em10_R1_ck_0A(cEm10* em)
{
    if (Em10DoorCk(em, 0)) {
        return;
    }
    if (Em10RackCk(em)) {
        return;
    }
    if (Em10LadderClimbCk(em)) {
        return;
    }
    if (Em10LadderCk(em)) {
        return;
    }
    if (Em10LadderResetCk(em)) {
        return;
    }
    if (Em10DropCk(em)) {
        return;
    }
    if (Em10JumpCk(em)) {
        return;
    }
    if (Em10FenceCk(em)) {
        return;
    }
    if (Em10WindowCk(em)) {
        return;
    }
}

static void Em10_R1_0A(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->r_no[3] = Rnd() % 256;
        Em10SetRunMotion(em);
        if (wk->wep_type == 4 && (wk->flag & 0x80000000)) {
            if (em->field_0x11d == 0x16) {
                EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x96, 0, wk->field_0x3d6, wk->wep, NULL);
            } else {
                EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 9, 0, wk->field_0x3d6, wk->wep, NULL);
            }
            wk->flag |= 0x80000000;
            wk->field_0x3b2 = Rnd() % 150 + 150;
            SndCall(6, 0x4C, &em->pos, 0, 0, em);
            wk->field_0x3c8 = 60;
        }
        wk->timer = 120;
        em->r_no[3] = 0;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            u8 frame = MotionRate(&em->motion);
            em->r_no[0] = 1;
            em->r_no[1] = 0x11;
            em->r_no[2] = 0;
            em->r_no[3] = frame;
            wk->field_0x3e1 = Rnd() % 7;
            break;
        }
        break;
    case 2:
        if (em->field_0x4ac & 0x01000000) {
            MotionSetCore(em, &em->motion, EmMotion(em, 231), EmMotion(em, 232), 10, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 231), EmMotion(em, 232), 10, 1, 0);
        }
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x2B, 0, 0, em, NULL);
        wk->timer = 30;
        em->r_no[2]++;
    case 3:
        if (em->motion.field_0xcc & 4) {
            if (em->field_0x11d == 0x16) {
                EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x96, 0, wk->field_0x3d6, wk->wep, NULL);
            } else {
                EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 9, 0, wk->field_0x3d6, wk->wep, NULL);
            }
            wk->flag |= 0x80000000;
            wk->field_0x3b2 = Rnd() % 150 + 150;
            SndCall(6, 0x4C, &em->pos, 0, 0, em);
            wk->field_0x3c8 = 60;
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
            break;
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
}

static void Em10_R1_ck_0B(cEm10* em)
{
    if (Em10DoorCk(em, 0)) {
        return;
    }
    if (Em10RackCk(em)) {
        return;
    }
    if (Em10LadderClimbCk(em)) {
        return;
    }
    if (Em10LadderCk(em)) {
        return;
    }
    if (Em10LadderResetCk(em)) {
        return;
    }
    if (Em10DropCk(em)) {
        return;
    }
    if (Em10JumpCk(em)) {
        return;
    }
    if (Em10FenceCk(em)) {
        return;
    }
    if (Em10WindowCk(em)) {
        return;
    }
}

static void Em10_R1_0B(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->r_no[3] = Rnd() % 256;
        Em10SetWalkMotion(em, 7);
        if (wk->wep_type == 4 && (wk->flag & 0x80000000)) {
            if (em->field_0x11d == 0x16) {
                EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x96, 0, wk->field_0x3d6, wk->wep, NULL);
            } else {
                EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 9, 0, wk->field_0x3d6, wk->wep, NULL);
            }
            wk->flag |= 0x80000000;
            wk->field_0x3b2 = Rnd() % 150 + 150;
            SndCall(6, 0x4C, &em->pos, 0, 0, em);
            wk->field_0x3c8 = 60;
        }
        wk->timer = 120;
        em->r_no[3] = 0;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            u8 frame = MotionRate(&em->motion);
            em->r_no[0] = 1;
            em->r_no[1] = 0x10;
            em->r_no[2] = 0;
            em->r_no[3] = frame;
            wk->field_0x3e1 = Rnd() % 11;
            break;
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
}

static void Em10_R1_0C(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    u32 flag;

    if ((wk->flag & 0x100) && (em->field_0x4ac & 0x2000)) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0: {
        u32 no = 0; /* never used */

        if (em->field_0x4ac & 0x01000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 118), EmMotion(em, 119), 10, flag, 0);
        em->r_no[2]++;
    }
    case 1:
        if ((em->motion.field_0xcc & 4) && wk->wep2) {
            if (em->field_0x4ac & 0x10000) {
                wk->wep = Em10CreateWeapon(em, wk->wep2_type);
                if (wk->wep) {
                    wk->wep_type = wk->wep2_type;
                } else {
                    wk->wep_type = 0;
                }
            } else {
                wk->wep2->setTransMode(1);
                wk->wep = wk->wep2;
                wk->wep2 = NULL;
                wk->wep_type = wk->wep2_type;
                wk->wep2_type = 0;
            }
            Em10WeaponParent(em);
        }
        if (MotionMove(em, NULL)) {
            if (wk->wep && wk->wep_type == 4 && !(wk->flag & 0x80000000)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x0E;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->wep && wk->wep_type == 9 && wk->field_0x370 == 0) {
                if (wk->field_0x2c4 < 15000.0f || em->field_0x4ca == 2 || em->field_0x4ca == 6 || em->field_0x4ca == 7) {
                    if (wk->flag & 1) {
                        if (em->field_0x4ac & 0x10000) {
                            em->r_no[0] = 1;
                            em->r_no[1] = 0x0F;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                            break;
                        }
                        if (em->pos.y > pPL->pos.y - 500.0f) {
                            em->r_no[0] = 1;
                            em->r_no[1] = 0x0F;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                            break;
                        }
                    }
                }
            }
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_0D(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    void* mot;
    void* seq;
    u32 flag;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        mot = EmMotion(em, 115);
        seq = EmMotion(em, 116);
        if (em->field_0x4ac & 0x01000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(em, &em->motion, mot, seq, 10, flag, 0);
        wk->timer = 30;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 0.19634955f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (em->motion.field_0xcc & 0x20) {
            Em10CallVoice(em, wk->field_0x400, 8);
        }
        if (em->motion.field_0xcc & 8) {
            wk->flag |= 0x02000000;
        }
        if (wk->timer) {
            wk->timer--;
            if (wk->timer == 0) {
                Em10FindCall(em);
            }
        }
        if (MotionMove(em, NULL)) {
            if (em->field_0x4ac & 0x02000000) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x11;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 2);
    if (Em10LostCk(em)) {
        return;
    }
}

static void Em10_R1_0E(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x4ac & 0x01000000) {
            MotionSetCore(em, &em->motion, EmMotion(em, 231), EmMotion(em, 232), 10, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 231), EmMotion(em, 232), 10, 1, 0);
        }
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x2B, 0, 0, em, NULL);
        wk->timer = 30;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 4) {
            if (em->field_0x11d == 0x16) {
                EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x96, 0, wk->field_0x3d6, wk->wep, NULL);
            } else {
                EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 9, 0, wk->field_0x3d6, wk->wep, NULL);
            }
            wk->flag |= 0x80000000;
            wk->field_0x3b2 = Rnd() % 150 + 150;
            SndCall(6, 0x4C, &em->pos, 0, 0, em);
            wk->field_0x3c8 = 60;
            Em10FindCall(em);
        }
        if (MotionMove(em, NULL)) {
            if (em->field_0x4ac & 0x02000000) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x11;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            Em10NextAct(em);
            break;
        }
        if ((em->motion.field_0xcc & 1) && wk->field_0x2bc > 1.9634955f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x15;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
}

static void Em10_R1_0F(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec vec;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x4ac & 0x01000000) {
            MotionSetCore(em, &em->motion, EmMotion(em, 126), EmMotion(em, 127), 10, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 126), EmMotion(em, 127), 10, 1, 0);
        }
        wk->timer = 30;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x11;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.field_0xcc & 1) {
            wk->field_0x370 = 9999;
            wk->wep->setEffAlways(0x10, 0x2D);
            vec.x = 0.0f;
            vec.y = 40.0f;
            vec.z = 60.0f;
            wk->wep->setEffAlways2(0x10, 0x2F, 0, &vec, 3);
            SndCall(8, 0x94, &em->pos, em->id, 0, em);
            if (Em10BombAtkCk(em)) {
                break;
            }
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
}

static void Em10_R1_ck_10(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if (Em10LostCk(em)) {
        return;
    }
    if (Em10DoorCk(em, 0)) {
        return;
    }
    if (Em10RackCk(em)) {
        return;
    }
    if (Em10LadderClimbCk(em)) {
        return;
    }
    if (Em10LadderCk(em)) {
        return;
    }
    if (Em10LadderResetCk(em)) {
        return;
    }
    if (Em10DropCk(em)) {
        return;
    }
    if (Em10JumpCk(em)) {
        return;
    }
    Em10HidePointCk(em);
    if (Em10FenceCk(em)) {
        return;
    }
    if (Em10WindowCk(em)) {
        return;
    }
    if ((em->field_0x4ac & 0x400) && wk->field_0x340 == 0 && wk->field_0x364 > 30) {
        float ang = Muku(&em->pos, &pPL->pos, em->ang.y, 3.1415927f);
        ang = ABSF(ang);
        if (ang < 0.5235988f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1C;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (Em10BombAct(em)) {
        return;
    }
    if (Em10ChainsawAct(em)) {
        return;
    }
    if (Em10ChainsawWaitCk(em)) {
        return;
    }
    if (wk->flag & 0x20000000) {
        float dis = SQ_DIST_XZ(&em->pos, &wk->field_0x20);
        if (dis < 4000000.0f) {
            wk->flag &= ~0x20000000;
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (em->pl_dist < 4000000.0f && wk->field_0x2d0 < em->field_0x4a4) {
            wk->flag &= ~0x20000000;
        }
    }
    if (Em10AreaOutCk(em)) {
        return;
    }
}

static void Em10_R1_10(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int end;
    float ang;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        Em10HandAngReset(em);
        Em10SetWalkMotion(em, 7);
        wk->timer = Rnd() & 1;
        wk->field_0xe8 = 0;
        wk->field_0xec = 15;
        wk->field_0xfc = 0.0f;
        if (wk->flag & 0x100) {
            wk->field_0x3ed = 1;
        }
        em->r_no[2]++;
    case 1:
        if ((em->field_0x4ac & 0x400) && wk->field_0x340 == 0 && em->pos.y > pPL->pos.y + 500.0f) {
            ang = Muku(&em->pos, &pPL->pos, em->ang.y, 3.1415927f);
        } else {
            ang = Muku(&em->pos, &wk->field_0x70, em->ang.y, 3.1415927f);
        }
        wk->field_0xfc = ang * 0.3f;
        wk->field_0xfc = Muku2(0.0f, wk->field_0xfc, 0.15707964f);
        em->ang.y += wk->field_0xfc;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        end = MotionMove(em, NULL);
        if ((wk->flag & 0x80) && wk->field_0x3f6 == 0 && em->hp == 1) {
            em->hp = 0;
        }
        if (em->pos.y < -99000.0f) {
            em->hp = 0;
        }
        if (em->hp <= 0) {
            if (end) {
                em->r_no[0] = 2;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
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
        if (Em10AttackCk(em, 0)) {
            break;
        }
        if ((em->field_0x4ac & 0x400) && wk->field_0x340 == 0 && em->pos.y > pPL->pos.y + 500.0f) {
            float pl_ang = Muku(&em->pos, &pPL->pos, em->ang.y, 3.1415927f);
            pl_ang = ABSF(pl_ang);
            if (wk->field_0x3fa <= 0 && pl_ang > 2.7488937f && em->pl_dist > 3.6e7f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x15;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        } else {
            if (wk->field_0x3fa <= 0 && wk->field_0x2bc > 2.7488937f && em->pl_dist > 3.6e7f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x15;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (end) {
            if (Em10DashCk(em)) {
                break;
            }
            if (Em10RunCk(em)) {
                break;
            }
            if (Rnd() % 10 == 0 && Ctrl12Ck(wk->ctrl12, CTRL12_ID_C) == 0) {
                Em10CallVoice(em, wk->field_0x40b, 8);
            }
        }
        if (wk->timer == 0 && Em10TurnCk(em)) {
            break;
        }
        if (wk->timer) {
            if (Em10AimedCk(em)) {
                wk->field_0xe8++;
                if (wk->field_0xe8 > 10) {
                    if (Rnd() % 3) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x1D;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x14;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    }
                    break;
                }
            } else {
                wk->field_0xe8 = 0;
            }
        }
        if (Em10FindCk(em, 2)) {
            break;
        }
        if ((wk->flag & 0x800000) && end && (Rnd() & 1) && wk->field_0x3b0 > 150) {
            if (em->field_0x11d == 0xA || em->field_0x11d == 0xA) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x5D;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
    Em10CallVoiceRnd(em);
    Em10BattleVoice(em);
    if (em->field_0x11d == 0x16) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x6D;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
}

static void Em10_R1_ck_11(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if (Em10LostCk(em)) {
        return;
    }
    if (Em10DoorCk(em, 0)) {
        return;
    }
    if (Em10RackCk(em)) {
        return;
    }
    if (Em10LadderClimbCk(em)) {
        return;
    }
    if (Em10LadderCk(em)) {
        return;
    }
    if (Em10LadderResetCk(em)) {
        return;
    }
    if (Em10DropCk(em)) {
        return;
    }
    if (Em10JumpCk(em)) {
        return;
    }
    Em10HidePointCk(em);
    if (Em10FenceCk(em)) {
        return;
    }
    if (Em10WindowCk(em)) {
        return;
    }
    if (Em10BombAct(em)) {
        return;
    }
    if (Em10ChainsawAct(em)) {
        return;
    }
    if (Em10ChainsawWaitCk(em)) {
        return;
    }
    if (wk->flag & 0x20000000) {
        float dis = SQ_DIST_XZ(&em->pos, &wk->field_0x20);
        if (dis < 4000000.0f) {
            wk->flag &= ~0x20000000;
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (em->pl_dist < 4000000.0f && wk->field_0x2d0 < em->field_0x4a4) {
            wk->flag &= ~0x20000000;
        }
    }
    if (Em10AreaOutCk(em)) {
        return;
    }
}

static void Em10_R1_11(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int end;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    wk->flag |= 0x40;
    if (wk->wep_type == 4 || wk->shield) {
        wk->flag &= ~0x40;
    }
    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x4ca != 6) {
            em->field_0x4ac &= ~0x80;
        }
        Em10SetRunMotion(em);
        wk->timer = Rnd() % 3 + 5;
        if (wk->field_0x3fb) {
            wk->field_0x388 = Rnd() % 450 + 150;
        } else {
            wk->field_0x388 = Rnd() % 150 + 150;
        }
        if (em->field_0x11d == 0xA || em->field_0x11d == 0xA) {
            wk->field_0xec = 60;
        } else {
            wk->field_0xec = 15;
        }
        if (wk->flag & 0x100) {
            wk->field_0x3ed = 1;
        }
        em->r_no[2]++;
    case 1:
        if ((em->field_0x4ac & 0x400) && wk->field_0x340 == 0 && em->pos.y > pPL->pos.y + 500.0f) {
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 0.19634955f);
        } else {
            em->ang.y += Muku(&em->pos, &wk->field_0x70, em->ang.y, 0.19634955f);
        }
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        end = MotionMove(em, NULL);
        if ((wk->flag & 0x80) && wk->field_0x3f6 == 0 && em->hp == 1) {
            em->hp = 0;
        }
        if (em->pos.y < -99000.0f) {
            em->hp = 0;
        }
        if (em->hp <= 0) {
            if (end) {
                em->r_no[0] = 2;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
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
        if (Em10AttackCk(em, 0)) {
            break;
        }
        if ((em->field_0x4ac & 0x400) && wk->field_0x340 == 0 && em->pos.y > pPL->pos.y + 500.0f) {
            float ang = Muku(&em->pos, &pPL->pos, em->ang.y, 3.1415927f);
            ang = ABSF(ang);
            if (wk->field_0x3fa <= 0 && ang > 2.7488937f && em->pl_dist > 3.6e7f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x15;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        } else {
            if (wk->field_0x3fa <= 0 && wk->field_0x2bc > 1.9634955f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x15;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        float dis;
        u8 frame;

        if (wk->field_0x3a8) {
            break;
        }
        if (end || wk->field_0x364 > 60) {
            wk->timer--;
            if (wk->timer <= 0) {
                frame = MotionRate(&em->motion);
                em->r_no[0] = 1;
                em->r_no[1] = 0x10;
                em->r_no[2] = 0;
                em->r_no[3] = frame;
                wk->field_0x3e1 = Rnd() % 11;
                break;
            }
        }
        dis = 2500.0f;
        if (pG->rank < 4) {
            dis = 5000.0f;
        }
        if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
            dis = 0.0f;
        }
        if (em->field_0x11d == 0x16 && wk->field_0x2c4 < 5000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x6D;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->field_0x2c4 < dis && wk->timer) {
            frame = MotionRate(&em->motion);
            em->r_no[0] = 1;
            em->r_no[1] = 0x10;
            em->r_no[2] = 0;
            em->r_no[3] = frame;
            wk->field_0x3e1 = Rnd() % 11;
            break;
        }
        if (Em10FindCk(em, 2)) {
            break;
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
    Em10CallVoiceRnd(em);
    Em10BattleVoice(em);
    if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
        DmgMgr.set((DMG_TYPE)3, 2, &em->pos, 1500.0f, 1000.0f);
    }
}

static void Em10_R1_ck_12(cEm10* em)
{
    if (em->hp <= 0) {
        return;
    }
    if (Em10LostCk(em)) {
        return;
    }
}

static void Em10_R1_12(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    s32 end;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        if (wk->shield) {
            if (em->field_0x4ac & 0x1000000) {
                MotionSetCore(em, &em->motion, EmMotion(em, 362), EmMotion(em, 363), 5, 0x45, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 362), EmMotion(em, 363), 5, 5, 0);
            }
        } else {
            switch (wk->wep_type) {
            case 0:
                if (em->field_0x4ac & 0x1000000) {
                    MotionSetCore(em, &em->motion, EmMotion(em, 21), EmMotion(em, 20), 5, 0x45, 0);
                } else {
                    MotionSetCore(em, &em->motion, EmMotion(em, 21), EmMotion(em, 20), 5, 5, 0);
                }
                break;
            default:
                if (em->field_0x4ac & 0x1000000) {
                    MotionSetCore(em, &em->motion, EmMotion(em, 228), EmMotion(em, 229), 5, 0x45, 0);
                } else {
                    MotionSetCore(em, &em->motion, EmMotion(em, 228), EmMotion(em, 229), 5, 5, 0);
                }
                break;
            case 1:
                if (em->field_0x4ac & 0x1000000) {
                    MotionSetCore(em, &em->motion, EmMotion(em, 343), EmMotion(em, 344), 5, 0x45, 0);
                } else {
                    MotionSetCore(em, &em->motion, EmMotion(em, 343), EmMotion(em, 344), 5, 5, 0);
                }
                break;
            case 6:
                if (em->field_0x4ac & 0x1000000) {
                    MotionSetCore(em, &em->motion, EmMotion(em, 322), EmMotion(em, 323), 5, 0x45, 0);
                } else {
                    MotionSetCore(em, &em->motion, EmMotion(em, 322), EmMotion(em, 323), 5, 5, 0);
                }
                break;
            }
        }
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->field_0x70, em->ang.y, 0.09817477f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        end = MotionMove(em, NULL);
        if ((wk->flag & 0x80) && wk->field_0x3f6 == 0 && em->hp == 1) {
            em->hp = 0;
        }
        if (em->hp <= 0) {
            if (end != 0) {
                em->r_no[0] = 2;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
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
        if (Em10AttackCk(em, 1)) {
            break;
        }
        if (em->r_no[3] != 0) {
            if (end != 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1B;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        } else if (end != 0 || em->pl_dist > 1.6e7f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1B;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
    Em10CallVoiceRnd(em);
    Em10BattleVoice(em);
}

static void Em10_R1_ck_13(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float dist;

    if (em->hp <= 0) {
        return;
    }
    if (Em10DoorCk(em, 1)) {
        return;
    }
    if (Em10RackCk(em)) {
        return;
    }
    if (Em10LadderClimbCk(em)) {
        return;
    }
    if (Em10LadderCk(em)) {
        return;
    }
    if (Em10LadderResetCk(em)) {
        return;
    }
    if (Em10DropCk(em)) {
        return;
    }
    if (Em10JumpCk(em)) {
        return;
    }
    if (Em10FenceCk(em)) {
        return;
    }
    if (Em10WindowCk(em)) {
        return;
    }
    if (em->r_no[2] == 0 && wk->field_0x340 != 8 && wk->field_0x2bc > 1.9198622f) {
        dist = SQ_DIST(&em->pos, &wk->field_0xb0);
        if (wk->field_0x3fa <= 0 && dist > 1000000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x15;
            em->r_no[2] = 0;
            em->r_no[3] = 2;
            return;
        }
    }
}

static void Em10_R1_13(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int end;
    void* mot0;
    void* mot1;
    u32 flag;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    wk->flag |= 0x40;
    if (wk->wep_type == 4 || wk->shield) {
        wk->flag &= ~0x40;
    }
    if (em->r_no[2] == 0 && wk->field_0x340 == 8) {
        em->r_no[2] = 6;
    }
    switch (em->r_no[2]) {
    case 0:
        switch (wk->field_0x340) {
        default:
            em->r_no[3] = 0;
            Em10SetRunMotion(em);
            break;
        case 6:
        case 9:
        case 10:
            Em10SetWalkMotion(em, 7);
            break;
        }
        em->r_no[2]++;
    case 1:
        switch (wk->field_0x340) {
        case 6:
        case 10:
            em->ang.y += Muku(&em->pos, &wk->field_0x70, em->ang.y, 0.09817477f);
            break;
        default:
            em->ang.y += Muku(&em->pos, &wk->field_0x70, em->ang.y, 0.2617994f);
            break;
        }
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        end = MotionMove(em, NULL);
        if ((wk->flag & 0x80) && wk->field_0x3f6 == 0 && em->hp == 1) {
            em->hp = 0;
        }
        if (em->hp <= 0) {
            em->r_no[0] = 2;
            em->r_no[1] = 9;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        float dist;
        float limit;
        dist = SQ_DIST(&em->pos, &wk->field_0xb0);
        limit = 250000.0f;
        if (wk->field_0x340 == 15) {
            limit = 9000000.0f;
        }
        if (dist < limit) {
            switch (wk->field_0x340) {
            case 0:
                break;
            case 1:
            case 10:
            case 11:
            case 13:
            case 15:
                wk->field_0x340 = 0;
                wk->field_0x20 = em->pos;
                switch (em->field_0x4bd) {
                default:
                    switch (em->field_0x4ca) {
                    default:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    case 1:
                    case 3:
                        em->r_no[0] = 1;
                        em->r_no[1] = 1;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    }
                    break;
                case 0x24:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x50;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 0x25:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x50;
                    em->r_no[2] = 0;
                    em->r_no[3] = 1;
                    break;
                case 0x2B:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x50;
                    em->r_no[2] = 0;
                    em->r_no[3] = 2;
                    break;
                case 0x36:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x60;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 0x19:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x48;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 0x3E:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x6A;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 0x40:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x6C;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                break;
            case 2:
                wk->field_0x340 = 0;
                wk->field_0x20 = em->pos;
                em->r_no[0] = 1;
                em->r_no[1] = 0xD;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 3:
            case 4:
                if (wk->goto_switch) {
                    em->r_no[2]++;
                } else {
                    wk->field_0x340 = 0;
                    switch (em->field_0x4bd) {
                    default:
                        switch (em->field_0x4ca) {
                        default:
                            em->r_no[0] = 1;
                            em->r_no[1] = 0;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                            break;
                        case 1:
                        case 3:
                            em->r_no[0] = 1;
                            em->r_no[1] = 1;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                            break;
                        }
                        break;
                    case 0x24:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x50;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    case 0x25:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x50;
                        em->r_no[2] = 0;
                        em->r_no[3] = 1;
                        break;
                    case 0x2B:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x50;
                        em->r_no[2] = 0;
                        em->r_no[3] = 2;
                        break;
                    case 0x36:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x60;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    case 0x19:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x48;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    case 0x3E:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x6A;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    case 0x40:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x6C;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    }
                }
                break;
            case 5:
                em->r_no[2] = 4;
                break;
            case 9:
                wk->field_0x340 = 0;
                if (Em10LadderResetCk(em)) {
                    return;
                }
                Em10NextAct(em);
                break;
            case 6:
            case 7:
                em->r_no[2] = 8;
                break;
            case 12:
                em->setFindPL();
                wk->field_0x340 = 0;
                Em10NextAct(em);
                break;
            case 14:
                wk->field_0x340 = 0;
                em->r_no[0] = 1;
                em->r_no[1] = 0x1A;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            break;
        }
        if (wk->field_0x3fa <= 0 && wk->field_0x2bc > 1.9198622f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x15;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        switch (wk->field_0x340) {
        default:
            break;
        case 6:
        case 7:
        case 10:
        case 11:
        case 15:
            Em10FindCk(em, 2);
            if (wk->flag & 0x100) {
                wk->field_0x340 = 0;
                wk->field_0x20 = em->pos;
                wk->field_0x3e1 = Rnd() % 11;
                Em10FindCall(em);
                switch (em->field_0x4bd) {
                default:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x10;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 0x24:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x50;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 0x25:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x50;
                    em->r_no[2] = 0;
                    em->r_no[3] = 1;
                    break;
                case 0x2B:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x50;
                    em->r_no[2] = 0;
                    em->r_no[3] = 2;
                    break;
                case 0x36:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x60;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 0x19:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x48;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 0x3E:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x6A;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 0x40:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x6C;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                break;
            }
            break;
        case 12:
        case 13:
            float height;
            height = pPL->pos.y - em->pos.y;
            height = ABSF(height);
            if ((wk->flag & 1) && height < 1500.0f && em->pl_dist < 1.6e7f) {
                em->setFindPL();
                wk->field_0x340 = 0;
                Em10NextAct(em);
                break;
            }
            if (pSUB && (wk->flag & 0x8000000)) {
                height = pSUB->pos.y - em->pos.y;
                height = ABSF(height);
                if ((wk->flag & 2) && height < 1500.0f && wk->field_0x2b4 < 1.6e7f) {
                    em->setFindPL();
                    wk->field_0x340 = 0;
                    Em10NextAct(em);
                    break;
                }
            }
            break;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 156), EmMotion(em, 157), 5, 1, 0);
        em->r_no[2]++;
    case 3:
        em->ang.y += Muku(&em->pos, &wk->goto_switch->pos, em->ang.y, 0.19634955f);
        if (MotionMove(em, NULL)) {
            switch (em->field_0x4bd) {
            default:
                switch (em->field_0x4ca) {
                default:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 1:
                case 3:
                    em->r_no[0] = 1;
                    em->r_no[1] = 1;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                break;
            case 0x24:
                em->r_no[0] = 1;
                em->r_no[1] = 0x50;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 0x25:
                em->r_no[0] = 1;
                em->r_no[1] = 0x50;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            case 0x2B:
                em->r_no[0] = 1;
                em->r_no[1] = 0x50;
                em->r_no[2] = 0;
                em->r_no[3] = 2;
                break;
            case 0x36:
                em->r_no[0] = 1;
                em->r_no[1] = 0x60;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 0x19:
                em->r_no[0] = 1;
                em->r_no[1] = 0x48;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 0x3E:
                em->r_no[0] = 1;
                em->r_no[1] = 0x6A;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 0x40:
                em->r_no[0] = 1;
                em->r_no[1] = 0x6C;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            wk->goto_switch = NULL;
            break;
        }
        if (em->motion.field_0xcc & 1) {
            switch (wk->field_0x340) {
            case 3:
                wk->goto_switch->setOpen();
                break;
            case 4:
                wk->goto_switch->setClose();
                break;
            default:
                break;
            }
            wk->field_0x340 = 0;
            break;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 35), EmMotion(em, 36), 3, 1, 0);
        em->ang.y = GetXZAngle(&em->pos, &wk->field_0x30);
        wk->field_0x340 = 0;
        em->atari_info.flag &= ~0x300;
        em->hp = 0;
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 3;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    case 6:
        mot0 = EmMotion(em, 115);
        mot1 = EmMotion(em, 116);
        if (em->field_0x4ac & 0x1000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(em, &em->motion, mot0, mot1, 0xA, flag, 0);
        em->r_no[2]++;
    case 7:
        wk->field_0x0 = wk->field_0x30;
        em->ang.y += Muku(&em->pos, &wk->field_0x0, em->ang.y, 0.19634955f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (em->motion.field_0xcc & 0x20) {
            Em10CallVoice(em, wk->field_0x400, 8);
        }
        if (em->motion.field_0xcc & 8) {
            wk->flag |= 0x2000000;
        }
        if (MotionMove(em, NULL)) {
            wk->field_0x340 = 0;
            Em10NextAct(em);
            break;
        }
        break;
    case 8:
        mot0 = EmMotion(em, 682);
        mot1 = EmMotion(em, 683);
        MotionSetCore(em, &em->motion, mot0, mot1, 0xA, 1, 0);
        em->r_no[2]++;
    case 9:
        if (MotionMove(em, NULL)) {
            wk->field_0x340 = 0;
            wk->field_0x20 = em->pos;
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        Em10FindCk(em, 2);
        if (wk->flag & 0x100) {
            wk->field_0x340 = 0;
            wk->field_0x20 = em->pos;
            wk->field_0x3e1 = Rnd() % 11;
            switch (em->field_0x4bd) {
            default:
                em->r_no[0] = 1;
                em->r_no[1] = 0x10;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 0x24:
                em->r_no[0] = 1;
                em->r_no[1] = 0x50;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 0x25:
                em->r_no[0] = 1;
                em->r_no[1] = 0x50;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            case 0x2B:
                em->r_no[0] = 1;
                em->r_no[1] = 0x50;
                em->r_no[2] = 0;
                em->r_no[3] = 2;
                break;
            case 0x36:
                em->r_no[0] = 1;
                em->r_no[1] = 0x60;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 0x19:
                em->r_no[0] = 1;
                em->r_no[1] = 0x48;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 0x3E:
                em->r_no[0] = 1;
                em->r_no[1] = 0x6A;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 0x40:
                em->r_no[0] = 1;
                em->r_no[1] = 0x6C;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            break;
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
}

static void Em10_R1_14(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    s32 end;
    u32 frame;
    u8 no;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    em->yarare.field_0x2c &= ~0x1;
    switch (em->r_no[2]) {
    case 0:
        frame = (u32)((float)(*(u16*)EmMotion(em, 6) & 0x3FFF) * em->r_no[3] / 256.0f);
        if (em->r_no[3] != 0) {
            MotionSetCore(em, &em->motion, EmMotion(em, 6), EmMotion(em, 7), 0x1E, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 6), EmMotion(em, 7), 0x1E, 0x45, 0);
        }
        em->r_no[3] = Rnd() & 1;
        wk->timer = Rnd() % 120 + 0x78;
        em->r_no[2]++;
    case 1:
        if ((em->field_0x4ac & 0x400) && wk->field_0x340 == 0 && em->pos.y > pPL->pos.y + 500.0f) {
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 0.09817477f);
        } else {
            em->ang.y += Muku(&em->pos, &wk->field_0x70, em->ang.y, 0.09817477f);
        }
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        end = MotionMove(em, NULL);
        if ((wk->flag & 0x80) && wk->field_0x3f6 == 0 && em->hp == 1) {
            em->hp = 0;
        }
        if (em->hp <= 0) {
            if (end != 0) {
                em->r_no[0] = 2;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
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
        if (Em10AttackCk(em, 0)) {
            break;
        }
        if (wk->timer != 0) {
            wk->timer--;
        } else {
            no = MotionFrame255(&em->motion);
            wk->field_0x3e1 = Rnd() % 11;
            em->r_no[0] = 1;
            em->r_no[1] = 0x10;
            em->r_no[2] = 0;
            em->r_no[3] = no;
            break;
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
}

static void Em10_R1_15(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;
    void* mot0;
    void* mot1;
    s32 flag;

    switch (em->r_no[2]) {
    case 0:
        switch (em->r_no[3]) {
        default:
            mot0 = EmMotion(em, 24);
            mot1 = EmMotion(em, 25);
            flag = 1;
            break;
        case 1:
            mot0 = EmMotion(em, 22);
            mot1 = EmMotion(em, 23);
            break;
        }
        if (wk->field_0x2b8 < 0.0f) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        if (wk->shield) {
            mot0 = EmMotion(em, 364);
            mot1 = EmMotion(em, 365);
            if (em->field_0x4ac & 0x1000000) {
                flag = 0x41;
            } else {
                flag = 1;
            }
        }
        if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
            mot0 = EmMotion(em, 278);
            mot1 = EmMotion(em, 279);
        }
        MotionSetCore(em, &em->motion, mot0, mot1, 0xA, flag, 0);
        wk->field_0xf8 = em->ang.y + 3.1415927f;
        wk->field_0xf8 = LIMIT_ANGLE(wk->field_0xf8);
        wk->timer = 0x3C;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 8) {
            if ((em->field_0x4ac & 0x400) && wk->field_0x340 == 0 && em->pos.y > pPL->pos.y + 500.0f) {
                ang = Muku(&em->pos, &pPL->pos, wk->field_0xf8, 0.09817477f);
            } else {
                ang = Muku(&em->pos, &wk->field_0x70, wk->field_0xf8, 0.09817477f);
            }
            wk->field_0xf8 += ang;
            wk->field_0xf8 = LIMIT_ANGLE(wk->field_0xf8);
            em->ang.y += ang;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.field_0xcc & 4) {
            if ((em->field_0x4ac & 0x400) && wk->field_0x340 == 0 && em->pos.y > pPL->pos.y + 500.0f) {
                em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 0.09817477f);
            } else {
                em->ang.y += Muku(&em->pos, &wk->field_0x70, em->ang.y, 0.09817477f);
            }
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if ((em->motion.field_0xcc & 1) && (wk->flag & 0x100)) {
            wk->flag |= 0x40000;
        }
        if (wk->timer != 0) {
            wk->timer--;
            if (wk->timer == 0) {
                if (wk->flag & 0x100) {
                    Em10FindCall(em);
                }
            }
        }
        if (MotionMove(em, NULL)) {
            wk->field_0x3fa = 0x5A;
            if (em->r_no[3] == 1) {
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (em->r_no[3] == 2 && wk->field_0x340 != 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x13;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (em->field_0x4ac & 0x80) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x11;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em10AttackCk(em, 0)) {
                break;
            }
            if (Em10DashCk(em)) {
                break;
            }
            if (!Em10RunCk(em)) {
                if (em->field_0x11d == 0x16) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x6D;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                wk->field_0x3e1 = Rnd() % 11;
                em->r_no[0] = 1;
                em->r_no[1] = 0x10;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->r_no[3] != 2 && Em10LostCk(em)) {
            wk->field_0x3fa = 0x5A;
            break;
        }
        if (pG->pl_life <= 0) {
            wk->field_0x3fa = 0x5A;
            em->r_no[0] = 1;
            em->r_no[1] = 0x1B;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (pSUB && pG->sub_life <= 0) {
            wk->field_0x3fa = 0x5A;
            em->r_no[0] = 1;
            em->r_no[1] = 0x1B;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->field_0x11d != 0xA && em->field_0x11d != 0xD && Em10AttackCk(em, 0)) {
            wk->field_0x3fa = 0x5A;
            break;
        }
        break;
    }
    Em10CallVoiceRnd(em);
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
}

static void Em10_R1_16(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, 3.1415927f);
        if (ang > 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 113), EmMotion(em, 114), 0x1E, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 113), EmMotion(em, 114), 0x1E, 0x41, 0);
        }
        wk->timer = 0xA;
        em->r_no[2]++;
    case 1:
        if (wk->timer != 0) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 0.09817477f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            Em10NextAct(em);
            break;
        }
        if (Em10AttackCk(em, 0)) {
            break;
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
}

static void Em10_R1_17(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        switch (em->r_no[3]) {
        default:
        case 0:
            MotionSetCore(em, &em->motion, EmMotion(em, 684), EmMotion(em, 685), 5, 1, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 684), EmMotion(em, 685), 5, 0x41, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 152), EmMotion(em, 153), 5, 1, 0);
            break;
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 152), EmMotion(em, 153), 5, 0x41, 0);
            break;
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->field_0x3d0 = 1;
            if (Em10AttackCk(em, 0)) {
                break;
            }
            if (Em10TurnSet(em) != 0) {
                break;
            }
            Em10NextAct(em);
            break;
        }
        if (em->motion.field_0xcc & 1) {
            wk->field_0x3d0 = 1;
            if (Em10AttackCk(em, 0)) {
                break;
            }
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
}

static void Em10_R1_18(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0xA);
        wk->timer = Rnd() % 150 + 0x5A;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->field_0x4ac & 1) {
            em->field_0x4ac &= ~0x1;
            em->setFindPL();
            em->r_no[0] = 1;
            em->r_no[1] = 0x17;
            em->r_no[2] = 0;
            em->r_no[3] = em->r_no[3];
            break;
        }
        if (wk->timer != 0) {
            wk->timer--;
        } else if (Em10BackCk(em, em->r_no[3])) {
            if (!(wk->flag & 0x100)) {
                em->setFindPL();
                Em10CallVoice(em, wk->field_0x400, 8);
                if (wk->timer != 0) {
                    wk->timer--;
                    if (wk->timer == 0) {
                        Em10FindCall(em);
                    }
                }
            }
            break;
        }
        if (wk->field_0x2c4 < 4000.0f) {
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
}

static void Em10_R1_19(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0xA);
        wk->timer = Rnd() % 150 + 0x5A;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->field_0x4ac & 1) {
            em->setFindPL();
            em->r_no[0] = 1;
            em->r_no[1] = 0x17;
            em->r_no[2] = 0;
            em->r_no[3] = em->r_no[3];
            break;
        }
        if (wk->field_0x2cc < em->field_0x4a4) {
            em->setFindPL();
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
}

static void Em10_R1_1A(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 154), NULL, 5, 1, 0);
        em->field_0x4ac &= ~0x1;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            if (wk->wep_type == 8) {
                if (wk->field_0x3ea == 0 && wk->wep_type == 8 && (wk->wep)) {
                    EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1F, 0, wk->field_0x3d9, wk->wep, NULL);
                }
                wk->field_0x3ea = 2;
            }
            break;
        }
        break;
    case 2:
        wk->timer = Rnd() % 90 + 0x78;
        em->r_no[2]++;
    case 3:
        MotionMove(em, NULL);
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 0.19634955f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (em->r_no[3] != 0) {
            if (wk->field_0x2c4 < 3000.0f) {
                em->setFindPL();
                em->r_no[2]++;
                break;
            }
            if (em->field_0x4ac & 1) {
                em->setFindPL();
                em->r_no[2]++;
                break;
            }
            if (wk->field_0x340 != 0) {
                em->setFindPL();
                em->r_no[2]++;
                break;
            }
        } else {
            if (wk->field_0x2c4 < 3000.0f) {
                em->setFindPL();
                em->r_no[2]++;
                break;
            }
            if (wk->timer != 0) {
                wk->timer--;
            } else {
                em->r_no[2]++;
                break;
            }
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 155), NULL, 5, 1, 0);
        em->r_no[2]++;
    case 5:
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 0.19634955f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            wk->field_0x3d0 = 1;
            if (Em10AttackCk(em, 0)) {
                if (em->r_no[1] == 0x21) {
                    em->r_no[2] = 2;
                }
                break;
            }
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
    if ((wk->flag & 0x80) && wk->field_0x3f6 == 0 && em->hp == 1) {
        em->hp = 0;
    }
    if (em->hp <= 0) {
        em->r_no[0] = 2;
        em->r_no[1] = 9;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
}

static void Em10_R1_1B(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;
    float pl_ang;
    void* mot0;
    void* mot1;
    s32 flag;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    if (em->r_no[2] == 0) {
        pl_ang = Muku(&em->pos, &pPL->pos, em->ang.y, 3.1415927f);
        pl_ang = ABSF(pl_ang);
        if (pl_ang > 2.3561945f) {
            em->r_no[2] = 2;
        }
    }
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
        wk->field_0xe8 = 0x23;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 0.024543693f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        if (pG->pl_life <= 0) {
            break;
        }
        if (pSUB && pG->sub_life <= 0) {
            break;
        }
        if (Em10LostCk(em)) {
            break;
        }
        if (wk->field_0xe8 != 0) {
            wk->field_0xe8--;
        }
        if (wk->field_0xe8 == 0 && Ctrl12Ck(wk->ctrl12, CTRL12_ID_9) == 0 && Ctrl12Ck(wk->ctrl12, CTRL12_ID_6) == 0 && wk->field_0x3c0 == 0) {
            if (Em10ReturnCk(em)) {
                break;
            }
            if (Em10AttackCk(em, 0)) {
                break;
            }
            if (em->field_0x4ca == 0 || em->field_0x4ca == 2 || em->field_0x4ca == 6 || em->field_0x4ca == 7) {
                if (Em10DashCk(em)) {
                    if (em->r_no[0] == 1 && em->r_no[1] == 0x1B) {
                        em->r_no[2] = 1;
                        wk->field_0xe8 = 0x23;
                    }
                    break;
                }
                Em10NextAct(em);
                break;
            }
            if (wk->field_0x2cc < em->field_0x4a4) {
                Em10NextAct(em);
                break;
            }
            if (em->field_0x4ac & 0x40) {
                Em10NextAct(em);
                break;
            }
        }
        if (wk->flag & 0x20000000) {
            if (!(wk->flag & 1) || em->pl_dist > 2.25e8f || wk->field_0x2d0 > em->field_0x4a4 + 10000.0f) {
                wk->field_0x3e1 = Rnd() % 3;
                em->r_no[0] = 1;
                em->r_no[1] = 0x11;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (Em10AreaOutCk(em)) {
            break;
        }
        break;
    case 2:
        mot0 = EmMotion(em, 24);
        mot1 = EmMotion(em, 25);
        flag = 1;
        if (wk->field_0x2b8 < 0.0f) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        if (wk->shield) {
            mot0 = EmMotion(em, 364);
            mot1 = EmMotion(em, 365);
            if (em->field_0x4ac & 0x1000000) {
                flag = 0x41;
            } else {
                flag = 1;
            }
        }
        if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
            mot0 = EmMotion(em, 278);
            mot1 = EmMotion(em, 279);
        }
        MotionSetCore(em, &em->motion, mot0, mot1, 0xA, flag, 0);
        wk->field_0xf8 = em->ang.y + 3.1415927f;
        wk->timer = 0x3C;
        em->r_no[2]++;
    case 3:
        if (em->motion.field_0xcc & 8) {
            ang = Muku(&em->pos, &pPL->pos, wk->field_0xf8, 0.09817477f);
            wk->field_0xf8 += ang;
            wk->field_0xf8 = LIMIT_ANGLE(wk->field_0xf8);
            em->ang.y += ang;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
            break;
        }
        if (Em10AttackCk(em, 0)) {
            break;
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
    if ((wk->flag & 0x80) && wk->field_0x3f6 == 0 && em->hp == 1) {
        em->hp = 0;
    }
    if (em->hp <= 0) {
        em->r_no[0] = 2;
        em->r_no[1] = 9;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em10CallVoiceRnd(em);
}

static void Em10_R1_1C(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0xA);
        wk->timer = 0xA;
        wk->field_0xe8 = 0x23;
        em->r_no[2]++;
    case 1:
        if (wk->timer != 0) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 0.09817477f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        MotionMove(em, NULL);
        ang = Muku(&em->pos, &pPL->pos, em->ang.y, 3.1415927f);
        ang = ABSF(ang);
        if (ang > 0.7853982f) {
            if (pG->pl_life <= 0) {
                break;
            }
            if (pSUB && pG->sub_life <= 0) {
                break;
            }
            Em10NextAct(em);
            break;
        }
        if (Em10AttackCk(em, 0)) {
            break;
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
    if ((wk->flag & 0x80) && wk->field_0x3f6 == 0 && em->hp == 1) {
        em->hp = 0;
    }
    if (em->hp <= 0) {
        em->r_no[0] = 2;
        em->r_no[1] = 9;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
}

static void Em10_R1_1D(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    u32 type;
    Vec pos0;
    Vec pos1;
    float ang;

    if (em->r_no[2] == 0 && (Rnd() & 1)) {
        em->r_no[2] = 2;
    }
    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        type = Rnd() & 1;
        if ((Rnd() & 1) == 0) {
            pos0.x = 0.0f;
            pos0.y = 250.0f;
            pos0.z = 0.0f;
            pos0.x = 0.0f;
            pos0.y = 250.0f;
            pos0.z = -1000.0f;
            PSMTXMultVec(em->field_0x10, &pos0, &pos0);
            PSMTXMultVec(em->field_0x10, &pos1, &pos1);
            if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0) == 0) {
                type = 2;
            } else {
                pos0.x = 0.0f;
                pos0.y = 250.0f;
                pos0.z = 1000.0f;
                PSMTXMultVec(em->field_0x10, &pos1, &pos1);
                if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0) == 0) {
                    type = 3;
                }
            }
        }
        switch (type) {
        default:
        case 0:
            MotionSetCore(em, &em->motion, EmMotion(em, 120), NULL, 0x1E, 1, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 120), NULL, 0x1E, 0x41, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 680), EmMotion(em, 681), 0x1E, 1, 0);
            break;
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 680), EmMotion(em, 681), 0x1E, 0x41, 0);
            break;
        }
        wk->timer = 0xF;
        wk->field_0xe8 = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em10NextAct(em);
            break;
        }
        if (wk->timer != 0) {
            wk->timer--;
        } else if (Em10AimedCk(em)) {
            wk->field_0xe8++;
            if (wk->field_0xe8 >= 0xB) {
                em->r_no[2] = 2;
                break;
            }
        } else {
            wk->field_0xe8 = 0;
        }
        break;
    case 2:
        ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, 3.1415927f);
        if (ang > 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 113), EmMotion(em, 114), 0x1E, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 113), EmMotion(em, 114), 0x1E, 0x41, 0);
        }
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
    if ((wk->flag & 0x80) && wk->field_0x3f6 == 0 && em->hp == 1) {
        em->hp = 0;
    }
    if (em->hp <= 0) {
        em->r_no[0] = 2;
        em->r_no[1] = 9;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
}

static void Em10_R1_1E(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        switch (em->field_0x4ca) {
        case 6:
        case 7:
        case 8:
            wk->field_0x3be = 0;
            break;
        default:
            wk->field_0x3be = Rnd() % 60 + 0x3C;
            break;
        }
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x10;
        wk->flag |= 0x1000000;
        em->setStatus(EM_STATUS_3);
        MotionMove(em, NULL);
        if (em->pl_dist > 6250000.0f && (wk->parasite)) {
            switch (wk->field_0x3fb) {
            default:
            case 2:
            case 0:
                if (wk->parasite->ckAtkEnable() != 0) {
                    wk->parasite->setAtk(1);
                }
                break;
            case 1:
                break;
            }
        }
        if (wk->field_0x3be != 0) {
            wk->field_0x3be--;
            break;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0x1F;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_1F(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    s32 flag;

    switch (em->r_no[2]) {
    case 0:
        if (em->motion.flag & 0x40) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        if (wk->flag & 0x20) {
            MotionSetCore(em, &em->motion, EmMotion(em, 109), EmMotion(em, 110), 0xF, flag, 0);
        } else if (em->field_0x11d == 6) {
            MotionSetCore(em, &em->motion, EmMotion(em, 170), EmMotion(em, 173), 0xF, flag, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 111), EmMotion(em, 112), 0xF, flag, 0);
        }
        if (!(wk->flag & 0x80)) {
            Em10CallVoice(em, wk->field_0x407, 8);
        }
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 0x80) {
            wk->flag |= 8;
            wk->flag |= 0x10;
            wk->flag |= 0x1000000;
            em->setStatus(EM_STATUS_3);
        } else {
            wk->flag &= ~0x10;
            wk->flag &= ~0x1000000;
        }
        if (MotionMove(em, NULL)) {
            Em10NextAct(em);
            break;
        }
        if (em->pl_dist > 6250000.0f && (wk->parasite)) {
            switch (wk->field_0x3fb) {
            default:
            case 2:
            case 0:
                if (wk->parasite->ckAtkEnable() != 0) {
                    wk->parasite->setAtk(1);
                }
                break;
            case 1:
                break;
            }
        }
        if (em->motion.field_0xcc & 2) {
            Em10DownEffSet(em, 0);
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_3B(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    s32 flag;
    void* mot0;
    void* mot1;
    s32 frame;

    switch (em->r_no[2]) {
    case 0:
        if (Rnd() & 1) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        if (em->r_no[3] != 0) {
            mot0 = EmMotion(em, 29);
            mot1 = EmMotion(em, 30);
        } else {
            mot0 = EmMotion(em, 27);
            mot1 = EmMotion(em, 28);
        }
        frame = Rnd() % 5 & 0xFF;
        MotionSetCore(em, &em->motion, mot0, mot1, 6, flag, frame);
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x2000;
        if (MotionMove(em, NULL)) {
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
    wk->flag |= 0x2000;
    Em10DmgAreaSet(em, 500.0f);
}

static void Em10_R1_3C(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Mtx m;
    Vec v;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 31), EmMotion(em, 32), 0xA, 1, 0);
        PSVECSubtract(&wk->field_0xa0, &em->pos, &wk->field_0xa0);
        PSMTXRotRad(m, 'y', em->ang.y);
        PSMTXInverse(m, m);
        PSMTXMultVecSR(m, &wk->field_0xa0, &wk->field_0xa0);
        wk->field_0xa0.y = 0.0f;
        em->r_no[2]++;
    case 1:
        PSVECScale(&wk->field_0xa0, &v, 0.2f);
        PSVECSubtract(&wk->field_0xa0, &v, &wk->field_0xa0);
        PSMTXRotRad(m, 'y', em->ang.y);
        PSMTXMultVecSR(m, &v, &v);
        PSVECAdd(&em->pos, &v, &em->pos);
        if (em->motion.field_0xcc & 4) {
            wk->flag |= 0x20000;
            em->setStatus(EM_STATUS_3);
        }
        if (MotionMove(em, NULL)) {
            Em10NextAct(em);
            wk->field_0x3ee = 0;
            wk->field_0x3ef = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_3D(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    void* mot0;
    void* mot1;
    s32 flag;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        mot0 = EmMotion(em, 121);
        mot1 = EmMotion(em, 122);
        if (em->field_0x4ac & 0x1000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        if (wk->wep) {
            switch (wk->wep_type) {
            case 4:
                mot0 = EmMotion(em, 233);
                mot1 = EmMotion(em, 234);
                SndCall(6, 0x50, &em->pos, 0, 0, em);
                break;
            }
        }
        MotionSetCore(em, &em->motion, mot0, mot1, 0xA, flag, 0);
        Em10CallVoice(em, wk->field_0x408, 8);
        wk->field_0x3d1 = 0;
        em->r_no[2]++;
    case 1:
        em->atari_info.flag |= 4;
        wk->field_0x3f1 = 2;
        if (MotionMove(em, NULL)) {
            wk->field_0x3c0 = 0xF;
            Em10NextAct(em);
            break;
        }
        if ((em->motion.field_0xcc & 0x20) || (em->motion.field_0xcc & 1)) {
            if (em->motion.field_0xcc & 1) {
                switch (wk->wep_type) {
                case 4:
                    Em10DoorHitCk(em, 2);
                    Em10RackHitCk(em, 2);
                    break;
                default:
                    u32 hit = Em10DoorHitCk(em, 1);
                    switch (hit) {
                    default:
                    case 0:
                    case 2:
                        Em10RackHitCk(em, 2);
                        break;
                    case 1:
                        Em10RackHitCk(em, 0);
                        break;
                    }
                }
            } else {
                Em10DoorHitCk(em, 0);
                Em10RackHitCk(em, 0);
            }
        } else if (em->motion.field_0xcc & 4) {
            bool hit = true;
            if (Em10DoorAtkCk(em)) {
                hit = false;
            }
            if (Em10RackAtkCk(em)) {
                hit = false;
            }
            if (hit) {
                em->r_no[2]++;
                break;
            }
        }
        break;
    case 2:
        mot0 = EmMotion(em, 121);
        mot1 = EmMotion(em, 123);
        if (em->field_0x4ac & 0x1000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(em, &em->motion, mot0, mot1, 0xA, flag, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            wk->field_0x3c0 = 0xF;
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_3E(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    void* mot0;
    void* mot1;
    s32 flag;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        mot0 = EmMotion(em, 124);
        mot1 = EmMotion(em, 125);
        if (em->field_0x4ac & 0x1000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        Em10CallVoice(em, wk->field_0x408, 8);
        if (wk->wep) {
            switch (wk->wep_type) {
            case 4:
                mot0 = EmMotion(em, 233);
                mot1 = EmMotion(em, 234);
                SndCall(6, 0x50, &em->pos, 0, 0, em);
                break;
            }
        }
        MotionSetCore(em, &em->motion, mot0, mot1, 0xA, flag, 0);
        wk->field_0x3d1 = 0;
        em->r_no[2]++;
    case 1:
        em->atari_info.flag |= 4;
        wk->field_0x3f1 = 2;
        if (MotionMove(em, NULL)) {
            wk->field_0x3c0 = 0xF;
            Em10NextAct(em);
            break;
        }
        if (em->motion.field_0xcc & 1) {
            Em10DoorHitCk(em, 2);
            Em10RackHitCk(em, 2);
        }
        break;
    case 2:
        mot0 = EmMotion(em, 121);
        mot1 = EmMotion(em, 123);
        if (em->field_0x4ac & 0x1000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(em, &em->motion, mot0, mot1, 0xA, flag, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            wk->field_0x3c0 = 0xF;
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_3F(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    void* mot0;
    void* mot1;
    s32 flag;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        mot0 = EmMotion(em, 121);
        mot1 = EmMotion(em, 122);
        if (em->field_0x4ac & 0x1000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        if (wk->wep) {
            switch (wk->wep_type) {
            case 4:
                mot0 = EmMotion(em, 233);
                mot1 = EmMotion(em, 234);
                SndCall(6, 0x50, &em->pos, 0, 0, em);
                break;
            }
        }
        MotionSetCore(em, &em->motion, mot0, mot1, 0xA, flag, 0);
        Em10CallVoice(em, wk->field_0x408, 8);
        wk->field_0x3d1 = 0;
        em->r_no[2]++;
    case 1:
        em->atari_info.flag |= 4;
        wk->field_0x3f1 = 2;
        if (MotionMove(em, NULL)) {
            wk->field_0x3c0 = 0xF;
            Em10NextAct(em);
            break;
        }
        if ((em->motion.field_0xcc & 0x20) || (em->motion.field_0xcc & 1)) {
            if (em->motion.field_0xcc & 1) {
                bool hit = false;
                if ((wk->window) && wk->window->hp > 0) {
                    if (wk->window->hp < 2 || wk->wep_type == 4) {
                        wk->window->SetBreakAll(&em->pos, 0, cEmWindow::EspBreakType_0);
                        wk->window = NULL;
                        hit = true;
                    } else {
                        wk->window->SetShake();
                    }
                }
                if (wk->wep_type == 4 || hit) {
                    Em10DoorHitCk(em, 2);
                    Em10RackHitCk(em, 2);
                } else {
                    Em10RackHitCk(em, 0);
                }
            } else {
                if ((wk->window) && wk->window->hp > 0) {
                    wk->window->SetShake();
                }
                Em10DoorHitCk(em, 0);
                Em10RackHitCk(em, 0);
            }
        } else if (em->motion.field_0xcc & 4) {
            bool hit = true;
            if ((wk->window) && wk->window->hp > 0) {
                hit = false;
            }
            if (Em10DoorAtkCk(em)) {
                hit = false;
            }
            if (Em10RackAtkCk(em)) {
                hit = false;
            }
            if (hit) {
                em->r_no[2]++;
                break;
            }
        }
        break;
    case 2:
        mot0 = EmMotion(em, 121);
        mot1 = EmMotion(em, 123);
        if (em->field_0x4ac & 0x1000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(em, &em->motion, mot0, mot1, 0xA, flag, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            wk->field_0x3c0 = 0xF;
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_40(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cParts* parts;
    float dist;
    s32 status;
    Vec v;
    Vec speed;
    Vec ang_speed;
    float scale;
    s32 flag;
    Mtx m;
    Vec pos;
    float floor;

    switch (em->r_no[2]) {
    case 0:
        PSMTXRotRad(m, 'y', wk->ladder->ang.y);
        TransMatrix(m, wk->ladder->pos);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 300.0f;
        PSMTXMultVec(m, &pos, &pos);
        PSVECSubtract(&pos, &em->pos, &wk->field_0xa0);
        em->ang.y = wk->ladder->ang.y + 3.1415927f;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        em->r_no[3] = Rnd() & 1;
        if (em->r_no[3] != 0) {
            flag = 0;
        } else {
            flag = 0x40;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 188), EmMotion(em, 189), 0xA, flag, 0);
        wk->timer = wk->ladder->getLadderNum();
        wk->field_0x0 = em->pos;
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x10000;
        em->setStatus(EM_STATUS_3);
        em->pos.x = wk->field_0x0.x;
        em->pos.z = wk->field_0x0.z;
        PSVECScale(&wk->field_0xa0, &v, 0.3f);
        PSVECAdd(&em->pos, &v, &em->pos);
        PSVECSubtract(&wk->field_0xa0, &v, &wk->field_0xa0);
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        scale = 1.0f / em->sca.x;
        PSVECScale(&speed, &speed, scale);
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        if (MotionMove(em, NULL)) {
            wk->timer -= 4;
            if (wk->timer <= 0) {
                em->r_no[2] = 4;
            } else {
                em->r_no[2]++;
            }
            break;
        }
        break;
    case 2:
        if (em->r_no[3] != 0) {
            flag = 4;
        } else {
            flag = 0x44;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 190), EmMotion(em, 191), 0xA, flag, 0);
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x10000;
        em->setStatus(EM_STATUS_3);
        em->pos.x = wk->field_0x0.x;
        em->pos.z = wk->field_0x0.z;
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        scale = 1.0f / em->sca.x;
        PSVECScale(&speed, &speed, scale);
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        if (MotionMove(em, NULL)) {
            wk->timer -= 2;
            if (wk->timer <= 0) {
                em->r_no[2] = 4;
            }
            break;
        }
        if (STA_CK(STATUS_FLAG_2D)) {
            parts = pPL->getPartsPtr(4);
            pos = parts->world;
            dist = SQ_DIST(&em->pos, &pos);
            if (dist < 90000.0f) {
                em->dmg_info.pos = pPL->pos;
                em->r_no[0] = 2;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        break;
    case 4:
        if (em->r_no[3] != 0) {
            flag = 0;
        } else {
            flag = 0x40;
        }
        if (wk->ladder->getType() == 1) {
            MotionSetCore(em, &em->motion, EmMotion(em, 194), EmMotion(em, 195), 0xA, flag, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 192), EmMotion(em, 193), 0xA, flag, 0);
        }
        em->r_no[2]++;
    case 5:
        if (!(em->motion.field_0xcc & 4)) {
            em->pos.x = wk->field_0x0.x;
            em->pos.z = wk->field_0x0.z;
            wk->flag |= 0x10000;
            em->setStatus(EM_STATUS_3);
        }
        if (em->motion.field_0xcc & 8) {
            floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
            if (em->pos.y < floor) {
                em->pos.y = floor;
            }
        }
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        scale = 1.0f / em->sca.x;
        PSVECScale(&speed, &speed, scale);
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        if (MotionMove(em, NULL)) {
            wk->field_0x3c0 = 0xF;
            Em10NextAct(em);
            wk->field_0x3ee = 0;
            wk->field_0x3ef = 0;
            break;
        }
        if (STA_CK(STATUS_FLAG_2D) && !(em->motion.field_0xcc & 4)) {
            parts = pPL->getPartsPtr(4);
            pos = parts->world;
            dist = SQ_DIST(&em->pos, &pos);
            if (dist < 90000.0f) {
                em->dmg_info.pos = pPL->pos;
                em->r_no[0] = 2;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        break;
    }
    wk->field_0x0 = em->pos;
    status = wk->ladder->getStatus();
    if ((wk->flag & 0x10000) && status == 3) {
        em->dmg_info.pos = pPL->pos;
        em->r_no[0] = 2;
        em->r_no[1] = 6;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em10SetHandModel(em, 0);
    if (em->r_no[3] != 0) {
        if (em->motion.field_0xcc & 1) {
            SndCall(6, 0x46, &em->pos, 0, 0, em);
        }
        if (em->motion.field_0xcc & 2) {
            SndCall(6, 0x45, &em->pos, 0, 0, em);
        }
    } else {
        if (em->motion.field_0xcc & 1) {
            SndCall(6, 0x45, &em->pos, 0, 0, em);
        }
        if (em->motion.field_0xcc & 2) {
            SndCall(6, 0x46, &em->pos, 0, 0, em);
        }
    }
}

static void Em10_R1_41(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cParts* parts;
    float dist;
    Vec v;
    Vec speed;
    Vec ang_speed;
    float scale;
    s32 flag;
    Mtx m;
    Vec pos;

    switch (em->r_no[2]) {
    case 0:
        PSMTXRotRad(m, 'y', wk->field_0x33c + 3.1415927f);
        TransMatrix(m, wk->field_0xa0);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 100.0f;
        PSMTXMultVec(m, &pos, &pos);
        PSVECSubtract(&pos, &em->pos, &wk->field_0xa0);
        wk->timer = em->r_no[3];
        em->r_no[3] = Rnd() & 1;
        if (em->r_no[3] != 0) {
            flag = 0;
        } else {
            flag = 0x40;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 196), EmMotion(em, 197), 0xA, flag, 0);
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x10000;
        em->setStatus(EM_STATUS_3);
        PSVECScale(&wk->field_0xa0, &v, 0.3f);
        PSVECAdd(&em->pos, &v, &em->pos);
        PSVECSubtract(&wk->field_0xa0, &v, &wk->field_0xa0);
        em->ang.y += Muku2(em->ang.y, wk->field_0x33c, 0.3926991f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        scale = 1.0f / em->sca.x;
        PSVECScale(&speed, &speed, scale);
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        if (MotionMove(em, NULL)) {
            wk->timer -= 2;
            if (wk->timer <= 0) {
                em->r_no[2] = 4;
            } else {
                em->r_no[2]++;
            }
            break;
        }
        break;
    case 2:
        if (em->r_no[3] != 0) {
            flag = 4;
        } else {
            flag = 0x44;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 198), EmMotion(em, 199), 0xA, flag, 0);
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x10000;
        em->setStatus(EM_STATUS_3);
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        scale = 1.0f / em->sca.x;
        PSVECScale(&speed, &speed, scale);
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        if (MotionMove(em, NULL)) {
            wk->timer -= 1;
            if (wk->timer <= 0) {
                em->r_no[2] = 4;
            }
            break;
        }
        if (STA_CK(STATUS_FLAG_2D)) {
            parts = pPL->getPartsPtr(4);
            pos = parts->world;
            dist = SQ_DIST(&em->pos, &pos);
            if (dist < 90000.0f) {
                em->dmg_info.pos = pPL->pos;
                em->r_no[0] = 2;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        break;
    case 4:
        if (em->r_no[3] != 0) {
            flag = 0;
        } else {
            flag = 0x40;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 200), EmMotion(em, 201), 0xA, flag, 0);
        em->r_no[2]++;
    case 5:
        if (!(em->motion.field_0xcc & 4)) {
            wk->flag |= 0x10000;
            em->setStatus(EM_STATUS_3);
        }
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        scale = 1.0f / em->sca.x;
        PSVECScale(&speed, &speed, scale);
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        if (MotionMove(em, NULL)) {
            wk->field_0x3c0 = 0xF;
            Em10NextAct(em);
            break;
        }
        if (STA_CK(STATUS_FLAG_2D) && !(em->motion.field_0xcc & 4)) {
            parts = pPL->getPartsPtr(4);
            pos = parts->world;
            dist = SQ_DIST(&em->pos, &pos);
            if (dist < 90000.0f) {
                em->dmg_info.pos = pPL->pos;
                em->r_no[0] = 2;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        break;
    }
    Em10SetHandModel(em, 0);
    if (em->r_no[3] != 0) {
        if (em->motion.field_0xcc & 1) {
            SndCall(6, 0x63, &em->pos, 0, 0, em);
        }
        if (em->motion.field_0xcc & 2) {
            SndCall(6, 0x62, &em->pos, 0, 0, em);
        }
    } else {
        if (em->motion.field_0xcc & 1) {
            SndCall(6, 0x62, &em->pos, 0, 0, em);
        }
        if (em->motion.field_0xcc & 2) {
            SndCall(6, 0x63, &em->pos, 0, 0, em);
        }
    }
}

static void Em10_R1_42(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec v;
    float ang;
    Mtx m;
    Vec pos;
    s32 flag;

    switch (em->r_no[2]) {
    case 0:
        PSMTXRotRad(m, 'y', wk->ladder->ang.y);
        TransMatrix(m, wk->ladder->pos);
        ang = Muku2(wk->ladder->ang.y, em->ang.y, 3.1415927f);
        if (ang > 0.0f) {
            pos.x = -615.27f;
            pos.y = 0.0f;
            pos.z = 1432.8f;
            flag = 1;
            wk->field_0x33c = wk->ladder->ang.y + 1.5707964f;
        } else {
            pos.x = 615.27f;
            pos.y = 0.0f;
            pos.z = 1432.8f;
            flag = 0x41;
            wk->field_0x33c = wk->ladder->ang.y - 1.5707964f;
        }
        wk->field_0x33c = Muku2(em->ang.y, wk->field_0x33c, 3.1415927f);
        PSMTXMultVec(m, &pos, &pos);
        PSVECSubtract(&pos, &em->pos, &wk->field_0xa0);
        MotionSetCore(em, &em->motion, EmMotion(em, 186), NULL, 0xA, flag, 0);
        wk->timer = 0x1F;
        wk->field_0xe8 = wk->timer + 0x52;
        em->r_no[2]++;
    case 1:
        PSVECScale(&wk->field_0xa0, &v, 0.2f);
        PSVECAdd(&em->pos, &v, &em->pos);
        PSVECSubtract(&wk->field_0xa0, &v, &wk->field_0xa0);
        ang = wk->field_0x33c * 0.2f;
        em->ang.y += ang;
        wk->field_0x33c -= ang;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (wk->timer != 0) {
            wk->timer--;
            if (wk->timer == 0) {
                wk->ladder->setReset(1);
            }
        }
        if (wk->field_0xe8 != 0) {
            wk->field_0xe8--;
            if (wk->timer == 0) {
                wk->flag |= 0x200000;
            }
        } else if (wk->ladder) {
            wk->ladder = NULL;
        }
        if (MotionMove(em, NULL)) {
            wk->field_0x3c0 = 0xF;
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_43(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float floor;
    s32 end;
    Vec v;

    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3] != 0) {
            MotionSetCore(em, &em->motion, EmMotion(em, 35), EmMotion(em, 36), 3, 1, 0);
            PSVECSubtract(&wk->field_0xa0, &em->pos, &wk->field_0xa0);
            wk->field_0xa0.y = 0.0f;
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 33), EmMotion(em, 34), 3, 1, 0);
            wk->field_0xa0.x = 0.0f;
            wk->field_0xa0.y = 0.0f;
            wk->field_0xa0.z = 0.0f;
        }
        wk->field_0x100 = 0;
        Em10CallVoice(em, wk->field_0x40e, 8);
        em->r_no[2]++;
    case 1:
        PSVECScale(&wk->field_0xa0, &v, 0.2f);
        PSVECAdd(&em->pos, &v, &em->pos);
        PSVECSubtract(&wk->field_0xa0, &v, &wk->field_0xa0);
        wk->flag |= 0x10080000;
        em->setStatus(EM_STATUS_3);
        end = MotionMove(em, NULL);
        if (wk->field_0x100 == 0) {
            Em10LandEffSet(em);
            if (CheckInWater(em, 0) != 0) {
                wk->field_0x100 = 1;
                if (pG->room_no == 0x311) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 3, 0, 0, NULL, NULL);
                    SndCall(6, 0xA, &em->pos, 0, 0, em);
                } else {
                    EstSetEm10WaterFall(em);
                    SndCall(6, 0x16, &em->pos, 0, 0, em);
                }
            }
        }
        if (em->motion.field_0xcc & 0x40) {
            break;
        }
        v = em->pos;
        v.y = em->old_pos.y;
        floor = SatMgr.getFloor(&v, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            wk->field_0x90.y = 0.0f;
            SndCall(8, 5, &em->pos, em->id, 0, em);
            MotionSetCore(em, &em->motion, EmMotion(em, 37), NULL, 3, 1, 0);
            MotionMove(em, NULL);
            em->r_no[2] = 4;
            break;
        }
        if (end != 0) {
            em->r_no[2]++;
            break;
        }
        break;
    case 2:
        wk->field_0x90.x = 0.0f;
        wk->field_0x90.y = -400.0f;
        wk->field_0x90.z = 0.0f;
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x10080000;
        em->setStatus(EM_STATUS_3);
        PSVECAdd(&em->pos, &wk->field_0x90, &em->pos);
        wk->field_0x90.y -= 20.0f;
        if (wk->field_0x100 == 0) {
            Em10LandEffSet(em);
            if (CheckInWater(em, 0) != 0) {
                wk->field_0x100 = 1;
                if (pG->room_no == 0x311) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 3, 0, 0, NULL, NULL);
                    SndCall(6, 0xA, &em->pos, 0, 0, em);
                } else {
                    EstSetEm10WaterFall(em);
                    SndCall(6, 0x16, &em->pos, 0, 0, em);
                }
            }
        }
        MotionMove(em, NULL);
        v = em->pos;
        v.y = em->old_pos.y;
        floor = SatMgr.getFloor(&v, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            wk->field_0x90.y = 0.0f;
            SndCall(8, 5, &em->pos, em->id, 0, em);
            MotionSetCore(em, &em->motion, EmMotion(em, 37), NULL, 3, 1, 0);
            MotionMove(em, NULL);
            em->r_no[2] = 4;
            break;
        }
        break;
    case 4:
        if (CheckInWater(em, 0) != 0) {
            Em10LandEffSet(em);
            if (wk->field_0x100 == 0) {
                wk->field_0x100 = 1;
                if (pG->room_no == 0x311) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 3, 0, 0, NULL, NULL);
                    SndCall(6, 0xA, &em->pos, 0, 0, em);
                } else {
                    EstSetEm10WaterFall(em);
                    SndCall(6, 0x16, &em->pos, 0, 0, em);
                }
            }
        } else if (ChkWaterEffectEnable(em->pos) != 0) {
            EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, 0x10, 0x31, 0, 0, em, NULL);
        } else {
            EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, 0x10, 0x17, 0, 0, em, NULL);
        }
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            wk->field_0x3c0 = 0xF;
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
    Em10DmgAreaSet(em, 800.0f);
}

static void Em10_R1_44(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Mtx m;
    Vec v;
    Vec pos;
    float floor;
    float scale;
    float dist;
    Vec speed;
    Vec ang_speed;

    switch (em->r_no[2]) {
    case 0:
        if (wk->field_0x40f == 1 && pG->field_0x7e70 != 0) {
            MotionSetCore(em, &em->motion, (void*)pG->field_0x7e70, EmMotion(em, 141), 0xA, 0, 0);
            dist = 3000.0f;
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 140), EmMotion(em, 141), 0xA, 0, 0);
            dist = 4000.0f;
        }
        PSMTXRotRad(m, 'y', em->ang.y);
        TransMatrix(m, em->pos);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = dist;
        PSMTXMultVec(m, &pos, &pos);
        floor = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
        wk->field_0xf8 = floor - em->pos.y;
        if (floor > 1000.0f) {
            wk->field_0xf8 = 0.0f;
        }
        if (floor < 0.0f) {
            wk->field_0xf8 = 0.0f;
        }
        wk->field_0x100 = 0;
        Em10CallVoice(em, wk->field_0x40e, 8);
        em->r_no[2]++;
    case 1:
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        if (em->motion.field_0xcc & 4) {
            wk->flag |= 0x80000;
            wk->flag |= 0x100000;
            wk->flag |= 0x1000;
            floor = wk->field_0xf8 * 0.1f;
            em->pos.y += floor;
            wk->field_0xf8 -= floor;
            scale = 1.0f / em->sca.x;
            PSVECScale(&speed, &speed, scale);
        }
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        em->setStatus(EM_STATUS_3);
        if (wk->field_0x100 == 0) {
            Em10LandEffSet(em);
            if (CheckInWater(em, 0) != 0) {
                wk->field_0x100 = 1;
                if (pG->room_no == 0x311) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 3, 0, 0, NULL, NULL);
                    SndCall(6, 0xA, &em->pos, 0, 0, em);
                } else {
                    EstSetEm10WaterFall(em);
                    SndCall(6, 0x16, &em->pos, 0, 0, em);
                }
            }
        }
        if (em->motion.field_0xcc & 1) {
            v = em->pos;
            v.y = em->old_pos.y;
            floor = SatMgr.getFloor(&v, NULL, 600.0f, 100000.0f, 0);
            if (em->pos.y < floor) {
                em->pos.y = floor;
                wk->field_0x90.y = 0.0f;
                SndCall(8, 5, &em->pos, em->id, 0, em);
                MotionSetCore(em, &em->motion, EmMotion(em, 37), NULL, 3, 1, 0);
                MotionMove(em, NULL);
                em->r_no[2] = 4;
                break;
            }
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            break;
        }
        break;
    case 2:
        wk->field_0x90.x = 0.0f;
        wk->field_0x90.y = -400.0f;
        wk->field_0x90.z = 0.0f;
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x10080000;
        em->setStatus(EM_STATUS_3);
        PSVECAdd(&em->pos, &wk->field_0x90, &em->pos);
        wk->field_0x90.y -= 20.0f;
        if (wk->field_0x100 == 0) {
            Em10LandEffSet(em);
            if (CheckInWater(em, 0) != 0) {
                wk->field_0x100 = 1;
                if (pG->room_no == 0x311) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 3, 0, 0, NULL, NULL);
                    SndCall(6, 0xA, &em->pos, 0, 0, em);
                } else {
                    EstSetEm10WaterFall(em);
                    SndCall(6, 0x16, &em->pos, 0, 0, em);
                }
            }
        }
        MotionMove(em, NULL);
        v = em->pos;
        v.y = em->old_pos.y;
        floor = SatMgr.getFloor(&v, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            wk->field_0x90.y = 0.0f;
            SndCall(8, 5, &em->pos, em->id, 0, em);
            MotionSetCore(em, &em->motion, EmMotion(em, 37), NULL, 3, 1, 0);
            MotionMove(em, NULL);
            em->r_no[2] = 4;
            break;
        }
        break;
    case 4:
        if (CheckInWater(em, 0) != 0) {
            Em10LandEffSet(em);
            if (wk->field_0x100 == 0) {
                wk->field_0x100 = 1;
                if (pG->room_no == 0x311) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 3, 0, 0, NULL, NULL);
                    SndCall(6, 0xA, &em->pos, 0, 0, em);
                } else {
                    EstSetEm10WaterFall(em);
                    SndCall(6, 0x16, &em->pos, 0, 0, em);
                }
            }
        } else if (ChkWaterEffectEnable(em->pos) != 0) {
            EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, 0x10, 0x31, 0, 0, em, NULL);
        } else {
            EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, 0x10, 0x17, 0, 0, em, NULL);
        }
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            wk->field_0x3c0 = 0xF;
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
    Em10DmgAreaSet(em, 800.0f);
}

static void Em10_R1_45(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Mtx m;
    Vec pos0;
    Vec pos1;
    Vec v;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 416), EmMotion(em, 417), 0xA, 1, 0);
        wk->field_0xf8 = (wk->field_0xa0.y - em->pos.y) + 500.0f;
        wk->field_0xf8 *= 0.010989011f;
        wk->field_0x90.x = 0.0f;
        wk->field_0x90.y = wk->field_0xf8 * 13.0f;
        wk->field_0x90.z = 0.0f;
        em->ang.y = wk->field_0x33c;
        PSMTXRotRad(m, 'y', wk->field_0x33c);
        TransMatrix(m, wk->field_0xa0);
        ScaleMatrix(m, em->sca);
        pos0.x = 0.0f;
        pos0.y = 0.0f;
        pos0.z = 1448.59f;
        PSMTXMultVec(m, &pos0, &pos0);
        RotMatrix(em->field_0x10, em->ang);
        TransMatrix(em->field_0x10, em->pos);
        ScaleMatrix(em->field_0x10, em->sca);
        pos1.x = 0.0f;
        pos1.y = 0.0f;
        pos1.z = 1448.59f;
        PSMTXMultVec(em->field_0x10, &pos1, &pos1);
        PSVECSubtract(&pos0, &pos1, &wk->field_0x0);
        wk->field_0x0.y = 0.0f;
        Em10CallVoice(em, wk->field_0x40d, 8);
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 0x40) {
            wk->flag |= 0x80000;
            wk->flag |= 0x100000;
            if (em->motion.field_0xcc & 4) {
                PSVECAdd(&em->pos, &wk->field_0x90, &em->pos);
                wk->field_0x90.y -= 33.333332f;
            } else {
                em->dmg_info.time = 2;
                PSVECAdd(&em->pos, &wk->field_0x90, &em->pos);
                wk->field_0x90.y -= wk->field_0xf8;
            }
            PSVECScale(&wk->field_0x0, &v, 0.1f);
            PSVECAdd(&em->pos, &v, &em->pos);
            PSVECSubtract(&wk->field_0x0, &v, &wk->field_0x0);
        }
        if (MotionMove(em, NULL)) {
            wk->field_0x3c0 = 0xF;
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
    Em10DmgAreaSet(em, 800.0f);
}

static void Em10_R1_46(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 165), NULL, 0xA, 1, 0);
        KeyStop(0x540EFCF1000UL);
        wk->field_0x318 = SndCall(8, 0x84, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        em->dmg_info.time = 2;
        if (em->motion.field_0xd4 > 35.7f && em->motion.field_0xd4 < 36.3f) {
            Em10SetBodyModel(em, 1);
            SndCall(8, 0x86, &em->pos, em->id, 0, em);
        }
        if (em->motion.field_0xd4 > 40.7f && em->motion.field_0xd4 < 41.3f) {
            Em10DispSubModel(em, 1);
        }
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 0.09817477f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        if (SubScreenOpen((SS_OPEN_FLAG)0x10, SS_ATTR_FLAG_0) != 0) {
            em->r_no[2]++;
        }
        break;
    case 3:
        MotionSetCore(em, &em->motion, EmMotion(em, 167), NULL, 0xA, 1, 0);
        SndCall(8, 0x86, &em->pos, em->id, 0, em);
        wk->field_0x318 = SndCall(8, 0x9A, &em->pos, em->id, 0, em);
        SPF_OFF(STOP_FLAG_00);
        em->r_no[2]++;
    case 4:
        if (em->motion.field_0xd4 > 33.7f && em->motion.field_0xd4 < 34.3f) {
            Em10SetBodyModel(em, 0);
        }
        if (em->motion.field_0xd4 > 26.7f && em->motion.field_0xd4 < 27.3f) {
            Em10DispSubModel(em, 0);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_47(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cParts* parts;

    em->atari_info.flag &= ~0x300;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 442), NULL, 0, 5, 0);
        wk->field_0x2d8 = NULL;
        wk->field_0xc0.x = 1.0f;
        wk->field_0xc0.y = 1.0f;
        wk->field_0xc0.z = 1.0f;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (Em10RobotCk(em)) {
            em->r_no[2]++;
            break;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 442), NULL, 0, 5, 0);
        em->r_no[2]++;
    case 3:
        em->pos.x = 0.0f;
        em->pos.y = 0.0f;
        em->pos.z = 0.0f;
        em->ang.x = 0.0f;
        em->ang.y = 0.0f;
        em->ang.z = 0.0f;
        RotMatrix(em->field_0x10, em->ang);
        TransMatrix(em->field_0x10, em->pos);
        ScaleMatrix(em->field_0x10, em->sca);
        parts = wk->field_0x2d8->getPartsPtr(0);
        PSMTXConcat(parts->field_0x10, em->field_0x10, em->field_0x10);
        em->motion.state |= 0x40000000;
        MotionMove(em, NULL);
        if (em->hp <= 0 || (((cEm*)wk->field_0x2d8)->field_0x4ac & 2)) {
            em->r_no[2]++;
            break;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 443), NULL, 3, 1, 0);
        em->hp = 0;
        em->clearStatus(EM_STATUS_5);
        em->r_no[2]++;
    case 5:
        em->pos.x = 0.0f;
        em->pos.y = -100.0f;
        em->pos.z = 0.0f;
        em->ang.x = 0.0f;
        em->ang.y = 0.0f;
        em->ang.z = 0.0f;
        parts = wk->field_0x2d8->getPartsPtr(0);
        RotMatrix(em->field_0x10, em->ang);
        TransMatrix(em->field_0x10, em->pos);
        ScaleMatrix(em->field_0x10, em->sca);
        PSMTXConcat(parts->field_0x10, em->field_0x10, em->field_0x10);
        em->motion.state |= 0x40000000;
        MotionMove(em, NULL);
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_48(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    u32 frame;

    wk->flag |= 0x8000;
    switch (em->r_no[2]) {
    case 0:
        frame = *(u16*)EmMotion(em, 5) & 0x3FFF;
        frame = Rnd() % frame;
        MotionSetCore(em, &em->motion, EmMotion(em, 5), NULL, 0xA, 5, frame);
        em->hp = 1;
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x40000;
        MotionMove(em, NULL);
        if (em->field_0x4ac & 1) {
            em->field_0x4ac &= ~0x1;
            em->r_no[2]++;
            break;
        }
        break;
    case 2:
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
            break;
        }
        break;
    }
    if (Em10LostCk(em)) {
        return;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_49(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    wk->flag |= 0x8000;
    em->atari_info.off();
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 5), NULL, 0, 5, 0);
        em->be_flag &= ~0x2;
        em->motion.state &= ~0x2200000;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->field_0x4ac & 1) {
            em->field_0x4ac &= ~0x1;
            em->be_flag |= 2;
            em->r_no[2]++;
            break;
        }
        break;
    case 2:
        wk->timer = 0x96;
        em->r_no[2]++;
    case 3:
        if (wk->timer != 0) {
            wk->timer--;
        } else {
            em->field_0x188 = 0.0f;
            em->be_flag &= ~0x2;
            wk->flag |= 0x400000;
        }
        if (MotionMove(em, NULL)) {
            em->hp = 0;
            em->field_0x188 = 0.0f;
            em->be_flag &= ~0x2;
            em->motion.state |= 0x02200000;
            wk->flag |= 0x400000;
            em->r_no[2]++;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_20(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    s32 frame;

    switch (em->r_no[2]) {
    case 0:
        frame = 0;
        if (wk->parasite_em) {
            frame = 0x1E;
            float dist;
            if (wk->parasite_em->ckLock() && pSUB) {
                dist = wk->field_0x2b4;
            } else {
                dist = em->pl_dist;
            }
            if (dist < 2560000.0f) {
                wk->parasite_em->setAtk();
            } else {
                wk->parasite_em->setPoison();
                wk->field_0x3ac = Rnd() % 300 + 0x12C;
            }
        }
        if (wk->parasite) {
            switch (wk->field_0x3fb) {
            default:
            case 2:
            case 0:
                frame = 0x1E;
                if (wk->flag & 0x8000000) {
                    wk->parasite->setAtk(1);
                } else {
                    wk->parasite->setAtk(0);
                }
                break;
            case 1:
                wk->parasite->setCritical();
            }
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 654), NULL, 0xA, 1, frame);
        wk->field_0x3d1 = 0;
        wk->timer = 0x78;
        em->setWeaponFall();
        if (wk->shield) {
            wk->shield->setFall(NULL, 20.0f);
            wk->shield = NULL;
        }
        em->r_no[2]++;
    case 1:
        if (wk->parasite) {
            if (wk->parasite->ckAtkHit()) {
                wk->field_0x3d1 = 1;
            }
        }
        if (wk->parasite_em) {
            if (wk->parasite_em->ckAtkHit()) {
                wk->field_0x3d1 = 1;
            }
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x3d1 != 0) {
                wk->field_0x3c0 = 0xF;
                if (pG->rank < 4) {
                    wk->field_0x3c0 = 0x2D;
                }
                if (pG->rank < 2) {
                    wk->field_0x3c0 = 0x5A;
                }
            }
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_21(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;
    s32 flag;
    float dist;
    float rate;
    Vec v;
    Vec target;
    cParts* parts;

    wk->flag |= 0x200;
    if (wk->flag & 1) {
        cParts* pl_parts = pPL->getPartsPtr(2);
        target = pl_parts->world;
    } else {
        target = pPL->pos;
        target.y += 1300.0f;
    }
    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x4ac & 0x1000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 300), EmMotion(em, 301), 0xA, flag, 0);
        Em10CallVoice(em, wk->field_0x408, 8);
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 0.3926991f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL) || (em->motion.field_0xcc & 4)) {
            if (wk->field_0x340 != 0) {
                em->r_no[2] = 8;
                break;
            }
            if (wk->wep == NULL) {
                em->r_no[2] = 8;
                break;
            }
            if (wk->field_0x3ea != 0) {
                em->r_no[2]++;
            } else {
                em->r_no[2] = 6;
            }
            break;
        }
        break;
    case 2:
        if (em->field_0x4ac & 0x1000000) {
            flag = 0x45;
        } else {
            flag = 5;
        }
        parts = em->getPartsPtr(3);
        PSVECSubtract(&target, &parts->world, &v);
        dist = SQRTF((v.x * v.x) + (v.z * v.z));
        ang = -Vu0Atan2f(v.y, dist);
        rate = ang * 325.9493f;
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->field_0x39c = rate;
        wk->field_0x3a0 = 0xA;
        wk->field_0x3a4 = 0;
        wk->timer = Rnd() % 30 + 0x1E;
        em->r_no[2]++;
    case 3:
        wk->field_0x3ba = 2;
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 0.09817477f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        parts = em->getPartsPtr(3);
        PSVECSubtract(&target, &parts->world, &v);
        dist = SQRTF((v.x * v.x) + (v.z * v.z));
        ang = -Vu0Atan2f(v.y, dist);
        rate = ang * 325.9493f;
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->field_0x39c = (wk->field_0x39c * 0.9f) + (rate * 0.1f);
        if (em->field_0x4ac & 0x1000000) {
            flag = 0x45;
        } else {
            flag = 5;
        }
        Em10AimMotionSet(em, EmMotion(em, 302), EmMotion(em, 307), EmMotion(em, 310), NULL, NULL, NULL, flag);
        MotionMove(em, NULL);
        if (wk->field_0x340 != 0) {
            em->r_no[2] = 8;
            break;
        }
        if (Em10LineCk(em)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x17;
            em->r_no[2] = 0;
            em->r_no[3] = Rnd() & 1;
            break;
        }
        if (!Em10ShotLineCk(em)) {
            em->r_no[2] = 8;
            break;
        }
        if (wk->wep == NULL) {
            em->r_no[2] = 8;
            break;
        }
        if (wk->timer != 0) {
            wk->timer--;
        } else {
            if (!(em->field_0x4ac & 1)) {
                if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_8)) {
                    break;
                }
                if (pPL->dmg_info.isDamage()) {
                    break;
                }
                if (pG->rank < 5 && !Em10DispCk(em)) {
                    break;
                }
                if (pG->rank < 4) {
                    if (Rnd() % 10 >= 5) {
                        wk->timer = Rnd() % 30 + 0x1E;
                        break;
                    }
                }
            }
            ang = Muku(&em->pos, &pPL->pos, em->ang.y, 3.1415927f);
            ang = ABSF(ang);
            if (ang < 0.19634955f) {
                em->field_0x4ac &= ~0x1;
                em->r_no[2]++;
                break;
            } else {
                em->r_no[2] = 8;
                break;
            }
        }
        break;
    case 4:
        Em10CallVoice(em, wk->field_0x408, 8);
        wk->timer = 1;
        if (pG->rank < 4) {
            wk->timer = 0;
        }
        wk->field_0x3a0 = 0;
        wk->field_0x3a4 = 0;
        em->r_no[2]++;
    case 5:
        parts = em->getPartsPtr(3);
        PSVECSubtract(&target, &parts->world, &v);
        dist = SQRTF((v.x * v.x) + (v.z * v.z));
        ang = -Vu0Atan2f(v.y, dist);
        rate = ang * 325.9493f;
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->field_0x39c = (wk->field_0x39c * 0.9f) + (rate * 0.1f);
        if (em->field_0x4ac & 0x1000000) {
            flag = 0x45;
        } else {
            flag = 5;
        }
        Em10AimMotionSet(em, EmMotion(em, 303), EmMotion(em, 308), EmMotion(em, 311), EmMotion(em, 304), EmMotion(em, 309), EmMotion(em, 312), flag);
        if (em->motion.field_0xcc & 4) {
            wk->field_0x3ba = 2;
        }
        if (em->motion.field_0xcc & 1) {
            if (em->field_0x11d != 6) {
                wk->field_0x3ea--;
            }
            wk->field_0x3ba = 0xA;
            wk->field_0x3f7 = 1;
            if ((wk->wep) && wk->field_0x230 != 0 && wk->field_0x234 != 0) {
                Vec pos;
                pos.x = 0.0f;
                pos.y = 57.4f;
                pos.z = 232.98f;
                PSMTXMultVec(wk->wep->field_0x10, &pos, &pos);
                cEmWep* wep = SetWeapon(wk->field_0x230, wk->field_0x234, &pos, &em->ang, 0);
                if (wep) {
                    Vec speed;
                    speed.x = fRand1_1() * 50.0f;
                    speed.y = fRand0_1() * 50.0f;
                    speed.z = (fRand1_1() * 50.0f) + 1000.0f;
                    wep->be_flag |= 0x4000;
                    PSMTXMultVecSR(wk->wep->field_0x10, &speed, &speed);
                    wep->setShot(&speed, &Em10_atk[7]);
                    wep->setSeDamage(8, 0x3F, em->id);
                    wep->setSeHit(8, 0x81, em->id);
                    wep->setSeHitWall(8, 0x82, em->id);
                    wep->setSeThrow(8, 0x80, em->id, 0xFF);
                    wep->setEffDamage(0, 0x18);
                    wep->setEffHit(0x10, 0xB);
                    wep->setEffWater(1, 0x37);
                    wep->setEffAlways(0x10, 0x20);
                    SndCall(8, 0x7F, &em->pos, em->id, 0, em);
                }
                if (wk->field_0x3ea == 0) {
                    EffectEspDelete(0, wk->field_0x3d9, wk->wep, NULL);
                    EffectEspgenDelete(0, wk->field_0x3d9, wk->wep);
                    EffectEfmDelete(0, wk->field_0x3d9, wk->wep);
                }
            }
        }
        if (MotionMove(em, NULL)) {
            if (!Em10ShotLineCk(em)) {
                em->r_no[2] = 8;
                break;
            }
            if (wk->wep == NULL) {
                em->r_no[2] = 8;
                break;
            }
            if (wk->field_0x3ea == 0) {
                if ((Rnd() & 3) && Em10AimAngSet(em)) {
                    break;
                }
                ang = Muku(&em->pos, &pPL->pos, em->ang.y, 3.1415927f);
                ang = ABSF(ang);
                if (ang < 0.19634955f) {
                    em->r_no[2]++;
                } else {
                    em->r_no[2] = 8;
                }
                break;
            }
            if (wk->timer != 0) {
                wk->timer--;
            } else {
                em->r_no[2] = 2;
                break;
            }
            if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_8)) {
                em->r_no[2] = 2;
                break;
            }
            if (pPL->dmg_info.isDamage()) {
                em->r_no[2] = 2;
                break;
            }
        }
        break;
    case 6:
        if (em->field_0x4ac & 0x1000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 305), EmMotion(em, 306), 0xA, flag, 0);
        em->r_no[2]++;
    case 7:
        if (em->motion.field_0xcc & 1) {
            wk->field_0x3ea = 2;
            if (wk->wep_type == 8 && (wk->wep)) {
                EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1F, 0, wk->field_0x3d9, wk->wep, NULL);
            }
        }
        if (MotionMove(em, NULL)) {
            ang = Muku(&em->pos, &pPL->pos, em->ang.y, 3.1415927f);
            ang = ABSF(ang);
            if (ang < 0.19634955f) {
                em->r_no[2] = 2;
            } else {
                if (Em10AimAngSet(em)) {
                    break;
                }
                em->r_no[2]++;
            }
            break;
        }
        break;
    case 8:
        if (em->field_0x4ac & 0x1000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 313), NULL, 0xA, flag, 0);
        em->r_no[2]++;
    case 9:
        if (MotionMove(em, NULL)) {
            if (wk->field_0x340 != 0) {
                Em10NextAct(em);
                break;
            }
            if (Em10AimAngSet(em)) {
                break;
            }
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
    if ((wk->flag & 0x80) && wk->field_0x3f6 == 0 && em->hp == 1) {
        em->hp = 0;
    }
    if (em->hp <= 0) {
        em->r_no[0] = 2;
        em->r_no[1] = 9;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
}

static void Em10_R1_22(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;
    float dist;
    float rate;
    Vec v;
    Vec target;
    cParts* parts;

    wk->flag |= 0x200;
    if (wk->flag & 1) {
        cParts* pl_parts = pPL->getPartsPtr(2);
        target = pl_parts->world;
    } else {
        target = pPL->pos;
        target.y += 1300.0f;
    }
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 385), EmMotion(em, 386), 0xA, 1, 0);
        Em10CallVoice(em, wk->field_0x408, 8);
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 4) {
            wk->flag |= 0x40000000;
        }
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 0.09817477f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            if (wk->field_0x340 != 0) {
                Em10NextAct(em);
                break;
            }
            if (wk->wep == NULL) {
                em->r_no[2] = 6;
                break;
            }
            em->r_no[2]++;
            break;
        }
        break;
    case 2:
        parts = em->getPartsPtr(3);
        PSVECSubtract(&target, &parts->world, &v);
        dist = SQRTF((v.x * v.x) + (v.z * v.z));
        ang = -Vu0Atan2f(v.y, dist);
        rate = ang * 325.9493f;
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->field_0x39c = rate;
        wk->field_0x3a0 = 0xA;
        wk->field_0x3a4 = 0;
        wk->timer = Rnd() % 30 + 0x1E;
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x40000000;
        wk->field_0x3ba = 2;
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 0.09817477f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        parts = em->getPartsPtr(3);
        PSVECSubtract(&target, &parts->world, &v);
        dist = SQRTF((v.x * v.x) + (v.z * v.z));
        ang = -Vu0Atan2f(v.y, dist);
        rate = ang * 325.9493f;
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->field_0x39c = (wk->field_0x39c * 0.9f) + (rate * 0.1f);
        Em10AimMotionSet(em, EmMotion(em, 387), EmMotion(em, 390), EmMotion(em, 392), NULL, NULL, NULL, 5);
        MotionMove(em, NULL);
        if (wk->field_0x340 != 0) {
            Em10NextAct(em);
            break;
        }
        if (wk->wep == NULL) {
            em->r_no[2] = 6;
            break;
        }
        if (!(em->field_0x4ac & 1)) {
            if (Em10LineCk(em)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x17;
                em->r_no[2] = 0;
                em->r_no[3] = Rnd() & 1;
                break;
            }
            if (!Em10ShotLineCk(em)) {
                Em10NextAct(em);
                break;
            }
        }
        if (wk->timer != 0) {
            wk->timer--;
        } else {
            if (!(em->field_0x4ac & 1)) {
                if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_8)) {
                    break;
                }
                if (pPL->dmg_info.isDamage()) {
                    break;
                }
            }
            ang = Muku(&em->pos, &pPL->pos, em->ang.y, 3.1415927f);
            ang = ABSF(ang);
            if (ang < 0.19634955f) {
                em->field_0x4ac &= ~0x1;
                em->r_no[2]++;
                break;
            } else {
                Em10NextAct(em);
                break;
            }
        }
        break;
    case 4:
        cEmWep* wep;
        Vec pos;
        wk->flag |= 0x40000000;
        Em10CallVoice(em, wk->field_0x408, 8);
        wk->timer = 1;
        if (pG->rank < 4) {
            wk->timer = 0;
        }
        wk->field_0x3a0 = 0;
        wk->field_0x3a4 = 0;
        pos.x = 0.0f;
        pos.y = 57.4f;
        pos.z = 232.98f;
        PSMTXMultVec(wk->wep->field_0x10, &pos, &pos);
        wep = SetWeapon(DataAdr(pG->field_0x58, 112), DataAdr(pG->field_0x58, 113), &pos, &em->ang, 0);
        if (wep) {
            Vec speed;
            speed.x = -500.0f;
            speed.y = 0.0f;
            speed.z = 0.0f;
            wep->be_flag |= 0x4000;
            PSMTXMultVecSR(wk->wep->field_0x10, &speed, &speed);
            wep->setRocket(em, &speed, &Em10_atk[7]);
            wep->setSeDamage(8, 0x3F, em->id);
            wep->setSeHit(8, 0x81, em->id);
            wep->setSeHitWall(8, 0x82, em->id);
            wep->setSeThrow(8, 0xB2, em->id, 0xFF);
            wep->setEffDamage(0, 0x18);
            wep->setEffHit(0x10, 0xB);
            wep->setEffWater(1, 0x37);
            wep->setEffAlways(0x10, 0x9F);
            SndCall(8, 0xB1, &em->pos, em->id, 0, em);
            cParts* rocket = wk->wep->getPartsPtr(2);
            rocket->sca.x = 0.0f;
            rocket->sca.y = 0.0f;
            rocket->sca.z = 0.0f;
        }
        em->r_no[2]++;
    case 5:
        parts = em->getPartsPtr(3);
        PSVECSubtract(&target, &parts->world, &v);
        dist = SQRTF((v.x * v.x) + (v.z * v.z));
        ang = -Vu0Atan2f(v.y, dist);
        rate = ang * 325.9493f;
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->field_0x39c = (wk->field_0x39c * 0.9f) + (rate * 0.1f);
        Em10AimMotionSet(em, EmMotion(em, 388), EmMotion(em, 391), EmMotion(em, 393), EmMotion(em, 389), NULL, NULL, 1);
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 6;
            break;
        }
        break;
    case 6:
        MotionSetCore(em, &em->motion, EmMotion(em, 394), EmMotion(em, 395), 0xA, 1, 0);
        em->r_no[2]++;
    case 7:
        if (MotionMove(em, NULL)) {
            Em10NextAct(em);
            break;
        }
        if (em->motion.field_0xcc & 1) {
            em->setWeaponFall();
        }
        break;
    }
    Em10SetHandModel(em, 0);
    if ((wk->flag & 0x80) && wk->field_0x3f6 == 0 && em->hp == 1) {
        em->hp = 0;
    }
    if (em->hp <= 0) {
        em->r_no[0] = 2;
        em->r_no[1] = 9;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
}

/* Aims at the player with the gatling gun and shoots. */
static void Em10_R1_23(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;
    float speed;
    float dist;
    float rate;
    Vec v;
    Vec target = pPL->pos;
    cParts* parts;

    target.y += 1200.0f;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 408), EmMotion(em, 409), 0xA, 1, 0);
        Em10CallVoice(em, wk->field_0x408, 8);
        SndCall(8, 0xB3, &em->pos, em->id, 0, em);
        wk->timer = 0xF;
        wk->field_0x39c = 0.0f;
        wk->field_0xec = 0;
        wk->field_0xf0 = 0;
        em->r_no[2]++;
    case 1:
        parts = em->getPartsPtr(0xA);
        ang = em->ang.y;
        ang += Muku(&parts->world, &pPL->pos, ang, RAD(180.0f)) + RAD(-20.0f);
        ang = LIMIT_ANGLE(ang);
        em->ang.y += Muku2(em->ang.y, ang, RAD(3.0f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            if (wk->field_0x340) {
                em->r_no[2] = 6;
                break;
            }
            em->r_no[2]++;
            break;
        }
        break;
    case 2:
        wk->field_0x3a0 = 0xA;
        wk->field_0x3a4 = 0;
        wk->field_0xe8 = 0x32;
        em->r_no[2]++;
    case 3:
        wk->field_0x3e0 = 1;
        wk->field_0x3ba = 2;
        dist = SQRTF(em->pl_dist);
        if (dist < 5000.0f) {
            dist = 5000.0f;
        }
        rate = dist * 0.0002f;
        speed = RAD(2.0f) * (1.0f / rate);
        parts = em->getPartsPtr(0xA);
        parts = em->getPartsPtr(0xA);
        ang = em->ang.y;
        ang += Muku(&parts->world, &pPL->pos, ang, RAD(180.0f)) + RAD(-20.0f);
        ang = LIMIT_ANGLE(ang);
        em->ang.y += Muku2(em->ang.y, ang, speed);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        wk->field_0x39c = wk->field_0x39c * 0.95f + 6.4f;
        em->partsFixMemory(0x15);
        Em10AimMotionSet(em, EmMotion(em, 410), EmMotion(em, 412), EmMotion(em, 414), NULL, NULL, NULL, 1);
        MotionMove(em, NULL);
        if (wk->field_0x340) {
            em->r_no[2] = 6;
            break;
        }
        if (wk->timer) {
            wk->timer--;
        } else {
            if (!(em->field_0x4ac & 1)) {
                if (pPL->dmg_info.isDamage()) {
                    break;
                }
                if (pG->rank < 5 && !Em10DispCk(em)) {
                    break;
                }
                if (pG->rank < 4) {
                    if ((u8)(Rnd() % 10u) >= 5) {
                        wk->timer = (u8)(Rnd() % 30u) + 30;
                        break;
                    }
                }
            }
            em->field_0x4ac &= ~0x1;
            em->r_no[2]++;
            break;
        }
        if (Em10WepAtkCk_00(em)) {
            break;
        }
        break;
    case 4:
        wk->timer = 1;
        if (pG->rank < 4) {
            wk->timer = 0;
        }
        wk->field_0x3a0 = 0;
        wk->field_0x3a4 = 0;
        wk->timer = 2;
        em->r_no[2]++;
    case 5:
        wk->field_0x3e0 = 1;
        dist = SQRTF(em->pl_dist);
        if (dist < 5000.0f) {
            dist = 5000.0f;
        }
        rate = dist * 0.0002f;
        speed = RAD(1.3f) * (1.0f / rate);
        parts = em->getPartsPtr(0xA);
        em->ang.y += Muku(&parts->world, &pPL->pos, em->ang.y, speed);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        parts = em->getPartsPtr(0);
        PSVECSubtract(&target, &parts->world, &v);
        dist = SQRTF(v.x * v.x + v.z * v.z);
        speed = -Vu0Atan2f(v.y, dist);
        if (speed < 0.0f) {
            rate = speed * 325.9493f;
        } else {
            rate = speed * 488.92398f;
        }
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->field_0x39c = wk->field_0x39c * 0.95f + rate * 0.05f;
        em->partsFixMemory(0x15);
        Em10AimMotionSet(em, EmMotion(em, 411), EmMotion(em, 413), EmMotion(em, 415), NULL, NULL, NULL, 1);
        if (MotionMove(em, NULL)) {
            if (!Em10ShotLineCk(em)) {
                em->r_no[2] = 6;
                break;
            }
            parts = em->getPartsPtr(0xA);
            if (EatMgr.hitCheck(parts->world, target, NULL, NULL, 0, 0x404000)) {
                em->r_no[2] = 6;
                break;
            }
            if (wk->pl_ang > RAD(45.0f)) {
                em->r_no[2] = 6;
                break;
            }
            PSVECSubtract(&pPL->pos, &em->pos, &v);
            dist = SQRTF(v.x * v.x + v.z * v.z);
            speed = -Vu0Atan2f(v.y, dist);
            speed = ABSF(speed);
            if (speed > RAD(25.0f)) {
                em->r_no[2] = 6;
                break;
            }
            wk->timer = 0x3C;
            em->r_no[2] = 2;
            break;
        }
        if (wk->timer) {
            if (wk->timer == 2) {
                float save = wk->field_0x334;
                Em10WaistMove(em);
                em->partsWorldCalc();
                if (Em10GatlingShoot(em) && wk->field_0xe8 >= 9) {
                    wk->field_0xe8 = 8;
                }
                wk->field_0x334 = save;
            }
            wk->timer--;
        } else {
            if (wk->pl_ang > RAD(120.0f) && wk->field_0xe8 >= 6) {
                wk->field_0xe8 = 5;
            }
            if (wk->field_0xe8) {
                wk->field_0xe8--;
                em->r_no[2] = 4;
            }
        }
        break;
    case 6:
        MotionSetCore(em, &em->motion, EmMotion(em, 313), NULL, 0xA, 1, 0);
        SndCall(8, 0xB4, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 7:
        if (MotionMove(em, NULL)) {
            if (wk->field_0x340) {
                Em10NextAct(em);
                break;
            }
            if (Em10AimAngSet(em)) {
                break;
            }
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
    if ((wk->flag & 0x80) && wk->field_0x3f6 == 0 && em->hp == 1) {
        em->hp = 0;
    }
    if (em->hp <= 0) {
        em->r_no[0] = 2;
        em->r_no[1] = 9;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
}

/* Throws the weapon in the hand. */
static void Em10_R1_24(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int flag;
    Vec speed;
    Vec v;
    float add;
    float ang;
    float dist;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x4ac & 0x01000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        switch (wk->wep_type) {
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 130), EmMotion(em, 131), 0xA, flag, 0x10);
            break;
        case 6:
            MotionSetCore(em, &em->motion, EmMotion(em, 317), EmMotion(em, 319), 0xA, flag, 0);
            break;
        }
        wk->timer = 0xA;
        wk->field_0xe8 = 0;
        Em10CallVoice(em, wk->field_0x408, 8);
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, PI / 32.0f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.field_0xcc & 4) {
            wk->field_0x3ba = 2;
        }
        if ((em->motion.field_0xcc & 1) && wk->wep) {
            speed.x = fRand1_1() * 50.0f + 20.0f;
            speed.y = fRand1_1() * 10.0f + 75.0f;
            speed.z = fRand1_1() * 10.0f + 350.0f;
            if (pG->rank < 4) {
                if ((u8)(Rnd() % 10u) >= 5) {
                    if ((u8)(Rnd() % 10u) >= 5) {
                        speed.x = 50.0f;
                    } else {
                        speed.x = -10.0f;
                    }
                }
            }
            if (pG->rank < 2) {
                if ((u8)(Rnd() % 10u) >= 2) {
                    if ((u8)(Rnd() % 10u) >= 5) {
                        speed.x = 50.0f;
                    } else {
                        speed.x = -10.0f;
                    }
                }
            }
            PSVECSubtract(&pPL->pos, &em->pos, &v);
            dist = SQRTF(v.x * v.x + v.z * v.z);
            ang = -Vu0Atan2f(v.y, dist);
            if (dist < 3000.0f) {
                if (dist < 1500.0f) {
                    add = Vu0Sinf(ang) * -700.0f;
                } else {
                    add = Vu0Sinf(ang) * -500.0f;
                }
            } else {
                add = Vu0Sinf(ang) * -400.0f;
            }
            speed.y += add;
            PSMTXMultVecSR(em->field_0x10, &speed, &speed);
            switch (wk->wep_type) {
            default:
                wk->wep->setThrow(&speed, &Em10_atk[5], 15.0f);
                break;
            case 6: {
                Vec to = pPL->pos;
                Vec from;

                to.y += 1500.0f;
                from.x = wk->wep->field_0x10[3][0];
                from.y = wk->wep->field_0x10[3][1];
                from.z = wk->wep->field_0x10[3][2];
                PSVECSubtract(&to, &from, &speed);
                if (speed.x == 0.0f && speed.y == 0.0f && speed.z == 0.0f) {
                    speed.x = speed.y = speed.z = 0.0f;
                } else {
                    PSVECNormalize(&speed, &speed);
                }
                PSVECScale(&speed, &speed, 250.0f);
                wk->wep->setThrowScythe(&speed, &Em10_atk[6]);
                break;
            }
            }
            wk->wep = NULL;
            wk->wep_type = 0;
            wk->field_0x3ba = 0xA;
        }
        if (wk->wep && GetEm10EyeEffectEnable()) {
            if (wk->field_0xe8) {
                wk->field_0xe8--;
            } else {
                wk->field_0xe8 = 0xE;
                switch (wk->wep_type) {
                case 2:
                    EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x89, 0, 0, wk->wep, NULL);
                    break;
                case 3:
                    EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x8A, 0, 0, wk->wep, NULL);
                    break;
                default:
                    break;
                }
            }
        }
        if (MotionMove(em, NULL)) {
            Em10NextAct(em);
            break;
        }
    }
    Em10SetHandModel(em, 0);
}

/* Throws the dynamite in the hand. */
static void Em10_R1_25(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x4ac & 0x01000000) {
            MotionSetCore(em, &em->motion, EmMotion(em, 130), EmMotion(em, 131), 0xA, 0x41, 0x10);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 130), EmMotion(em, 131), 0xA, 1, 0x10);
        }
        wk->timer = 0xA;
        Em10CallVoice(em, wk->field_0x408, 8);
        if (wk->field_0x370 > 90) {
            wk->field_0x370 = 90;
        }
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, PI / 32.0f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.field_0xcc & 4) {
            wk->field_0x3ba = 2;
        }
        if ((em->motion.field_0xcc & 1) && wk->wep) {
            Em10BombThrow(em);
        }
        if (MotionMove(em, NULL)) {
            Em10NextAct(em);
            break;
        }
    }
    Em10SetHandModel(em, 0);
}

/* Lights a stick of dynamite and throws it, again and again, from its place. */
static void Em10_R1_50(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec v;
    Mtx inv;
    int flag;
    float ang;
    int frame;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0xA);
        wk->field_0xf8 = em->ang.y;
        em->r_no[2]++;
    case 1:
        if (em->r_no[3]) {
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, PI / 32.0f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        } else {
            ang = Muku(&em->pos, &pPL->pos, wk->field_0xf8, RAD(180.0f));
            if (ang > RAD(10.0f)) {
                ang = RAD(10.0f);
            }
            if (ang < RAD(-10.0f)) {
                ang = RAD(-10.0f);
            }
            ang += wk->field_0xf8;
            ang = LIMIT_ANGLE(ang);
            em->ang.y += Muku2(em->ang.y, ang, PI / 32.0f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        MotionMove(em, NULL);
        if (Em10LostCk(em)) {
            break;
        }
        if (wk->wep == NULL) {
            em->r_no[2] = 6;
            break;
        }
        if (em->field_0x4ac & 1) {
            em->field_0x4ac &= ~0x1;
            wk->field_0x370 = 9999;
            wk->wep->setEffAlways(0x10, 0x2D);
            v.x = 0.0f;
            v.y = 40.0f;
            v.z = 60.0f;
            wk->wep->setEffAlways2(0x10, 0x2F, 0, &v, 3);
            SndCall(8, 0x94, &em->pos, em->id, 0, em);
            em->r_no[2] = 4;
            break;
        }
        if (wk->field_0x2cc < em->field_0x4a4) {
            em->field_0x4bd = 0;
            em->r_no[0] = 1;
            em->r_no[1] = 0x1B;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->r_no[3] && !(wk->flag & 1)) {
            break;
        }
        if (!pPL->dmg_info.isDamage() && pG->pl_life > 0) {
            PSMTXInverse(em->field_0x10, inv);
            PSMTXMultVec(inv, &pPL->pos, &v);
            if (v.x > -2000.0f && v.x < 2000.0f && v.y < 1000.0f && v.z > 1000.0f && v.z < 20000.0f && Em10ThrowLineCk(em)) {
                if (wk->field_0x370) {
                    em->r_no[2] = 4;
                } else {
                    em->r_no[2] = 2;
                }
                break;
            }
        }
        break;
    case 2:
        if (em->field_0x4ac & 0x01000000) {
            MotionSetCore(em, &em->motion, EmMotion(em, 126), EmMotion(em, 127), 0xA, 0x40, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 126), EmMotion(em, 127), 0xA, 0, 0);
        }
        em->r_no[2]++;
    case 3:
        MotionMove(em, NULL);
        if (em->motion.field_0xcc & 1) {
            wk->field_0x370 = 9999;
            wk->wep->setEffAlways(0x10, 0x2D);
            v.x = 0.0f;
            v.y = 40.0f;
            v.z = 60.0f;
            wk->wep->setEffAlways2(0x10, 0x2F, 0, &v, 3);
            SndCall(8, 0x94, &em->pos, em->id, 0, em);
            if (Em10ThrowLineCk(em)) {
                em->r_no[2]++;
            } else {
                em->r_no[2] = 0;
            }
            break;
        }
        break;
    case 4:
        if (em->field_0x4ac & 0x01000000) {
            MotionSetCore(em, &em->motion, EmMotion(em, 130), EmMotion(em, 131), 0xA, 0x40, 0x12);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 130), EmMotion(em, 131), 0xA, 0, 0x12);
        }
        Em10CallVoice(em, wk->field_0x408, 8);
        wk->timer = 10;
        em->r_no[2]++;
    case 5:
        if (wk->timer) {
            wk->timer--;
        } else if (em->r_no[3]) {
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, PI / 32.0f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.field_0xcc & 4) {
            wk->field_0x3ba = 2;
        }
        if ((em->motion.field_0xcc & 1) && wk->wep) {
            Em10BombThrow(em);
        }
        if (MotionMove(em, NULL)) {
            if (em->r_no[3] == 2) {
                em->r_no[2] = 8;
            } else {
                em->r_no[2] = 0;
            }
            break;
        }
        if ((em->motion.field_0xcc & 2) && em->r_no[3] == 2) {
            em->r_no[2] = 8;
            break;
        }
        break;
    case 6:
        frame = 0;
        if (em->field_0x4ac & 0x01000000) {
            flag = 0x40;
        } else {
            flag = 0;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 118), EmMotion(em, 119), 0xA, flag, 0);
        em->r_no[2]++;
    case 7:
        if ((em->motion.field_0xcc & 4) && wk->wep2) {
            if (em->field_0x4ac & 0x10000) {
                wk->wep = Em10CreateWeapon(em, wk->wep2_type);
                if (wk->wep) {
                    wk->wep_type = wk->wep2_type;
                } else {
                    wk->wep_type = 0;
                }
            } else {
                wk->wep2->setTransMode(1);
                wk->wep = wk->wep2;
                wk->wep2 = NULL;
                wk->wep_type = wk->wep2_type;
                wk->wep2_type = 0;
            }
            Em10WeaponParent(em);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
            break;
        }
        break;
    case 8:
        MotionSetCore(em, &em->motion, EmMotion(em, 154), NULL, 5, 1, 0);
        em->r_no[2]++;
    case 9:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            if (wk->wep2) {
                if (em->field_0x4ac & 0x10000) {
                    wk->wep = Em10CreateWeapon(em, wk->wep2_type);
                    if (wk->wep) {
                        wk->wep_type = wk->wep2_type;
                    } else {
                        wk->wep_type = 0;
                    }
                } else {
                    wk->wep2->setTransMode(1);
                    wk->wep = wk->wep2;
                    wk->wep2 = NULL;
                    wk->wep_type = wk->wep2_type;
                    wk->wep2_type = 0;
                }
                Em10WeaponParent(em);
            }
        }
        break;
    case 10:
        wk->timer = (u8)(Rnd() % 90u) + 90;
        em->r_no[2]++;
    case 11:
        MotionMove(em, NULL);
        if (wk->field_0x2c4 < 3000.0f) {
            em->setFindPL();
            em->r_no[2]++;
            break;
        }
        if (wk->flag & 1) {
            if (wk->timer) {
                wk->timer--;
            } else {
                em->r_no[2]++;
                break;
            }
        }
        break;
    case 12:
        MotionSetCore(em, &em->motion, EmMotion(em, 155), NULL, 5, 1, 0);
        wk->field_0x370 = 9999;
        wk->wep->setEffAlways(0x10, 0x2D);
        v.x = 0.0f;
        v.y = 40.0f;
        v.z = 60.0f;
        wk->wep->setEffAlways2(0x10, 0x2F, 0, &v, 3);
        SndCall(8, 0x94, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 13:
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 4;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

/* Throws dynamite in a fixed direction when it is told to. */
static void Em10_R1_6A(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec v;
    int flag;
    int frame;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0xA);
        em->r_no[2]++;
    case 1:
        PosToPos(&em->pos, &wk->field_0x10, &em->pos, 0.01f);
        em->ang.y += Muku2(em->ang.y, wk->field_0x298, PI / 32.0f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        if (Em10LostCk(em)) {
            break;
        }
        if (wk->wep == NULL) {
            em->r_no[2] = 4;
            break;
        }
        if (em->field_0x4ac & 1) {
            em->field_0x4ac &= ~0x1;
            wk->field_0x370 = 9999;
            wk->wep->setEffAlways(0x10, 0x2D);
            v.x = 0.0f;
            v.y = 40.0f;
            v.z = 60.0f;
            wk->wep->setEffAlways2(0x10, 0x2F, 0, &v, 3);
            SndCall(8, 0x94, &em->pos, em->id, 0, em);
            em->r_no[2] = 2;
            break;
        }
        break;
    case 2:
        if (em->field_0x4ac & 0x01000000) {
            MotionSetCore(em, &em->motion, EmMotion(em, 130), EmMotion(em, 131), 0xA, 0x40, 0x12);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 130), EmMotion(em, 131), 0xA, 0, 0x12);
        }
        Em10CallVoice(em, wk->field_0x408, 8);
        wk->timer = 10;
        em->r_no[2]++;
    case 3:
        if (wk->timer) {
            wk->timer--;
        } else if (em->r_no[3]) {
            em->ang.y += Muku2(em->ang.y, wk->field_0x298, PI / 32.0f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.field_0xcc & 4) {
            wk->field_0x3ba = 2;
        }
        if ((em->motion.field_0xcc & 1) && wk->wep) {
            Em10BombThrow(em);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 4;
            break;
        }
        break;
    case 4:
        frame = 0;
        if (em->field_0x4ac & 0x01000000) {
            flag = 0x40;
        } else {
            flag = 0;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 118), EmMotion(em, 119), 0xA, flag, 0);
        em->r_no[2]++;
    case 5:
        if ((em->motion.field_0xcc & 4) && wk->wep2) {
            if (em->field_0x4ac & 0x10000) {
                wk->wep = Em10CreateWeapon(em, wk->wep2_type);
                if (wk->wep) {
                    wk->wep_type = wk->wep2_type;
                } else {
                    wk->wep_type = 0;
                }
            } else {
                wk->wep2->setTransMode(1);
                wk->wep = wk->wep2;
                wk->wep2 = NULL;
                wk->wep_type = wk->wep2_type;
                wk->wep2_type = 0;
            }
            Em10WeaponParent(em);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

/* Lights a stick of dynamite after a while and throws it at the player. */
static void Em10_R1_6C(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec v;
    int flag;
    int frame;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0xA);
        wk->timer = (u8)(Rnd() % 30u) + 60;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (Em10LostCk(em)) {
            break;
        }
        if (wk->wep == NULL) {
            em->r_no[2] = 4;
            break;
        }
        if (wk->field_0x2cc < em->field_0x4a4) {
            em->field_0x4bd = 0;
            em->r_no[0] = 1;
            em->r_no[1] = 0x10;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->field_0x370 = 9999;
            wk->wep->setEffAlways(0x10, 0x2D);
            v.x = 0.0f;
            v.y = 40.0f;
            v.z = 60.0f;
            wk->wep->setEffAlways2(0x10, 0x2F, 0, &v, 3);
            SndCall(8, 0x94, &em->pos, em->id, 0, em);
            em->r_no[2] = 2;
            break;
        }
        break;
    case 2:
        if (em->field_0x4ac & 0x01000000) {
            MotionSetCore(em, &em->motion, EmMotion(em, 130), EmMotion(em, 131), 0xA, 0x40, 0x12);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 130), EmMotion(em, 131), 0xA, 0, 0x12);
        }
        Em10CallVoice(em, wk->field_0x408, 8);
        wk->timer = 10;
        em->r_no[2]++;
    case 3:
        if (wk->timer) {
            wk->timer--;
        } else if (em->r_no[3]) {
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, PI / 32.0f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.field_0xcc & 4) {
            wk->field_0x3ba = 2;
        }
        if ((em->motion.field_0xcc & 1) && wk->wep) {
            Em10BombThrow(em);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 4;
            break;
        }
        break;
    case 4:
        frame = 0;
        if (em->field_0x4ac & 0x01000000) {
            flag = 0x40;
        } else {
            flag = 0;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 118), EmMotion(em, 119), 0xA, flag, 0);
        em->r_no[2]++;
    case 5:
        if ((em->motion.field_0xcc & 4) && wk->wep2) {
            if (em->field_0x4ac & 0x10000) {
                wk->wep = Em10CreateWeapon(em, wk->wep2_type);
                if (wk->wep) {
                    wk->wep_type = wk->wep2_type;
                } else {
                    wk->wep_type = 0;
                }
            } else {
                wk->wep2->setTransMode(1);
                wk->wep = wk->wep2;
                wk->wep2 = NULL;
                wk->wep_type = wk->wep2_type;
                wk->wep2_type = 0;
            }
            Em10WeaponParent(em);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

/* Stands and looks at the player until it is told to attack. */
static void Em10_R1_60(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0xA);
        wk->field_0xf8 = em->ang.y;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, PI / 32.0f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        if (Em10LostCk(em)) {
            break;
        }
        if (em->field_0x4ac & 1) {
            em->field_0x4bd = 0;
            em->r_no[0] = 1;
            em->r_no[1] = 0x22;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

/* Strikes with the weapon in the hand, or with the arms. */
static void Em10_R1_26(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    void* mot;
    void* seq;
    int flag;
    float step;
    Vec pos0;
    Vec pos1;
    u32 type;
    cParts* parts;

    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x4ac & 0x01000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        mot = EmMotion(em, 128);
        seq = EmMotion(em, 129);
        if (wk->wep_type == 0xB) {
            mot = EmMotion(em, 376);
            seq = EmMotion(em, 377);
        }
        if (wk->wep_type == 0xF) {
            mot = EmMotion(em, 421);
            seq = EmMotion(em, 422);
        }
        if (wk->shield) {
            mot = EmMotion(em, 368);
            seq = EmMotion(em, 369);
        }
        if (em->field_0x11d == 2) {
            mot = EmMotion(em, 418);
            seq = EmMotion(em, 419);
        }
        if (em->field_0x11d == 0x18) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x98, 0, 0, em, NULL);
        }
        MotionSetCore(em, &em->motion, mot, seq, 0xA, flag, 0);
        Em10CallVoice(em, wk->field_0x408, 8);
        wk->timer = 20;
        if (pG->rank < 4) {
            wk->timer = 5;
        }
        if (pG->rank > 6) {
            wk->timer = 30;
        }
        wk->field_0x3d1 = 0;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        }
        if (wk->timer || (em->motion.field_0xcc & 8)) {
            if (em->motion.field_0xcc & 8) {
                step = PI / 64.0f;
            } else {
                step = PI / 16.0f;
            }
            if ((wk->flag & 0x08000000) && pSUB) {
                em->ang.y += Muku(&em->pos, &pSUB->pos, em->ang.y, step);
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            } else {
                em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, step);
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            }
        }
        if (em->motion.field_0xcc & 0x20) {
            switch (wk->wep_type) {
            case 7:
                SndCall(8, 0x42, &em->pos, em->id, 0, em);
                break;
            case 15:
                SndCall(8, 0x42, &em->pos, em->id, 0, em);
                break;
            default:
                SndCall(8, 0x3D, &em->pos, em->id, 0, em);
                break;
            }
            if (em->field_0x11d == 2) {
                SndCall(8, 0xB3, &em->pos, em->id, 0, em);
            }
        }
        if (em->motion.field_0xcc & 1) {
            type = 0;
            if (wk->wep_type == 0xA) {
                type = 1;
            }
            if (wk->wep_type == 0xB) {
                type = 2;
            }
            if (wk->wep_type == 0xF) {
                type = 3;
            }
            if (em->field_0x11d == 2) {
                type = 0x10;
            }
            if (em->field_0x11d == 0x18) {
                type = 0x12;
            }
            if (em->field_0x11d == 2) {
                parts = em->getPartsPtr(0x22);
                Em10AtkHitCk(em, &parts->world, &parts->field_0xb0, 0x10, 0);
                parts = em->getPartsPtr(0x23);
                Em10AtkHitCk(em, &parts->world, &parts->field_0xb0, 0x10, 0);
                parts = em->getPartsPtr(0x24);
                Em10AtkHitCk(em, &parts->world, &parts->field_0xb0, 0x10, 0);
                parts = em->getPartsPtr(0x10);
                Em10AtkHitCk(em, &parts->world, &parts->field_0xb0, 0x10, 0);
            }
            if (em->field_0x11d == 0x18) {
                parts = em->getPartsPtr(0xA);
                pos1.x = 1000.0f;
                pos1.y = 0.0f;
                pos1.z = -1000.0f;
                PSMTXMultVec(parts->field_0x10, &pos1, &pos1);
                pos0.x = 200.0f;
                pos0.y = 0.0f;
                pos0.z = -200.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, 0);
                pos0.x = -50.0f;
                pos0.y = 0.0f;
                pos0.z = 50.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, 0);
                pos0.x = -300.0f;
                pos0.y = 0.0f;
                pos0.z = 300.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, 0);
                pos0.x = -550.0f;
                pos0.y = 0.0f;
                pos0.z = 550.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, 0);
            }
            if (wk->wep) {
                if (wk->wep_type == 0xB) {
                    parts = wk->wep->getPartsPtr(0xA);
                    Em10AtkHitCk(em, &parts->world, &parts->field_0xb0, type, 0);
                    pos0.x = 0.0f;
                    pos0.y = 0.0f;
                    pos0.z = 150.0f;
                    PSMTXMultVec(wk->wep->field_0x10, &pos0, &pos0);
                    Em10AtkHitCk(em, &pos0, &em->pos, type, 0);
                } else {
                    pos1.x = 0.0f;
                    pos1.y = 0.0f;
                    pos1.z = -1000.0f;
                    PSMTXMultVec(wk->wep->field_0x10, &pos1, &pos1);
                    pos0.x = 0.0f;
                    pos0.y = 0.0f;
                    pos0.z = -200.0f;
                    PSMTXMultVec(wk->wep->field_0x10, &pos0, &pos0);
                    Em10AtkHitCk(em, &pos0, &pos1, type, 0);
                    pos0.x = 0.0f;
                    pos0.y = 0.0f;
                    pos0.z = 50.0f;
                    PSMTXMultVec(wk->wep->field_0x10, &pos0, &pos0);
                    Em10AtkHitCk(em, &pos0, &pos1, type, 0);
                    if (wk->wep_type == 0x10) {
                        pos0.x = 0.0f;
                        pos0.y = 0.0f;
                        pos0.z = 300.0f;
                        PSMTXMultVec(wk->wep->field_0x10, &pos0, &pos0);
                        Em10AtkHitCk(em, &pos0, &pos1, type, 0);
                        pos0.x = 0.0f;
                        pos0.y = 0.0f;
                        pos0.z = 550.0f;
                        PSMTXMultVec(wk->wep->field_0x10, &pos0, &pos0);
                        Em10AtkHitCk(em, &pos0, &pos1, type, 0);
                    }
                }
            }
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x3d1 == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->field_0x3d1) {
                wk->field_0x3c0 = 15;
                if (pG->rank < 4) {
                    wk->field_0x3c0 = 45;
                }
                if (pG->rank < 2) {
                    wk->field_0x3c0 = 90;
                }
                if (wk->wep_type == 0xF) {
                    wk->field_0x3c0 = 90;
                }
                if (em->field_0x11d == 2) {
                    wk->field_0x3c0 = 90;
                }
            }
            Em10NextAct(em);
            break;
        }
    }
    Em10SetHandModel(em, 0);
}

/* Strikes with both hands. */
static void Em10_R1_27(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int flag;
    float step;
    cParts* parts;

    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x4ac & 0x01000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 366), EmMotion(em, 367), 0xA, flag, 0);
        Em10CallVoice(em, wk->field_0x408, 8);
        wk->timer = 20;
        if (pG->rank < 4) {
            wk->timer = 5;
        }
        if (pG->rank > 6) {
            wk->timer = 30;
        }
        wk->field_0x3d1 = 0;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        }
        if (wk->timer || (em->motion.field_0xcc & 8)) {
            if (em->motion.field_0xcc & 8) {
                step = PI / 64.0f;
            } else {
                step = PI / 32.0f;
            }
            if ((wk->flag & 0x08000000) && pSUB) {
                em->ang.y += Muku(&em->pos, &pSUB->pos, em->ang.y, step);
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            } else {
                em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, step);
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            }
        }
        if (em->motion.field_0xcc & 0x20) {
            if (wk->wep_type == 7) {
                SndCall(8, 0x42, &em->pos, em->id, 0, em);
            } else {
                SndCall(8, 0x3D, &em->pos, em->id, 0, em);
            }
        }
        if (em->motion.field_0xcc & 1) {
            if (em->field_0x4ac & 0x01000000) {
                parts = em->getPartsPtr(0xA);
            } else {
                parts = em->getPartsPtr(0x10);
            }
            Vec pos = parts->world;
            Em10AtkHitCk(em, &pos, &parts->field_0xb0, 4, 0);
            pos.y -= 500.0f;
            Em10AtkHitCk(em, &pos, &parts->field_0xb0, 4, 0);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x3d1 == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->field_0x3d1) {
                wk->field_0x3c0 = 15;
                if (pG->rank < 4) {
                    wk->field_0x3c0 = 45;
                }
                if (pG->rank < 2) {
                    wk->field_0x3c0 = 90;
                }
            }
            Em10NextAct(em);
            break;
        }
    }
    Em10SetHandModel(em, 0);
}

/* Pushes with the weapon: a stun rod or a fork. */
static void Em10_R1_28(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int flag;

    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x4ac & 0x01000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        wk->field_0xe8 = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 132), EmMotion(em, 133), 0xA, flag, 0);
        wk->field_0x3c6 = 60;
        wk->field_0xe8 = 1;
        SndCall(8, 0x8C, &em->pos, em->id, 0, em);
        wk->timer = 10;
        wk->field_0x3d1 = 0;
        wk->field_0x3d2 = 0;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            if ((wk->flag & 0x08000000) && pSUB) {
                em->ang.y += Muku(&em->pos, &pSUB->pos, em->ang.y, PI / 32.0f);
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            } else {
                em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, PI / 32.0f);
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            }
        }
        if ((em->motion.field_0xcc & 1) && wk->wep) {
            Em10PushPLCk(em);
            Em10RushPLCk(em);
        }
        if (em->motion.field_0xcc & 2) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x23, 0, wk->field_0x3d8, em, NULL);
        }
        if (em->motion.field_0xcc & 0x20) {
            wk->field_0x320 = SndCall(8, 0x8D, &em->pos, em->id, 0, em);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x3d1 == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->field_0x3d1) {
                wk->field_0x3c0 = 15;
                if (pG->rank < 4) {
                    wk->field_0x3c0 = 45;
                }
                if (pG->rank < 2) {
                    wk->field_0x3c0 = 90;
                }
            }
            Em10NextAct(em);
            break;
        }
    }
    Em10SetHandModel(em, 0);
}

/* Thrusts with the long weapon, higher or lower after the place of the player. */
static void Em10_R1_29(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int flag;
    float height;
    u32 dir;
    Vec pos0;
    Vec pos1;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        height = pPL->pos.y - em->pos.y;
        dir = 0;
        if (height > -100.0f) {
            dir = 1;
        }
        if (height < -800.0f) {
            dir = 2;
        }
        if (em->field_0x4ac & 0x01000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        switch (dir) {
        default:
        case 0:
            MotionSetCore(em, &em->motion, EmMotion(em, 349), EmMotion(em, 350), 0xA, flag, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 351), EmMotion(em, 352), 0xA, flag, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 353), EmMotion(em, 354), 0xA, flag, 0);
            break;
        }
        wk->timer = 20;
        if (pG->rank < 4) {
            wk->timer = 5;
        }
        if (pG->rank > 6) {
            wk->timer = 30;
        }
        wk->field_0x3d1 = 0;
        Em10CallVoice(em, wk->field_0x408, 8);
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 0x20) {
            SndCall(8, 0x3D, &em->pos, em->id, 0, em);
        }
        if (wk->timer) {
            wk->timer--;
            if ((wk->flag & 0x08000000) && pSUB) {
                em->ang.y += Muku(&em->pos, &pSUB->pos, em->ang.y, PI / 16.0f);
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            } else {
                em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, PI / 16.0f);
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            }
        }
        if ((em->motion.field_0xcc & 1) && wk->wep && wk->field_0x3d1 == 0) {
            pos1.x = 0.0f;
            pos1.y = 0.0f;
            pos1.z = -2000.0f;
            PSMTXMultVec(wk->wep->field_0x10, &pos1, &pos1);
            pos0.x = 0.0f;
            pos0.y = 0.0f;
            pos0.z = -1000.0f;
            PSMTXMultVec(wk->wep->field_0x10, &pos0, &pos0);
            Em10AtkHitCk(em, &pos0, &pos1, 8, 0);
            pos0.x = 0.0f;
            pos0.y = 0.0f;
            pos0.z = -700.0f;
            PSMTXMultVec(wk->wep->field_0x10, &pos0, &pos0);
            Em10AtkHitCk(em, &pos0, &pos1, 8, 0);
            pos0.x = 0.0f;
            pos0.y = 0.0f;
            pos0.z = -400.0f;
            PSMTXMultVec(wk->wep->field_0x10, &pos0, &pos0);
            Em10AtkHitCk(em, &pos0, &pos1, 8, 0);
            pos0.x = 0.0f;
            pos0.y = 0.0f;
            pos0.z = -100.0f;
            PSMTXMultVec(wk->wep->field_0x10, &pos0, &pos0);
            Em10AtkHitCk(em, &pos0, &pos1, 8, 0);
            pos0.x = 0.0f;
            pos0.y = 0.0f;
            pos0.z = 300.0f;
            PSMTXMultVec(wk->wep->field_0x10, &pos0, &pos0);
            Em10AtkHitCk(em, &pos0, &pos1, 8, 0);
            pos0.x = 0.0f;
            pos0.y = 0.0f;
            pos0.z = 600.0f;
            PSMTXMultVec(wk->wep->field_0x10, &pos0, &pos0);
            Em10AtkHitCk(em, &pos0, &pos1, 8, 0);
            if (wk->field_0x3d1) {
                EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x44, 0, 0, wk->wep, NULL);
            }
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x3d1 == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->field_0x3d1) {
                wk->field_0x3c0 = 15;
                if (pG->rank < 4) {
                    wk->field_0x3c0 = 45;
                }
                if (pG->rank < 2) {
                    wk->field_0x3c0 = 90;
                }
            }
            Em10NextAct(em);
            break;
        }
    }
    Em10SetHandModel(em, 0);
}

/* Strikes with the scythe, higher or lower after the height of the player. */
static void Em10_R1_2A(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int flag;
    cParts* parts;
    float step;
    Vec pos0;
    Vec pos1;
    u32 type;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x4ac & 0x01000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        parts = pPL->getPartsPtr(4);
        if (parts->world.y < em->pos.y + 1300.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 328), EmMotion(em, 329), 0xA, flag, em->r_no[3]);
            em->r_no[3] = 1;
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 317), EmMotion(em, 318), 0xA, flag, em->r_no[3]);
            em->r_no[3] = 0;
        }
        wk->timer = 20;
        if (pG->rank < 4) {
            wk->timer = 5;
        }
        if (pG->rank > 6) {
            wk->timer = 30;
        }
        wk->field_0x3d1 = 0;
        Em10CallVoice(em, wk->field_0x408, 8);
        wk->field_0xe8 = 31;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        }
        if (wk->timer || (em->motion.field_0xcc & 8)) {
            if (em->motion.field_0xcc & 8) {
                step = PI / 64.0f;
            } else {
                step = PI / 16.0f;
            }
            if ((wk->flag & 0x08000000) && pSUB) {
                em->ang.y += Muku(&em->pos, &pSUB->pos, em->ang.y, step);
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            } else {
                em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, step);
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            }
        }
        if (wk->field_0xe8) {
            wk->field_0xe8--;
            if (wk->field_0xe8 == 0) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x43, 0, 0, em, NULL);
            }
        }
        if ((em->motion.field_0xcc & 1) && wk->wep) {
            if (em->r_no[3]) {
                type = 0xA;
            } else {
                type = 9;
            }
            pos1.x = 0.0f;
            pos1.y = 0.0f;
            pos1.z = -1000.0f;
            PSMTXMultVec(wk->wep->field_0x10, &pos1, &pos1);
            pos0.x = 0.0f;
            pos0.y = 0.0f;
            pos0.z = 200.0f;
            PSMTXMultVec(wk->wep->field_0x10, &pos0, &pos0);
            Em10AtkHitCk(em, &pos0, &pos1, type, 0);
            pos0.x = 0.0f;
            pos0.y = 0.0f;
            pos0.z = 400.0f;
            PSMTXMultVec(wk->wep->field_0x10, &pos0, &pos0);
            Em10AtkHitCk(em, &pos0, &pos1, type, 0);
            pos0.x = 0.0f;
            pos0.y = 0.0f;
            pos0.z = 600.0f;
            PSMTXMultVec(wk->wep->field_0x10, &pos0, &pos0);
            Em10AtkHitCk(em, &pos0, &pos1, type, 0);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x3d1 == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->field_0x3d1) {
                wk->field_0x3c0 = 15;
                if (pG->rank < 4) {
                    wk->field_0x3c0 = 45;
                }
                if (pG->rank < 2) {
                    wk->field_0x3c0 = 90;
                }
            }
            Em10NextAct(em);
            break;
        }
    }
    Em10SetHandModel(em, 0);
}

/* Swings the chainsaw at the place of the player. */
static void Em10_R1_2B(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    void* mot;
    void* seq;

    if (Em10BattleCk(em)) {
        wk->field_0x3ae = 150;
    }
    switch (em->r_no[2]) {
    case 0:
        mot = EmMotion(em, 284);
        seq = EmMotion(em, 285);
        MotionSetCore(em, &em->motion, mot, seq, 0xA, 1, 0);
        Em10CallVoice(em, wk->field_0x408, 8);
        wk->field_0x3ae = 0;
        wk->timer = 20;
        if (pG->rank < 4) {
            wk->timer = 5;
        }
        if (pG->rank > 6) {
            wk->timer = 30;
        }
        wk->field_0x100 = 0;
        wk->field_0x3d1 = 0;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        }
        if (wk->timer || (em->motion.field_0xcc & 8)) {
            float step;

            if (em->motion.field_0xcc & 8) {
                step = PI / 64.0f;
            } else {
                step = PI / 16.0f;
            }
            em->ang.y += Muku(&em->pos, &wk->field_0x50, em->ang.y, step);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.field_0xcc & 0x20) {
            SndCall(8, 0x3D, &em->pos, em->id, 0, em);
        }
        if (em->motion.field_0xcc & 3) {
            cParts* parts;
            u32 type = 0xD;
            u8 no;
            Vec pos0;
            Vec pos1;

            wk->field_0x3d1 = 0;
            no = 10;
            if (em->motion.field_0xcc & 2) {
                no = 16;
                pos1.x = -500.0f;
                pos1.y = 0.0f;
                pos1.z = 0.0f;
                parts = em->getPartsPtr(no);
                PSMTXMultVec(parts->field_0x10, &pos1, &pos1);
                pos0.x = -300.0f;
                pos0.y = 0.0f;
                pos0.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, no);
                pos0.x = 0.0f;
                pos0.y = 0.0f;
                pos0.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, no);
                pos0.x = 300.0f;
                pos0.y = 0.0f;
                pos0.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, no);
                pos0.x = 600.0f;
                pos0.y = 0.0f;
                pos0.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, no);
            } else {
                no = 10;
                pos1.x = 500.0f;
                pos1.y = 0.0f;
                pos1.z = 0.0f;
                parts = em->getPartsPtr(no);
                PSMTXMultVec(parts->field_0x10, &pos1, &pos1);
                pos0.x = 300.0f;
                pos0.y = 0.0f;
                pos0.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, no);
                pos0.x = 0.0f;
                pos0.y = 0.0f;
                pos0.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, no);
                pos0.x = -300.0f;
                pos0.y = 0.0f;
                pos0.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, no);
                pos0.x = -600.0f;
                pos0.y = 0.0f;
                pos0.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, no);
            }
            if (wk->field_0x3d1) {
                wk->field_0x100++;
            }
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x3d1 == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->field_0x3d1) {
                wk->field_0x3c0 = 15;
                if (pG->rank < 4) {
                    wk->field_0x3c0 = 45;
                }
                if (pG->rank < 2) {
                    wk->field_0x3c0 = 90;
                }
            }
            if (wk->field_0x3ae == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x5D;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            Em10NextAct(em);
            break;
        }
        if ((em->motion.field_0xcc & 4) && wk->field_0x3d1 == 0) {
            if (wk->field_0x3ae && (u8)(Rnd() % 10u) >= 5) {
                if (Em10ChainsawAtkCk2(em)) {
                    break;
                }
                float dist = SQ_DIST_XZ(&em->pos, &wk->field_0x50);
                if (dist > 4000.0f * 4000.0f) {
                    if (em->r_no[0] != 1 || em->r_no[1] != 0x11) {
                        Em10CallVoice(em, 0x71, 6);
                        wk->field_0x3e1 = 0;
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x11;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    }
                }
            } else {
                wk->field_0x3ae = 0;
            }
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

/* What ends the attack while running. */
static void Em10_R1_ck_6D(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if (Em10LostCk(em)) {
        return;
    }
    if (Em10DoorCk(em, 0)) {
        return;
    }
    if (Em10RackCk(em)) {
        return;
    }
    if (Em10LadderClimbCk(em)) {
        return;
    }
    if (Em10LadderCk(em)) {
        return;
    }
    if (Em10LadderResetCk(em)) {
        return;
    }
    if (Em10DropCk(em)) {
        return;
    }
    if (Em10JumpCk(em)) {
        return;
    }
    Em10HidePointCk(em);
    if (Em10FenceCk(em)) {
        return;
    }
    if (Em10WindowCk(em)) {
        return;
    }
    if ((em->field_0x4ac & 0x400) && wk->field_0x340 == 0 && wk->field_0x364 > 30) {
        float ang = Muku(&em->pos, &pPL->pos, em->ang.y, RAD(180.0f));
        ang = ABSF(ang);
        if (ang < RAD(30.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1C;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (Em10BombAct(em)) {
        return;
    }
    if (Em10ChainsawAct(em)) {
        return;
    }
    if (Em10ChainsawWaitCk(em)) {
        return;
    }
    if (wk->flag & 0x20000000) {
        float dist = SQ_DIST_XZ(&em->pos, &wk->field_0x20);
        if (dist < 2000.0f * 2000.0f) {
            wk->flag &= ~0x20000000;
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (em->pl_dist < 2000.0f * 2000.0f && wk->field_0x2d0 < em->field_0x4a4) {
            wk->flag &= ~0x20000000;
        }
    }
    if (Em10AreaOutCk(em)) {
        return;
    }
}

/* Strikes while it runs on. */
static void Em10_R1_6D(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int end;
    float ang;
    float pl_ang;
    cParts* parts;
    u32 type;
    u8 no;
    Vec pos0;
    Vec pos1;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 700), EmMotion(em, 701), 5, 5, 0);
        Em10CallVoice(em, wk->field_0x408, 8);
        wk->timer = 20;
        if (pG->rank < 4) {
            wk->timer = 5;
        }
        if (pG->rank > 6) {
            wk->timer = 30;
        }
        wk->field_0x100 = 0;
        wk->field_0x3d1 = 0;
        em->r_no[2]++;
    case 1:
        ang = Muku(&em->pos, &wk->field_0x70, em->ang.y, RAD(180.0f));
        wk->field_0xfc = ang * 0.3f;
        wk->field_0xfc = Muku2(0.0f, wk->field_0xfc, RAD(9.0f));
        em->ang.y += wk->field_0xfc;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        end = MotionMove(em, NULL);
        if ((wk->flag & 0x80) && wk->field_0x3f6 == 0 && em->hp == 1) {
            em->hp = 0;
        }
        if (em->hp <= 0) {
            if (end) {
                em->r_no[0] = 2;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            break;
        }
        if (end || (em->motion.field_0xcc & 4)) {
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
            if ((em->field_0x4ac & 0x400) && wk->field_0x340 == 0 && em->pos.y > pPL->pos.y + 500.0f) {
                pl_ang = Muku(&em->pos, &pPL->pos, em->ang.y, RAD(180.0f));
                pl_ang = ABSF(pl_ang);
                if (wk->field_0x3fa <= 0 && pl_ang > PI * 0.875f && em->pl_dist > 6000.0f * 6000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x15;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            } else if (wk->field_0x3fa <= 0 && wk->field_0x2bc > PI * 0.875f && em->pl_dist > 6000.0f * 6000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x15;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->field_0x3d1) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1B;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (end) {
            if ((u8)(Rnd() % 10u) == 0 && !Ctrl12Ck(wk->ctrl12, CTRL12_ID_C)) {
                Em10CallVoice(em, wk->field_0x40b, 8);
            }
        }
        if (em->motion.field_0xcc & 0x20) {
            SndCall(8, 0x3D, &em->pos, em->id, 0, em);
            if (pG->room_no == 0x404 && (em->motion.frame == 3.0f || em->motion.frame == 46.0f)) {
                SndCall(6, 0x50, &em->pos, em->id, 0, em);
            }
        }
        if (em->motion.field_0xcc & 1) {
            type = 0xD;
            wk->field_0x3d1 = 0;
            no = 10;
            no = 10;
            pos1.x = 500.0f;
            pos1.y = 0.0f;
            pos1.z = 0.0f;
            parts = em->getPartsPtr(no);
            PSMTXMultVec(parts->field_0x10, &pos1, &pos1);
            pos0.x = 300.0f;
            pos0.y = 0.0f;
            pos0.z = 0.0f;
            PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
            Em10AtkHitCk(em, &pos0, &pos1, 0xC, no);
            pos0.x = 0.0f;
            pos0.y = 0.0f;
            pos0.z = 0.0f;
            PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
            Em10AtkHitCk(em, &pos0, &pos1, 0xC, no);
            pos0.x = -300.0f;
            pos0.y = 0.0f;
            pos0.z = 0.0f;
            PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
            Em10AtkHitCk(em, &pos0, &pos1, 0xC, no);
            pos0.x = -600.0f;
            pos0.y = 0.0f;
            pos0.z = 0.0f;
            PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
            Em10AtkHitCk(em, &pos0, &pos1, 0xC, no);
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
    Em10CallVoiceRnd(em);
    Em10BattleVoice(em);
}

/* Runs to the player and swings the chainsaw again and again. */
static void Em10_R1_2C(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int end;
    float ang;
    float dist;
    cParts* parts;

    if (em->r_no[2] == 0 && (wk->field_0x3f3 == 4 || wk->field_0x3f4 == 4)) {
        em->r_no[2] = 2;
    }
    if (Em10BattleCk(em)) {
        wk->field_0x3ae = 150;
    }
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 289), EmMotion(em, 290), 0xA, 5, 0);
        Em10CallVoice(em, wk->field_0x408, 8);
        wk->field_0x3ae = 0;
        wk->timer = (u8)(Rnd() % 5u) + 10;
        wk->field_0x100 = 0;
        wk->field_0x3d1 = 0;
        em->r_no[2]++;
    case 1:
        dist = SQ_DIST(&em->pos, &wk->field_0x50);
        if (dist < 1000.0f * 1000.0f) {
            wk->timer = 0;
        } else {
            ang = Muku(&em->pos, &wk->field_0x70, em->ang.y, RAD(180.0f));
            wk->field_0xfc = ang * 0.3f;
            wk->field_0xfc = Muku2(0.0f, wk->field_0xfc, PI / 16.0f);
            em->ang.y += wk->field_0xfc;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        end = MotionMove(em, NULL);
        if (em->motion.field_0xcc & 0x20) {
            SndCall(8, 0x3D, &em->pos, em->id, 0, em);
        }
        if (em->motion.field_0xcc & 3) {
            u32 type = 0xD;
            Vec pos0;
            Vec pos1;

            if (em->motion.field_0xcc & 2) {
                pos1.x = -500.0f;
                pos1.y = 0.0f;
                pos1.z = 0.0f;
                parts = em->getPartsPtr(0x10);
                PSMTXMultVec(parts->field_0x10, &pos1, &pos1);
                pos0.x = -300.0f;
                pos0.y = 0.0f;
                pos0.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, 0);
                pos0.x = 0.0f;
                pos0.y = 0.0f;
                pos0.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, 0);
                pos0.x = 300.0f;
                pos0.y = 0.0f;
                pos0.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, 0);
                pos0.x = 600.0f;
                pos0.y = 0.0f;
                pos0.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, 0);
            } else {
                pos1.x = 500.0f;
                pos1.y = 0.0f;
                pos1.z = 0.0f;
                parts = em->getPartsPtr(0xA);
                PSMTXMultVec(parts->field_0x10, &pos1, &pos1);
                pos0.x = 300.0f;
                pos0.y = 0.0f;
                pos0.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, 0);
                pos0.x = 0.0f;
                pos0.y = 0.0f;
                pos0.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, 0);
                pos0.x = -300.0f;
                pos0.y = 0.0f;
                pos0.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, 0);
                pos0.x = -600.0f;
                pos0.y = 0.0f;
                pos0.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
                Em10AtkHitCk(em, &pos0, &pos1, type, 0);
            }
        }
        if (end || (em->motion.field_0xcc & 4)) {
            if (wk->field_0x3d1) {
                wk->timer = 0;
            }
            if (wk->timer) {
                wk->timer--;
            } else {
                wk->field_0x3c0 = 15;
                if (pG->rank < 4) {
                    wk->field_0x3c0 = 45;
                }
                if (pG->rank < 2) {
                    wk->field_0x3c0 = 90;
                }
                if (wk->field_0x3ae == 0) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x5D;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                Em10NextAct(em);
                break;
            }
            if (wk->field_0x3fa <= 0 && wk->field_0x2bc > PI * 0.625f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x15;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            break;
        }
        break;
    case 2: {
        MotionSetCore(em, &em->motion, EmMotion(em, 277), NULL, 3, 1, 0);
        wk->timer = 25;
        wk->field_0xe8 = 46;
        cParts* body = em->getPartsPtr(0);
        SndCall(6, 0x71, &body->world, 0, 0, em);
        em->r_no[2]++;
    }
    case 3:
        if (em->motion.field_0xd4 > 9.7f && em->motion.field_0xd4 < 10.3f) {
            wk->field_0x3f3 = 1;
            wk->field_0x3f4 = 1;
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

/* Cuts the head of the player off when the chainsaw hits him for the last time. */
static void Em10_R1_ck_2D(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cParts* parts;
    u32 type;
    Vec pos0;
    Vec pos1;

    if (em->hp <= 0) {
        return;
    }
    if (em->r_no[2] != 5) {
        return;
    }
    if (!(em->motion.field_0xcc & 1)) {
        return;
    }
    type = 0xE;
    pos1.x = 500.0f;
    pos1.y = 0.0f;
    pos1.z = 0.0f;
    parts = em->getPartsPtr(0xA);
    PSMTXMultVec(parts->field_0x10, &pos1, &pos1);
    pos0.x = 0.0f;
    pos0.y = 0.0f;
    pos0.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
    Em10AtkHitCk(em, &pos0, &pos1, type, 0);
    pos0.x = -300.0f;
    pos0.y = 0.0f;
    pos0.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
    Em10AtkHitCk(em, &pos0, &pos1, type, 0);
    pos0.x = -600.0f;
    pos0.y = 0.0f;
    pos0.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
    Em10AtkHitCk(em, &pos0, &pos1, type, 0);
    switch (pG->field_0x7eea) {
    case 0:
    case 3:
    case 5:
        if (!isEffJpn() && wk->field_0x3d1 && pG->pl_life <= 0) {
            pG->pl_life = 1;
            em->r_no[0] = 1;
            em->r_no[1] = 0x2E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        break;
    }
}

/* Runs through the player with the running chainsaw and gets it stuck in a wall. */
static void Em10_R1_2D(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cParts* parts;
    void* mot;
    void* seq;
    Vec pos0;
    Vec pos1;
    Mtx inv;
    Vec rel;
    Vec hit;
    Vec normal;
    Vec ang;
    float dist;

    if (Em10BattleCk(em)) {
        wk->field_0x3ae = 150;
    }
    switch (em->r_no[2]) {
    case 0:
        mot = EmMotion(em, 280);
        seq = EmMotion(em, 281);
        MotionSetCore(em, &em->motion, mot, seq, 0xA, 1, 0);
        Em10CallVoice(em, wk->field_0x408, 8);
        wk->field_0x3d1 = 0;
        wk->field_0x3aa = 450;
        wk->field_0x3ae = 0;
        wk->timer = 80;
        wk->field_0xe8 = 15;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xd4 > 14.7f && em->motion.field_0xd4 < 15.3f) {
            if (wk->field_0x3f3 != 2) {
                wk->field_0x3f3 = 1;
            }
            if (wk->field_0x3f4 != 2) {
                wk->field_0x3f4 = 1;
            }
        }
        em->ang.y += Muku(&em->pos, &wk->field_0x50, em->ang.y, PI / 8.0f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (wk->timer) {
            wk->timer--;
        } else {
            PSMTXInverse(em->field_0x10, inv);
            PSMTXMultVec(inv, &pPL->pos, &rel);
            if (rel.x > -300.0f && rel.x < 300.0f && rel.y > -500.0f && rel.y < 500.0f && rel.z > 0.0f && rel.z < 2500.0f) {
                MotionMove(em, NULL);
                em->r_no[2] = 4;
                break;
            }
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            break;
        }
        break;
    case 2:
        mot = EmMotion(em, 267);
        seq = EmMotion(em, 268);
        MotionSetCore(em, &em->motion, mot, seq, 3, 5, 3);
        wk->field_0x100 = 1;
        em->r_no[2]++;
    case 3:
        dist = SQ_DIST(&wk->field_0x50, &em->pos);
        if (dist > 7000.0f * 7000.0f && wk->field_0x100) {
            if (wk->pl_ang < RAD(30.0f)) {
                em->ang.y += Muku(&em->pos, &wk->field_0x50, em->ang.y, PI / 64.0f);
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            } else {
                wk->field_0x100 = 0;
            }
        } else {
            wk->field_0x100 = 0;
        }
        MotionMove(em, NULL);
        pos0.x = 0.0f;
        pos0.y = 500.0f;
        pos0.z = 0.0f;
        pos1.x = 0.0f;
        pos1.y = 500.0f;
        pos1.z = 2800.0f;
        PSMTXMultVec(em->field_0x10, &pos0, &pos0);
        PSMTXMultVec(em->field_0x10, &pos1, &pos1);
        if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            em->r_no[2] = 4;
            break;
        }
        PSMTXInverse(em->field_0x10, inv);
        PSMTXMultVec(inv, &pPL->pos, &rel);
        if (rel.x > -300.0f && rel.x < 300.0f && rel.y > -500.0f && rel.y < 500.0f && rel.z > 0.0f && rel.z < 2500.0f) {
            em->r_no[2] = 4;
            break;
        }
        if (wk->field_0x364 > 5) {
            em->r_no[2] = 4;
            break;
        }
        break;
    case 4:
        mot = EmMotion(em, 286);
        seq = EmMotion(em, 287);
        MotionSetCore(em, &em->motion, mot, seq, 3, 1, 0);
        Em10CallVoice(em, wk->field_0x408, 8);
        wk->field_0x100 = 0;
        em->r_no[2]++;
    case 5:
        if (em->motion.field_0xcc & 0x20) {
            SndCall(8, 0x3D, &em->pos, em->id, 0, em);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x3d1 == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->field_0x3d1) {
                wk->field_0x3c0 = 15;
                if (pG->rank < 4) {
                    wk->field_0x3c0 = 45;
                }
                if (pG->rank < 2) {
                    wk->field_0x3c0 = 90;
                }
            }
            if (wk->field_0x3ae == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x5D;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            Em10NextAct(em);
            break;
        }
        if ((em->motion.field_0xcc & 2) && wk->field_0x100 == 0) {
            pos0.x = 50.0f;
            pos0.y = 1440.0f;
            pos0.z = 0.0f;
            pos1.x = 50.0f;
            pos1.y = 1440.0f;
            pos1.z = 1650.0f;
            PSMTXMultVec(em->field_0x10, &pos0, &pos0);
            PSMTXMultVec(em->field_0x10, &pos1, &pos1);
            ang = em->ang;
            ang.y += RAD(180.0f);
            ang.y = LIMIT_ANGLE(ang.y);
            if (EatMgr.hitCheck(pos0, pos1, &hit, &normal, 0, 0x4000)) {
                pos1 = hit;
                ang.y = Vu0Atan2f(normal.x, normal.z);
                if (1) {
                    EstSet(NULL, 0xFFFFFFFF, &pos1, &ang, 0x10, 0x7C, 0, 0, NULL, NULL);
                } else {
                    EstSet(NULL, 0xFFFFFFFF, &pos1, &ang, 0x10, 0x7D, 0, 0, NULL, NULL);
                }
                wk->field_0x100 = 1;
                parts = em->getPartsPtr(0);
                SndCall(6, 0x72, &parts->world, 0, 0, em);
            }
        }
        if ((em->motion.field_0xcc & 4) && wk->field_0x100) {
            em->r_no[2] = 6;
            break;
        }
        break;
    case 6:
        mot = EmMotion(em, 282);
        seq = EmMotion(em, 283);
        MotionSetCore(em, &em->motion, mot, seq, 3, 1, 0);
        Em10CallVoice(em, wk->field_0x408, 8);
        if (1) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x7E, 0, 0, em, NULL);
        } else {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x7F, 0, 0, em, NULL);
        }
        wk->timer = 120;
        em->r_no[2]++;
    case 7:
        if (wk->timer) {
            wk->timer--;
            em->atari_info.flag |= 4;
            wk->field_0x3f1 = 2;
        }
        if (em->motion.field_0xcc & 1) {
            parts = em->getPartsPtr(0);
            SndCall(6, 0x73, &parts->world, 0, 0, em);
        }
        if (em->motion.field_0xcc & 4) {
            parts = em->getPartsPtr(0);
            SndCall(6, 0x74, &parts->world, 0, 0, em);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x3d1 == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->field_0x3d1) {
                wk->field_0x3c0 = 15;
                if (pG->rank < 4) {
                    wk->field_0x3c0 = 45;
                }
                if (pG->rank < 2) {
                    wk->field_0x3c0 = 90;
                }
            }
            if (em->pl_dist > 2500.0f * 2500.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x5D;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                Em10NextAct(em);
            }
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

/* Cuts the head of the player off with the chainsaw. */
static void Em10_R1_2E(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int end;

    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 288), NULL, 0xA, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x8C, 0, 0, em, NULL);
        EmCatchPLSet(em, 0.0f, 2, 241.15f, 0.0f, 975.16f, Em10PlCatch_00);
        wk->timer = 10;
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xd4 > 123.7f && em->motion.field_0xd4 < 124.3f) {
            wk->field_0x3f3 = 1;
            pG->pl_life = 0;
            DiedemoExec(2, 0);
        }
        if (wk->timer) {
            wk->timer--;
            end = EmCatchMotionMove(em, 0.3f, 0.2f);
        } else {
            end = MotionMove(em, NULL);
        }
        break;
    }
    em->field_0x460 = em->pos;
    Em10SetHandModel(em, 0);
}

/* The player while his head is cut off. */
static void Em10PlCatch_00(cPlayer* pl)
{
    int end;

    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        pl->atari_info.off();
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 291), NULL, 5, 1, 0);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x10, 0x8B, 0, 0, pl, NULL);
        pl->atari_info.set(400.0f, 700.0f, 10);
        pl->field_0x4d8 = SndCall(1, 0xC, &pPL->pos, 0, 0, pPL);
        pl->field_0x4d0 = 10;
        pl->r_no[2]++;
    case 1:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
            end = EmCatchMotionMove(pl, 0.3f, 0.2f);
        } else {
            end = MotionMove(pl, NULL);
        }
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

/* Goes on to hold the player as soon as the weapon touches him. */
static void Em10_R1_ck_2F(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if ((em->motion.field_0xcc & 1) && wk->wep) {
        if (Em10RushHitCk(em)) {
            Em10SetState(em, 1, 0x30);
            return;
        }
    }
}

/* Rushes with the drill to the place where the player was. */
static void Em10_R1_2F(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int flag;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x4ac & 0x01000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 233), EmMotion(em, 234), 0xA, flag, 0x1E);
        wk->timer = 5;
        wk->field_0x3d1 = 0;
        wk->field_0x3f0 = 0;
        SndStop(wk->field_0x324, 0);
        wk->field_0x324 = SndCall(6, 0x50, &em->pos, 0, 0, em);
        SndStop(wk->field_0x318, 0);
        SndStop(wk->field_0x31c, 0);
        wk->field_0x318 = SndCall(6, 0x3D, &em->pos, 0, 0, em);
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &wk->field_0x70, em->ang.y, PI / 32.0f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x3d1 == 0) {
                GameAddPoint(LVADD_11);
            }
            Em10NextAct(em);
            break;
        }
        if (em->motion.field_0xcc & 1) {
            Em10DoorHitCk(em, 2);
            Em10RackHitCk(em, 2);
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

/* Has the player on the drill. */
static void Em10_R1_30(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int flag;
    int end;
    Vec pos;

    wk->flag |= 0x800;
    Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 30);
    Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    em->dmg_info.set(0, 2);
    switch (em->r_no[2]) {
    case 0:
        switch (pG->field_0x7eea) {
        default:
            EmCatchPLSet(em, 0.0f, 2, -15.17f, 0.0f, 853.48f, Em10PlCatch_01);
            break;
        case 2:
            EmCatchPLSet(em, 0.0f, 2, 8.56f, 0.0f, 520.49f, Em10PlCatch_01);
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 251), NULL, 5, 1, 0);
        wk->field_0xe8 = 0;
        PlSetDamageSe(0);
        SndStop(wk->field_0x324, 0);
        wk->field_0x100 = SndCall(6, 0x4F, &em->pos, 0, 0, em);
        if (isEffJpn() && (u8)(Rnd() % 10u) >= 5) {
            em->r_no[3] = 1;
        } else {
            em->r_no[3] = 3;
        }
        PlGachaInit();
        wk->timer = 19;
        wk->field_0xe8 = 41;
        GameAddPoint(LVADD_2);
        wk->field_0xec = 0;
        VibSetData(DataAdr(pG->field_0x50, 7), 0xD, 1);
        em->r_no[2]++;
    case 1:
        Ctrl12Set(wk->ctrl12, CTRL12_ID_9, 5);
        if (wk->wep) {
            if (wk->field_0xec) {
                wk->field_0xec--;
            } else {
                wk->field_0xec = 2;
                EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x50, 0, 0, wk->wep, NULL);
            }
        }
        if (wk->timer) {
            wk->timer--;
        } else {
            if (wk->field_0xe8) {
                wk->field_0xe8--;
            } else {
                pG->pl_life = 0;
            }
        }
        if (pG->pl_life > 0) {
            if (wk->field_0xe8) {
                wk->field_0xe8--;
            } else {
                wk->field_0xe8 = 10;
                if (wk->wep) {
                    pos.x = 0.0f;
                    pos.y = 0.0f;
                    pos.z = 250.0f;
                    PSMTXMultVec(wk->wep->field_0x10, &pos, &pos);
                    EstSet(NULL, 0xFFFFFFFF, &pos, &em->ang, 0x10, 0x10, 0, 0, NULL, NULL);
                }
            }
        } else {
            em->dmg_info.time = 2;
            em->r_no[2] = 4;
            SndStop(wk->field_0x100, 0);
            SndCall(6, 0x54, &em->pos, 0, 0, em);
            break;
        }
        end = EmCatchMotionMove(em, 0.3f, 0.2f);
        if (end || PlGachaGet() > 30) {
            em->dmg_info.time = 2;
            em->r_no[2]++;
            SndStop(wk->field_0x100, 0);
            SndCall(6, 0x54, &em->pos, 0, 0, em);
            break;
        }
        break;
    case 2:
        if (em->field_0x4ac & 0x01000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        em->atari_info.flag &= ~0x4;
        MotionSetCore(em, &em->motion, EmMotion(em, 254), EmMotion(em, 255), 5, flag, 0);
        em->r_no[2]++;
    case 3:
        em->dmg_info.time = 2;
        wk->flag &= ~0x800;
        if (MotionMove(em, NULL)) {
            wk->field_0x3c0 = 15;
            if (pG->rank < 4) {
                wk->field_0x3c0 = 45;
            }
            if (pG->rank < 2) {
                wk->field_0x3c0 = 90;
            }
            Em10NextAct(em);
            break;
        }
        break;
    case 4:
        if (em->field_0x4ac & 0x01000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        em->atari_info.flag &= ~0x4;
        wk->timer = 30;
        MotionSetCore(em, &em->motion, EmMotion(em, 253), NULL, 5, flag, 0);
        em->r_no[2]++;
    case 5:
        em->dmg_info.time = 2;
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->flag &= ~0x800;
        }
        MotionMove(em, NULL);
        break;
    }
    em->field_0x460 = em->pos;
    if (wk->flag & 0x800) {
        Em10DieCamera(em, em->r_no[3], 1);
    }
    wk->flag |= 0x2000;
    Em10DmgAreaSet(em, 800.0f);
    Em10SetHandModel(em, 0);
}

/* The player on the drill. */
static void Em10PlCatch_01(cPlayer* pl)
{
    int flag;
    int end;

    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.set(0, 2);
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 257), NULL, 5, 1, 0);
        pl->atari_info.set(400.0f, 700.0f, 10);
        pl->field_0x4d8 = SndCall(1, 0xC, &pPL->pos, 0, 0, pPL);
        if (isEffJpn()) {
            SndCall(6, 0x5C, &pPL->pos, 0, 0, pPL);
        }
        pl->r_no[2]++;
    case 1:
        end = EmCatchMotionMove(pl, 0.3f, 0.2f);
        if (pG->pl_life <= 0) {
            pl->r_no[2] = 4;
            break;
        }
        if (pPL->field_0x490->r_no[0] != 1 || pPL->field_0x490->r_no[1] != 0x30) {
            EndPlDamage();
            SndStop(pl->field_0x4d8, 0);
            pl->dmg_info.set(0, 30);
            break;
        }
        if (end || pPL->field_0x490->r_no[2] == 2) {
            pl->r_no[2] = 2;
            break;
        }
        break;
    case 2:
        if (pPL->field_0x490->field_0x4ac & 0x01000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 258), NULL, 5, flag, 0);
        SndStop(pl->field_0x4d8, 0);
        pl->r_no[2]++;
    case 3:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        break;
    case 4:
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(pG->field_0x58, 76), (void*)DataAdr(pG->field_0x58, 77), 5, 1, 0);
        if (isEffJpn()) {
            SndStop(pl->field_0x4d8, 0);
            PlSetDamageSe(0xD);
            EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x10, 0x57, 0, 0, pPL, NULL);
        }
        pl->field_0x4d0 = 15;
        pl->r_no[2]++;
    case 5:
        if (pl->motion.field_0xd4 > 71.7f && pl->motion.field_0xd4 < 72.3f) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x10, 0x4D, 0, 0, pl, NULL);
        }
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
            if (pl->field_0x4d0 == 0 && !isEffJpn()) {
                SndStop(pl->field_0x4d8, 0);
                if (isEffJpn()) {
                    PlSetDamageSe(0xD);
                    EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x10, 0xA4, 0, 0, pPL, NULL);
                } else {
                    Em10PlHeadBreak();
                }
            }
        }
        MotionMove(pl, NULL);
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

/* Goes on to hold or to pierce the player, after the difference in height. */
static void Em10_R1_ck_31(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if ((em->motion.field_0xcc & 1) && wk->wep) {
        if (Em10RushHitCk(em)) {
            float height = pPL->pos.y - em->pos.y;
            height = ABSF(height);
            if (height > 50.0f) {
                Em10SetState(em, 1, 0x30);
            } else {
                Em10SetState(em, 1, 0x32);
            }
            return;
        }
    }
}

/* Thrusts at the player with the drill. */
static void Em10_R1_31(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int flag;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x4ac & 0x01000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 235), EmMotion(em, 236), 0xA, flag, 0);
        wk->timer = 5;
        wk->field_0x3d1 = 0;
        wk->field_0x3f0 = 0;
        SndStop(wk->field_0x324, 0);
        wk->field_0x324 = SndCall(6, 0x50, &em->pos, 0, 0, em);
        SndStop(wk->field_0x318, 0);
        SndStop(wk->field_0x31c, 0);
        wk->field_0x318 = SndCall(6, 0x3D, &em->pos, 0, 0, em);
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, PI / 32.0f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x3d1 == 0) {
                GameAddPoint(LVADD_11);
            }
            Em10NextAct(em);
            break;
        }
    }
    Em10SetHandModel(em, 0);
}

/* Pierces the player with the drill. */
static void Em10_R1_32(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    wk->flag |= 0x800;
    Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 30);
    Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 256), NULL, 5, 1, 0);
        switch (pG->field_0x7eea) {
        default:
            EmCatchPLSet(em, 0.0f, 2, 24.27f, 0.0f, 805.87f, Em10PlCatch_02);
            break;
        case 2:
            EmCatchPLSet(em, 0.0f, 2, 24.27f, 0.0f, 805.87f, Em10PlCatch_02);
            break;
        }
        wk->field_0xe8 = 0;
        SndStop(wk->field_0x324, 0);
        wk->field_0x100 = SndCall(6, 0x4F, &em->pos, 0, 0, em);
        em->r_no[3] = 1;
        wk->timer = 18;
        wk->field_0xec = 0;
        GameAddPoint(LVADD_2);
        if (isEffJpn()) {
            SndCall(6, 0x5C, &pPL->pos, 0, 0, pPL);
        }
        VibSetData(DataAdr(pG->field_0x50, 7), 0xD, 1);
        em->r_no[2]++;
    case 1:
        Ctrl12Set(wk->ctrl12, CTRL12_ID_9, 5);
        if (wk->timer) {
            wk->timer--;
            if (wk->wep) {
                if (wk->field_0xec) {
                    wk->field_0xec--;
                } else {
                    wk->field_0xec = 2;
                    EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x4F, 0, 0, wk->wep, NULL);
                }
            }
        }
        if (em->motion.field_0xd4 > 17.7f && em->motion.field_0xd4 < 18.3f) {
            SndStop(wk->field_0x100, 0);
            SndCall(6, 0x54, &em->pos, 0, 0, em);
        }
        if (EmCatchMotionMove(em, 0.3f, 0.2f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1B;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    em->field_0x460 = em->pos;
    if (wk->flag & 0x800) {
        if (wk->timer) {
            Em10DieCamera(em, em->r_no[3], 1);
        } else {
            Em10DieCamera(em, em->r_no[3], 0);
        }
    }
    Em10SetHandModel(em, 0);
}

/* The player while the drill goes through him. */
static void Em10PlCatch_02(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 259), NULL, 5, 1, 0);
        pl->atari_info.set(400.0f, 700.0f, 10);
        pl->field_0x4d8 = SndCall(1, 0xC, &pPL->pos, 0, 0, pPL);
        pl->r_no[2]++;
    case 1:
        if (pl->motion.field_0xd4 > 17.7f && pl->motion.field_0xd4 < 18.3f) {
            pG->pl_life = 0;
            SndStop(pl->field_0x4d8, 0);
            if (isEffJpn()) {
                PlSetDamageSe(0xD);
                EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x10, 0xA4, 0, 0, pPL, NULL);
            } else {
                Em10PlHeadBreak();
            }
        }
        if (pl->motion.field_0xd4 > 76.7f && pl->motion.field_0xd4 < 77.3f) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x10, 0x4D, 0, 0, pl, NULL);
        }
        if (pl->motion.field_0xd4 > 39.7f && pl->motion.field_0xd4 < 40.3f) {
            SndCall(5, 4, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 70.7f && pl->motion.field_0xd4 < 71.3f) {
            SndCall(5, 5, &pl->pos, 0, 0, pl);
        }
        if (EmCatchMotionMove(pl, 0.3f, 0.2f)) {
            pl->r_no[2]++;
            break;
        }
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
    if (pG->pl_life <= 0) {
        SndStop(pl->field_0x4d8, 0);
    }
}

/* Chooses how to hold the player or his partner when the hands reach one of them. */
static void Em10_R1_ck_33(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if (em->motion.field_0xcc & 2) {
        if (Em10CatchPLCk(em)) {
            if (pG->field_0x7eea == 1) {
                PlSetFace(1);
                Em10SetState(em, 1, 0x36);
                return;
            }
            float ang = Muku2(em->ang.y, pPL->ang.y, RAD(180.0f));
            ang = ABSF(ang);
            if ((ang < RAD(90.0f) && (Em10NearCk(em) || pSUB)) || wk->wep_type == 9) {
                if (wk->wep_type == 9 && wk->field_0x370) {
                    Em10SetState(em, 1, 0x38);
                } else {
                    Em10SetState(em, 1, 0x37);
                }
            } else {
                Em10SetState(em, 1, 0x34);
            }
            return;
        }
        if (Em10CatchSubCk(em)) {
            return;
        }
    }
}

/* Grabs at the player or his partner, turning to him first. */
static void Em10_R1_33(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;
    float add;

    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3] && pSUB) {
            ang = Muku(&em->pos, &pSUB->pos, em->ang.y, RAD(180.0f));
        } else {
            ang = Muku(&em->pos, &pPL->pos, em->ang.y, RAD(180.0f));
        }
        add = ABSF(ang);
        if (add < RAD(75.0f)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 134), EmMotion(em, 135), 0xA, 1, 0);
            wk->field_0x100 = 0;
        } else if (add < PI * 0.625f) {
            if (ang < 0.0f) {
                wk->field_0x100 = 1;
                MotionSetCore(em, &em->motion, EmMotion(em, 136), EmMotion(em, 137), 0xA, 0x41, 0);
            } else {
                wk->field_0x100 = 2;
                MotionSetCore(em, &em->motion, EmMotion(em, 136), EmMotion(em, 137), 0xA, 1, 0);
            }
        } else {
            wk->field_0x100 = 3;
            if (ang < 0.0f) {
                MotionSetCore(em, &em->motion, EmMotion(em, 138), EmMotion(em, 139), 0xA, 0x41, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 138), EmMotion(em, 139), 0xA, 1, 0);
            }
        }
        wk->field_0xf8 = em->ang.y;
        switch (wk->field_0x100) {
        default:
        case 0:
            wk->field_0xf8 = em->ang.y;
            break;
        case 1:
            wk->field_0xf8 = em->ang.y - RAD(90.0f);
            break;
        case 2:
            wk->field_0xf8 = em->ang.y + RAD(90.0f);
            break;
        case 3:
            wk->field_0xf8 = em->ang.y + RAD(180.0f);
            break;
        }
        wk->field_0xf8 = LIMIT_ANGLE(wk->field_0xf8);
        wk->field_0xfc = RAD(18.0f);
        if (pG->rank < 4) {
            wk->field_0xfc = RAD(6.0f);
        }
        Em10CallVoice(em, wk->field_0x401, 8);
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 8) {
            if (em->r_no[3] && pSUB) {
                add = Muku(&em->pos, &pSUB->pos, wk->field_0xf8, wk->field_0xfc);
            } else {
                add = Muku(&em->pos, &pPL->pos, wk->field_0xf8, wk->field_0xfc);
            }
            wk->field_0xf8 += add;
            wk->field_0xf8 = LIMIT_ANGLE(wk->field_0xf8);
            em->ang.y += add;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if ((wk->flag & 0x80) && wk->field_0x3f6 == 0 && em->hp == 1) {
                em->hp = 0;
            }
            if (em->hp <= 0) {
                em->r_no[0] = 2;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            GameAddPoint(LVADD_11);
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

/* Holds the player by the neck, until he comes free or is thrown down. */
static void Em10_R1_34(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int end;
    int damage;
    float rate;

    wk->flag |= 0x800;
    Em10AtkWaitSet(em, 1);
    switch (em->r_no[2]) {
    case 0:
        wk->field_0x0 = em->sca;
        em->sca.x = 1.0f;
        em->sca.y = 1.0f;
        em->sca.z = 1.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 655), NULL, 5, 1, 0);
        PlSetDamageSe(0);
        switch (pG->field_0x7eea) {
        default:
            PlSetFace(1);
            EmCatchPLSet(em, 0.0f, 2, -180.0f, 0.0f, 470.18f, Em10PlCatch_03);
            break;
        case 2:
            PlSetFace(1);
            EmCatchPLSet(em, 0.0f, 2, -172.81f, 0.0f, 428.66f, Em10PlCatch_03);
            break;
        }
        em->dmg_info.set(0, 0);
        wk->timer = 15;
        wk->field_0xe8 = 40;
        wk->field_0xec = pG->pl_life;
        SndCall(8, 0x85, &em->pos, em->id, 0, em);
        wk->field_0x100 = SndCall(8, 0x85, &em->pos, em->id, 0, em);
        em->r_no[3] = 0;
        PlGachaInit();
        GameAddPoint(LVADD_2);
        em->r_no[2]++;
    case 1:
        Ctrl12Set(wk->ctrl12, CTRL12_ID_9, 5);
        Em10CatchCamera(em, em->r_no[3], 0.1f, 0);
        PlGachaMove();
        if (em->motion.field_0xd4 > 43.7f && em->motion.field_0xd4 < 44.3f) {
            SndStop(wk->field_0x100, 0);
            wk->field_0x100 = SndCall(8, 0x85, &em->pos, em->id, 0, em);
        }
        damage = 10;
        rate = Em10GetDamageRate(em);
        damage = (int)(damage * rate);
        if ((em->field_0x4ac & 4) && !SYS_CK(SYSTEM_FLAG_1A)) {
            damage = damage / 2 + 1;
        }
        LifeDownSet2(pPL, damage, 0, 1);
        if (EmCatchMotionMove(em, 0.3f, 0.2f) || (em->motion.field_0xd4 > 34.7f && em->motion.field_0xd4 < 35.3f)) {
            em->dmg_info.time = 2;
            if (PlGachaGet() < 10 || (pG->pl_life < 2 && wk->field_0xec < 200)) {
                if (pG->pl_life < 2) {
                    pG->pl_life = 0;
                }
                em->r_no[2] = 2;
            } else {
                em->r_no[2] = 4;
            }
            break;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 656), EmMotion(em, 657), 5, 1, 0);
        wk->timer = 48;
        SndStop(wk->field_0x100, 0);
        Em10CallVoice(em, wk->field_0x409, 8);
        if (pG->room_no != 0x21B && (pG->room_no != 0x513 || !(pPL->field_0x494 & 1))) {
            Em10WaterCamera(em);
        }
        em->r_no[2]++;
    case 3:
        em->dmg_info.time = 2;
        Ctrl12Set(wk->ctrl12, CTRL12_ID_9, 5);
        if (wk->timer) {
            wk->timer--;
            end = EmCatchMotionMove(em, 0.3f, 0.2f);
            if (wk->timer == 0) {
                QuakeExec(0, 0, 10, 8.0f, 2);
            }
        } else {
            end = MotionMove(em, NULL);
        }
        if (end) {
            wk->flag &= ~0x800;
            em->sca = em->sca; // the size kept in field_0x0 is not given back
            em->atari_info.flag &= ~0x4;
            if ((wk->flag & 0x80) && wk->field_0x3f6 == 0 && em->hp == 1) {
                em->hp = 0;
            }
            if (em->hp <= 0) {
                em->r_no[0] = 2;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            Em10NextAct(em);
            break;
        }
        if (pG->room_no != 0x21B && (pG->room_no != 0x513 || !(pPL->field_0x494 & 1))) {
            Em10HoldCamera(em);
        } else {
            Em10CatchCamera(em, em->r_no[3], 0.1f, 0);
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 658), EmMotion(em, 659), 5, 1, 0);
        wk->timer = 14;
        switch (pG->field_0x7eea) {
        default:
            break;
        case 2:
            PlSetFace(1);
            EmCatchPLSet(em, 0.0f, 2, -280.09f, 0.0f, 364.05f, Em10PlCatch_03);
            pPL->r_no[2] = 4;
            break;
        }
        SndStop(wk->field_0x100, 0);
        em->r_no[3] = 1;
        wk->timer = 55;
        damage = 100;
        if (!(wk->flag & 0x80)) {
            if (PlGachaGet() > 30) {
                damage = 9999;
            }
            if (PlGachaGet() > 20 && (Rnd() & 1)) {
                damage = 9999;
            }
            if (wk->flag & 0x80) {
                damage = 0;
            }
            if (damage == 9999) {
                GameAddPoint(LVADD_9);
            }
        }
        LifeDownSet2(em, damage, 0, 0);
        if (em->hp <= 0) {
            SndCall(1, 0x35, &pPL->pos, 0, 0, pPL);
            if (!Em10EyeEffCk(em)) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0xA2, 0, 0, em, NULL);
            }
        } else {
            SndCall(1, 0x3D, &pPL->pos, 0, 0, pPL);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x4B, 0, 0, em, NULL);
        }
        EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x10, 0x4C, 0, 0, pPL, NULL);
        pPL->dmg_info.time = 2;
        wk->flag |= 0x20;
        em->r_no[2]++;
    case 5:
        em->dmg_info.time = 2;
        if (wk->timer) {
            wk->timer--;
            Em10CatchCamera(em, em->r_no[3], 1.0f, 0);
        } else {
            wk->flag &= ~0x800;
            wk->flag |= 0x2000;
        }
        end = MotionMove(em, NULL);
        if (end) {
            wk->flag &= ~0x800;
            em->sca = em->sca;
            em->atari_info.flag &= ~0x4;
            Em10AtkWaitSet(em, 1);
            wk->flag |= 0x20;
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.field_0xcc & 2) {
            Em10DownEffSet(em, 1);
        }
        if (em->motion.field_0xcc & 1) {
            if (!(wk->flag & 0x80) && em->hp <= 0) {
                if (!Em10EyeEffCk(em)) {
                    SndStop(wk->field_0x318, 0);
                    SndStop(wk->field_0x31c, 0);
                    SndCall(8, 7, &em->pos, em->id, 0, em);
                } else {
                    if (!Em10HeadBreakCk(em)) {
                        Em10HeadBreak(em, 0, 1);
                    }
                }
            }
            SndCall(1, 0x3A, &pPL->pos, 0, 0, pPL);
            SndCall(1, 0x3B, &pPL->pos, 0, 0, pPL);
            wk->field_0x3e6 = wk->field_0x404;
            Em10DamageVoice(em, wk->field_0x3e6, wk->field_0x3fc);
        }
        break;
    }
    em->field_0x460 = em->pos;
    Em10SetHandModel(em, 1);
    if (em->motion.field_0xcc & 0x10) {
        Em10DmgAreaSet(em, 800.0f);
    }
}

/* The player while he is held by the neck. */
static void Em10PlCatch_03(cPlayer* pl)
{
    int end;
    int damage;
    float rate;

    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 663), NULL, 5, 1, 0);
        pl->atari_info.set(400.0f * 1.2f, 400.0f, 10);
        pl->field_0x958->setTrans(0, 0);
        VibSetData(DataAdr(pG->field_0x50, 7), 0xC, 1);
        pl->r_no[2]++;
    case 1:
        EmCatchMotionMove(pl, 0.3f, 0.2f);
        if (pPL->field_0x490->r_no[0] != 1 || pPL->field_0x490->r_no[1] != 0x34) {
            VibSetClearType(1);
            pl->field_0x958->setTrans(1, 0);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        pl->r_no[2] = pPL->field_0x490->r_no[2];
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 664), NULL, 5, 1, 0);
        pl->field_0x4d0 = 40;
        VibSetClearType(1);
        if (CheckInWater(pl, 0)) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1B, 0, 0, pl, NULL);
            SndCall(6, 0x17, &pl->pos, 0, 0, pl);
        } else if (ChkWaterEffectEnable(pl->pos)) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x10, 0x2C, 0, 0, pl, NULL);
        } else {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x10, 0x21, 0, 0, pl, NULL);
        }
        if (pl->motion.field_0xd4 > 34.7f && pl->motion.field_0xd4 < 35.3f) {
            VibSetData(DataAdr(pG->field_0x50, 7), 0xB, 1);
        }
        pl->r_no[2]++;
    case 3:
        end = MotionMove(pl, NULL);
        if (pPL->field_0x490->r_no[0] != 1 || pPL->field_0x490->r_no[1] != 0x34) {
            pl->field_0x958->setTrans(1, 0);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        if (pl->motion.field_0xd4 > 4.7f && pl->motion.field_0xd4 < 5.3f) {
            SndCall(1, 9, &pl->pos, pl->id, 0, pl);
        }
        if (pl->motion.field_0xd4 > 36.7f && pl->motion.field_0xd4 < 37.3f) {
            damage = 180;
            rate = Em10GetDamageRate((cEm10*)pl);
            damage = (int)(damage * rate);
            if ((pl->field_0x4ac & 4) && !SYS_CK(SYSTEM_FLAG_1A)) {
                damage = damage / 2 + 1;
            }
            if (pG->pl_life > 50) {
                LifeDownSet2(pPL, damage, 0, 1);
            } else {
                LifeDownSet2(pPL, damage, 0, 0);
            }
            if (!CheckInWater(pl, 0)) {
                SndCall(5, 5, &pl->pos, pl->id, 0, pl);
                SndCall(1, 0x12, &pl->pos, pl->id, 0, pl);
                if (pG->pl_life <= 0) {
                    PlSetDamageSe(0xD);
                }
            }
        }
        if (pl->motion.field_0xd4 > 33.7f && pl->motion.field_0xd4 < 34.3f && CheckInWater(pl, 0)) {
            SndCall(6, 0x18, &pl->pos, 0, 0, pl);
        }
        if (end) {
            if (pG->pl_life > 0) {
                pl->field_0x958->setTrans(1, 0);
                pPL->setRno(1, 0, 10, 0);
                break;
            } else {
                pl->r_no[2] = 6;
                break;
            }
        }
        break;
    case 4:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 665), NULL, 5, 1, 0);
        pl->field_0x4d0 = 14;
        VibSetClearType(1);
        pl->r_no[2]++;
    case 5:
        pl->setStatus(EM_STATUS_3);
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
            end = EmCatchMotionMove(pl, 0.3f, 0.2f);
            if (pPL->field_0x490->r_no[0] != 1 || pPL->field_0x490->r_no[1] != 0x34) {
                pl->field_0x958->setTrans(1, 0);
                EndPlDamage();
                pl->dmg_info.set(0, 30);
                break;
            }
        } else {
            end = MotionMove(pl, NULL);
        }
        if (end) {
            pl->field_0x958->setTrans(1, 0);
            pl->clearStatus(EM_STATUS_3);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        if (pl->motion.field_0xd4 > 29.7f && pl->motion.field_0xd4 < 30.3f && CheckInWater(pl, 0)) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 1, 0x24, 0, 0, pl, NULL);
        }
        if ((pl->motion.field_0xd4 > 34.7f && pl->motion.field_0xd4 < 35.3f) ||
            (pl->motion.field_0xd4 > 39.7f && pl->motion.field_0xd4 < 40.3f)) {
            if (CheckInWater(pl, 0)) {
                EstSet(pl, 0xFFFFFFFF, NULL, NULL, 1, 0x23, 0, 0, pl, NULL);
            }
        }
        if (pl->motion.field_0xd4 > 18.7f && pl->motion.field_0xd4 < 19.3f) {
            SndCall(1, 0x4F, &pPL->pos, 0, 0, pPL);
        }
        if (pl->motion.field_0xd4 > 37.7f && pl->motion.field_0xd4 < 38.3f) {
            SndCall(5, 0x14, &pPL->pos, 0, 0, pPL);
        }
        break;
    case 6:
        MotionMove(pl, NULL);
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

static void Em10_R1_35(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int end;

    wk->flag |= 0x800;
    Em10AtkWaitSet(em, 1);
    switch (em->r_no[2]) {
    case 0:
        wk->field_0x0 = em->sca;
        em->sca.x = 1.0f;
        em->sca.y = 1.0f;
        em->sca.z = 1.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 655), NULL, 5, 1, 0);
        SubCharSetFace(1);
        EmCatchSubSet(em, pSUB, 0.0f, 2, -180.0f, 0.0f, 470.18f, Em10SubCatch_00);
        em->dmg_info.set(0, 0);
        wk->timer = 15;
        wk->field_0xe8 = 40;
        SndCall(8, 0x85, &em->pos, em->id, 0, em);
        wk->field_0x100 = SndCall(8, 0x85, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        Ctrl12Set(wk->ctrl12, CTRL12_ID_9, 5);
        if (em->motion.field_0xd4 > 43.7f && em->motion.field_0xd4 < 44.3f) {
            SndStop(wk->field_0x100, 0);
            wk->field_0x100 = SndCall(8, 0x85, &em->pos, em->id, 0, em);
        }
        if (EmCatchMotionMove(em, 0.3f, 0.2f)) {
            em->r_no[2] = 2;
            break;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 658), EmMotion(em, 659), 5, 1, 0);
        wk->timer = 14;
        SndStop(wk->field_0x100, 0);
        wk->flag |= 0x20;
        em->r_no[2]++;
    case 3:
        end = MotionMove(em, NULL);
        if (end) {
            wk->flag &= ~0x800;
            em->sca = em->sca;
            em->atari_info.flag &= ~0x4;
            Em10AtkWaitSet(em, 1);
            wk->flag |= 0x20;
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.field_0xcc & 1) {
            SndCall(1, 0x3A, &pPL->pos, 0, 0, pPL);
            SndCall(1, 0x3B, &pPL->pos, 0, 0, pPL);
            wk->field_0x3e6 = wk->field_0x404;
            Em10DamageVoice(em, wk->field_0x3e6, wk->field_0x3fc);
        }
        break;
    }
    em->field_0x460 = em->pos;
    Em10SetHandModel(em, 1);
    if (em->motion.field_0xcc & 0x10) {
        Em10DmgAreaSet(em, 800.0f);
    }
}

static void Em10SubCatch_00()
{
    cSubChar* sub = (cSubChar*)pSUB;

    STA_ON(STATUS_FLAG_2F);
    STA_ON(STATUS_FLAG_42);
    sub->dmg_info.set(0, 10);
    sub->field_0x480 = sub->field_0x490->field_0x480;
    switch (sub->r_no[2]) {
    case 0:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 663), NULL, 5, 1, 0);
        sub->atari_info.set(480.00003f, 400.0f, 10);
        SndCall(8, 9, &sub->pos, sub->id, 0, sub);
        sub->r_no[2]++;
    case 1:
        EmCatchMotionMove(sub, 0.3f, 0.2f);
        if (sub->field_0x490->r_no[0] != 1 && sub->field_0x490->r_no[1] != 0x34) {
            EndSubDamage();
            sub->dmg_info.set(0, 30);
            break;
        }
        sub->r_no[2] = sub->field_0x490->r_no[2];
        break;
    case 2:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 665), NULL, 5, 1, 0);
        SndCall(8, 0x11, &sub->pos, sub->id, 0, sub);
        sub->field_0x67c = 15;
        sub->r_no[2]++;
    case 3:
        if (MotionMove(sub, NULL)) {
            EndSubDamage();
            sub->dmg_info.set(0, 30);
            break;
        }
        if (sub->field_0x67c) {
            sub->field_0x67c--;
            if (sub->field_0x490->r_no[0] != 1 && sub->field_0x490->r_no[1] != 0x34) {
                EndSubDamage();
                sub->dmg_info.set(0, 30);
                break;
            }
        }
        break;
    }
    sub->field_0x460 = sub->pos;
    sub->field_0x480 = sub->field_0x484;
}

static void Em10_R1_36(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int end;
    int damage;

    wk->flag |= 0x800;
    Em10AtkWaitSet(em, 1);
    switch (em->r_no[2]) {
    case 0:
        wk->field_0x0 = em->sca;
        em->sca.x = 1.0f;
        em->sca.y = 1.0f;
        em->sca.z = 1.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 424), NULL, 5, 1, 0);
        EmCatchPLSet(em, 0.0f, 2, -150.33f, 0.0f, 415.26f, Em10PlCatch_04);
        em->dmg_info.set(0, 0);
        wk->timer = 15;
        wk->field_0xe8 = 40;
        wk->field_0xec = pG->pl_life;
        if (pG->field_0x7eed != 2) {
            SndCall(8, 0x85, &em->pos, em->id, 0, em);
            wk->field_0x100 = SndCall(8, 0x85, &em->pos, em->id, 0, em);
        }
        SndCall(1, 7, &em->pos, 0, 0, em);
        em->r_no[3] = 0;
        PlGachaInit();
        if (pG->field_0x7eed != 2) {
            GameAddPoint(LVADD_2);
        }
        wk->timer = 40;
        em->r_no[2]++;
    case 1:
        Ctrl12Set(wk->ctrl12, CTRL12_ID_9, 5);
        Em10CatchCamera(em, em->r_no[3], 0.1f, 0);
        if (em->motion.field_0xd4 > 39.7f && em->motion.field_0xd4 < 40.3f) {
            SndStop(wk->field_0x100, 0);
            wk->field_0x100 = SndCall(8, 0x85, &em->pos, em->id, 0, em);
        }
        if (wk->timer) {
            wk->timer--;
        } else {
            PlGachaMove();
            damage = 10;
            if ((em->field_0x4ac & 4) && !SYS_CK(SYSTEM_FLAG_1A)) {
                damage = damage / 2 + 1;
            }
            LifeDownSet2(pPL, damage, 0, 0);
        }
        if (EmCatchMotionMove(em, 0.3f, 0.2f) || PlGachaGet() >= 11 || pG->pl_life <= 0 || pG->field_0x7eed == 2) {
            em->dmg_info.time = 2;
            if (pG->pl_life <= 0) {
                em->r_no[2] = 2;
            } else {
                em->r_no[2] = 4;
            }
            break;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 427), NULL, 5, 1, 0);
        SndStop(wk->field_0x100, 0);
        Em10CallVoice(em, wk->field_0x409, 8);
        SndCall(1, 0xD, &em->pos, 0, 0, em);
        em->r_no[3] = Rnd() & 1;
        em->r_no[2]++;
    case 3:
        Em10DieCamera2(em, em->r_no[3]);
        em->dmg_info.time = 2;
        MotionMove(em, NULL);
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 425), EmMotion(em, 426), 5, 1, 0);
        wk->timer = 14;
        SndStop(wk->field_0x100, 0);
        em->r_no[3] = (Rnd() & 1) + 1;
        wk->timer = 55;
        SndCall(1, 0x35, &em->pos, 0, 0, em);
        pPL->dmg_info.time = 2;
        em->r_no[2]++;
    case 5:
        em->dmg_info.time = 2;
        if (wk->timer) {
            wk->timer--;
            Em10DieCamera2(em, em->r_no[3]);
        }
        if (wk->timer) {
            wk->timer--;
            end = EmCatchMotionMove(em, 0.3f, 0.2f);
        } else {
            end = MotionMove(em, NULL);
        }
        if (end) {
            wk->flag &= ~0x800;
            em->sca = em->sca;
            em->atari_info.flag &= ~0x4;
            Em10AtkWaitSet(em, 1);
            wk->flag |= 0x20;
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.field_0xcc & 2) {
            Em10DownEffSet(em, 1);
        }
        if (em->motion.field_0xcc & 1) {
            SndCall(1, 0x3A, &em->pos, 0, 0, em);
        }
        break;
    }
    em->field_0x460 = em->pos;
    Em10SetHandModel(em, 1);
    if (em->motion.field_0xcc & 0x10) {
        Em10DmgAreaSet(em, 800.0f);
    }
}

static void Em10PlCatch_04(cPlayer* pl)
{
    int end;

    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 428), NULL, 5, 1, 0);
        pl->atari_info.set(480.00003f, 400.0f, 10);
        VibSetData(DataAdr(pG->field_0x50, 7), 12, 1);
        pl->r_no[2]++;
    case 1:
        EmCatchMotionMove(pl, 0.3f, 0.2f);
        if (pPL->field_0x490->r_no[0] != 1 || pPL->field_0x490->r_no[1] != 0x36) {
            VibSetClearType(1);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        pl->r_no[2] = pPL->field_0x490->r_no[2];
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 430), NULL, 5, 1, 0);
        pl->field_0x4d0 = 40;
        if (CheckInWater(pl, 0)) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1B, 0, 0, pl, NULL);
            SndCall(6, 0x17, &pl->pos, 0, 0, pl);
        } else if (ChkWaterEffectEnable(pl->pos)) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x10, 0x2C, 0, 0, pl, NULL);
        } else {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x10, 0x21, 0, 0, pl, NULL);
        }
        VibSetClearType(1);
        pl->r_no[2]++;
    case 3:
        MotionMove(pl, NULL);
        if (pl->motion.field_0xd4 > 29.7f && pl->motion.field_0xd4 < 30.3f) {
            VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
        }
        break;
    case 4:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 429), NULL, 5, 1, 0);
        pl->field_0x4d0 = 14;
        VibSetClearType(1);
        pl->r_no[2]++;
    case 5:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
            end = EmCatchMotionMove(pl, 0.3f, 0.2f);
            if (pPL->field_0x490->r_no[0] != 1 || pPL->field_0x490->r_no[1] != 0x36) {
                EndPlDamage();
                pl->dmg_info.set(0, 30);
                break;
            }
        } else {
            end = MotionMove(pl, NULL);
        }
        if (end) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

static void Em10_R1_37(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int end;
    cParts* parts;
    int damage;

    parts = pPL->getPartsPtr(4);
    wk->flag |= 0x800;
    Em10AtkWaitSet(em, 0);
    switch (em->r_no[2]) {
    case 0:
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 0);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 0);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_9, 0);
        wk->field_0x0 = em->sca;
        em->sca.x = 1.0f;
        em->sca.y = 1.0f;
        em->sca.z = 1.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 660), NULL, 5, 1, 0);
        PlSetDamageSe(0);
        switch (pG->field_0x7eea) {
        default:
            PlSetFace(1);
            EmCatchPLSet(em, 3.1415927f, 2, 178.63f, 0.0f, -190.03f, Em10PlCatch_05);
            break;
        case 2:
            PlSetFace(1);
            EmCatchPLSet(em, 3.1415927f, 2, 178.53f, 0.0f, -190.03f, Em10PlCatch_05);
            break;
        }
        STA_ON(STATUS_FLAG_30);
        em->dmg_info.set(0, 0);
        wk->timer = 15;
        if (wk->field_0x370) {
            wk->field_0x370 = 30;
        }
        SndCall(8, 0x85, &parts->world, em->id, 0, pPL);
        wk->field_0x100 = SndCall(8, 0x85, &parts->world, em->id, 0, pPL);
        em->r_no[3] = 0;
        PlGachaInit();
        STA_ON(STATUS_FLAG_32);
        wk->field_0xe8 = 45;
        em->r_no[2]++;
    case 1:
        Em10CatchCamera(em, em->r_no[3], 0.1f, 0);
        PlGachaMove();
        if (wk->field_0xe8) {
            wk->field_0xe8--;
        }
        if (EmCatchMotionMove(em, 0.3f, 0.2f) || wk->field_0xe8 == 0) {
            em->dmg_info.time = 2;
            em->r_no[2] = 2;
            break;
        }
        if (!STA_CK(STATUS_FLAG_32)) {
            em->r_no[2] = 4;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 661), EmMotion(em, 662), 5, 1, 0);
        SndStop(wk->field_0x100, 0);
        damage = 100;
        if (!(wk->flag & 0x80)) {
            if (PlGachaGet() >= 41) {
                damage = 9999;
            }
            if (PlGachaGet() >= 31 && (Rnd() & 1)) {
                damage = 9999;
            }
            if (wk->flag & 0x80) {
                damage = 0;
            }
            if (damage == 9999) {
                GameAddPoint(LVADD_9);
            }
        }
        LifeDownSet2(em, damage, 0, 0);
        if (em->hp <= 0) {
            SndCall(1, 0x35, &parts->world, 0, 0, pPL);
            if (!Em10EyeEffCk(em)) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0xA1, 0, 0, em, NULL);
            }
        } else {
            SndCall(1, 0x3D, &parts->world, 0, 0, pPL);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x4A, 0, 0, em, NULL);
        }
        EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x10, 0x4C, 0, 0, pPL, NULL);
        pPL->dmg_info.time = 2;
        em->r_no[2]++;
    case 3:
        em->dmg_info.time = 2;
        end = MotionMove(em, NULL);
        if (end) {
            wk->flag &= ~0x800;
            em->sca = em->sca;
            em->atari_info.flag &= ~0x4;
            Em10AtkWaitSet(em, 1);
            wk->flag &= ~0x20;
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.field_0xcc & 2) {
            Em10DownEffSet(em, 1);
        }
        if (em->motion.field_0xcc & 1) {
            if (!(wk->flag & 0x80) && em->hp <= 0) {
                if (!Em10EyeEffCk(em)) {
                    SndStop(wk->field_0x318, 0);
                    SndStop(wk->field_0x31c, 0);
                    SndCall(8, 7, &em->pos, em->id, 0, em);
                } else if (!Em10HeadBreakCk(em)) {
                    Em10HeadBreak(em, 0, 1);
                }
            }
            SndCall(1, 0x3A, &parts->world, 0, 0, pPL);
            SndCall(1, 0x3B, &parts->world, 0, 0, pPL);
            wk->field_0x3e6 = wk->field_0x404;
            Em10DamageVoice(em, wk->field_0x3e6, wk->field_0x3fc);
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 87), EmMotion(em, 88), 5, 1, 0);
        SndStop(wk->field_0x100, 0);
        em->sca = em->sca;
        wk->flag &= ~0x800;
        em->atari_info.flag &= ~0x4;
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            Em10AtkWaitSet(em, 0);
            Em10NextAct(em);
            break;
        }
        break;
    }
    em->field_0x460 = em->pos;
    Em10SetHandModel(em, 1);
    if (em->motion.field_0xcc & 0x10) {
        Em10DmgAreaSet(em, 800.0f);
    }
}

static void Em10PlCatch_05(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    STA_ON(STATUS_FLAG_32);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 666), NULL, 5, 1, 0);
        pl->field_0x958->setTrans(false, 0);
        pl->atari_info.set(480.00003f, 400.0f, 10);
        pl->dmg_info.set(0, 10);
        pl->r_no[2]++;
    case 1:
        EmCatchMotionMove(pl, 0.3f, 0.2f);
        if (pPL->field_0x490->r_no[0] != 1 || pPL->field_0x490->r_no[1] != 0x37) {
            pl->field_0x958->setTrans(true, 0);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        pl->r_no[2] = pPL->field_0x490->r_no[2];
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 667), NULL, 5, 1, 0);
        pl->r_no[2]++;
    case 3:
        pl->dmg_info.time = 2;
        if (MotionMove(pl, NULL)) {
            pl->field_0x958->setTrans(true, 0);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

static void Em10_R1_38(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    CAMERA* cam;
    cParts* parts;
    float dist;
    Vec ang;

    wk->flag |= 0x800;
    Em10AtkWaitSet(em, 1);
    switch (em->r_no[2]) {
    case 0:
        wk->field_0x0 = em->sca;
        em->sca.x = 1.0f;
        em->sca.y = 1.0f;
        em->sca.z = 1.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 660), NULL, 5, 1, 0);
        PlSetDamageSe(0);
        switch (pG->field_0x7eea) {
        default:
            PlSetFace(1);
            EmCatchPLSet(em, 3.1415927f, 2, 178.63f, 0.0f, -190.03f, Em10PlCatch_06);
            break;
        case 2:
            PlSetFace(1);
            EmCatchPLSet(em, 3.1415927f, 2, 178.53f, 0.0f, -190.03f, Em10PlCatch_06);
            break;
        }
        STA_ON(STATUS_FLAG_30);
        em->dmg_info.set(0, 0);
        wk->timer = 15;
        if (wk->field_0x370) {
            wk->field_0x370 = 150;
        }
        SndCall(8, 0x85, &em->pos, em->id, 0, em);
        wk->field_0x100 = SndCall(8, 0x85, &em->pos, em->id, 0, em);
        em->r_no[3] = 0;
        PlGachaInit();
        STA_ON(STATUS_FLAG_32);
        wk->field_0xe8 = 80;
        em->r_no[2]++;
    case 1:
        Em10CatchCamera(em, em->r_no[3], 0.1f, 0);
        PlGachaMove();
        if (wk->field_0xe8) {
            wk->field_0xe8--;
            if (wk->field_0xe8 == 0) {
                if (wk->field_0x370) {
                    wk->field_0x370 = 0;
                }
                if (wk->wep) {
                    wk->wep->setLost();
                    wk->wep = NULL;
                    wk->wep_type = 0;
                }
                Em10ParasiteLost(em, 1, 1);
                if (wk->parasite_em) {
                    wk->parasite_em->setHide();
                    wk->parasite_em = NULL;
                }
                em->hp = 0;
                em->atari_info.flag &= ~0x300;
                em->atari_info.flag |= 8;
                EmSetDie(em);
                EmReserveDropItem(em);
                Em10MercPointSet(em);
                em->clearStatus(EM_STATUS_5);
                em->setStatus(EM_STATUS_8);
                SndStop(wk->field_0x100, 0);
                SndCall(8, 0x96, &em->pos, em->id, 0, em);
                cam = &pG->camera;
                parts = em->getPartsPtr(0);
                dist = SQ_DIST(&cam->pos, &parts->world);
                if (dist < 4000000.0f) {
                    ang.x = 0.0f;
                    ang.y = GetXZAngle(&parts->world, &cam->pos);
                    ang.z = 0.0f;
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, &ang, 0x10, 0x47, 0, 0, NULL, NULL);
                } else {
                    EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x30, 0, 0, em, NULL);
                }
                wk->timer = 3;
                MotionMove(em, NULL);
                em->r_no[2] = 2;
                break;
            }
        }
        EmCatchMotionMove(em, 0.3f, 0.2f);
        if (PlGachaGet() >= 16) {
            em->r_no[2] = 4;
            break;
        }
        break;
    case 2:
        em->r_no[2]++;
    case 3:
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
            if (wk->timer == 0) {
                wk->flag |= 0x400000;
                wk->field_0x3ec = 1;
                em->be_flag &= ~0x2;
            }
        }
        Em10CatchCamera(em, em->r_no[3], 0.1f, 0);
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 661), EmMotion(em, 662), 5, 1, 0);
        SndStop(wk->field_0x100, 0);
        SndCall(1, 0x3D, &pPL->pos, 0, 0, pPL);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x4A, 0, 0, em, NULL);
        EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x10, 0x4C, 0, 0, pPL, NULL);
        pPL->dmg_info.time = 2;
        em->r_no[2]++;
    case 5:
        em->dmg_info.time = 2;
        if (MotionMove(em, NULL)) {
            wk->flag &= ~0x800;
            em->sca = em->sca;
            em->atari_info.flag &= ~0x4;
            Em10AtkWaitSet(em, 1);
            wk->flag &= ~0x20;
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.field_0xcc & 1) {
            parts = pPL->getPartsPtr(4);
            SndCall(1, 0x3A, &parts->world, 0, 0, pPL);
            SndCall(1, 0x3B, &parts->world, 0, 0, pPL);
            wk->field_0x3e6 = wk->field_0x404;
            Em10DamageVoice(em, wk->field_0x3e6, wk->field_0x3fc);
        }
        if (em->motion.field_0xcc & 2) {
            Em10DownEffSet(em, 1);
        }
        break;
    }
    em->field_0x460 = em->pos;
    Em10SetHandModel(em, 1);
    if (em->motion.field_0xcc & 0x10) {
        Em10DmgAreaSet(em, 800.0f);
    }
}

static void Em10PlCatch_06(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 666), NULL, 5, 1, 0);
        pl->field_0x958->setTrans(false, 0);
        pl->atari_info.set(480.00003f, 400.0f, 10);
        pl->r_no[2]++;
    case 1:
        EmCatchMotionMove(pl, 0.3f, 0.2f);
        if (pPL->field_0x490->r_no[0] != 1 || pPL->field_0x490->r_no[1] != 0x38) {
            pl->field_0x958->setTrans(true, 0);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        pl->r_no[2] = pl->field_0x490->r_no[2];
        break;
    case 2:
        pG->pl_life = 0;
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x10, 0x4E, 0, 0, pl, NULL);
        pl->field_0x4d0 = 3;
        pl->r_no[2]++;
    case 3:
        EmCatchMotionMove(pl, 0.3f, 0.2f);
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
            if (pl->field_0x4d0 == 0) {
                pl->be_flag &= ~0x2;
                PlDeleteEff();
            }
        }
        break;
    case 4:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 667), NULL, 5, 1, 0);
        pl->r_no[2]++;
    case 5:
        if (MotionMove(pl, NULL)) {
            pl->field_0x958->setTrans(true, 0);
            EndPlDamage();
            break;
        }
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

static void Em10_R1_ck_39(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;

    if (em->hp <= 0) {
        return;
    }
    if ((em->motion.field_0xcc & 2) && Em10CatchPLCk(em)) {
        ang = Muku2(em->ang.y, pPL->ang.y, 3.1415927f);
        ang = ABSF(ang);
        if (ang < 1.5707964f && (Em10NearCk(em) || pSUB || wk->wep_type == 9)) {
            if (wk->wep_type == 9 && wk->field_0x370) {
                *(u32*)em->r_no = 0x3801;
            } else {
                *(u32*)em->r_no = 0x3701;
            }
        } else {
            *(u32*)em->r_no = 0x3401;
        }
        return;
    }
}

static void Em10_R1_39(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 142), EmMotion(em, 143), 10, 1, 0);
        em->r_no[3] = 0;
        Em10CallVoice(em, wk->field_0x401, 8);
        wk->timer = 15;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 0.19634955f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            wk->field_0x380 = Rnd() % 300 + 300;
            GameAddPoint(LVADD_11);
            Em10NextAct(em);
            break;
        }
        if ((em->motion.field_0xcc & 1) && CheckInWater(em, 0)) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 1, 0x33, 0, 0, em, NULL);
            SndCall(6, 0x16, &em->pos, 0, 0, em);
            break;
        }
        if ((em->motion.field_0xcc & 0x20) && CheckInWater(em, 0)) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 1, 0x34, 0, 0, em, NULL);
            SndCall(6, 0x11, &em->pos, 0, 0, em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_3A(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec v;
    float dist;
    float floor;
    u32 i;
    int end;

    wk->flag |= 0x800;
    wk->flag |= 0x4000;
    switch (em->r_no[2]) {
    case 0:
        wk->field_0x0 = em->sca;
        em->sca.x = 1.0f;
        em->sca.y = 1.0f;
        em->sca.z = 1.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 671), NULL, 5, 1, 0);
        EmCatchSubSet(em, pSUB, 0.0f, 2, -194.22f, 0.0f, 582.05f, Em10SubCarry);
        em->dmg_info.set(0, 0);
        em->field_0x4ac &= ~0x400;
        wk->field_0xe8 = 40;
        Em10RouteAngSet(em);
        Em10JumpPointCk(em);
        RouteCkToPos(em, &wk->field_0x30, &wk->field_0x70, 1, &wk->field_0x378);
        wk->field_0x2b8 = Muku(&em->pos, &wk->field_0x70, em->ang.y, 3.1415927f);
        wk->field_0x2bc = ABSF(wk->field_0x2b8);
        wk->field_0x2c0 = SQ_DIST_XZ(&em->pos, &wk->field_0x30);
        wk->field_0x3e4 = 1;
        em->setWeaponFall();
        if (wk->shield) {
            wk->shield->setFall(NULL, 20.0f);
            wk->shield = NULL;
        }
        if (em->field_0x4ca == 5) {
            em->field_0x4ca = 0;
        }
        wk->timer = 10;
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x4000000;
        if (wk->timer) {
            wk->timer--;
            end = EmCatchMotionMove(em, 0.3f, 0.2f);
        } else {
            end = MotionMove(em, NULL);
        }
        if (pG->field_0x7eed == 2 && em->motion.field_0xd4 > 28.7f && em->motion.field_0xd4 < 29.3f) {
            em->r_no[0] = 2;
            em->r_no[1] = 0xC;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (end) {
            em->r_no[2]++;
            break;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 672), NULL, 5, 5, 0);
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x4000000;
        Em10JumpPointCk(em);
        em->ang.y += Muku(&em->pos, &wk->field_0x70, em->ang.y, 0.09817477f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        if (pG->field_0x7eed == 2) {
            em->r_no[0] = 2;
            em->r_no[1] = 0xC;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (!STA_CK(STATUS_FLAG_2F)) {
            Em10NextAct(em);
            break;
        }
        switch (Em10GetWindowType(em)) {
        case 0:
        case 3:
        case 4:
        default:
            break;
        case 1:
            em->r_no[2] = 4;
            em->r_no[3] = 1;
            return;
        case 2:
            em->r_no[2] = 6;
            return;
        }
        Em10DoorCk(em, 0);
        Em10RackCk(em);
        switch (Em10GetFenceType(em)) {
        case 0:
        default:
            break;
        case 1:
            em->r_no[2] = 4;
            return;
        case 2:
            em->r_no[2] = 6;
            em->r_no[3] = 1;
            return;
        }
        if (Em10GetDropType(em)) {
            em->r_no[2] = 6;
            em->r_no[3] = 0;
            return;
        }
        dist = SQ_DIST(&em->pos, &wk->field_0x30);
        if (dist < 640000.0f) {
            em->r_no[2] = 14;
            break;
        }
        if (!STA_CK(STATUS_FLAG_2F)) {
            Em10NextAct(em);
            break;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 146), EmMotion(em, 147), 10, 1, 0);
        PSVECSubtract(&wk->field_0xa0, &em->pos, &wk->field_0xa0);
        wk->field_0xa0.y = 0.0f;
        em->r_no[2]++;
    case 5:
        em->setStatus(EM_STATUS_3);
        PSVECScale(&wk->field_0xa0, &v, 0.2f);
        PSVECAdd(&em->pos, &v, &em->pos);
        PSVECSubtract(&wk->field_0xa0, &v, &wk->field_0xa0);
        if (em->motion.field_0xcc & 4) {
            wk->flag |= 0x20000;
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 2;
            break;
        }
        break;
    case 6:
        MotionSetCore(em, &em->motion, EmMotion(em, 148), EmMotion(em, 149), 3, 1, 0);
        wk->field_0x100 = 0;
        em->r_no[2]++;
    case 7:
        em->dmg_info.time = 2;
        wk->flag |= 0x10080000;
        em->setStatus(EM_STATUS_3);
        MotionMove(em, NULL);
        if (wk->field_0x100 == 0) {
            Em10LandEffSet(em);
            if (CheckInWater(em, 0)) {
                wk->field_0x100 = 1;
                if (pG->room_no == 0x311) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 3, 0, 0, NULL, NULL);
                    SndCall(6, 0xA, &em->pos, 0, 0, em);
                } else {
                    EstSetEm10WaterFall(em);
                    SndCall(6, 0x16, &em->pos, 0, 0, em);
                }
            }
        }
        if (em->motion.field_0xcc & 0x40) {
            break;
        }
        v = em->pos;
        v.y = em->old_pos.y;
        floor = SatMgr.getFloor(&v, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y > floor) {
            break;
        }
        em->pos.y = floor;
        wk->field_0x90.y = 0.0f;
        em->r_no[2]++;
        MotionSetCore(em, &em->motion, EmMotion(em, 150), NULL, 3, 1, 0);
        MotionMove(em, NULL);
        break;
    case 8:
        SndCall(8, 0x77, &em->pos, em->id, 0, em);
        MotionSetCore(em, &em->motion, EmMotion(em, 150), NULL, 3, 1, 0);
        if (CheckInWater(em, 0)) {
            Em10LandEffSet(em);
            if (wk->field_0x100 == 0) {
                wk->field_0x100 = 1;
                if (pG->room_no == 0x311) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 3, 0, 0, NULL, NULL);
                    SndCall(6, 0xA, &em->pos, 0, 0, em);
                } else {
                    EstSetEm10WaterFall(em);
                    SndCall(6, 0x16, &em->pos, 0, 0, em);
                }
            }
        } else if (ChkWaterEffectEnable(em->pos)) {
            EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, 0x10, 0x31, 0, 0, NULL, NULL);
        } else {
            EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, 0x10, 0x17, 0, 0, NULL, NULL);
        }
        em->r_no[2]++;
    case 9:
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 2;
            break;
        }
        break;
    case 14:
        MotionSetCore(em, &em->motion, EmMotion(em, 151), NULL, 3, 5, 0);
        wk->field_0xec = 30;
        em->r_no[2]++;
    case 15:
        MotionMove(em, NULL);
        if (!STA_CK(STATUS_FLAG_2F)) {
            Em10NextAct(em);
            break;
        }
        if (wk->field_0xec) {
            wk->field_0xec--;
            if (wk->field_0xec == 0) {
                SceEventStart(false);
                pPL->dmg_info.set(0, 0x80);
                pPL->setNoSuspend(1);
                em->setNoSuspend(1);
                em->dmg_info.time = 0x80;
                pG->sub_life = 0;
                em->atari_info.off();
                if (pSUB) {
                    pSUB->atari_info.off();
                    pSUB->setNoSuspend(1);
                }
                em->r_no[2]++;
                break;
            }
        }
        break;
    case 16:
        MotionSetCore(em, &em->motion, EmMotion(em, 672), NULL, 5, 5, 0);
        EffectDeleteAll();
        {
            Vec pos = { 0.0f, 0.0f, 2000.0f };
            Vec ang = em->ang;
            PSMTXMultVec(em->field_0x10, &pos, &pos);
            EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 4, 0, 1, 0, NULL, NULL);
        }
        DPF_ON(DISP_FLAG_04);
        pPL->setNoSuspend(0);
        DBG_OFF(DEBUG_FLAG_72);
        STA_ON(STATUS_FLAG_39);
        {
            _GXColor color = { 0, 0, 0, 0 };
            bio4_GXSetCopyClear(color, 0xFFFFFF);
        }
        for (i = 0; i < EmMgr.getArrayNum(); i++) {
            cEm* e = EmMgr.fastAt(i);
            if (e && e != em && pSUB && e != pSUB && e->isAlive() == true) {
                e->setNoSuspend(0);
            }
        }
        for (i = 0; i < ObjMgr.getArrayNum(); i++) {
            cObj* obj = ObjMgr.fastAt(i);
            if (obj && obj->isAlive() == true) {
                obj->setNoSuspend(0);
            }
        }
        wk->field_0xec = 50;
        em->r_no[2]++;
    case 17:
        if (wk->field_0xec) {
            wk->field_0xec--;
        } else {
            em->field_0x188 -= 0.04f;
            if (em->field_0x188 < 0.0f) {
                em->field_0x188 = 0.0f;
            }
            if (pSUB) {
                pSUB->field_0x188 -= 0.04f;
                if (pSUB->field_0x188 < 0.0f) {
                    pSUB->field_0x188 = 0.0f;
                }
            }
        }
        MotionMove(em, NULL);
        Em10SubCarryCamera(em);
        break;
    }
    em->field_0x460 = em->pos;
    Em10SetHandModel(em, 0);
}

static void Em10SubCarry()
{
    cSubChar* sub = (cSubChar*)pSUB;
    Vec v;
    int end;
    u16 no;
    cParts* parts;

    sub->field_0x480 = sub->field_0x490->field_0x480;
    STA_ON(STATUS_FLAG_2F);
    STA_ON(STATUS_FLAG_42);
    if (pG->rank < 2) {
        sub->dmg_info.time = 30;
    }
    switch (sub->r_no[2]) {
    case 0:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 674), NULL, 5, 1, 0);
        sub->atari_info.onSca();
        sub->atari_info.offOba();
        if (Rnd() & 1) {
            no = 0;
        } else {
            no = 3;
        }
        SndCall(8, no, &sub->pos, sub->id, 0, sub);
        sub->field_0x67c = 10;
        sub->r_no[2]++;
    case 1:
        sub->atari_info.onSca();
        sub->atari_info.offOba();
        sub->setStatus(EM_STATUS_3);
        if (sub->field_0x67c) {
            sub->field_0x67c--;
            end = EmCatchMotionMove(sub, 0.3f, 0.2f);
        } else {
            end = MotionMove(sub, NULL);
        }
        if (pG->field_0x7eed == 2 && sub->motion.field_0xd4 > 28.7f && sub->motion.field_0xd4 < 29.3f) {
            sub->r_no[2] = 10;
            break;
        }
        if (sub->field_0x490->dmg_info.isDamage()) {
            EndSubDamage();
        }
        if (end) {
            sub->r_no[2]++;
            break;
        }
        break;
    case 2:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 675), NULL, 5, 4, 0);
        sub->field_0x67c = 40;
        sub->field_0x680 = 60;
        sub->field_0x684 = 0;
        sub->r_no[2]++;
    case 3:
        sub->atari_info.onSca();
        sub->atari_info.offOba();
        sub->setStatus(EM_STATUS_3);
        v.x = -176.17f;
        v.y = 0.0f;
        v.z = 40.95f;
        PSMTXMultVec(sub->field_0x490->field_0x10, &v, &sub->pos);
        sub->ang.y = sub->field_0x490->ang.y + 3.1415927f;
        sub->ang.y = LIMIT_ANGLE(sub->ang.y);
        MotionMove(sub, NULL);
        if (sub->field_0x490->r_no[0] == 2 || sub->field_0x490->r_no[0] == 3) {
            sub->r_no[2] = 10;
            break;
        }
        if (sub->field_0x680) {
            sub->field_0x680--;
        } else {
            sub->field_0x680 = Rnd() % 30 + 60;
            if (sub->field_0x684) {
                sub->field_0x684 = 0;
                SndCall(8, 1, &sub->pos, sub->id, 0, sub);
            } else {
                sub->field_0x684 = 1;
                SndCall(8, 2, &sub->pos, sub->id, 0, sub);
            }
        }
        sub->r_no[2] = sub->field_0x490->r_no[2];
        break;
    case 4:
        v.x = -176.17f;
        v.y = 0.0f;
        v.z = -79.17f;
        PSMTXMultVec(sub->field_0x490->field_0x10, &v, &sub->pos);
        sub->ang.y = sub->field_0x490->ang.y + 3.1415927f;
        sub->ang.y = LIMIT_ANGLE(sub->ang.y);
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 158), NULL, 5, 1, 0);
        sub->field_0x67c = 40;
        sub->field_0x680 = 60;
        sub->field_0x684 = 0;
        sub->r_no[2]++;
    case 5:
        sub->atari_info.off();
        sub->setStatus(EM_STATUS_3);
        MotionMove(sub, NULL);
        if (sub->field_0x490->r_no[0] == 2 || sub->field_0x490->r_no[0] == 3) {
            sub->r_no[2] = 10;
            break;
        }
        if (sub->field_0x680) {
            sub->field_0x680--;
        } else {
            sub->field_0x680 = Rnd() % 30 + 60;
            if (sub->field_0x684) {
                sub->field_0x684 = 0;
                SndCall(8, 1, &sub->pos, sub->id, 0, sub);
            } else {
                sub->field_0x684 = 1;
                SndCall(8, 2, &sub->pos, sub->id, 0, sub);
            }
        }
        sub->r_no[2] = sub->field_0x490->r_no[2];
        break;
    case 6:
        v.x = -184.08f;
        v.y = 0.0f;
        v.z = 40.78f;
        PSMTXMultVec(sub->field_0x490->field_0x10, &v, &sub->pos);
        sub->ang.y = sub->field_0x490->ang.y + 3.1415927f;
        sub->ang.y = LIMIT_ANGLE(sub->ang.y);
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 159), NULL, 5, 1, 0);
        sub->field_0x67c = 40;
        sub->field_0x680 = 60;
        sub->field_0x684 = 0;
        sub->r_no[2]++;
    case 7:
        sub->atari_info.off();
        sub->setStatus(EM_STATUS_3);
        sub->dmg_info.time = 2;
        MotionMove(sub, NULL);
        if (sub->field_0x490->r_no[0] == 2 || sub->field_0x490->r_no[0] == 3) {
            sub->r_no[2] = 10;
            break;
        }
        if (sub->field_0x680) {
            sub->field_0x680--;
        } else {
            sub->field_0x680 = Rnd() % 30 + 60;
            if (sub->field_0x684) {
                sub->field_0x684 = 0;
                SndCall(8, 1, &sub->pos, sub->id, 0, sub);
            } else {
                sub->field_0x684 = 1;
                SndCall(8, 2, &sub->pos, sub->id, 0, sub);
            }
        }
        sub->r_no[2] = sub->field_0x490->r_no[2];
        break;
    case 8:
        v.x = -147.03f;
        v.y = 0.0f;
        v.z = 219.32f;
        PSMTXMultVec(sub->field_0x490->field_0x10, &v, &sub->pos);
        sub->ang.y = sub->field_0x490->ang.y + 3.1415927f;
        sub->ang.y = LIMIT_ANGLE(sub->ang.y);
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 160), NULL, 5, 1, 0);
        sub->field_0x67c = 40;
        sub->field_0x680 = 60;
        sub->field_0x684 = 0;
        sub->r_no[2]++;
    case 9:
        sub->atari_info.off();
        sub->setStatus(EM_STATUS_3);
        MotionMove(sub, NULL);
        if (sub->field_0x490->r_no[0] == 2 || sub->field_0x490->r_no[0] == 3) {
            sub->r_no[2] = 10;
            break;
        }
        if (sub->field_0x680) {
            sub->field_0x680--;
        } else {
            sub->field_0x680 = Rnd() % 30 + 60;
            if (pG->sub_life > 0) {
                if (sub->field_0x684) {
                    sub->field_0x684 = 0;
                    SndCall(8, 1, &sub->pos, sub->id, 0, sub);
                } else {
                    sub->field_0x684 = 1;
                    SndCall(8, 2, &sub->pos, sub->id, 0, sub);
                }
            }
        }
        sub->r_no[2] = sub->field_0x490->r_no[2];
        break;
    case 10:
        sub->pos = sub->field_0x490->pos;
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 676), NULL, 5, 1, 0);
        MotionMove(sub, NULL);
        sub->partsWorldCalc();
        for (parts = sub->parts; parts; parts = parts->next_parts) {
            parts->field_0xb0 = parts->field_0xa0 = parts->world;
        }
        sub->atari_info.on();
        if (ChkWaterEffectEnable(sub->pos)) {
            EstSet(sub, 0xFFFFFFFF, NULL, NULL, 4, 0xC, 0, 0, sub, NULL);
        } else {
            EstSet(sub, 0xFFFFFFFF, NULL, NULL, 4, 0xB, 0, 0, sub, NULL);
        }
        sub->r_no[2]++;
        break;
    case 11:
        if (MotionCheckCrossFrame(&sub->motion, 19.0f)) {
            SndCall(5, 0xC, &sub->pos, sub->id, 0, sub);
            if (pG->field_0x7eed == 2) {
                SndCall(8, 0x43, &sub->pos, sub->id, 0, NULL);
            }
        }
        if (MotionMove(sub, NULL)) {
            sub->clearStatus(EM_STATUS_3);
            sub->r_no[2]++;
            break;
        }
        break;
    case 12:
        sub->field_0x480 = sub->field_0x484;
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 54), NULL, 0, 1, 0);
        sub->r_no[2]++;
    case 13:
        if (MotionMove(sub, NULL)) {
            EndSubDamage();
        }
        break;
    case 14:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 675), NULL, 3, 1, 0);
        sub->r_no[2]++;
    case 15:
        sub->atari_info.off();
        sub->setStatus(EM_STATUS_3);
        sub->dmg_info.time = 30;
        v.x = -116.87f;
        v.y = 0.0f;
        v.z = 40.67f;
        PSMTXMultVec(sub->field_0x490->field_0x10, &v, &sub->pos);
        sub->ang.y = sub->field_0x490->ang.y + 3.1415927f;
        sub->ang.y = LIMIT_ANGLE(sub->ang.y);
        MotionMove(sub, NULL);
        if (sub->field_0x490->r_no[0] == 2 || sub->field_0x490->r_no[0] == 3) {
            sub->r_no[2] = 10;
            break;
        }
        sub->r_no[2] = sub->field_0x490->r_no[2];
        break;
    case 16:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 675), NULL, 5, 4, 0);
        sub->r_no[2]++;
    case 17:
        sub->setStatus(EM_STATUS_3);
        v.x = -176.17f;
        v.y = 0.0f;
        v.z = 40.95f;
        PSMTXMultVec(sub->field_0x490->field_0x10, &v, &sub->pos);
        sub->ang.y = sub->field_0x490->ang.y + 3.1415927f;
        sub->ang.y = LIMIT_ANGLE(sub->ang.y);
        MotionMove(sub, NULL);
        if (sub->field_0x490->r_no[0] == 2 || sub->field_0x490->r_no[0] == 3) {
            sub->r_no[2] = 10;
            break;
        }
        if (sub->field_0x680) {
            sub->field_0x680--;
        } else {
            sub->field_0x680 = Rnd() % 30 + 60;
            if (sub->field_0x684) {
                sub->field_0x684 = 0;
                SndCall(8, 1, &sub->pos, sub->id, 0, sub);
            } else {
                sub->field_0x684 = 1;
                SndCall(8, 2, &sub->pos, sub->id, 0, sub);
            }
        }
        sub->r_no[2] = sub->field_0x490->r_no[2];
        break;
    }
    sub->field_0x460 = sub->pos;
    if (!sub->field_0x490->isAlive()) {
        sub->pos.y = SatMgr.getFloor(&sub->pos, NULL, 600.0f, 100000.0f, 0);
        EndSubDamage();
    }
    sub->field_0x480 = sub->field_0x484;
}

static void Em10SubCarryCamera(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    Vec pos;
    Vec target;

    pos.x = 250.0f;
    pos.y = 579.0f;
    pos.z = -2530.0f;
    target.x = 0.0f;
    target.y = 1075.0f;
    target.z = 0.0f;
    PSMTXMultVec(em->field_0x10, &pos, &pos);
    PSMTXMultVec(em->field_0x10, &target, &target);
    PosToPos(&cam->pos, &pos, &wk->camera.pos, 1.0f);
    PosToPos(&cam->target, &target, &wk->camera.target, 1.0f);
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    wk->camera.fovy = 55.0f;
    CameraSetOrientationUp(&wk->camera);
    CamCtrl.SetExtraCamera(&wk->camera);
}

static void Em10_R0_Damage(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em10_R1_Dm_tbl[em->r_no[1]](em);
}

static void Em10_R1_Dm_00(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    void* mot;
    void* mot2;
    s32 flag;
    float ang;
    u32 type;
    u32 no;
    YARARE_INFO* yarare;

    switch (em->r_no[2]) {
    case 0:
        yarare = em->dmg_info.yarare;
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        ang = Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang < PI / 2.0f) {
            type = 0;
            if (yarare->field_0x2e == 8) {
                type = 1;
            }
            if (yarare->field_0x2e == 9) {
                type = 2;
            }
            if (yarare->field_0x2e == 0xE) {
                type = 3;
            }
            if (yarare->field_0x2e == 0xF) {
                type = 4;
            }
            if (yarare->field_0x2e == 0x13) {
                type = 5;
            }
            if (yarare->field_0x2e == 0x17) {
                type = 6;
            }
            if (yarare->field_0x2e == 0x14) {
                type = 8;
            }
            if (yarare->field_0x2e == 0x18) {
                type = 9;
            }
        } else {
            type = 7;
            if (yarare->field_0x2e == 0x14) {
                type = 8;
            }
            if (yarare->field_0x2e == 0x18) {
                type = 9;
            }
            if (yarare->field_0x2e == 9) {
                type = 10;
            }
            if (yarare->field_0x2e == 0xF) {
                type = 11;
            }
        }
        if (wk->wep_type == 12) {
            type = 12;
        }
        wk->timer = 0;
        wk->field_0xe8 = 0;
        wk->field_0xec = 2;
        wk->field_0xf4 = 10;
        wk->field_0x100 = 0;
        if (em->field_0x11d == 6 || em->field_0x11d == 0x16) {
            if (type == 8) {
                type = 5;
            }
            if (type == 9) {
                type = 6;
            }
        }
        flag = 1;
        mot2 = NULL;
        wk->field_0x3e6 = wk->field_0x404;
        switch (type) {
        default:
        case 0:
            switch (Rnd() % 3) {
            default:
            case 0:
                mot = EmMotion(em, 38);
                mot2 = EmMotion(em, 39);
                break;
            case 1:
                mot = EmMotion(em, 40);
                mot2 = EmMotion(em, 41);
                break;
            case 2:
                mot = EmMotion(em, 40);
                mot2 = EmMotion(em, 41);
                break;
            }
            if (em->motion.flag & 0x40) {
                flag = 1;
            } else {
                flag = 0x41;
            }
            if (wk->wep_type == 1) {
                mot = EmMotion(em, 345);
                mot2 = EmMotion(em, 346);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
            }
            if (wk->wep_type == 6) {
                mot = EmMotion(em, 324);
                mot2 = EmMotion(em, 325);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
            }
            if (wk->wep_type == 4) {
                mot = EmMotion(em, 247);
                mot2 = EmMotion(em, 248);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
            }
            if (wk->shield) {
                mot = EmMotion(em, 374);
                mot2 = EmMotion(em, 375);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
            }
            break;
        case 1:
            no = Rnd() & 1;
            if ((wk->parasite_em || wk->parasite) && no == 1) {
                no = 0;
            }
            switch (no) {
            default:
            case 0:
                mot = EmMotion(em, 40);
                mot2 = EmMotion(em, 41);
                break;
            case 1:
                mot = EmMotion(em, 51);
                mot2 = EmMotion(em, 52);
                wk->timer = 10;
                wk->field_0xe8 = 60;
                wk->field_0x3e6 = wk->field_0x3fd;
                break;
            }
            em->setWeaponFall();
            flag = 1;
            if (wk->wep_type == 1) {
                mot = EmMotion(em, 345);
                mot2 = EmMotion(em, 346);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
                wk->field_0x3e6 = wk->field_0x404;
            }
            if (wk->wep_type == 6) {
                mot = EmMotion(em, 324);
                mot2 = EmMotion(em, 325);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
                wk->field_0x3e6 = wk->field_0x404;
            }
            if (wk->wep_type == 4) {
                mot = EmMotion(em, 247);
                mot2 = EmMotion(em, 248);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
                wk->field_0x3e6 = wk->field_0x404;
            }
            if (wk->shield) {
                mot = EmMotion(em, 374);
                mot2 = EmMotion(em, 375);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
                wk->field_0x3e6 = wk->field_0x404;
            }
            break;
        case 2:
            no = Rnd() & 1;
            if ((wk->parasite_em || wk->parasite) && no == 1) {
                no = 0;
            }
            switch (no) {
            default:
            case 0:
                mot = EmMotion(em, 50);
                break;
            case 1:
                mot = EmMotion(em, 51);
                mot2 = EmMotion(em, 52);
                wk->timer = 10;
                wk->field_0xe8 = 60;
                wk->field_0x3e6 = wk->field_0x3fd;
                break;
            }
            if (wk->wep && !(em->field_0x4ac & 0x1000000)) {
                mot = EmMotion(em, 85);
                mot2 = EmMotion(em, 86);
                wk->field_0x3e6 = wk->field_0x404;
                em->setWeaponFall();
            }
            flag = 1;
            if (wk->shield) {
                mot = EmMotion(em, 374);
                mot2 = EmMotion(em, 375);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
            }
            break;
        case 3:
            no = Rnd() & 1;
            if ((wk->parasite_em || wk->parasite) && no == 1) {
                no = 0;
            }
            switch (no) {
            default:
            case 0:
                mot = EmMotion(em, 42);
                mot2 = EmMotion(em, 43);
                flag = 1;
                break;
            case 1:
                mot = EmMotion(em, 51);
                mot2 = EmMotion(em, 52);
                flag = 0x41;
                wk->timer = 10;
                wk->field_0xe8 = 60;
                wk->field_0x3e6 = wk->field_0x3fd;
                break;
            }
            em->setWeaponFall();
            if (wk->wep_type == 1) {
                mot = EmMotion(em, 345);
                mot2 = EmMotion(em, 346);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
                wk->field_0x3e6 = wk->field_0x404;
            }
            if (wk->wep_type == 6) {
                mot = EmMotion(em, 324);
                mot2 = EmMotion(em, 325);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
                wk->field_0x3e6 = wk->field_0x404;
            }
            if (wk->wep_type == 4) {
                mot = EmMotion(em, 247);
                mot2 = EmMotion(em, 248);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
                wk->field_0x3e6 = wk->field_0x404;
            }
            if (wk->shield) {
                mot = EmMotion(em, 374);
                mot2 = EmMotion(em, 375);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
                wk->field_0x3e6 = wk->field_0x404;
            }
            break;
        case 4:
            no = Rnd() & 1;
            if ((wk->parasite_em || wk->parasite) && no == 1) {
                no = 0;
            }
            switch (no) {
            default:
            case 0:
                mot = EmMotion(em, 50);
                break;
            case 1:
                mot = EmMotion(em, 51);
                mot2 = EmMotion(em, 52);
                wk->timer = 10;
                wk->field_0xe8 = 60;
                wk->field_0x3e6 = wk->field_0x3fd;
                break;
            }
            if (wk->wep && (em->field_0x4ac & 0x1000000)) {
                mot = EmMotion(em, 85);
                mot2 = EmMotion(em, 86);
                wk->field_0x3e6 = wk->field_0x404;
                em->setWeaponFall();
            }
            flag = 0x41;
            if (wk->shield) {
                mot = EmMotion(em, 374);
                mot2 = EmMotion(em, 375);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
            }
            break;
        case 5:
            no = Rnd() % 3;
            if ((wk->parasite_em || wk->parasite) && no == 1) {
                no = 0;
            }
            switch (no) {
            default:
            case 0:
                mot = EmMotion(em, 53);
                mot2 = EmMotion(em, 54);
                break;
            case 1:
                mot = EmMotion(em, 55);
                mot2 = EmMotion(em, 56);
                wk->field_0x3e6 = wk->field_0x3ff;
                break;
            case 2:
                mot = EmMotion(em, 81);
                mot2 = EmMotion(em, 82);
                wk->flag |= 0x20;
                wk->timer = 999;
                break;
            }
            wk->field_0xf4 = 0;
            flag = 1;
            if (wk->shield) {
                mot = EmMotion(em, 372);
                mot2 = EmMotion(em, 373);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
                wk->timer = 0;
            }
            break;
        case 6:
            no = Rnd() % 3;
            if ((wk->parasite_em || wk->parasite) && no == 1) {
                no = 0;
            }
            switch (no) {
            default:
            case 0:
                mot = EmMotion(em, 53);
                mot2 = EmMotion(em, 54);
                break;
            case 1:
                mot = EmMotion(em, 55);
                mot2 = EmMotion(em, 56);
                wk->field_0x3e6 = wk->field_0x3ff;
                break;
            case 2:
                mot = EmMotion(em, 81);
                mot2 = EmMotion(em, 82);
                wk->flag |= 0x20;
                wk->timer = 999;
                break;
            }
            wk->field_0xf4 = 0;
            flag = 0x41;
            if (wk->shield) {
                mot = EmMotion(em, 372);
                mot2 = EmMotion(em, 373);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
                wk->timer = 0;
            }
            break;
        case 7:
            mot = EmMotion(em, 69);
            mot2 = EmMotion(em, 70);
            if (em->motion.flag & 0x40) {
                flag = 1;
            } else {
                flag = 0x41;
            }
            if (wk->wep_type == 1) {
                mot = EmMotion(em, 347);
                mot2 = EmMotion(em, 348);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
            }
            if (wk->wep_type == 6) {
                mot = EmMotion(em, 326);
                mot2 = EmMotion(em, 327);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
            }
            if (wk->wep_type == 4) {
                mot = EmMotion(em, 249);
                mot2 = EmMotion(em, 250);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
            }
            if (wk->shield) {
                mot = EmMotion(em, 370);
                mot2 = EmMotion(em, 371);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
            }
            wk->field_0xf4 = 0;
            wk->timer = 10;
            break;
        case 8:
            switch (Rnd() % 3) {
            default:
            case 0:
            case 1:
                mot = EmMotion(em, 57);
                mot2 = EmMotion(em, 58);
                wk->timer = 10;
                wk->field_0xf4 = 0;
                wk->field_0x100 = 1;
                break;
            case 2:
                mot = EmMotion(em, 81);
                mot2 = EmMotion(em, 82);
                wk->flag |= 0x20;
                wk->timer = 999;
                break;
            }
            flag = 1;
            if (wk->shield) {
                mot = EmMotion(em, 372);
                mot2 = EmMotion(em, 373);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
                wk->timer = 0;
                wk->field_0x100 = 2;
            }
            wk->field_0xf4 = 0;
            break;
        case 9:
            switch (Rnd() % 3) {
            default:
            case 0:
            case 1:
                mot = EmMotion(em, 57);
                mot2 = EmMotion(em, 58);
                wk->timer = 10;
                wk->field_0xf4 = 0;
                wk->field_0x100 = 1;
                break;
            case 2:
                mot = EmMotion(em, 81);
                mot2 = EmMotion(em, 82);
                wk->flag |= 0x20;
                wk->timer = 999;
                break;
            }
            flag = 0x41;
            if (wk->shield) {
                mot = EmMotion(em, 372);
                mot2 = EmMotion(em, 373);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
                wk->timer = 0;
                wk->field_0x100 = 2;
            }
            wk->field_0xf4 = 0;
            break;
        case 10:
            mot = EmMotion(em, 71);
            mot2 = EmMotion(em, 72);
            if (wk->wep && !(em->field_0x4ac & 0x1000000)) {
                mot = EmMotion(em, 85);
                mot2 = EmMotion(em, 86);
                em->setWeaponFall();
            }
            wk->field_0xf4 = 0;
            flag = 1;
            if (wk->shield) {
                mot = EmMotion(em, 374);
                mot2 = EmMotion(em, 375);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
            }
            break;
        case 11:
            mot = EmMotion(em, 71);
            mot2 = EmMotion(em, 72);
            if (wk->wep && (em->field_0x4ac & 0x1000000)) {
                mot = EmMotion(em, 85);
                mot2 = EmMotion(em, 86);
                em->setWeaponFall();
            }
            wk->field_0xf4 = 0;
            flag = 0x41;
            if (wk->shield) {
                mot = EmMotion(em, 374);
                mot2 = EmMotion(em, 375);
                if (em->field_0x4ac & 0x1000000) {
                    flag = 0x41;
                } else {
                    flag = 1;
                }
            }
            break;
        case 12:
            mot = EmMotion(em, 81);
            mot2 = EmMotion(em, 82);
            wk->flag |= 0x20;
            wk->timer = 999;
            wk->field_0xf4 = 0;
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, mot, mot2, 6, flag, 0);
        wk->field_0xf0 = 10;
        Em10DownEffSet(em, 0);
        SndStop(wk->field_0x324, 0);
        if (wk->parasite && wk->parasite->ckAtkEnable()) {
            wk->parasite->setDamage();
        }
        if (wk->parasite_em) {
            if (wk->parasite_em->ckAtkEnable()) {
                wk->parasite_em->setDamage();
            }
        }
        if (wk->shield) {
            wk->timer = 0;
        }
        em->r_no[2]++;
    case 1:
        if (wk->field_0xec) {
            wk->field_0xec--;
            if (wk->field_0xec == 0) {
                Em10DamageVoice(em, wk->field_0x3e6, wk->field_0x3fc);
            }
        }
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->flag &= ~0x8;
        }
        if (wk->field_0xe8) {
            wk->field_0xe8--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, PI / 32.0f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.field_0xcc & 2) {
            wk->flag |= 0x40000000;
        }
        if (em->motion.field_0xcc & 1) {
            if (ChkWaterEffectEnable(em->pos)) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x32, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1A, 0, 0, em, NULL);
            }
        }
        if (MotionMove(em, NULL) || (em->motion.field_0xcc & 4)) {
            if (em->motion.field_0xcc & 0x80) {
                wk->flag |= 0x10;
                wk->flag |= 0x1000000;
                em->setStatus(EM_STATUS_3);
                em->r_no[0] = 1;
                em->r_no[1] = 0x1E;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            } else {
                Em10NextAct(em);
                break;
            }
        }
        if (!(em->motion.field_0xcc & 0x80) && wk->field_0xf4) {
            wk->field_0xf4--;
            if (wk->field_0xf4 == 0 && Em10AimAngSet(em)) {
                break;
            }
        }
        break;
    }
    Em10SetHandModel(em, 0);
    switch (wk->field_0x100) {
    default:
    case 0:
        break;
    case 1:
        switch (pG->field_0x7eea) {
        default:
            if (wk->field_0x3fb == 0) {
                Em10ActBtnCk(em);
            } else {
                Em10ActBtnCk2(em);
            }
            break;
        case 4:
            Em10ActBtnCk2(em);
            break;
        case 2:
            Em10ActBtnCk(em);
            break;
        case 5:
            Em10ActBtnCk(em);
            break;
        case 3:
            Em10ActBtnCk(em);
            break;
        }
        break;
    case 2:
        switch (pG->field_0x7eea) {
        default:
            Em10ActBtnCk(em);
            break;
        case 4:
            Em10ActBtnCk(em);
            break;
        case 2:
            Em10ActBtnCk(em);
            break;
        case 5:
            Em10ActBtnCk(em);
            break;
        case 3:
            wk->flag |= 0x40000000;
            Em10ActBtnCk(em);
            wk->flag &= ~0x40000000;
            break;
        }
        break;
    }
}

static void Em10_R1_Dm_01(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;
    s32 flag;
    Mtx mat;
    Vec v;
    float throw_ang;

    switch (em->r_no[2]) {
    case 0:
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        Em10SetBodyModel(em, 0);
        Em10DispSubModel(em, 0);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        if (em->field_0x4ac & 0x1000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        ang = Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang < PI / 2.0f) {
            switch (Rnd() % 3) {
            default:
            case 0:
                MotionSetCore(em, &em->motion, EmMotion(em, 44), EmMotion(em, 45), 6, flag, 0);
                break;
            case 1:
                MotionSetCore(em, &em->motion, EmMotion(em, 46), EmMotion(em, 47), 6, flag, 0);
                break;
            case 2:
                MotionSetCore(em, &em->motion, EmMotion(em, 48), EmMotion(em, 49), 6, flag, 0);
                break;
            }
        } else {
            switch (Rnd() & 1) {
            default:
            case 0:
                MotionSetCore(em, &em->motion, EmMotion(em, 44), EmMotion(em, 45), 6, flag, 0);
                break;
            case 1:
                MotionSetCore(em, &em->motion, EmMotion(em, 46), EmMotion(em, 47), 6, flag, 0);
                break;
            }
        }
        wk->timer = 15;
        wk->field_0xec = 2;
        if (wk->field_0x24c) {
            if (Rnd() % 10 >= 5 || em->field_0x11d == 2) {
                switch (wk->field_0x3e9) {
                case 0:
                    break;
                default:
                    throw_ang = GetXZAngle(&pPL->pos, &em->pos);
                    PSMTXRotRad(mat, 'y', throw_ang);
                    v.x = 0.0f;
                    v.y = 40.0f;
                    v.z = -50.0f;
                    PSMTXMultVecSR(em->field_0x10, &v, &v);
                    wk->field_0x24c->setFall(&v, 2);
                    wk->field_0x24c = NULL;
                    wk->field_0x3e9 = 0;
                    break;
                case 3:
                case 4:
                    ObjMgr.destroy(wk->field_0x24c);
                    wk->field_0x24c = NULL;
                    wk->field_0x3e9 = 0;
                    break;
                }
            }
        }
        if (wk->field_0x250) {
            throw_ang = GetXZAngle(&pPL->pos, &em->pos);
            PSMTXRotRad(mat, 'y', throw_ang);
            v.x = 0.0f;
            v.y = 40.0f;
            v.z = -50.0f;
            PSMTXMultVecSR(em->field_0x10, &v, &v);
            wk->field_0x250->setFall(&v, 3);
            wk->field_0x250 = NULL;
        }
        Em10DownEffSet(em, 0);
        SndStop(wk->field_0x324, 0);
        if (wk->parasite && wk->parasite->ckAtkEnable()) {
            wk->parasite->setDamage();
        }
        if (wk->parasite_em) {
            if (wk->parasite_em->ckAtkEnable()) {
                wk->parasite_em->setDamage();
            }
        }
        em->r_no[2]++;
    case 1:
        if (wk->field_0xec) {
            wk->field_0xec--;
            if (wk->field_0xec == 0) {
                Em10DamageVoice(em, wk->field_0x3fe, wk->field_0x3fc);
            }
        }
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->flag &= ~0x8;
        }
        if (MotionMove(em, NULL)) {
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
    Em10ActBtnCk(em);
}

static void Em10_R1_Dm_0D(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    s32 flag;

    switch (em->r_no[2]) {
    case 0:
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        if (em->field_0x4ac & 0x1000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 686), EmMotion(em, 687), 6, flag, Rnd() % 5);
        wk->timer = 15;
        wk->field_0xec = 2;
        Em10DownEffSet(em, 0);
        SndStop(wk->field_0x324, 0);
        if (wk->parasite && wk->parasite->ckAtkEnable()) {
            wk->parasite->setDamage();
        }
        if (wk->parasite_em) {
            if (wk->parasite_em->ckAtkEnable()) {
                wk->parasite_em->setDamage();
            }
        }
        em->r_no[2]++;
    case 1:
        if (wk->field_0xec) {
            wk->field_0xec--;
            if (wk->field_0xec == 0) {
                Em10DamageVoice(em, wk->field_0x3fe, wk->field_0x3fc);
            }
        }
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->flag &= ~0x8;
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            break;
        }
        break;
    case 2:
        if (em->field_0x4ac & 0x1000000) {
            flag = 0x45;
        } else {
            flag = 5;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 688), EmMotion(em, 689), 6, flag, 0);
        wk->timer = Rnd() % 5 + 5;
        em->r_no[2]++;
    case 3:
        wk->flag &= ~0x8;
        if (MotionMove(em, NULL)) {
            if (wk->timer) {
                wk->timer--;
            } else {
                em->r_no[2]++;
                break;
            }
        }
        break;
    case 4:
        if (em->field_0x4ac & 0x1000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 690), EmMotion(em, 691), 6, flag, 0);
        em->r_no[2]++;
    case 5:
        wk->flag &= ~0x8;
        if (MotionMove(em, NULL)) {
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
    Em10ActBtnCk(em);
}

static void Em10_R1_Dm_0E(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    YARARE_INFO* yarare;
    float ang;

    wk->field_0x3ca = Rnd() % 150 + 150;
    wk->flag &= ~0x8;
    Em10BattleCk(em);
    wk->flag |= 0x100;
    wk->field_0x3ae = 450;
    switch (em->r_no[2]) {
    case 0:
        yarare = em->dmg_info.yarare;
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        ang = Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang < PI / 2.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 271), EmMotion(em, 272), 3, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 273), EmMotion(em, 274), 3, 1, 0);
        }
        Em10DamageVoice(em, wk->field_0x3fd, wk->field_0x3fc);
        wk->field_0xb0 = pG->sound_pos;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em10NextAct(em);
            break;
        }
        if (em->motion.field_0xcc & 1) {
            Em10CallVoice(em, wk->field_0x407, 8);
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_Dm_0F(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float add;

    wk->field_0x3ca = Rnd() % 150 + 150;
    Em10BattleCk(em);
    wk->flag |= 0x100;
    wk->field_0x3ae = 450;
    switch (em->r_no[2]) {
    case 0:
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 275), EmMotion(em, 276), 3, 1, 0);
        if (wk->parasite) {
            if (wk->parasite->ckAtkEnable()) {
                wk->parasite->setDamage();
            }
            EstSet(wk->parasite, 0xFFFFFFFF, NULL, NULL, 0x10, 0x77, 0, 0, wk->parasite, NULL);
        }
        Em10SetVoice(em, wk->field_0x3fd);
        wk->field_0xb0 = pG->sound_pos;
        wk->field_0xf8 = em->ang.y + PI;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 8) {
            add = Muku(&em->pos, &wk->field_0x70, wk->field_0xf8, PI / 32.0f);
            wk->field_0xf8 += add;
            wk->field_0xf8 = LIMIT_ANGLE(wk->field_0xf8);
            em->ang.y += add;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_Dm_11(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    YARARE_INFO* yarare;
    float ang;

    wk->field_0x3ca = Rnd() % 150 + 150;
    Em10BattleCk(em);
    wk->flag |= 0x100;
    wk->field_0x3ae = 450;
    switch (em->r_no[2]) {
    case 0:
        yarare = em->dmg_info.yarare;
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        ang = Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang < PI / 2.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 404), EmMotion(em, 405), 3, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 406), EmMotion(em, 407), 3, 1, 0);
        }
        Em10DamageVoice(em, wk->field_0x3fd, wk->field_0x3fc);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_Dm_10(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec v;

    switch (em->r_no[2]) {
    case 0:
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        em->r_no[3] = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 212), EmMotion(em, 213), 0, 1, 0);
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, PI);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        pPL->ang.y = em->ang.y + PI;
        pPL->ang.y = LIMIT_ANGLE(pPL->ang.y);
        v.x = -2.01f;
        v.y = 0.0f;
        v.z = 628.03f;
        RotMatrix(em->field_0x10, em->ang);
        TransMatrix(em->field_0x10, em->pos);
        PSMTXMultVec(em->field_0x10, &v, &pPL->pos);
        Em10DamageVoice(em, wk->field_0x404, wk->field_0x3fc);
        em->setWeaponFall();
        if (wk->shield) {
            wk->shield->setFall(NULL, 20.0f);
            wk->shield = NULL;
        }
        Em10DownEffSet(em, 1);
        SndStop(wk->field_0x324, 0);
        wk->field_0x100 = 0;
        wk->field_0x3f2 = 0;
        wk->field_0xec = 0;
        if (Rnd() % 100 < 40) {
            LifeDownSet(em, 9999, 0);
        } else {
            LifeDownSet(em, 300, 0);
        }
        if (em->hp > 0) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x84, 0, 0, em, NULL);
        }
        wk->flag |= 0x20;
        if (wk->parasite && wk->parasite->ckAtkEnable()) {
            wk->parasite->setDamage();
        }
        if (wk->parasite_em) {
            if (wk->parasite_em->ckAtkEnable()) {
                wk->parasite_em->setDamage();
            }
        }
        em->r_no[2]++;
    case 1:
        if (wk->field_0x3f2 == 0) {
            em->atari_info.flag |= 4;
            wk->field_0x3f1 = 2;
        }
        em->dmg_info.set(0, 2);
        if (em->motion.field_0xcc & 0x80) {
            wk->flag |= 0x10;
            wk->flag |= 0x1000000;
            em->setStatus(EM_STATUS_3);
        }
        if (em->motion.field_0xcc & 1) {
            Em10LandEffSet(em);
            if (ChkWaterEffectEnable(em->pos)) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x32, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1A, 0, 0, em, NULL);
            }
            if (em->hp <= 0) {
                em->hp = 0;
                Em10HeadBreak(em, 3, 1);
                SndCall(1, 0x12, &em->pos, 0, 0, em);
            } else {
                EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, 0x10, 0x83, 0, 0, NULL, NULL);
                SndCall(8, 0xB0, &em->pos, em->id, 0, em);
            }
        }
        if (em->motion.field_0xcc & 2) {
            Em10DownEffSet(em, 1);
        }
        if (wk->field_0x100 == 0 && CheckInWater(em, 0)) {
            wk->field_0x100 = 1;
            if (pG->room_no == 0x311) {
                EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 3, 0, 0, NULL, NULL);
                SndCall(6, 0xA, &em->pos, 0, 0, em);
            } else {
                EstSetEm10WaterFall(em);
                SndCall(6, 0x16, &em->pos, 0, 0, em);
            }
        }
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
    Em10DmgAreaSet(em, 1200.0f);
}

static void Em10_R1_Dm_14(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec v;

    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        em->r_no[3] = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 695), EmMotion(em, 696), 0, 1, 0);
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, PI);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        pPL->ang.y = em->ang.y + PI;
        pPL->ang.y = LIMIT_ANGLE(pPL->ang.y);
        v.x = -28.49f;
        v.y = 0.0f;
        v.z = 1382.54f;
        RotMatrix(em->field_0x10, em->ang);
        TransMatrix(em->field_0x10, em->pos);
        PSMTXMultVec(em->field_0x10, &v, &pPL->pos);
        em->setWeaponFall();
        if (wk->shield) {
            wk->shield->setFall(NULL, 20.0f);
            wk->shield = NULL;
        }
        Em10DownEffSet(em, 1);
        SndStop(wk->field_0x324, 0);
        wk->field_0x100 = 0;
        wk->field_0x3f2 = 0;
        wk->field_0xec = 0;
        if (Rnd() % 100 < 40) {
            LifeDownSet(em, 9999, 0);
        } else {
            LifeDownSet(em, 1000, 0);
        }
        wk->flag |= 0x20;
        if (wk->parasite && wk->parasite->ckAtkEnable()) {
            wk->parasite->setDamage();
        }
        if (wk->parasite_em) {
            if (wk->parasite_em->ckAtkEnable()) {
                wk->parasite_em->setDamage();
            }
        }
        em->r_no[2]++;
    case 1:
        em->dmg_info.set(0, 2);
        if (em->motion.field_0xcc & 0x80) {
            wk->flag |= 0x10;
            wk->flag |= 0x1000000;
            em->setStatus(EM_STATUS_3);
        }
        if (em->motion.field_0xcc & 1) {
            Em10LandEffSet(em);
            if (em->hp <= 0) {
                em->hp = 0;
                Em10HeadBreak(em, 0, 1);
            }
            SndCall(1, 0x3A, &pPL->pos, 0, 0, pPL);
            SndCall(1, 0x3B, &pPL->pos, 0, 0, pPL);
            wk->field_0x3e6 = wk->field_0x404;
            Em10DamageVoice(em, wk->field_0x3e6, wk->field_0x3fc);
        }
        if (em->motion.field_0xcc & 2) {
            Em10DownEffSet(em, 1);
        }
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
    Em10DmgAreaSet(em, 800.0f);
}

static void Em10_R1_Dm_15(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int end;
    cParts* parts;

    switch (em->r_no[2]) {
    case 0:
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 698), EmMotion(em, 699), 0, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x90, 0, 0, em, NULL);
        EmCatchPLSet(em, 0.0f, 2, -75.21f, 0.0f, 1076.1f, Em10PlAct_02);
        Em10DownEffSet(em, 1);
        SndStop(wk->field_0x324, 0);
        em->hp = 0;
        wk->flag &= ~0x20;
        wk->timer = 30;
        em->r_no[2]++;
    case 1:
        em->dmg_info.set(0, 2);
        if (em->motion.field_0xcc & 0x80) {
            wk->flag |= 0x10;
            wk->flag |= 0x1000000;
            em->setStatus(EM_STATUS_3);
        } else {
            em->pos.y = pPL->pos.y;
            wk->flag |= 0x80000;
        }
        if (em->motion.field_0xcc & 2) {
            Em10DownEffSet(em, 1);
        }
        if (wk->timer) {
            wk->timer--;
            end = EmCatchMotionMove(em, 1.0f, 1.0f);
        } else {
            end = MotionMove(em, NULL);
        }
        if (end) {
            em->pos.y = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            break;
        }
        if (em->motion.field_0xcc & 1) {
            parts = em->getPartsPtr(4);
            SndCall(1, 0x4C, &parts->world, 0, 0, em);
            Em10DamageVoice(em, wk->field_0x404, wk->field_0x3fc);
            em->setWeaponFall();
            if (wk->shield) {
                wk->shield->setFall(NULL, 20.0f);
                wk->shield = NULL;
            }
            Em10MercPointSet(em);
        }
        break;
    }
    em->field_0x460 = em->pos;
    Em10SetHandModel(em, 0);
    Em10DmgAreaSet(em, 1500.0f);
}

static void Em10_R1_Dm_12(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec v;
    float floor;

    switch (em->r_no[2]) {
    case 0:
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 693), NULL, 3, 1, 2);
        em->ang.y = pPL->ang.y + PI;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em10DamageVoice(em, wk->field_0x404, wk->field_0x3fc);
        em->setWeaponFall();
        if (wk->shield) {
            wk->shield->setFall(NULL, 20.0f);
            wk->shield = NULL;
        }
        Em10DownEffSet(em, 1);
        wk->flag |= 0x20;
        SndStop(wk->field_0x324, 0);
        if (wk->parasite && wk->parasite->ckAtkEnable()) {
            wk->parasite->setDamage();
        }
        if (wk->parasite_em) {
            if (wk->parasite_em->ckAtkEnable()) {
                wk->parasite_em->setDamage();
            }
        }
        wk->timer = 12;
        wk->field_0x100 = 0;
        wk->field_0x3f2 = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->hp = 0;
            em->r_no[2]++;
            break;
        }
        em->atari_info.flag |= 4;
        wk->field_0x3f1 = 2;
        wk->field_0xec++;
        em->dmg_info.set(0, 2);
        wk->flag |= 0x80000;
        em->setStatus(EM_STATUS_3);
        if (wk->field_0x100 == 0) {
            Em10LandEffSet(em);
            if (CheckInWater(em, 0)) {
                wk->field_0x100 = 1;
                if (pG->room_no == 0x311) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 3, 0, 0, NULL, NULL);
                    SndCall(6, 0xA, &em->pos, 0, 0, em);
                } else {
                    EstSetEm10WaterFall(em);
                    SndCall(6, 0x16, &em->pos, 0, 0, em);
                }
            }
        }
        {
            Vec from = em->old_pos;
            Vec to = em->pos;
            from.y += 400.0f;
            to.y = from.y;
            SatMgr.adjust(NULL, &from, &to, 400.0f, 0x2081, 0x1C2810);
            em->pos.x = to.x;
            em->pos.z = to.z;
        }
        if (wk->timer) {
            wk->timer--;
            v = em->pos;
            v.y = em->old_pos.y;
            floor = SatMgr.getFloor(&v, NULL, 600.0f, 100000.0f, 0);
            if (em->pos.y < floor + 50.0f) {
                em->pos.y = floor;
            }
        } else {
            v = em->pos;
            v.y = em->old_pos.y;
            floor = SatMgr.getFloor(&v, NULL, 600.0f, 100000.0f, 0);
            v.x += 10.0f;
            if (em->pos.y < floor) {
                em->pos.y = floor;
                wk->field_0x90.y = 0.0f;
                em->r_no[2]++;
                MotionMove(em, NULL);
                if (wk->field_0xec > 30) {
                    em->hp = 0;
                } else {
                    SndCall(8, 0x77, &em->pos, em->id, 0, em);
                    if (ChkWaterEffectEnable(em->pos)) {
                        EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, 0x10, 0x31, 0, 0, NULL, NULL);
                    } else {
                        EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, 0x10, 0x17, 0, 0, NULL, NULL);
                    }
                }
                wk->flag &= ~0x80000;
                break;
            }
        }
        DmgMgr.set((DMG_TYPE)3, 2, &em->pos, 1500.0f, 800.0f);
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 694), NULL, 3, 1, 0);
        {
            int damage = wk->field_0xec * 50;
            if (em->field_0x11d == 6) {
                damage = 0;
            }
            LifeDownSet2(em, damage, 0, 0);
        }
        if (em->pos.y < -99000.0f) {
            em->hp = 0;
        }
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x10;
        wk->flag |= 0x1000000;
        em->setStatus(EM_STATUS_3);
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
    Em10DmgAreaSet(em, 800.0f);
}

static void Em10_R1_Dm_13(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    YARARE_INFO* yarare;

    switch (em->r_no[2]) {
    case 0:
        yarare = em->dmg_info.yarare;
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 695), EmMotion(em, 696), 3, 1, 0);
        wk->flag &= ~0x20;
        if (em->hp <= 0) {
            Em10HeadBreak(em, 1, 0);
            em->setWeaponFall();
            if (wk->shield) {
                wk->shield->setFall(NULL, 20.0f);
                wk->shield = NULL;
            }
        }
        if (!(wk->flag & 0x80)) {
            Em10CallVoice(em, wk->field_0x406, 8);
        }
        if (wk->parasite && wk->parasite->ckAtkEnable()) {
            wk->parasite->setDamage();
        }
        if (wk->parasite_em) {
            if (wk->parasite_em->ckAtkEnable()) {
                wk->parasite_em->setDamage();
            }
        }
        Em10DownEffSet(em, 0);
        SndStop(wk->field_0x324, 0);
        GameAddPoint(LVADD_9);
        wk->field_0xf0 = 10;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 0x80) {
            wk->flag |= 0x10;
            wk->flag |= 0x1000000;
            em->setStatus(EM_STATUS_3);
        }
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_Dm_02(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    s32 flag;
    YARARE_INFO* yarare;

    switch (em->r_no[2]) {
    case 0:
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        yarare = em->dmg_info.yarare;
        if (Rnd() & 1) {
            flag = 1;
        } else {
            flag = 0x41;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 87), EmMotion(em, 88), 6, flag, 0);
        Em10DamageVoice(em, wk->field_0x404, wk->field_0x3fc);
        Em10DownEffSet(em, 0);
        SndStop(wk->field_0x324, 0);
        if (wk->parasite && wk->parasite->ckAtkEnable()) {
            wk->parasite->setDamage();
        }
        if (wk->parasite_em) {
            if (wk->parasite_em->ckAtkEnable()) {
                wk->parasite_em->setDamage();
            }
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_Dm_03(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    s32 flag;
    YARARE_INFO* yarare;

    switch (em->r_no[2]) {
    case 0:
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        yarare = em->dmg_info.yarare;
        flag = 1;
        if (yarare->field_0x2e == 0x13) {
            flag = 0x41;
        }
        if (yarare->field_0x2e == 0x14) {
            flag = 0x41;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 89), EmMotion(em, 90), 3, flag, 0);
        wk->flag &= ~0x20;
        Em10DamageVoice(em, wk->field_0x404, wk->field_0x3fc);
        Em10DownEffSet(em, 0);
        SndStop(wk->field_0x324, 0);
        if (wk->parasite && wk->parasite->ckAtkEnable()) {
            wk->parasite->setDamage();
        }
        if (wk->parasite_em) {
            if (wk->parasite_em->ckAtkEnable()) {
                wk->parasite_em->setDamage();
            }
        }
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 0x80) {
            wk->flag |= 0x10;
            wk->flag |= 0x1000000;
            em->setStatus(EM_STATUS_3);
        }
        if (em->motion.field_0xcc & 1) {
            if (ChkWaterEffectEnable(em->pos)) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x32, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1A, 0, 0, em, NULL);
            }
        }
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_Dm_04(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec pos;
    float ang;
    float floor;
    s32 flag;
    Vec speed;
    Vec rot;

    switch (em->r_no[2]) {
    case 0:
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        Em10SetBodyModel(em, 0);
        Em10DispSubModel(em, 0);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        wk->timer = 0;
        if (em->r_no[3] != 0) {
            wk->timer = 1;
        }
        em->r_no[3] = Rnd() & 1;
        if (em->r_no[3] != 0) {
            flag = 1;
        } else {
            flag = 0x41;
        }
        ang = Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
        ang = ABSF(ang);
        wk->field_0xf8 = 1.0f;
        if (!(Rnd() % 10 < 7 && em->hp <= 0)) {
            if (ang < (PI / 2.0f)) {
                if ((Rnd() & 1) || (wk->flag & 0x80)) {
                    MotionSetCore(em, &em->motion, EmMotion(em, 67), EmMotion(em, 68), 3, flag, 0);
                    em->ang.y += Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
                    wk->flag &= ~0x20;
                    wk->field_0x90.x = 0.0f;
                    wk->field_0x90.y = -100.0f;
                    wk->field_0x90.z = -100.0f;
                } else {
                    MotionSetCore(em, &em->motion, EmMotion(em, 63), EmMotion(em, 64), 3, flag, 0);
                    em->ang.y += Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
                    wk->flag |= 0x20;
                    wk->field_0x90.x = 0.0f;
                    wk->field_0x90.y = -100.0f;
                    wk->field_0x90.z = -100.0f;
                }
            } else if (Rnd() & 1) {
                MotionSetCore(em, &em->motion, EmMotion(em, 75), EmMotion(em, 76), 3, flag, 0);
                em->ang.y += Muku(&em->dmg_info.pos, &em->pos, em->ang.y, PI);
                wk->flag |= 0x20;
                wk->field_0x90.x = 0.0f;
                wk->field_0x90.y = -100.0f;
                wk->field_0x90.z = 100.0f;
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 77), EmMotion(em, 78), 3, flag, 0);
                em->ang.y += Muku(&em->dmg_info.pos, &em->pos, em->ang.y, PI);
                wk->flag &= ~0x20;
                wk->field_0x90.x = 0.0f;
                wk->field_0x90.y = -100.0f;
                wk->field_0x90.z = 100.0f;
            }
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        } else {
            if (ang < (PI / 2.0f) && Rnd() % 10 >= 7) {
                MotionSetCore(em, &em->motion, EmMotion(em, 65), EmMotion(em, 66), 3, flag, 0);
                wk->flag &= ~0x20;
                wk->field_0x90.x = 0.0f;
                wk->field_0x90.y = -200.0f;
                wk->field_0x90.z = -100.0f;
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 59), EmMotion(em, 60), 3, flag, 0);
                wk->flag |= 0x20;
                if (em->r_no[3] == 1) {
                    wk->field_0xf8 = 2.0f;
                }
                wk->field_0x90.x = 0.0f;
                wk->field_0x90.y = -200.0f;
                wk->field_0x90.z = -100.0f;
            }
            em->ang.y += Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        Em10DamageVoice(em, wk->field_0x404, wk->field_0x3fc);
        em->setWeaponFall();
        if (wk->shield) {
            wk->shield->setFall(NULL, 20.0f);
            wk->shield = NULL;
        }
        if (wk->parasite && wk->parasite->ckAtkEnable()) {
            wk->parasite->setDamage();
        }
        if (wk->parasite_em) {
            if (wk->parasite_em->ckAtkEnable()) {
                wk->parasite_em->setDamage();
            }
        }
        Em10DownEffSet(em, 1);
        SndStop(wk->field_0x324, 0);
        wk->field_0x100 = 0;
        wk->field_0x3f2 = 0;
        wk->field_0xec = 0;
        em->r_no[2]++;
    case 1:
        if (wk->field_0x3f2 == 0) {
            em->atari_info.flag |= 4;
            wk->field_0x3f1 = 2;
            em->dmg_info.set(0, 2);
        }
        if (em->motion.field_0xcc & 0x80) {
            wk->flag |= 0x10;
            wk->flag |= 0x1000000;
            em->setStatus(EM_STATUS_3);
        }
        if (em->motion.field_0xcc & 0x10) {
            wk->flag |= 0x80000;
            em->setStatus(EM_STATUS_3);
        }
        if (em->motion.field_0xcc & 1) {
            if (ChkWaterEffectEnable(em->pos)) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x32, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1A, 0, 0, em, NULL);
            }
        }
        if (em->motion.field_0xcc & 2) {
            Em10DownEffSet(em, 1);
        }
        MotionGetSpeed(em, &em->motion, 0, &speed, &rot);
        PSVECScale(&speed, &speed, wk->field_0xf8);
        MotionAddSpeed(em, &em->motion, &speed, &rot);
        if (wk->field_0x100 == 0) {
            Em10LandEffSet(em);
            if (CheckInWater(em, 0)) {
                wk->field_0x100 = 1;
                if (pG->room_no == 0x311) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 3, 0, 0, NULL, NULL);
                    SndCall(6, 0xA, &em->pos, 0, 0, em);
                } else {
                    EstSetEm10WaterFall(em);
                    SndCall(6, 0x16, &em->pos, 0, 0, em);
                }
            }
        }
        pos = em->pos;
        pos.y = em->old_pos.y;
        floor = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
        if ((wk->flag & 0x80000) && (wk->field_0x3f2 == 0) && (em->pos.y < (floor + 50.0f))) {
            em->pos.y = floor;
        }
        if (wk->field_0x3f2 != 0) {
            wk->flag &= ~0x80000;
        }
        if (MotionMove(em, NULL)) {
            if (em->pos.y < -99000.0f) {
                em->hp = 0;
            }
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->timer != 0) {
            cParts* parts = em->getPartsPtr(0);
            if (!(em->motion.field_0xcc & 0x80)) {
                parts->field_0x50[1][3] *= 1.5f;
            }
        }
        if (wk->field_0x3f2 == 1) {
            if (em->pos.y > floor + 300.0f) {
                em->r_no[2]++;
                LogErr(0, 0, "YAMANOUCHI ni sugu RENRAKU!! Em10 floor error!!");
                break;
            }
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = -100.0f;
            PSMTXMultVec(em->field_0x10, &pos, &pos);
            pos.y = em->old_pos.y;
            floor = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
            if (em->pos.y > floor + 300.0f) {
                em->r_no[2]++;
                LogErr(0, 0, "YAMANOUCHI ni sugu RENRAKU!! Em10 floor error!!");
                break;
            }
            pos.x = 50.0f;
            pos.y = 0.0f;
            pos.z = -50.0f;
            PSMTXMultVec(em->field_0x10, &pos, &pos);
            pos.y = em->old_pos.y;
            floor = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
            if (em->pos.y > floor + 300.0f) {
                em->r_no[2]++;
                LogErr(0, 0, "YAMANOUCHI ni sugu RENRAKU!! Em10 floor error!!");
                break;
            }
        }
        if (em->motion.field_0xcc & 4) {
            if (em->pos.y > floor + 300.0f) {
                em->r_no[2]++;
                break;
            }
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = -100.0f;
            PSMTXMultVec(em->field_0x10, &pos, &pos);
            pos.y = em->old_pos.y;
            floor = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
            if (em->pos.y > floor + 300.0f) {
                em->r_no[2]++;
                break;
            }
            pos.x = 50.0f;
            pos.y = 0.0f;
            pos.z = -50.0f;
            PSMTXMultVec(em->field_0x10, &pos, &pos);
            pos.y = em->old_pos.y;
            floor = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
            if (em->pos.y > floor + 300.0f) {
                em->r_no[2]++;
                break;
            }
            wk->flag &= ~0x80000;
            wk->field_0x3f2 = 1;
        }
        break;
    case 2:
        if (em->r_no[3] != 0) {
            flag = 1;
        } else {
            flag = 0x41;
        }
        if (wk->flag & 0x20) {
            MotionSetCore(em, &em->motion, EmMotion(em, 91), EmMotion(em, 94), 3, flag, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 83), NULL, 3, flag, 0);
        }
        em->r_no[2]++;
    case 3:
        em->atari_info.flag |= 4;
        wk->field_0x3f1 = 2;
        wk->field_0xec++;
        em->dmg_info.set(0, 2);
        if (em->motion.field_0xcc & 0x10) {
            wk->flag |= 0x80000;
            em->setStatus(EM_STATUS_3);
        }
        wk->field_0x90.y -= 20.0f;
        PSMTXMultVecSR(em->field_0x10, &wk->field_0x90, &pos);
        PSVECAdd(&em->pos, &pos, &em->pos);
        if (wk->field_0x100 == 0) {
            Em10LandEffSet(em);
            if (CheckInWater(em, 0)) {
                wk->field_0x100 = 1;
                if (pG->room_no == 0x311) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 3, 0, 0, NULL, NULL);
                    SndCall(6, 0xA, &em->pos, 0, 0, em);
                } else {
                    EstSetEm10WaterFall(em);
                    SndCall(6, 0x16, &em->pos, 0, 0, em);
                }
            }
        }
        pos = em->pos;
        pos.y = em->old_pos.y;
        floor = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
        pos.x += 10.0f;
        if (em->pos.y < floor) {
            em->pos.y = floor;
            wk->field_0x90.y = 0.0f;
            em->r_no[2]++;
            MotionMove(em, NULL);
            if (wk->field_0xec > 60) {
                em->hp = 0;
            } else {
                SndCall(8, 0x77, &em->pos, em->id, 0, em);
                if (ChkWaterEffectEnable(em->pos)) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, 0x10, 0x31, 0, 0, NULL, NULL);
                } else {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, 0x10, 0x17, 0, 0, NULL, NULL);
                }
            }
            wk->flag &= ~0x80000;
            break;
        }
        MotionMove(em, NULL);
        break;
    case 4:
        if (em->r_no[3] != 0) {
            flag = 1;
        } else {
            flag = 0x41;
        }
        if (wk->flag & 0x20) {
            MotionSetCore(em, &em->motion, EmMotion(em, 91), EmMotion(em, 93), 3, flag, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 84), NULL, 3, flag, 0);
        }
        s32 damage;
        damage = wk->field_0xec * 50;
        if (em->field_0x11d == 6) {
            damage = 0;
        }
        LifeDownSet2(em, damage, 0, 0);
        if (em->pos.y < -99000.0f) {
            em->hp = 0;
        }
        em->r_no[2]++;
    case 5:
        wk->flag |= 0x10;
        wk->flag |= 0x1000000;
        em->setStatus(EM_STATUS_3);
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->r_no[3] == 2) {
            cParts* parts = em->getPartsPtr(0);
            if (!(em->motion.field_0xcc & 0x80)) {
                parts->field_0x50[1][3] *= 1.5f;
            }
        }
        break;
    }
    Em10SetHandModel(em, 0);
    Em10DmgAreaSet(em, 800.0f);
}

static void Em10_R1_Dm_05(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    s32 flag;

    switch (em->r_no[2]) {
    case 0:
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        em->r_no[3] = Rnd() & 1;
        if (em->r_no[3] != 0) {
            flag = 1;
        } else {
            flag = 0x41;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 91), EmMotion(em, 92), 3, flag, 0);
        wk->flag |= 0x20;
        Em10DamageVoice(em, wk->field_0x404, wk->field_0x3fc);
        em->setWeaponFall();
        if (wk->shield) {
            wk->shield->setFall(NULL, 20.0f);
            wk->shield = NULL;
        }
        if (wk->parasite && wk->parasite->ckAtkEnable()) {
            wk->parasite->setDamage();
        }
        if (wk->parasite_em) {
            if (wk->parasite_em->ckAtkEnable()) {
                wk->parasite_em->setDamage();
            }
        }
        Em10DownEffSet(em, 1);
        SndStop(wk->field_0x324, 0);
        em->r_no[2]++;
    case 1:
        em->dmg_info.set(0, 2);
        if (em->motion.field_0xcc & 0x80) {
            wk->flag |= 0x10;
            wk->flag |= 0x1000000;
            em->setStatus(EM_STATUS_3);
        }
        if (em->motion.field_0xcc & 1) {
            if (ChkWaterEffectEnable(em->pos)) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x32, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1A, 0, 0, em, NULL);
            }
        }
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
    Em10DmgAreaSet(em, 800.0f);
}

static void Em10_R1_Dm_06(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec pos;
    float floor;
    s32 flag;
    Vec pos0;
    Vec pos1;
    s32 damage;

    switch (em->r_no[2]) {
    case 0:
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        em->r_no[3] = Rnd() & 1;
        if (em->r_no[3] != 0) {
            flag = 1;
        } else {
            flag = 0x41;
        }
        pos0.x = 0.0f;
        pos0.y = -1000.0f;
        pos0.z = -1500.0f;
        pos1.x = 2000.0f;
        pos1.y = -1000.0f;
        pos1.z = -1500.0f;
        PSMTXMultVec(em->field_0x10, &pos0, &pos0);
        PSMTXMultVec(em->field_0x10, &pos1, &pos1);
        if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0) != 0) {
            flag = 1;
        }
        pos0.x = 0.0f;
        pos0.y = -1000.0f;
        pos0.z = -1500.0f;
        pos1.x = -2000.0f;
        pos1.y = -1000.0f;
        pos1.z = -1500.0f;
        PSMTXMultVec(em->field_0x10, &pos0, &pos0);
        PSMTXMultVec(em->field_0x10, &pos1, &pos1);
        if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0) != 0) {
            flag = 0x41;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 204), EmMotion(em, 205), 3, flag, 0);
        wk->flag |= 0x20;
        Em10DamageVoice(em, wk->field_0x40a, wk->field_0x40a);
        em->setWeaponFall();
        if (wk->shield) {
            wk->shield->setFall(NULL, 20.0f);
            wk->shield = NULL;
        }
        if (wk->parasite && wk->parasite->ckAtkEnable()) {
            wk->parasite->setDamage();
        }
        if (wk->parasite_em) {
            if (wk->parasite_em->ckAtkEnable()) {
                wk->parasite_em->setDamage();
            }
        }
        wk->timer = 0;
        Em10DownEffSet(em, 1);
        SndStop(wk->field_0x324, 0);
        GameAddPoint((LVADD)9);
        wk->field_0x100 = 0;
        em->r_no[2]++;
    case 1:
        em->dmg_info.set(0, 2);
        wk->flag |= 0x80000;
        em->setStatus(EM_STATUS_3);
        if (MotionMove(em, NULL)) {
            wk->field_0x100 = 1;
        }
        if (!(em->motion.field_0xcc & 4)) {
            break;
        }
        if (wk->field_0x100 != 0) {
            em->pos.y -= 1000.0f;
        }
        wk->timer++;
        pos = em->pos;
        pos.y = em->old_pos.y;
        floor = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y > floor) {
            break;
        }
        em->pos.y = floor;
        wk->field_0x90.y = 0.0f;
        em->r_no[2]++;
    case 2:
        if (em->r_no[3] != 0) {
            flag = 1;
        } else {
            flag = 0x41;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 91), EmMotion(em, 93), 3, flag, 0);
        damage = wk->timer * 50;
        if (em->field_0x11d == 6) {
            damage = 0;
        }
        LifeDownSet2(em, damage, 0, 0);
        if (em->pos.y < -99000.0f) {
            em->hp = 0;
        }
        SndCall(8, 0x77, &em->pos, em->id, 0, em);
        if (ChkWaterEffectEnable(em->pos)) {
            EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, 0x10, 0x31, 0, 0, NULL, NULL);
        } else {
            EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, 0x10, 0x17, 0, 0, NULL, NULL);
        }
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x10;
        wk->flag |= 0x1000000;
        em->setStatus(EM_STATUS_3);
        if (em->motion.field_0xcc & 1) {
            Em10LandEffSet(em);
            if (ChkWaterEffectEnable(em->pos)) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x32, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1A, 0, 0, em, NULL);
            }
        }
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
    Em10DmgAreaSet(em, 800.0f);
}

static void Em10_R1_Dm_07(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec pos;
    float ang;
    float floor;
    s32 flag;
    s32 end;

    switch (em->r_no[2]) {
    case 0:
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        if (em->r_no[3] != 0) {
            em->r_no[3] = Rnd() & 1;
            if (em->r_no[3] != 0) {
                flag = 1;
            } else {
                flag = 0x41;
            }
            MotionSetCore(em, &em->motion, EmMotion(em, 97), EmMotion(em, 98), 3, flag, 0);
        } else {
            em->r_no[3] = Rnd() & 1;
            if (em->r_no[3] != 0) {
                flag = 1;
            } else {
                flag = 0x41;
            }
            MotionSetCore(em, &em->motion, EmMotion(em, 95), EmMotion(em, 96), 3, flag, 0);
        }
        wk->flag &= ~0x20;
        Em10DamageVoice(em, wk->field_0x40a, wk->field_0x40a);
        em->setWeaponFall();
        if (wk->shield) {
            wk->shield->setFall(NULL, 20.0f);
            wk->shield = NULL;
        }
        if (wk->parasite && wk->parasite->ckAtkEnable()) {
            wk->parasite->setDamage();
        }
        if (wk->parasite_em) {
            if (wk->parasite_em->ckAtkEnable()) {
                wk->parasite_em->setDamage();
            }
        }
        em->field_0x4ac &= ~0x400;
        wk->timer = 0;
        wk->field_0xe8 = 0xF;
        wk->field_0x100 = 0;
        Em10DownEffSet(em, 1);
        SndStop(wk->field_0x324, 0);
        wk->field_0xf8 = Muku2(em->ang.y, wk->field_0x33c, PI);
        wk->field_0xec = 0x14;
        em->r_no[2]++;
    case 1:
        em->dmg_info.set(0, 2);
        em->field_0x4ac &= ~0x400;
        ang = wk->field_0xf8 * 0.1f;
        em->ang.y += ang;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        wk->field_0xf8 -= ang;
        if (wk->field_0xe8 != 0) {
            wk->field_0xe8--;
            if (wk->field_0xe8 == 0) {
                STA_ON(STATUS_FLAG_2E);
            }
        }
        if (wk->field_0xec != 0) {
            wk->field_0xec--;
            if ((em->r_no[3] == 2) && (wk->gondola)) {
                cParts* parts = wk->gondola->getPartsPtr(0);
                Vec move;
                PSVECSubtract(&parts->world, &parts->field_0xb0, &move);
                move.y = 0.0f;
                PSVECAdd(&em->pos, &move, &em->pos);
            }
        } else if (wk->gondola) {
            wk->gondola->setGetOffEm(em);
            wk->gondola = NULL;
        }
        wk->flag |= 0x80000;
        wk->flag |= 0x1000;
        em->setStatus(EM_STATUS_3);
        end = MotionMove(em, NULL);
        if (!(em->motion.field_0xcc & 4)) {
            break;
        }
        wk->timer++;
        pos = em->pos;
        pos.y = em->old_pos.y;
        floor = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
        if (wk->field_0x100 == 0) {
            Em10LandEffSet(em);
            if (CheckInWater(em, 0) != 0) {
                wk->field_0x100 = 1;
                if (pG->room_no == 0x311) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 3, 0, 0, NULL, NULL);
                    SndCall(6, 0xA, &em->pos, 0, 0, em);
                } else {
                    EstSetEm10WaterFall(em);
                    SndCall(6, 0x16, &em->pos, 0, 0, em);
                }
            }
        }
        if (em->pos.y < floor) {
            em->pos.y = floor;
            wk->field_0x90.y = 0.0f;
            if (em->r_no[3] != 0) {
                flag = 1;
            } else {
                flag = 0x41;
            }
            MotionSetCore(em, &em->motion, EmMotion(em, 99), EmMotion(em, 100), 3, flag, 0);
            MotionMove(em, NULL);
            em->r_no[2] = 4;
            break;
        }
        if (end != 0) {
            em->r_no[2]++;
            break;
        }
        break;
    case 2:
        wk->field_0x90.x = 0.0f;
        wk->field_0x90.y = -300.0f;
        wk->field_0x90.z = 0.0f;
        if (wk->gondola) {
            wk->gondola->setGetOffEm(em);
            wk->gondola = NULL;
        }
        em->r_no[2]++;
    case 3:
        wk->timer++;
        em->dmg_info.set(0, 2);
        wk->flag |= 0x80000;
        wk->flag |= 0x1000;
        em->setStatus(EM_STATUS_3);
        PSVECAdd(&em->pos, &wk->field_0x90, &em->pos);
        wk->field_0x90.y -= 20.0f;
        if (wk->field_0x100 == 0) {
            Em10LandEffSet(em);
            if (CheckInWater(em, 0) != 0) {
                wk->field_0x100 = 1;
                if (pG->room_no == 0x311) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 3, 0, 0, NULL, NULL);
                    SndCall(6, 0xA, &em->pos, 0, 0, em);
                } else {
                    EstSetEm10WaterFall(em);
                    SndCall(6, 0x16, &em->pos, 0, 0, em);
                }
            }
            if ((pG->room_no == 0x222) && (em->pos.y <= -9900.0f)) {
                Vec eff = em->pos;
                eff.y = -9900.0f;
                EstSet(NULL, 0xFFFFFFFF, &eff, NULL, 1, 6, 0, 0, NULL, NULL);
                wk->field_0x100 = 1;
            }
        }
        MotionMove(em, NULL);
        pos = em->pos;
        pos.y = em->old_pos.y;
        floor = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            wk->field_0x90.y = 0.0f;
            if (em->r_no[3] != 0) {
                flag = 1;
            } else {
                flag = 0x41;
            }
            MotionSetCore(em, &em->motion, EmMotion(em, 99), EmMotion(em, 100), 3, flag, 0);
            MotionMove(em, NULL);
            em->r_no[2] = 4;
            break;
        }
        break;
    case 4: {
        s32 damage = wk->timer * 50;
        LifeDownSet2(em, damage, 0, 0);
        if (em->pos.y < -99000.0f) {
            em->hp = 0;
        }
        if (wk->gondola) {
            wk->gondola->setGetOffEm(em);
            wk->gondola = NULL;
        }
        if ((s32) wk->timer >= 0x3D) {
            em->hp = 0;
        } else {
            Em10LandEffSet(em);
            if (CheckInWater(em, 0) != 0) {
                if (wk->field_0x100 == 0) {
                    wk->field_0x100 = 1;
                    if (pG->room_no == 0x311) {
                        EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 3, 0, 0, NULL, NULL);
                        SndCall(6, 0xA, &em->pos, 0, 0, em);
                    } else {
                        EstSetEm10WaterFall(em);
                        SndCall(6, 0x16, &em->pos, 0, 0, em);
                    }
                }
            } else {
                SndCall(8, 0x77, &em->pos, em->id, 0, em);
                if (ChkWaterEffectEnable(em->pos)) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, 0x10, 0x31, 0, 0, NULL, NULL);
                } else {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, 0x10, 0x17, 0, 0, NULL, NULL);
                }
            }
        }
        em->r_no[2]++;
    }
    case 5:
        wk->flag |= 0x10;
        wk->flag |= 0x1000000;
        em->setStatus(EM_STATUS_3);
        if (em->motion.field_0xcc & 1) {
            if (ChkWaterEffectEnable(em->pos)) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x32, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1A, 0, 0, em, NULL);
            }
        }
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
    Em10DmgAreaSet(em, 800.0f);
}

static void Em10_R1_Dm_08(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    s32 flag;
    float ang;
    YARARE_INFO* yarare;

    switch (em->r_no[2]) {
    case 0:
        yarare = em->dmg_info.yarare;
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        ang = Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang < (PI / 2.0f)) {
            em->r_no[3] = Rnd() & 1;
            if (em->motion.flag & 0x40) {
                flag = 0x41;
            } else {
                flag = 1;
            }
            MotionSetCore(em, &em->motion, EmMotion(em, 61), EmMotion(em, 62), 0xF, flag, 0);
            wk->flag |= 0x20;
        } else {
            em->r_no[3] = Rnd() & 1;
            if (em->motion.flag & 0x40) {
                flag = 0x41;
            } else {
                flag = 1;
            }
            MotionSetCore(em, &em->motion, EmMotion(em, 73), EmMotion(em, 74), 0xF, flag, 0);
            wk->flag &= ~0x20;
        }
        if (em->hp <= 0) {
            em->setWeaponFall();
            if (wk->shield) {
                wk->shield->setFall(NULL, 20.0f);
                wk->shield = NULL;
            }
        }
        if (!(wk->flag & 0x80)) {
            Em10CallVoice(em, wk->field_0x406, 8);
        }
        if (wk->parasite && wk->parasite->ckAtkEnable()) {
            wk->parasite->setDamage();
        }
        if (wk->parasite_em) {
            if (wk->parasite_em->ckAtkEnable()) {
                wk->parasite_em->setDamage();
            }
        }
        Em10DownEffSet(em, 0);
        SndStop(wk->field_0x324, 0);
        GameAddPoint((LVADD)9);
        wk->field_0xf0 = 0xA;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 0x80) {
            wk->flag |= 0x10;
            wk->flag |= 0x1000000;
            em->setStatus(EM_STATUS_3);
        }
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_Dm_09(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    s32 flag;

    switch (em->r_no[2]) {
    case 0:
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        Em10SetBodyModel(em, 0);
        Em10DispSubModel(em, 0);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        em->r_no[3] = Rnd() & 1;
        if (em->r_no[3] != 0) {
            flag = 1;
        } else {
            flag = 0x41;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 105), EmMotion(em, 106), 0xF, flag, 0);
        wk->flag &= ~0x20;
        if (em->hp <= 0) {
            em->setWeaponFall();
            if (wk->shield) {
                wk->shield->setFall(NULL, 20.0f);
                wk->shield = NULL;
            }
        }
        if (!(wk->flag & 0x80)) {
            Em10CallVoice(em, wk->field_0x406, 8);
        }
        Em10DownEffSet(em, 0);
        SndStop(wk->field_0x324, 0);
        if (wk->parasite && wk->parasite->ckAtkEnable()) {
            wk->parasite->setDamage();
        }
        if (wk->parasite_em) {
            if (wk->parasite_em->ckAtkEnable()) {
                wk->parasite_em->setDamage();
            }
        }
        wk->field_0xf0 = 0xA;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 0x80) {
            wk->flag |= 0x10;
            wk->flag |= 0x1000000;
            em->setStatus(EM_STATUS_3);
        }
        if (em->motion.field_0xcc & 1) {
            if (ChkWaterEffectEnable(em->pos)) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x32, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1A, 0, 0, em, NULL);
            }
        }
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_Dm_0A(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    s32 flag;

    switch (em->r_no[2]) {
    case 0:
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        if (em->motion.flag & 0x40) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        if (wk->flag & 0x20) {
            MotionSetCore(em, &em->motion, EmMotion(em, 79), NULL, 5, flag, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 80), NULL, 5, flag, 0);
        }
        if (wk->parasite && wk->parasite->ckAtkEnable()) {
            wk->parasite->setDamage();
        }
        if (wk->parasite_em) {
            if (wk->parasite_em->ckAtkEnable()) {
                wk->parasite_em->setDamage();
            }
        }
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x10;
        wk->flag |= 0x1000000;
        em->setStatus(EM_STATUS_3);
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1F;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_Dm_0B(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    s32 flag;
    cModelInfo* info;
    u32 i;

    switch (em->r_no[2]) {
    case 0:
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        Em10SetBodyModel(em, 0);
        Em10DispSubModel(em, 0);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        if (em->field_0x4ac & 0x1000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 101), EmMotion(em, 102), 3, flag, Rnd() % 5);
        LifeDownSet(em, 0x1F4, 0);
        if (em->r_no[3] == 0) {
            EffectEspDelete(0, wk->field_0x3d8, em, NULL);
            EffectEspgenDelete(0, wk->field_0x3d8, em);
            EffectEfmDelete(0, wk->field_0x3d8, em);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x24, 0, 0, em, NULL);
        }
        SndStop(wk->field_0x320, 0);
        SndCall(8, 0x8E, &em->pos, em->id, 0, em);
        SndCall(8, 0x90, &em->pos, em->id, 0, em);
        Em10CallVoice(em, wk->field_0x3fe, 8);
        Em10DownEffSet(em, 0);
        SndStop(wk->field_0x324, 0);
        wk->timer = 0x32;
        wk->flag &= ~0x20;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 0x80) {
            wk->flag |= 0x10;
            wk->flag |= 0x1000000;
            em->setStatus(EM_STATUS_3);
        } else {
            wk->flag &= ~0x8;
        }
        if (wk->timer != 0) {
            wk->timer--;
            LifeDownSet2(em, 0xA, 0, 0);
        }
        if (em->hp <= 0) {
            info = em->model_info;
            while (info) {
                if (info->color.r > 0x20) {
                    info->color.r -= 0x20;
                }
                info->color.g = info->color.r;
                info->color.b = info->color.r;
                info = info->next_info;
            }
            if (wk->field_0x24c) {
                wk->field_0x24c->setBurn();
            }
            if (wk->parasite) {
                wk->parasite->setBurn();
            }
            for (i = 0; i < 5; i++) {
                if (wk->parasite_parts[i]) {
                    wk->parasite_parts[i]->setBurn();
                }
            }
        }
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_Dm_0C(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 89), EmMotion(em, 90), 3, 1, 0);
        Em10DownEffSet(em, 0);
        SndStop(wk->field_0x324, 0);
        wk->flag &= ~0x20;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if ((em->motion.field_0xcc & 4) && (em->hp <= 0)) {
            em->r_no[0] = 3;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R0_Die(cEm10* em)
{
    em->field_0x4c7 = 0;
    EM10_WORK* wk = &em->wk;
    em->motion.state &= ~0x2000000;
    wk->flag |= 8;
    Em10_R1_Die_tbl[em->r_no[1]](em);
}

static void Em10_R1_Die_00(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    s32 lost;

    wk->flag |= 0x10;
    wk->flag |= 0x1000000;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        Em10HandAngReset(em);
        Em10SetBodyModel(em, 0);
        Em10DispSubModel(em, 1);
        Em10MercPointSet(em);
        EmSetDie(em);
        if (em->field_0x11d != 6) {
            EmSetDieCnt(em);
            EmReserveDropItem(em);
        }
        em->clearStatus(EM_STATUS_5);
        em->setStatus(EM_STATUS_8);
        EmSetDropItem(em);
        em->atari_info.flag &= ~0x200;
        wk->timer = 0;
        if (wk->parasite_em) {
            wk->timer = 0x3C;
        }
        if (wk->field_0x3e3 != 0) {
            wk->field_0x3e3 = 0;
            Ctrl12CntAdd(wk->ctrl12, CTRL12_ID_CNT_4, -1);
        }
        if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
            if (wk->parasite) {
                EffectEspDelete(0, wk->field_0x3da, wk->parasite, NULL);
                EffectEspgenDelete(0, wk->field_0x3da, wk->parasite);
                EffectEfmDelete(0, wk->field_0x3da, wk->parasite);
                wk->parasite->setLostWait(0);
                wk->parasite = NULL;
            }
        }
        em->setWeaponFall();
        if (wk->shield) {
            wk->shield->setFall(NULL, 20.0f);
            wk->shield = NULL;
        }
        Em10ParasiteEmFree(em);
        Em10ParasiteLost(em, 0, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->field_0x370 != 0) {
            em->r_no[0] = 3;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->timer != 0) {
            wk->timer--;
        } else if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_7) == 0) {
            lost = 0;
            if ((pG->stage == 1) && (pG->room == 0)) {
                lost = 1;
            }
            if (em->field_0x4ac & 0x10000000) {
                lost = 1;
            }
            if ((wk->field_0x3fb == 1) && (em->field_0x4ac & 0x100)) {
                lost = 1;
            }
            if (em->field_0x11d == 6) {
                lost = 1;
            }
            if (em->field_0x11d == 2) {
                lost = 1;
            }
            if (em->field_0x11d == 0xA) {
                lost = 1;
            }
            if (em->field_0x11d == 0xD) {
                lost = 1;
            }
            if (em->field_0x11d == 0x1A) {
                lost = 1;
            }
            if (em->field_0x4bd == 0x39) {
                lost = 1;
            }
            if ((pG->stage == 4) && (pG->room < 5)) {
                lost = 0;
            }
            if (lost != 0) {
                em->r_no[2]++;
                break;
            } else {
                em->r_no[0] = 3;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                if (isEffJpn()) {
                    Em10ParasiteFree(em);
                }
                Ctrl12Set(wk->ctrl12, CTRL12_ID_7, Rnd() % 10 + 15);
                break;
            }
        }
        break;
    case 2:
        MotionMove(em, NULL);
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_Die_03(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    wk->flag |= 0x400;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.flag &= ~0x300;
        em->atari_info.flag |= 8;
        Em10MercPointSet(em);
        EmSetDie(em);
        EmReserveDropItem(em);
        em->clearStatus(EM_STATUS_5);
        if (CheckInWater(em, 0)) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 1, 0x35, 0, 0, em, NULL);
        } else if (wk->flag & 0x20) {
            switch (em->field_0x11d) {
            case 0: case 1: case 3: case 4: case 10: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 23: case 24: case 25: case 26:
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0, 0, 0, em, NULL);
                break;
            case 2: case 5: case 6: case 7: case 8: case 9: case 11: case 12:
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x58, 0, 0, em, NULL);
                break;
            }
        } else {
            switch (em->field_0x11d) {
            case 0: case 1: case 3: case 4: case 10: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 23: case 24: case 25: case 26:
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x19, 0, 0, em, NULL);
                break;
            case 2: case 5: case 6: case 7: case 8: case 9: case 11: case 12:
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x59, 0, 0, em, NULL);
                break;
            }
        }
        Em10ParasiteLost(em, 1, 1);
        if (wk->parasite_em) {
            wk->parasite_em->setHide();
            wk->parasite_em = NULL;
        }
        wk->timer = 0xF;
        wk->field_0xe8 = 0x35;
        wk->field_0xec = 1;
        if (wk->wep_type == 4) {
            wk->field_0xec = 0x3C;
        }
        SndCall(8, 0x44, &em->pos, em->id, 0, em);
        wk->field_0x338 = 1.0f;
        em->r_no[2]++;
    case 1:
        if (wk->field_0xec != 0) {
            wk->field_0xec--;
            if (wk->field_0xec == 0) {
                em->setStatus(EM_STATUS_8);
            }
        }
        if (wk->timer != 0) {
            wk->timer--;
        } else {
            wk->field_0x338 -= 0.028f;
            if (wk->field_0x338 < 0.1f) {
                wk->field_0x338 = 0.1f;
            }
            em->pos.y -= 6.0f;
        }
        TransMatrix(em->field_0x10, em->pos);
        if (wk->field_0xe8 != 0) {
            wk->field_0xe8--;
        } else {
            em->field_0x188 -= 0.1f;
            if (em->field_0x188 <= 0.0f) {
                em->field_0x188 = 0.0f;
                if (wk->wep) {
                    wk->wep->setLost();
                    wk->wep = NULL;
                    wk->wep_type = 0;
                }
                if (wk->wep2) {
                    wk->wep2->setLost();
                    wk->wep2 = NULL;
                    wk->wep2_type = 0;
                }
                if (wk->chain) {
                    if (wk->chain->isAlive()) {
                        ObjMgr.destroy(wk->chain);
                    }
                    wk->chain = NULL;
                }
                Em10ParasiteLost(em, 1, 1);
                if (wk->parasite_em) {
                    wk->parasite_em->setHide();
                    wk->parasite_em = NULL;
                }
                em->be_flag &= ~0x2;
                wk->flag |= 0x400000;
                wk->field_0x3ec = 1;
                em->r_no[2]++;
                break;
            }
        }
        break;
    }
}

static void Em10_R1_Die_01(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    wk->flag |= 0x1000000;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        Em10HandAngReset(em);
        Em10MercPointSet(em);
        if (wk->flag & 0x20) {
            MotionSetCore(em, &em->motion, EmMotion(em, 107), NULL, 6, 1, 0);
            wk->timer = 0x46;
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 108), NULL, 6, 1, 0);
            wk->timer = 0x4A;
        }
        Em10DamageVoice(em, wk->field_0x404, wk->field_0x3fc);
        em->setWeaponFall();
        if (wk->shield) {
            wk->shield->setFall(NULL, 20.0f);
            wk->shield = NULL;
        }
        em->r_no[2]++;
    case 1:
        if (wk->timer != 0) {
            wk->timer--;
            if (wk->timer == 0) {
                SndCall(8, 4, &em->pos, em->id, 0, em);
            }
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_Die_02(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec ang;

    switch (em->r_no[2]) {
    case 0:
        Em10HandAngReset(em);
        Em10SetBodyModel(em, 0);
        Em10DispSubModel(em, 0);
        Em10MercPointSet(em);
        MotionSetCore(em, &em->motion, EmMotion(em, 103), EmMotion(em, 104), 0xF, 1, 0);
        wk->flag &= ~0x20;
        Em10DamageVoice(em, wk->field_0x404, wk->field_0x3fc);
        em->setWeaponFall();
        if (wk->shield) {
            wk->shield->setFall(NULL, 20.0f);
            wk->shield = NULL;
        }
        if (em->field_0x11d != 6) {
            EmReserveDropItem(em);
        }
        wk->timer = 0x49;
        Em10DownEffSet(em, 0);
        SndStop(wk->field_0x324, 0);
        if ((em->field_0x11d == 0xA) || (em->field_0x11d == 0xD)) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x85, 0, 0, em, NULL);
            SndCall(8, 0x44, &em->pos, em->id, 0, em);
            if (wk->parasite) {
                EffectEspDelete(0, wk->field_0x3da, wk->parasite, NULL);
                EffectEspgenDelete(0, wk->field_0x3da, wk->parasite);
                EffectEfmDelete(0, wk->field_0x3da, wk->parasite);
                wk->parasite->setLostWait(0x64);
                wk->parasite = NULL;
            }
        }
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 0x80) {
            wk->flag |= 0x10;
            wk->flag |= 0x1000000;
            em->setStatus(EM_STATUS_3);
        }
        if (em->motion.field_0xcc & 1) {
            ang = em->ang;
            ang.y += fRand1_1() * PI;
            ang.y = LIMIT_ANGLE(ang.y);
            EstSet(NULL, 0xFFFFFFFF, &em->pos, &ang, 0x10, 0x18, 0, 0, NULL, NULL);
            if (ChkWaterEffectEnable(em->pos)) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x32, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1A, 0, 0, em, NULL);
            }
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            break;
        }
        if (wk->timer != 0) {
            wk->timer--;
            if (wk->timer == 0) {
                em->clearStatus(EM_STATUS_5);
                em->setStatus(EM_STATUS_8);
                EmSetDropItem(em);
                em->be_flag |= 0x10000;
            }
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_Die_04(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        Em10HandAngReset(em);
        Em10MercPointSet(em);
        MotionSetCore(em, &em->motion, EmMotion(em, 89), EmMotion(em, 90), 3, 1, 0);
        wk->flag &= ~0x20;
        em->hp = 0;
        Em10DamageVoice(em, wk->field_0x404, wk->field_0x3fc);
        Em10DownEffSet(em, 0);
        SndStop(wk->field_0x324, 0);
        em->setWeaponFall();
        if (wk->shield) {
            wk->shield->setFall(NULL, 20.0f);
            wk->shield = NULL;
        }
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 0x80) {
            wk->flag |= 0x10;
            wk->flag |= 0x1000000;
            em->setStatus(EM_STATUS_3);
        }
        if (em->motion.field_0xcc & 1) {
            if (ChkWaterEffectEnable(em->pos)) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x32, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x1A, 0, 0, em, NULL);
            }
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}

static void Em10_R1_Die_05(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cParts* parts;
    CAMERA* cam;
    float dist;
    Vec ang;

    switch (em->r_no[2]) {
    case 0:
        Em10MercPointSet(em);
        if (wk->field_0x370 != 0) {
            wk->field_0x370 = 0;
            if (wk->wep) {
            }
        }
        if (wk->wep) {
            wk->wep->setLost();
            wk->wep = NULL;
            wk->wep_type = 0;
        }
        if (wk->parasite_em) {
            wk->parasite_em->setHide();
            wk->parasite_em = NULL;
        }
        em->hp = 0;
        SndStop(wk->field_0x324, 0);
        em->atari_info.flag &= ~0x300;
        em->atari_info.flag |= 8;
        EmSetDie(em);
        EmReserveDropItem(em);
        Em10MercPointSet(em);
        if (em->field_0x11d != 6) {
            EmSetDieCnt(em);
        }
        em->clearStatus(EM_STATUS_5);
        em->setStatus(EM_STATUS_8);
        EmSetDropItem(em);
        wk->timer = 1;
        wk->field_0xe8 = 3;
        SndCall(8, 0x96, &em->pos, em->id, 0, em);
        SndCall(8, 8, &em->pos, em->id, 0, em);
        MotionMove(em, NULL);
        em->r_no[2]++;
    case 1:
        if (wk->timer != 0) {
            wk->timer--;
            if (wk->timer == 0) {
                if (em->r_no[3] == 2) {
                    EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x9B, 0, 0, em, NULL);
                } else {
                    parts = em->getPartsPtr(0);
                    if ((wk->flag & 0x1000000) || (wk->flag & 0x400000)) {
                        EstSet(NULL, 0xFFFFFFFF, &parts->world, NULL, 0x10, 0x2A, 0, 0, NULL, NULL);
                    } else {
                        cam = &pG->camera;
                        dist = SQ_DIST(&cam->pos, &parts->world);
                        if (dist < 4000000.0f) {
                            ang.x = 0.0f;
                            ang.y = GetXZAngle(&parts->world, &cam->pos);
                            ang.z = 0.0f;
                            EstSet(NULL, 0xFFFFFFFF, &em->pos, &ang, 0x10, 0x47, 0, 0, NULL, NULL);
                        } else {
                            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x30, 0, 0, em, NULL);
                        }
                    }
                }
                if (em->r_no[3] == 0) {
                    PlWepHitCheck2(NULL, &em->pos, &em->pos, 0x13, 2, 6000.0f);
                }
            }
        }
        if (wk->field_0xe8 != 0) {
            wk->field_0xe8--;
        } else {
            SndStop(wk->field_0x318, 0);
            SndStop(wk->field_0x31c, 0);
            Em10ParasiteLost(em, 2, 1);
            if (wk->parasite_em) {
                wk->parasite_em->setHide();
                wk->parasite_em = NULL;
            }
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
            wk->flag |= 0x400000;
            em->be_flag &= ~0x2;
            em->r_no[2]++;
            break;
        }
        break;
        em->r_no[2]++;
    case 2:
        wk->timer = 0x5A;
        em->r_no[2]++;
    case 3:
        if (wk->timer != 0) {
            wk->timer--;
        } else {
            wk->field_0x3ec = 1;
        }
    }
}

static void Em10RouteCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec pos;
    Vec hit;
    Vec pos0;
    Vec pos1;
    Vec target;
    Vec dir;
    float dist;

    if (em->hp <= 0) {
        return;
    }
    if ((em->field_0x11d == 0xA) || (em->field_0x11d == 0xD)) {
        wk->flag |= 4;
    }
    if ((em->r_no[0] != 0) && !(wk->flag & 4) && (RouteCkTiming(em))) {
        Em10ActiveCk(em);
        if (em->be_flag & 0x20000000) {
            float dy;

            if ((wk->flag & 0x8000000) && (pSUB)) {
                dy = pSUB->pos.y - em->pos.y;
                dy = ABSF(dy);
                if (dy < 1000.0f) {
                    wk->field_0x70 = pSUB->pos;
                    wk->field_0x2b8 = Muku(&em->pos, &wk->field_0x70, em->ang.y, PI);
                    wk->field_0x2bc = ABSF(wk->field_0x2b8);
                }
            } else {
                dy = pPL->pos.y - em->pos.y;
                dy = ABSF(dy);
                if (dy < 1000.0f) {
                    wk->field_0x50 = pPL->pos;
                    wk->field_0x2a4 = Muku(&em->pos, &wk->field_0x50, em->ang.y, PI);
                    wk->pl_ang = ABSF(wk->field_0x2a4);
                    wk->field_0x70 = wk->field_0x50;
                    wk->field_0x2b8 = wk->field_0x2a4;
                    wk->field_0x2bc = wk->pl_ang;
                    wk->field_0x2c0 = em->pl_dist;
                }
            }
        }
        return;
    }
    wk->field_0x3e4 = 0;
    if (wk->flag & 0x8000) {
        wk->flag &= ~0x8000000;
        wk->field_0x50 = pPL->pos;
        wk->field_0x2a4 = Muku(&em->pos, &wk->field_0x50, em->ang.y, PI);
        wk->pl_ang = ABSF(wk->field_0x2a4);
        if (wk->field_0x3df & 1) {
            pos0.x = 200.0f;
            pos0.y = 1500.0f;
            pos0.z = 0.0f;
        } else {
            pos0.x = -200.0f;
            pos0.y = 1500.0f;
            pos0.z = 0.0f;
        }
        PSMTXMultVec(em->field_0x10, &pos0, &pos0);
        wk->field_0x3df++;
        pos1.x = pPL->pos.x;
        pos1.y = pPL->pos.y + 1500.0f;
        pos1.z = pPL->pos.z;
        if (!EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x4000)) {
            wk->flag |= 1;
        }
        wk->field_0x70 = wk->field_0x50;
        wk->field_0x2b8 = wk->field_0x2a4;
        wk->field_0x2bc = wk->pl_ang;
        wk->field_0x2c0 = em->pl_dist;
        Em10ActiveCk(em);
        return;
    }
    dist = SQRTF(em->pl_dist);
    if (dist > 4000.0f) {
        dist = 4000.0f;
    }
    dist *= 0.00025f;
    if ((wk->shield != NULL) || (em->field_0x11d == 0xA) || (em->field_0x11d == 0xD)) {
        switch (em->list_no % 3) {
        default:
        case 0:
            wk->field_0x3e1 = 0;
            break;
        case 1:
            wk->field_0x3e1 = 7;
            break;
        case 2:
            wk->field_0x3e1 = 8;
            break;
        }
    }
    switch (wk->field_0x3e1) {
    default:
    case 0:
        pos.x = 0.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 1:
        pos.x = dist * 2000.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 2:
        pos.x = dist * -2000.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 3:
        pos.x = dist * 3000.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 4:
        pos.x = dist * -3000.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 5:
        pos.x = dist * 4000.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 6:
        pos.x = dist * -4000.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 7:
        pos.x = dist * 1000.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 8:
        pos.x = dist * -1000.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 9:
        pos.x = dist * 2500.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 10:
        pos.x = dist * -2500.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    }
    PSMTXMultVec(pPL->field_0x10, &pos, &pos);
    target = pPL->pos;
    target.y += 500.0f;
    if (SatMgr.hitCheck(target, pos, &hit, NULL, 0, 0)) {
        PSVECSubtract(&target, &hit, &dir);
        if ((dir.x == 0.0f) && (dir.y == 0.0f) && (dir.z == 0.0f)) {
            dir.x = dir.y = dir.z = 0.0f;
        } else {
            PSVECNormalize(&dir, &dir);
        }
        PSVECScale(&dir, &dir, 350.0f);
        PSVECAdd(&hit, &dir, &pos);
    }
    target = pos;
    if ((em->pl_dist < 12250000.0f) && (wk->field_0x3b6 == 0)) {
        if (wk->field_0x3c4 < 300) {
            float ang_abs;
            float ang;

            ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
            if (ang > 0.0f) {
                if (ang > RAD(45.0f)) {
                    ang -= RAD(45.0f);
                } else {
                    ang = 0.0f;
                }
            } else if (ang < -RAD(45.0f)) {
                ang += RAD(45.0f);
            } else {
                ang = 0.0f;
            }
            ang_abs = ABSF(ang);
            target.x = ang * 3500.0f;
            target.y = 500.0f;
            target.z = ang_abs * 3000.0f;
            PSMTXMultVec(pPL->field_0x10, &target, &target);
            pos = pPL->pos;
            pos.y += 500.0f;
            if (SatMgr.hitCheck(pos, target, &hit, NULL, 0, 0)) {
                PSVECSubtract(&pos, &hit, &dir);
                if ((dir.x == 0.0f) && (dir.y == 0.0f) && (dir.z == 0.0f)) {
                    dir.x = dir.y = dir.z = 0.0f;
                } else {
                    PSVECNormalize(&dir, &dir);
                }
                PSVECScale(&dir, &dir, 350.0f);
                PSVECAdd(&hit, &dir, &target);
            }
            if (ang_abs < RAD(22.5f)) {
                wk->field_0x3c4 = 0;
            } else {
                wk->field_0x3c4++;
            }
        }
    } else {
        wk->field_0x3c4 = 0;
    }
    wk->field_0x2c4 = RouteCkPosToPosDis(&em->pos, &pPL->pos);
    wk->field_0x2cc = RouteCkPosToPosDis(&wk->field_0x20, &pPL->pos);
    wk->field_0x2d0 = RouteCkPosToPosDis(&wk->field_0x20, &em->pos);
    if ((em->field_0x11d == 0xA) || (em->field_0x11d == 0xD)) {
        if ((wk->field_0x340 == 0) && (wk->flag & 0x100)) {
            target = wk->field_0xb0;
        }
    }
    wk->flag &= ~0x3;
    u32 mode = 0;
    if (pPL->pos.y > em->pos.y + 1000.0f) {
        mode = 1;
    }
    if (RouteCkToPos(em, &target, &wk->field_0x50, mode, &wk->field_0x378)) {
    }
    wk->field_0x2a4 = Muku(&em->pos, &wk->field_0x50, em->ang.y, PI);
    wk->pl_ang = ABSF(wk->field_0x2a4);
    if (em->r_no[0] == 0) {
        wk->field_0x2a4 = 0.0f;
        wk->pl_ang = 0.0f;
        em->pl_dist = 100000000.0f;
    }
    if (wk->field_0x3df & 1) {
        pos0.x = 200.0f;
        pos0.y = 1500.0f;
        pos0.z = 0.0f;
    } else {
        pos0.x = -200.0f;
        pos0.y = 1500.0f;
        pos0.z = 0.0f;
    }
    PSMTXMultVec(em->field_0x10, &pos0, &pos0);
    wk->field_0x3df++;
    pos1.x = pPL->pos.x;
    pos1.y = pPL->pos.y + 1500.0f;
    pos1.z = pPL->pos.z;
    if (!EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x4000)) {
        wk->flag |= 1;
    }
    if ((em->field_0x4ca == 5) && (wk->flag & 1) && (wk->field_0x2c4 < 5000.0f)) {
        float dy = pPL->pos.y - em->pos.y;
        dy = ABSF(dy);
        if (dy < 1000.0f) {
            em->field_0x4ca = 0;
        }
    }
    if (pSUB) {
        if (RouteCkToEm(em, pSUB, &wk->field_0x60, 0)) {
        }
        wk->field_0x2c8 = RouteCkPosToPosDis(&em->pos, &pSUB->pos);
        wk->field_0x2b4 = SQ_DIST_XZ(&em->pos, &pSUB->pos);
        wk->field_0x2ac = Muku(&em->pos, &wk->field_0x60, em->ang.y, PI);
        wk->field_0x2b0 = ABSF(wk->field_0x2ac);
        if (em->r_no[0] == 0) {
            wk->field_0x2ac = 0.0f;
            wk->field_0x2b0 = 0.0f;
            wk->field_0x2b4 = 100000000.0f;
        }
        pos0.x = em->pos.x;
        pos0.y = em->pos.y + 1500.0f;
        pos0.z = em->pos.z;
        pos1.x = pSUB->pos.x;
        pos1.y = pSUB->pos.y + 1500.0f;
        pos1.z = pSUB->pos.z;
        if (!EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            wk->flag |= 2;
        }
    } else {
        wk->flag &= ~0x8000000;
        wk->field_0x60 = wk->field_0x50;
        wk->field_0x2c8 = 100000000.0f;
        wk->field_0x2b4 = 1e16f;
        wk->field_0x2ac = 0.0f;
        wk->field_0x2b0 = 0.0f;
    }
    if ((wk->flag & 0x20000000) && !(wk->flag & 0x4000)) {
        wk->field_0x30 = wk->field_0x20;
        wk->flag |= 0x4000000;
    }
    if (wk->field_0x340 != 0) {
        wk->field_0x30 = wk->field_0xb0;
        wk->flag |= 0x4000000;
    }
    if (!(wk->flag & 0x4000000)) {
        if (wk->flag & 0x800000) {
            if (Em10PointMove(em)) {
                Em10ActiveCk(em);
                return;
            } else {
                wk->flag &= ~0x800000;
                wk->field_0x368 = 0;
            }
        }
    }
    switch (Em10ActiveCk(em)) {
    default:
    case 0:
        wk->flag &= ~0x8000000;
        wk->field_0x70 = wk->field_0x50;
        wk->field_0x2b8 = wk->field_0x2a4;
        wk->field_0x2bc = wk->pl_ang;
        wk->field_0x2c0 = em->pl_dist;
        if (wk->field_0x3a8 != 0) {
            if (em->pl_dist > 36000000.0f) {
                wk->field_0x3a8 = 0;
            }
            RouteCkEscEm(em, pPL, &wk->field_0x70);
        }
        break;
    case 1:
        wk->flag |= 0x8000000;
        wk->field_0x70 = wk->field_0x60;
        wk->field_0x2b8 = wk->field_0x2ac;
        wk->field_0x2bc = wk->field_0x2b0;
        wk->field_0x2c0 = wk->field_0x2b4;
        break;
    }
    if (wk->field_0x3ee != 0) {
        wk->flag |= 0x4000000;
        wk->field_0x30.x = 109672.0f;
        wk->field_0x30.y = 500.0f;
        wk->field_0x30.z = -48196.0f;
        dist = SQ_DIST_XZ(&em->pos, &wk->field_0x30);
        if (dist < 4000000.0f) {
            wk->field_0x3ee = 0;
        }
        pos = em->pos;
        pos.y += 500.0f;
        if (!SatMgr.hitCheck(pos, wk->field_0x30, NULL, NULL, 0, 0)) {
            wk->field_0x3ee = 0;
        }
    }
    if (wk->field_0x3ef != 0) {
        wk->flag |= 0x4000000;
        wk->field_0x30.x = 113323.0f;
        wk->field_0x30.y = 500.0f;
        wk->field_0x30.z = -51441.0f;
        dist = SQ_DIST_XZ(&em->pos, &wk->field_0x30);
        if (dist < 4000000.0f) {
            wk->field_0x3ef = 0;
        }
        pos = em->pos;
        pos.y += 500.0f;
        if (!SatMgr.hitCheck(pos, wk->field_0x30, NULL, NULL, 0, 0)) {
            wk->field_0x3ef = 0;
        }
    }
    if (wk->flag & 0x4000000) {
        RouteCkToPos(em, &wk->field_0x30, &wk->field_0x70, 1, &wk->field_0x378);
        wk->field_0x2b8 = Muku(&em->pos, &wk->field_0x70, em->ang.y, PI);
        wk->field_0x2bc = ABSF(wk->field_0x2b8);
        wk->field_0x2c0 = SQ_DIST_XZ(&em->pos, &wk->field_0x30);
        wk->field_0x3e4 = 1;
    }
    if (em->be_flag & 0x20000000) {
        float dy;

        if ((wk->flag & 0x8000000) && (pSUB)) {
            dy = pSUB->pos.y - em->pos.y;
            dy = ABSF(dy);
            if (dy < 1000.0f) {
                wk->field_0x70 = pSUB->pos;
                wk->field_0x2b8 = Muku(&em->pos, &wk->field_0x70, em->ang.y, PI);
                wk->field_0x2bc = ABSF(wk->field_0x2b8);
            }
        } else {
            dy = pPL->pos.y - em->pos.y;
            dy = ABSF(dy);
            if (dy < 1000.0f) {
                wk->field_0x50 = pPL->pos;
                wk->field_0x2a4 = Muku(&em->pos, &wk->field_0x50, em->ang.y, PI);
                wk->pl_ang = ABSF(wk->field_0x2a4);
                wk->field_0x70 = wk->field_0x50;
                wk->field_0x2b8 = wk->field_0x2a4;
                wk->field_0x2bc = wk->pl_ang;
                wk->field_0x2c0 = em->pl_dist;
            }
        }
    }
}

static u32 Em10GetActiveNum(cEm10* em)
{
    EM10_WORK* wk;
    cEm* e;
    u32 i;
    u32 num;

    num = 0;
    for (i = 0; i < EmMgr.getArrayNum(); i++) {
        e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (!IsGanado(e->id)) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (e == em) {
            continue;
        }
        if (!e->checkStatus(EM_STATUS_5)) {
            continue;
        }
        wk = &((cEm10*)e)->wk;
        if (!(wk->flag & 0x8000000)) {
            continue;
        }
        num++;
    }
    return num;
}

static bool Em10ActiveCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (pSUB == NULL) {
        return false;
    }
    if (wk->flag & 0x8000) {
        return false;
    }
    if (wk->flag & 0x4000000) {
        return false;
    }
    if (pG->room_no != 0x30F && pG->room_no != 0x334 && em->r_no[0] == 1
        && (em->r_no[1] == 0 || em->r_no[1] == 0x1B || em->r_no[1] == 1)) {
        return false;
    }
    if ((pG->stage == 1 && pG->room == 1) || (pG->stage == 1 && pG->room == 0x11) || (pG->stage == 4 && pG->room == 0)) {
        if (pSUB->pos.y > 6000.0f) {
            return false;
        }
    }
    if ((pG->stage == 3 && pG->room == 0xF) || (pG->stage == 3 && pG->room == 0x34)) {
        if (wk->wep_type == 0) {
            return false;
        }
    }
    if (wk->wep_type == 8) {
        return false;
    }
    if (em->field_0x11d == 6) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_14)) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_2F)) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_3C)) {
        return false;
    }
    if (em->field_0x4ac & 0x40) {
        return true;
    }
    if (em->field_0x11d == 0xA) {
        return false;
    }
    if (em->field_0x11d == 0xD) {
        return false;
    }
    if (Em10GetActiveNum(em) >= 2) {
        return false;
    }
    if (wk->flag & 0x8000000) {
        return true;
    }
    if (pG->stage == 1 && pG->room == 0x1C && pSUB) {
        if (pPL->pos.y >= 3000.0f && em->pos.y >= 3000.0f && pSUB->pos.y <= 1000.0f) {
            return false;
        }
        if (pPL->pos.y <= 1000.0f && em->pos.y <= 1000.0f && pSUB->pos.y >= 3000.0f) {
            return false;
        }
    }
    if (pG->stage == 5 && pG->room == 0x10) {
        return false;
    }
    if (wk->field_0x2c4 < wk->field_0x2c8 + 2000.0f) {
        return false;
    } else {
        return true;
    }
    return false;
}

static int Em10GetRndPoint(cEm10* em)
{
    s32 no;
    s32 num;
    s32 i;
    EMI_POINT* p;

    if (pG->emi == NULL) {
        return -1;
    }
    num = 0;
    for (i = 0; i < pG->emi->num; i++) {
        p = &pG->emi->point[i];
        if (p->type != 1) {
            continue;
        }
        if (p->kind != 3) {
            continue;
        }
        num++;
    }
    if (num == 0) {
        return -1;
    }
    no = Rnd() % num;
    num = 0;
    for (i = 0; i < pG->emi->num; i++) {
        p = &pG->emi->point[i];
        if (p->type != 1) {
            continue;
        }
        if (p->kind != 3) {
            continue;
        }
        if (no == num) {
            return i;
        }
        num++;
    }
    return -1;
}

static int Em10GetNextPoint(cEm10* em)
{
    s32 num;
    s32 no;

    no = Em10GetRndPoint(em);
    if (no >= 0) {
        return no;
    }
    num = RouteCkGetPointNumber();
    if (num <= 0) {
        return -1;
    }
    no = Rnd() % num;
    if (!(Rnd() & 3)) {
        no = RouteCkGetNearPoint(&pPL->pos);
    }
    return no;
}

static void Em10GetPointPos(cEm10* em, Vec* pos)
{
    EM10_WORK* wk = &em->wk;
    EMI_POINT* p;

    if (pG->emi && wk->field_0x36c >= 0 && wk->field_0x36c < pG->emi->num) {
        p = &pG->emi->point[wk->field_0x36c];
        if (p->type == 1 && p->kind == 3) {
            *pos = p->pos;
            return;
        }
    }
    RouteCkGetPoint(wk->field_0x36c, pos);
}

static int Em10NextPointCk(cEm10* em, int no)
{
    EM10_WORK* wk = &em->wk;
    Vec pos;
    float dist;

    if (no <= 0) {
        return Em10GetNextPoint(em);
    }
    Em10GetPointPos(em, &pos);
    dist = SQ_DIST_XZ(&em->pos, &pos);
    if (dist < 2250000.0f) {
        return Em10GetNextPoint(em);
    }
    if (wk->field_0x364 > 30) {
        return Em10GetNextPoint(em);
    }
    return no;
}

static bool Em10PointMove(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec pos;

    wk->field_0x36c = Em10NextPointCk(em, wk->field_0x36c);
    if (wk->field_0x36c < 0) {
        return false;
    }
    Em10GetPointPos(em, &pos);
    RouteCkToPos(em, &pos, &wk->field_0x70, 0, NULL);
    wk->field_0x2b8 = Muku(&em->pos, &wk->field_0x70, em->ang.y, PI);
    wk->field_0x2bc = ABSF(wk->field_0x2b8);
    wk->field_0x2c0 = SQ_DIST_XZ(&em->pos, &wk->field_0x70);
    return true;
}

static bool Em10AttackCk(cEm10* em, u32 mode)
{
    EM10_WORK* wk = &em->wk;

    if ((mode == 0) && (Em10WaitCk(em))) {
        return true;
    }
    if (wk->field_0x3a8 != 0) {
        return false;
    }
    if ((wk->field_0x3d0 == 0) && (Ctrl12Ck(wk->ctrl12, CTRL12_ID_6))) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_2A)) {
        return false;
    }
    if (Em10ParasiteAtkCk(em)) {
        return true;
    }
    if (wk->parasite_em) {
        return false;
    }
    switch (em->field_0x11d) {
    default:
        if (wk->parasite) {
            return false;
        }
        break;
    case 0xA:
    case 0xD:
        break;
    }
    if (em->field_0x11d == 0x16) {
        return false;
    }
    if (Em10WepAtkCk_01(em)) {
        return true;
    }
    if (Em10WepAtkCk_00(em)) {
        return true;
    }
    if (Em10WepAtkCk_02(em)) {
        return true;
    }
    if (Em10WepAtkCk_03(em)) {
        return true;
    }
    if (Em10ChainsawAtkCk(em)) {
        return true;
    }
    if (Em10ChainsawAtkCk2(em)) {
        return true;
    }
    if (Em10BowgunAtkCk(em)) {
        return true;
    }
    if (Em10RocketAtkCk(em)) {
        return true;
    }
    if (Em10GatlingAtkCk(em)) {
        return true;
    }
    if (Em10ThrowAtkCk(em)) {
        return true;
    }
    if (Em10BombAtkCk(em)) {
        return true;
    }
    if ((pG->room_no == 0x21B) && (STA_CK(STATUS_FLAG_44))) {
        return false;
    }
    if (Em10TorchAtkCk(em)) {
        return true;
    }
    if (Em10ReadyCk(em)) {
        return true;
    }
    if (Em10FireThrowCk(em)) {
        return true;
    }
    return false;
}

static bool Em10ReadyCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float dy;
    float ang;
    Vec pos0;
    Vec pos1;

    if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_6)) {
        return false;
    }
    if (wk->field_0x3c0 != 0) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_30)) {
        return false;
    }
    if (wk->shield) {
        return false;
    }
    if (em->field_0x11d == 0xA) {
        return false;
    }
    if (em->field_0x11d == 0xD) {
        return false;
    }
    if (em->field_0x11d == 2) {
        return false;
    }
    if (em->field_0x11d == 0x18) {
        return false;
    }
    if (pG->pl_life <= 0) {
        return false;
    }
    if (!(wk->flag & 1)) {
        return false;
    }
    if ((wk->wep) && !(wk->flag & 0x8000000) && (wk->wep_type != 9)) {
        return false;
    }
    dy = em->pos.y - pPL->pos.y;
    dy = ABSF(dy);
    if (dy > 300.0f) {
        return false;
    }
    if (!(em->field_0x4ac & 0x20) && (wk->field_0x380 == 0) && !(wk->flag & 0x8000000) && (!Ctrl12Ck(wk->ctrl12, CTRL12_ID_6)) && (pG->rank >= 4) && (em->pl_dist < 12250000.0f) && (em->pl_dist > 4000000.0f) && (wk->pl_ang < RAD(45.0f))) {
        ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
        ang = ABSF(ang);
        if (ang < RAD(30.0f)) {
            if (Rnd() & 1) {
                wk->field_0x380 = Rnd() % 300 + 300;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x39;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
        }
    }
    if (em->pl_dist > 1210000.0f) {
        if (!Em10FrontCk(em)) {
            return false;
        }
        if (em->pl_dist > 4000000.0f) {
            return false;
        }
    }
    pos0 = em->pos;
    pos1 = pPL->pos;
    pos0.y += 1500.0f;
    pos1.y += 1500.0f;
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    if (pG->rank < 2) {
        if (em->r_no[0] != 1 || em->r_no[1] != 0x1B) {
            if (Rnd() % 10 >= 5) {
                wk->field_0x3c0 = 0x1E;
                em->r_no[0] = 1;
                em->r_no[1] = 0x1B;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
        }
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x33;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

static bool Em10FireThrowCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float dy;
    Vec pos0;
    Vec pos1;

    if (pSUB == NULL) {
        return false;
    }
    if (wk->parasite_em) {
        return false;
    }
    if (wk->wep_type == 4) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_14)) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_3C)) {
        return false;
    }
    if (wk->shield) {
        return false;
    }
    if (em->field_0x11d == 0xA) {
        return false;
    }
    if (em->field_0x11d == 0xD) {
        return false;
    }
    if (em->field_0x11d == 2) {
        return false;
    }
    if (em->field_0x11d == 0x18) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_2F)) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_48)) {
        return false;
    }
    if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_6)) {
        return false;
    }
    if (wk->field_0x3c0 != 0) {
        return false;
    }
    if (pSUB->hp <= 0) {
        return false;
    }
    if (!(wk->flag & 2)) {
        return false;
    }
    dy = em->pos.y - pSUB->pos.y;
    dy = ABSF(dy);
    if (dy > 300.0f) {
        return false;
    }
    if (wk->field_0x2b4 > 1210000.0f) {
        return false;
    }
    pos0 = em->pos;
    pos1 = pSUB->pos;
    pos0.y += 1500.0f;
    pos1.y += 1500.0f;
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x33;
    em->r_no[2] = 0;
    em->r_no[3] = 1;
    return true;
}

static bool Em10CatchPLCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Mtx inv;
    Vec pos;
    Vec pos0;
    Vec pos1;
    Mtx mat;
    float ang;

    if (pPL->dmg_info.isDamage()) {
        return false;
    }
    if (pG->pl_life <= 0) {
        return false;
    }
    if (em->hp <= 0) {
        return false;
    }
    if (!(em->motion.field_0xcc & 2)) {
        return false;
    }
    if (!(wk->flag & 1)) {
        return false;
    }
    if (wk->field_0x3f6 > 0x2D) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_30)) {
        return false;
    }
    if ((wk->flag & 0x80) && (em->field_0x4ac & 0x100000)) {
        return false;
    }
    PSMTXInverse(em->field_0x10, inv);
    PSMTXMultVec(inv, &pPL->pos, &pos);
    if (pos.y < -500.0f) {
        return false;
    }
    if (pos.y > 500.0f) {
        return false;
    }
    if (pos.z < 0.0f) {
        return false;
    }
    if (pos.z > 900.0f) {
        return false;
    }
    if (!(pos.x > -400.0f && pos.x < 400.0f)) {
        return false;
    }
    pos0 = em->pos;
    pos1 = pPL->pos;
    pos0.y += 500.0f;
    pos1.y += 500.0f;
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    ang = GetXZAngle(&em->pos, &pPL->pos);
    PSMTXRotRad(mat, 'y', ang);
    TransMatrix(mat, em->pos);
    pos0.x = 300.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = 300.0f;
    pos1.y = 500.0f;
    pos1.z = 500.0f;
    PSMTXMultVec(mat, &pos0, &pos0);
    PSMTXMultVec(mat, &pos1, &pos1);
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    pos0.x = 300.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = 300.0f;
    pos1.y = 500.0f;
    pos1.z = 500.0f;
    PSMTXMultVec(mat, &pos0, &pos0);
    PSMTXMultVec(mat, &pos1, &pos1);
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    pPL->dmg_info.set(0, 2);
    em->dmg_info.set(0, 2);
    VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
    Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 0x1E);
    Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 0x78);
    return true;
}

static bool Em10CatchSubCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Mtx inv;
    Vec pos;
    Vec pos0;
    Vec pos1;
    Mtx mat;
    float ang;

    if (pSUB == NULL) {
        return false;
    }
    if (pSUB->id == 2) {
        return false;
    }
    if (pSUB->dmg_info.isDamage()) {
        return false;
    }
    if (pSUB->hp <= 0) {
        return false;
    }
    if (em->hp <= 0) {
        return false;
    }
    if (!(em->motion.field_0xcc & 2)) {
        return false;
    }
    if (!(wk->flag & 2)) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_2F)) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_48)) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_14)) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_3C)) {
        return false;
    }
    if (wk->flag & 0x80) {
        return false;
    }
    PSMTXInverse(em->field_0x10, inv);
    PSMTXMultVec(inv, &pSUB->pos, &pos);
    if (pos.y < -500.0f) {
        return false;
    }
    if (pos.y > 500.0f) {
        return false;
    }
    if (pos.z < 0.0f) {
        return false;
    }
    if (pos.z > 900.0f) {
        return false;
    }
    if (!(pos.x > -400.0f && pos.x < 400.0f)) {
        return false;
    }
    pSUB->dmg_info.set(0, 2);
    em->dmg_info.set(0, 2);
    pos0 = em->pos;
    pos1 = pSUB->pos;
    pos0.y += 500.0f;
    pos1.y += 500.0f;
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    ang = GetXZAngle(&em->pos, &pPL->pos);
    PSMTXRotRad(mat, 'y', ang);
    TransMatrix(mat, em->pos);
    pos0.x = 300.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = 300.0f;
    pos1.y = 500.0f;
    pos1.z = 500.0f;
    PSMTXMultVec(mat, &pos0, &pos0);
    PSMTXMultVec(mat, &pos1, &pos1);
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    pos0.x = 300.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = 300.0f;
    pos1.y = 500.0f;
    pos1.z = 500.0f;
    PSMTXMultVec(mat, &pos0, &pos0);
    PSMTXMultVec(mat, &pos1, &pos1);
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    if (pSUB->id == 4) {
        STA_ON(STATUS_FLAG_2F);
        STA_ON(STATUS_FLAG_42);
        wk->field_0x340 = 0;
        *(u32*)em->r_no = 0x3501;
    } else {
        STA_ON(STATUS_FLAG_2F);
        STA_ON(STATUS_FLAG_42);
        wk->field_0x340 = 0;
        wk->flag |= 0x4000;
        *(u32*)em->r_no = 0x3A01;
    }
    return true;
}

static bool Em10RushHitCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    ATK_INFO atk;
    s32 hit;
    Vec pos0;
    Vec pos1;

    if (!(em->motion.field_0xcc & 1)) {
        return false;
    }
    if (wk->wep == NULL) {
        return false;
    }
    atk = Em10_atk[12];
    pos0.x = 0.0f;
    pos0.y = 0.0f;
    pos0.z = 500.0f;
    pos1.x = 0.0f;
    pos1.y = 0.0f;
    pos1.z = -1000.0f;
    PSMTXMultVec(wk->wep->field_0x10, &pos0, &pos0);
    PSMTXMultVec(wk->wep->field_0x10, &pos1, &pos1);
    hit = EmAtkHitCk(&atk, &pos0, &pos1, 0);
    if (hit & 1) {
        pG->pl_life = 1;
        pPL->dmg_info.set(0, 0x80);
        em->dmg_info.set(0, 0x80);
        VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        return true;
    }
    if (hit & 2) {
        LifeDownSet(pSUB, 9999, 0);
        return false;
    }
    pos0.x = 0.0f;
    pos0.y = 0.0f;
    pos0.z = 0.0f;
    pos1.x = 0.0f;
    pos1.y = 0.0f;
    pos1.z = -1000.0f;
    PSMTXMultVec(wk->wep->field_0x10, &pos0, &pos0);
    PSMTXMultVec(wk->wep->field_0x10, &pos1, &pos1);
    hit = EmAtkHitCk(&atk, &pos0, &pos1, 0);
    if (hit & 1) {
        pG->pl_life = 1;
        pPL->dmg_info.set(0, 0x80);
        em->dmg_info.set(0, 0x80);
        VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        return true;
    }
    if (hit & 2) {
        LifeDownSet(pSUB, 9999, 0);
        return false;
    }
    pos0.x = 0.0f;
    pos0.y = 0.0f;
    pos0.z = -200.0f;
    pos1.x = 0.0f;
    pos1.y = 0.0f;
    pos1.z = -1000.0f;
    PSMTXMultVec(wk->wep->field_0x10, &pos0, &pos0);
    PSMTXMultVec(wk->wep->field_0x10, &pos1, &pos1);
    pos0.y = em->pos.y + 500.0f;
    hit = EmAtkHitCk(&atk, &pos0, &pos1, 0);
    if (hit & 1) {
        pG->pl_life = 1;
        pPL->dmg_info.set(0, 0x80);
        em->dmg_info.set(0, 0x80);
        VibSetData(DataAdr(pG->field_0x50, 7), 0xD, 1);
        return true;
    }
    if (hit & 2) {
        LifeDownSet(pSUB, 9999, 0);
        return false;
    }
    return false;
}

static bool Em10EyeEffCk(cEm10* em)
{
    if (!isEffJpn()) {
        return true;
    }
    if (pG->room_no == 0x400) {
        return false;
    }
    if (pG->room_no == 0x403) {
        return false;
    }
    if (pG->room_no == 0x404) {
        return false;
    }
    switch (em->field_0x11d) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 11:
    case 12:
    case 26:
        if (!GetEm10EyeEffectEnable()) {
            return false;
        }
        break;
    default:
        break;
    }
    return true;
}

static bool Em10HeadBreak(cEm10* em, u32 type, u32 eff)
{
    EM10_WORK* wk = &em->wk;
    s32 no_break;
    s32 parasite;
    Mtx mat;
    Vec speed;
    float ang;

    switch (type) {
    case 0:
    case 1:
        if (!Em10EyeEffCk(em)) {
            SndStop(wk->field_0x318, 0);
            SndStop(wk->field_0x31c, 0);
            SndCall(8, 7, &em->pos, em->id, 0, em);
            if (type == 3) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x78, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0xA0, 0, 0, em, NULL);
            }
            return false;
        }
    }
    no_break = 0;
    if (em->field_0x11d == 6) {
        no_break = 1;
    }
    if (em->field_0x11d == 0xA) {
        no_break = 1;
    }
    if (em->field_0x11d == 0xD) {
        no_break = 1;
    }
    if (em->field_0x11d == 2) {
        no_break = 1;
    }
    if (em->field_0x11d == 0x1A) {
        no_break = 1;
    }
    if ((pG->stage == 1) && (pG->room == 0)) {
        no_break = 1;
    }
    if (wk->wep_type == 4) {
        no_break = 1;
    }
    if ((em->field_0x4ac & 0x200) && (wk->field_0x3fb == 1)) {
        no_break = 1;
    }
    if ((em->field_0x4ac & 0x200) && (wk->field_0x3fb == 2)) {
        no_break = 1;
    }
    if ((wk->flag & 0x80) && (wk->parasite == NULL)) {
        no_break = 1;
    }
    if (wk->parasite) {
        parasite = 1;
    } else {
        parasite = 0;
    }
    if (isEffJpn()) {
        no_break = 1;
        if ((type == 2) && (em->field_0x4ac & 0x100000) && (parasite == 0) && (!Ctrl12CntCk(wk->ctrl12, CTRL12_ID_CNT_4, 2))) {
            no_break = 0;
        }
    }
    if (no_break != 0) {
        if (eff == 0) {
            Em10BloodSet(em, 0);
        }
        return false;
    }
    switch (type) {
    default:
    case 0:
        SndStop(wk->field_0x318, 0);
        SndStop(wk->field_0x31c, 0);
        SndCall(8, 7, &em->pos, em->id, 0, em);
        wk->flag |= 0x80;
        EmSetDie(em);
        EmReserveDropItem(em);
        Em10MercPointSet(em);
        break;
    case 1:
    case 3:
        SndStop(wk->field_0x318, 0);
        SndStop(wk->field_0x31c, 0);
        SndCall(8, 7, &em->pos, em->id, 0, em);
        wk->flag |= 0x80;
        EmSetDie(em);
        EmReserveDropItem(em);
        Em10MercPointSet(em);
        break;
    case 2:
        SndStop(wk->field_0x318, 0);
        SndStop(wk->field_0x31c, 0);
        SndCall(8, 7, &em->pos, em->id, 0, em);
        wk->flag |= 0x80;
        if ((em->field_0x4ac & 0x100000) && (parasite == 0) && (!Ctrl12CntCk(wk->ctrl12, CTRL12_ID_CNT_4, 2))) {
            wk->field_0x3e3 = 1;
            Ctrl12CntAdd(wk->ctrl12, CTRL12_ID_CNT_4, 1);
            wk->field_0x37c = (Rnd() % 3 * 30) + 1;
            em->hp = 0xBB8;
        } else {
            EmSetDie(em);
            EmReserveDropItem(em);
            Em10MercPointSet(em);
        }
        break;
    }
    Em10SetFaceModel(em, 1);
    if (type == 3) {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x78, 0, 0, em, NULL);
    } else if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_B)) {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x34, 0, 0, em, NULL);
    } else {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_B, 0x2D);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 3, 0, 0, em, NULL);
    }
    EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 6, 0, 0, em, NULL);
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
    if (wk->field_0x24c) {
        switch (wk->field_0x3e9) {
        case 0:
            break;
        default:
            ang = GetXZAngle(&pPL->pos, &em->pos);
            PSMTXRotRad(mat, 'y', ang);
            speed.x = 0.0f;
            speed.y = 40.0f;
            speed.z = -50.0f;
            PSMTXMultVecSR(em->field_0x10, &speed, &speed);
            wk->field_0x24c->setFall(&speed, 2);
            wk->field_0x24c = NULL;
            wk->field_0x3e9 = 0;
            break;
        case 3:
        case 4:
            ObjMgr.destroy(wk->field_0x24c);
            wk->field_0x24c = NULL;
            wk->field_0x3e9 = 0;
            break;
        }
    }
    if (wk->field_0x250) {
        ang = GetXZAngle(&pPL->pos, &em->pos);
        PSMTXRotRad(mat, 'y', ang);
        speed.x = 0.0f;
        speed.y = 40.0f;
        speed.z = -50.0f;
        PSMTXMultVecSR(em->field_0x10, &speed, &speed);
        wk->field_0x250->setFall(&speed, 3);
        wk->field_0x250 = NULL;
    }
    em->setWeaponFall();
    if (wk->shield) {
        wk->shield->setFall(NULL, 20.0f);
        wk->shield = NULL;
    }
    return true;
}

static void Em10SetVoice(cEm10* em, u8 no)
{
    EM10_WORK* wk = &em->wk;
    s32 voice;

    SndStop(wk->field_0x318, 0);
    SndStop(wk->field_0x31c, 0);
    if (wk->flag & 0x80) {
        return;
    }
    switch (em->field_0x11d) {
    default:
    case 0:
        voice = 0;
        break;
    case 1:
        voice = 1;
        break;
    case 2:
        voice = 2;
        break;
    case 3:
        voice = 3;
        break;
    case 4:
        voice = 4;
        break;
    case 5:
        voice = 2;
        break;
    case 7:
        voice = 2;
        break;
    case 8:
        voice = 2;
        break;
    case 9:
        voice = 2;
        break;
    case 10:
        voice = 2;
        break;
    case 13:
        voice = 2;
        break;
    case 6:
        voice = 5;
        break;
    case 14:
        voice = 2;
        break;
    case 15:
        voice = 2;
        break;
    case 16:
        voice = 2;
        break;
    case 17:
        voice = 2;
        break;
    case 18:
        voice = 2;
        break;
    case 19:
        voice = 2;
        break;
    case 20:
        voice = 2;
        break;
    case 21:
        voice = 2;
        break;
    case 23:
        voice = 2;
        break;
    case 24:
        voice = 2;
        break;
    case 25:
        voice = 2;
        break;
    case 26:
        voice = 3;
        break;
    }
    wk->field_0x318 = Ctrl11StopAndSetSe(wk->ctrl11, em, Rnd() % 20 + 20, no, voice);
    wk->field_0x3c2 = Rnd() % 120 + 120;
}

static void Em10CallVoice(cEm10* em, u8 no, u16 prio)
{
    EM10_WORK* wk = &em->wk;
    SndStop(wk->field_0x318, 0);
    SndStop(wk->field_0x31c, 0);
    if (wk->flag & 0x80) {
        return;
    }
    wk->field_0x318 = Ctrl11SetSe2(wk->ctrl11, em, Rnd() % 20 + 20, no, 6, prio);
    wk->field_0x3c2 = Rnd() % 120 + 120;
}

static void Em10SetVoiceRnd(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    if (wk->field_0x3c2 != 0) {
        wk->field_0x3c2--;
        return;
    }
    wk->field_0x3c2 = Rnd() % 120 + 120;
    if (wk->flag & 0x80) {
        return;
    }
    wk->field_0x31c = Ctrl11SetSe(wk->ctrl11, em, Rnd() % 20 + 20, wk->field_0x403, 6);
}

static void Em10CallVoiceRnd(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    if (!(wk->flag & 0x80000000)) {
        return;
    }
    if (wk->wep_type != 4) {
        return;
    }
    if (pG->pl_life <= 0) {
        return;
    }
    if (em->pl_dist > 25000000.0f) {
        if (wk->field_0x3b2 != 0) {
            wk->field_0x3b2--;
        } else {
            wk->field_0x3b2 = Rnd() % 150 + 150;
            wk->field_0x3b4 = 150;
            wk->field_0x324 = SndCall(6, 0x4B, &em->pos, 0, 0, em);
        }
    } else if (wk->field_0x3b4 == 0) {
        SndStop(wk->field_0x324, 0);
        wk->field_0x324 = SndCall(6, 0x3E, &em->pos, 0, 0, em);
        wk->field_0x3b4 = 150;
        wk->field_0x3b2 = Rnd() % 150 + 150;
    }
}

static bool Em10ModelInit(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (!em->modelInit(wk->field_0x108, wk->field_0x104)) {
        LogErr(0, 0, "EM10 pEm->modelInit() failed.");
        return false;
    }
    wk->field_0x264 = NULL;
    wk->field_0x268 = NULL;
    wk->field_0x26c = NULL;
    if (em->field_0x11d == 6) {
        if (wk->field_0x144 && wk->field_0x148) {
            wk->field_0x264 = ModInfoMgr.create(wk->field_0x144, wk->field_0x148);
            if (wk->field_0x264) {
                em->addModel(wk->field_0x264);
            }
        }
        Em10SetBodyModel(em, 0);
        Em10DispSubModel(em, 0);
    }
    wk->field_0x260 = 0;
    Em10SetFaceModel(em, 0);
    wk->field_0x258 = NULL;
    wk->field_0x25c = NULL;
    Em10SetHandModel(em, 0);
    em->field_0x398 = &Em10_fs_tbl;
    wk->field_0x254 = NULL;
    Em10PartsInit(em);
    Em10WeaponInit(em);
    Em10ShieldInit(em);
    Em10HeadModelInit(em);
    return true;
}

void Em10SetSeTbl(cEm* em, u32 no)
{
    EM10_WORK* wk = &((cEm10*)em)->wk;

    switch (no) {
    default:
    case 0:
        wk->field_0x3fc = 0x16;
        wk->field_0x3fd = 0x17;
        wk->field_0x3fe = 0x18;
        wk->field_0x3ff = 0x19;
        wk->field_0x400 = 0x1A;
        wk->field_0x401 = 0x1B;
        wk->field_0x402 = 0x1C;
        wk->field_0x403 = 0x25;
        wk->field_0x404 = 0x47;
        wk->field_0x405 = 0x48;
        wk->field_0x406 = 0x49;
        wk->field_0x407 = 0x4A;
        wk->field_0x408 = 0x4B;
        wk->field_0x409 = 0x4C;
        wk->field_0x40a = 0x4D;
        wk->field_0x40b = 0x4E;
        wk->field_0x40c = 0x5B;
        wk->field_0x40d = 0xB5;
        wk->field_0x40e = 0x15;
        break;
    case 1:
        wk->field_0x3fc = 0x1E;
        wk->field_0x3fd = 0x1F;
        wk->field_0x3fe = 0x20;
        wk->field_0x3ff = 0x21;
        wk->field_0x400 = 0x22;
        wk->field_0x401 = 0x23;
        wk->field_0x402 = 0x24;
        wk->field_0x403 = 0x27;
        wk->field_0x404 = 0x51;
        wk->field_0x405 = 0x52;
        wk->field_0x406 = 0x53;
        wk->field_0x407 = 0x54;
        wk->field_0x408 = 0x55;
        wk->field_0x409 = 0x56;
        wk->field_0x40a = 0x57;
        wk->field_0x40b = 0x58;
        wk->field_0x40c = 0x5C;
        wk->field_0x40d = 0xB6;
        wk->field_0x40e = 0x1D;
        break;
    case 2:
        wk->field_0x3fc = 0x2E;
        wk->field_0x3fd = 0x2F;
        wk->field_0x3fe = 0x30;
        wk->field_0x3ff = 0x31;
        wk->field_0x400 = 0x32;
        wk->field_0x401 = 0x33;
        wk->field_0x402 = 0x34;
        wk->field_0x403 = 0x29;
        wk->field_0x404 = 0x65;
        wk->field_0x405 = 0x66;
        wk->field_0x406 = 0x67;
        wk->field_0x407 = 0x68;
        wk->field_0x408 = 0x69;
        wk->field_0x409 = 0x6A;
        wk->field_0x40a = 0x6B;
        wk->field_0x40b = 0x6C;
        wk->field_0x40c = 0x5D;
        wk->field_0x40d = 0xB7;
        wk->field_0x40e = 0x2D;
        break;
    case 3:
        wk->field_0x3fc = 0x36;
        wk->field_0x3fd = 0x37;
        wk->field_0x3fe = 0x38;
        wk->field_0x3ff = 0x39;
        wk->field_0x400 = 0x3A;
        wk->field_0x401 = 0x3B;
        wk->field_0x402 = 0x3C;
        wk->field_0x403 = 0x2B;
        wk->field_0x404 = 0x6F;
        wk->field_0x405 = 0x70;
        wk->field_0x406 = 0x71;
        wk->field_0x407 = 0x72;
        wk->field_0x408 = 0x73;
        wk->field_0x409 = 0x74;
        wk->field_0x40a = 0x75;
        wk->field_0x40b = 0x76;
        wk->field_0x40c = 0x5E;
        wk->field_0x40d = 0xB8;
        wk->field_0x40e = 0x35;
        break;
    }
    if (em->field_0x11d == 6) {
        wk->field_0x3fc = 0xE;
    }
}

static void Em10WeaponInit(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    wk->wep_type = 0;
    wk->wep2_type = 0;
    wk->wep = NULL;
    wk->wep2 = NULL;
    if (em->field_0x11d == 0xA) {
        return;
    }
    if (em->field_0x11d == 0xD) {
        return;
    }
    if (em->field_0x11d == 2) {
        return;
    }
    if ((em->field_0x4ac & 0x40000000) && (wk->wep == NULL)) {
        if (wk->field_0x3fb == 0) {
            if ((wk->field_0x1b0 != 0) && (wk->field_0x1b4 != 0)) {
                wk->wep_type = 5;
            }
        } else {
            wk->wep_type = 0xC;
        }
    }
    if ((wk->field_0x218 != 0) && (wk->field_0x21c != 0) && (em->field_0x4ac & 0x4000000) && (wk->wep == NULL)) {
        if (wk->field_0x3fb == 2) {
            wk->wep_type = 0xF;
        } else {
            wk->wep_type = 6;
        }
    }
    if ((wk->field_0x1a8 != 0) && (wk->field_0x1ac != 0) && (wk->field_0x3fb == 0) && (em->field_0x4ac & 0x80000000) && (wk->wep == NULL)) {
        wk->wep_type = 1;
    }
    if ((wk->field_0x208 != 0) && (wk->field_0x20c != 0) && (em->field_0x4ac & 0x20000000) && (wk->wep == NULL)) {
        if (wk->field_0x3fb == 0) {
            if (!(em->field_0x4ac & 0x2000)) {
                wk->wep_type = 2;
            }
        } else {
            em->field_0x4ac &= ~0x2000;
            wk->wep_type = 0xB;
        }
    }
    if ((wk->field_0x200 != 0) && (wk->field_0x204 != 0) && (em->field_0x4ac & 0x8000000) && (wk->wep == NULL) && !(em->field_0x4ac & 0x2000)) {
        if (wk->field_0x3fb == 2) {
            wk->wep_type = 2;
        } else {
            wk->wep_type = 3;
        }
    }
    if ((wk->field_0x238 != 0) && (wk->field_0x23c != 0) && (em->field_0x4ac & 0x4000) && (wk->wep == NULL) && !(em->field_0x4ac & 0x2000)) {
        wk->wep_type = 0xA;
    }
    if ((wk->field_0x210 != 0) && (wk->field_0x214 != 0) && (em->field_0x4ac & 0x10000000) && (wk->wep == NULL)) {
        wk->wep_type = 4;
    }
    if ((wk->field_0x220 != 0) && (wk->field_0x224 != 0) && (em->field_0x4ac & 0x800) && (wk->wep == NULL)) {
        if (wk->field_0x3fb == 2) {
            wk->wep_type = 0x10;
        } else {
            wk->wep_type = 7;
        }
    }
    if ((wk->field_0x228 != 0) && (wk->field_0x22c != 0) && (em->field_0x11d == 6)) {
        em->field_0x4ac |= 0x1A000;
    }
    if ((em->field_0x4ac & 0x8000) && (wk->wep == NULL)) {
        wk->field_0x3ea = 2;
        if (!(em->field_0x4ac & 0x2000)) {
            wk->wep_type = 8;
        }
    }
    if ((em->field_0x4ac & 0x20000) && (wk->wep == NULL)) {
        if (!(em->field_0x4ac & 0x2000)) {
            wk->wep_type = 9;
        }
        em->field_0x4ac &= ~0x100000;
    }
    wk->wep = Em10CreateWeapon(em, wk->wep_type);
    if (wk->wep == NULL) {
        wk->wep_type = 0;
    }
    Em10WeaponParent(em);
    Em10Weapon2Init(em);
}

static void Em10PartsInit(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cModelInfo* info;
    Vec pos;
    Vec ang;

    wk->field_0x24c = NULL;
    wk->field_0x3e9 = 0;
    wk->field_0x250 = NULL;
    wk->field_0x274 = NULL;
    wk->field_0x278 = NULL;
    wk->field_0x27c = NULL;
    wk->field_0x280 = NULL;
    wk->field_0x284 = NULL;
    wk->field_0x288 = NULL;
    wk->field_0x28c = NULL;
    wk->field_0x290 = NULL;
    wk->field_0x294 = NULL;
    if (em->field_0x11d == 10) {
        return;
    }
    if (em->field_0x11d == 13) {
        return;
    }
    switch (em->field_0x11d) {
    case 0:
    default:
        if (wk->field_0x1d4 && wk->field_0x1d8 && (em->field_0x4ac & 0x800000) && wk->field_0x24c == NULL) {
            pos.x = 0.0f;
            pos.y = 125.7f;
            pos.z = 20.0f;
            ang.x = 0.0f;
            ang.y = 0.0f;
            ang.z = 0.0f;
            wk->field_0x24c = SetObj12(wk->field_0x1d4, wk->field_0x1d8, &pos, &ang);
            if (wk->field_0x24c) {
                wk->field_0x24c->setParent(em, 4, 1);
                wk->field_0x3e9 = 1;
            }
        }
        if (wk->field_0x1d4 && wk->field_0x1dc && (em->field_0x4ac & 0x80000) && wk->field_0x24c == NULL) {
            pos.x = 0.0f;
            pos.y = 125.7f;
            pos.z = 20.0f;
            ang.x = 0.0f;
            ang.y = 0.0f;
            ang.z = 0.0f;
            wk->field_0x24c = SetObj12(wk->field_0x1d4, wk->field_0x1dc, &pos, &ang);
            if (wk->field_0x24c) {
                wk->field_0x24c->setParent(em, 4, 1);
                wk->field_0x3e9 = 2;
            }
        }
        if (wk->field_0x1e0 && wk->field_0x1e4 && (em->field_0x4ac & 0x400000) && wk->field_0x24c == NULL) {
            pos.x = 0.0f;
            pos.y = 5.0f;
            pos.z = 0.0f;
            ang.x = 0.0f;
            ang.y = 0.0f;
            ang.z = 0.0f;
            wk->field_0x24c = SetObj12(wk->field_0x1e0, wk->field_0x1e4, &pos, &ang);
            if (wk->field_0x24c) {
                wk->field_0x24c->setParent(em, 4, 1);
                wk->field_0x3e9 = 3;
            }
        }
        if (wk->field_0x1e0 && wk->field_0x1e8 && (em->field_0x4ac & 0x40000) && wk->field_0x24c == NULL) {
            pos.x = 0.0f;
            pos.y = 5.0f;
            pos.z = 0.0f;
            ang.x = 0.0f;
            ang.y = 0.0f;
            ang.z = 0.0f;
            wk->field_0x24c = SetObj12(wk->field_0x1e0, wk->field_0x1e8, &pos, &ang);
            if (wk->field_0x24c) {
                wk->field_0x24c->setParent(em, 4, 1);
                wk->field_0x3e9 = 4;
            }
        }
        if (wk->field_0x1ec && wk->field_0x1f0 && (em->field_0x4ac & 0x200) && wk->field_0x24c == NULL) {
            pos.x = 0.0f;
            pos.y = 87.0f;
            pos.z = 11.0f;
            ang.x = 0.0f;
            ang.y = 0.0f;
            ang.z = 0.0f;
            wk->field_0x24c = SetObj12(wk->field_0x1ec, wk->field_0x1f0, &pos, &ang);
            if (wk->field_0x24c) {
                wk->field_0x24c->setParent(em, 4, 1);
                wk->field_0x3e9 = 5;
            }
        }
        if (wk->field_0x1ec && wk->field_0x1f4 && (em->field_0x4ac & 0x100) && wk->field_0x24c == NULL) {
            pos.x = 0.0f;
            pos.y = 87.0f;
            pos.z = 11.0f;
            ang.x = 0.0f;
            ang.y = 0.0f;
            ang.z = 0.0f;
            wk->field_0x24c = SetObj12(wk->field_0x1ec, wk->field_0x1f4, &pos, &ang);
            if (wk->field_0x24c) {
                wk->field_0x24c->setParent(em, 4, 1);
                wk->field_0x3e9 = 6;
            }
        }
        if (wk->field_0x1f8 && wk->field_0x1fc && (em->field_0x4ac & 0x200000)) {
            pos.x = 0.0f;
            pos.y = 54.71f;
            pos.z = 72.73f;
            ang.x = 0.0f;
            ang.y = 0.0f;
            ang.z = 0.0f;
            wk->field_0x250 = SetObj12(wk->field_0x1f8, wk->field_0x1fc, &pos, &ang);
            if (wk->field_0x250) {
                wk->field_0x250->setParent(em, 4, 1);
            }
        }
        if (wk->field_0x160 && wk->field_0x164 && (em->field_0x4ac & 0x400000)) {
            info = ModInfoMgr.create(wk->field_0x160, wk->field_0x164);
            em->addModel(info);
            wk->field_0x278 = info;
        }
        if (wk->field_0x160 && wk->field_0x168 && (em->field_0x4ac & 0x40000)) {
            info = ModInfoMgr.create(wk->field_0x160, wk->field_0x168);
            em->addModel(info);
            wk->field_0x278 = info;
        }
        break;
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 13:
        if ((em->field_0x4ac & 0x40002) && !(em->field_0x4ac & 0x81000)) {
            em->field_0x4ac |= 0x80000;
        }
        if (em->field_0x4ac & 0x300) {
            em->field_0x4ac &= ~0x80000;
            em->field_0x4ac |= 0x1000;
        }
        if ((em->field_0x4ac & 0x80000) && wk->field_0x16c && wk->field_0x104) {
            info = ModInfoMgr.create(wk->field_0x16c, wk->field_0x104);
            em->addModel(info);
            wk->field_0x274 = info;
        }
        if ((em->field_0x4ac & 0x1000) && wk->field_0x170 && wk->field_0x104) {
            info = ModInfoMgr.create(wk->field_0x170, wk->field_0x104);
            em->addModel(info);
            wk->field_0x274 = info;
            if (wk->field_0x260) {
                wk->field_0x260->be_flag &= ~8;
            }
            em->field_0x4ac &= ~0x204000;
        }
        if ((em->field_0x4ac & 0x800000) && wk->field_0x174 && wk->field_0x178) {
            info = ModInfoMgr.create(wk->field_0x174, wk->field_0x178);
            em->addModel(info);
            wk->field_0x27c = info;
        }
        if ((em->field_0x4ac & 0x400000) && wk->field_0x17c && wk->field_0x180) {
            info = ModInfoMgr.create(wk->field_0x17c, wk->field_0x180);
            em->addModel(info);
            wk->field_0x280 = info;
        }
        if ((em->field_0x4ac & 0x40000) && wk->field_0x184 && wk->field_0x188) {
            info = ModInfoMgr.create(wk->field_0x184, wk->field_0x188);
            em->addModel(info);
            wk->field_0x284 = info;
        }
        if ((em->field_0x4ac & 2) && wk->field_0x284 == NULL && wk->field_0x184) {
            info = ModInfoMgr.create(wk->field_0x184, (u32)EmMotion(em, 544));
            em->addModel(info);
            wk->field_0x284 = info;
        }
        if ((em->field_0x4ac & 0x200) && wk->field_0x18c && wk->field_0x190) {
            info = ModInfoMgr.create(wk->field_0x18c, wk->field_0x190);
            em->addModel(info);
            wk->field_0x288 = info;
            if (wk->field_0x260) {
                wk->field_0x260->be_flag &= ~8;
            }
        }
        if ((em->field_0x4ac & 0x100) && wk->field_0x194 && wk->field_0x198) {
            info = ModInfoMgr.create(wk->field_0x194, wk->field_0x198);
            em->addModel(info);
            wk->field_0x28c = info;
        }
        if ((em->field_0x4ac & 0x200000) && wk->field_0x19c && wk->field_0x1a0) {
            info = ModInfoMgr.create(wk->field_0x19c, wk->field_0x1a0);
            em->addModel(info);
            wk->field_0x290 = info;
        }
        if ((em->field_0x4ac & 0x4000) && wk->field_0x290 == NULL && wk->field_0x19c && wk->field_0x1a4) {
            info = ModInfoMgr.create(wk->field_0x19c, wk->field_0x1a4);
            em->addModel(info);
            wk->field_0x290 = info;
        }
        break;
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 23:
    case 24:
        if ((em->field_0x4ac & 0x800000) && wk->field_0x24c == NULL) {
            pos.x = 0.0f;
            pos.y = 80.0f;
            pos.z = 0.0f;
            ang.x = 0.0f;
            ang.y = 0.0f;
            ang.z = 0.0f;
            wk->field_0x24c = SetObj12((u32)EmMotion(em, 613), (u32)EmMotion(em, 614), &pos, &ang);
            if (wk->field_0x24c) {
                wk->field_0x24c->setParent(em, 4, 1);
                wk->field_0x3e9 = 9;
            }
        }
        if ((em->field_0x4ac & 0x200000) && wk->field_0x24c == NULL) {
            pos.x = 0.0f;
            pos.y = 80.0f;
            pos.z = 0.0f;
            ang.x = 0.0f;
            ang.y = 0.0f;
            ang.z = 0.0f;
            wk->field_0x24c = SetObj12((u32)EmMotion(em, 610), (u32)EmMotion(em, 611), &pos, &ang);
            if (wk->field_0x24c) {
                wk->field_0x24c->setParent(em, 4, 1);
                wk->field_0x3e9 = 9;
            }
        }
        if ((em->field_0x4ac & 0x80000) && wk->field_0x24c == NULL) {
            pos.x = 0.0f;
            pos.y = 80.0f;
            pos.z = 0.0f;
            ang.x = 0.0f;
            ang.y = 0.0f;
            ang.z = 0.0f;
            wk->field_0x24c = SetObj12((u32)EmMotion(em, 610), (u32)EmMotion(em, 611), &pos, &ang);
            if (wk->field_0x24c) {
                wk->field_0x24c->setParent(em, 4, 1);
                wk->field_0x3e9 = 9;
            }
        }
        if (em->field_0x4ac & 0x200) {
            info = ModInfoMgr.create((u32)EmMotion(em, 591), (u32)EmMotion(em, 592));
            em->addModel(info);
            wk->field_0x288 = info;
            if (wk->field_0x260) {
                wk->field_0x260->be_flag &= ~8;
            }
        }
        if (em->field_0x4ac & 0x100) {
            info = ModInfoMgr.create((u32)EmMotion(em, 579), (u32)EmMotion(em, 580));
            em->addModel(info);
            wk->field_0x284 = info;
        }
        if ((em->field_0x4ac & 2) && wk->field_0x284 == NULL) {
            info = ModInfoMgr.create((u32)EmMotion(em, 581), wk->field_0x104);
            em->addModel(info);
            wk->field_0x284 = info;
        }
        if ((em->field_0x4ac & 0x40000) && wk->field_0x274 == NULL) {
            info = ModInfoMgr.create((u32)EmMotion(em, 573), (u32)EmMotion(em, 574));
            em->addModel(info);
            wk->field_0x274 = info;
        }
        if ((em->field_0x4ac & 0x4000) && wk->field_0x274 == NULL) {
            info = ModInfoMgr.create((u32)EmMotion(em, 575), (u32)EmMotion(em, 576));
            em->addModel(info);
            wk->field_0x274 = info;
        }
        if ((em->field_0x4ac & 0x1000) && wk->field_0x274 == NULL) {
            info = ModInfoMgr.create((u32)EmMotion(em, 577), (u32)EmMotion(em, 578));
            em->addModel(info);
            wk->field_0x274 = info;
        }
        break;
    case 2:
        pos.x = 0.0f;
        pos.y = 155.38f;
        pos.z = 23.4f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        wk->field_0x24c = SetObj12((u32)EmMotion(em, 607), (u32)EmMotion(em, 608), &pos, &ang);
        if (wk->field_0x24c) {
            wk->field_0x24c->setParent(em, 4, 1);
            wk->field_0x3e9 = 10;
        }
    }
}

static cEmWep* Em10CreateWeapon(cEm10* em, u8 type)
{
    EM10_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;
    cEmWep* wep = NULL;

    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    switch (type) {
    case 0:
    default:
        break;
    case 1:
        if (wk->field_0x1a8 && wk->field_0x1ac) {
            wep = SetWeapon(wk->field_0x1a8, wk->field_0x1ac, &pos, &ang, 0);
        }
        break;
    case 2:
        if (wk->field_0x3fb == 2) {
            if (wk->field_0x200 && wk->field_0x204) {
                wep = SetWeapon(wk->field_0x200, wk->field_0x204, &pos, &ang, 0);
            }
        } else {
            if (wk->field_0x208 && wk->field_0x20c) {
                wep = SetWeapon(wk->field_0x208, wk->field_0x20c, &pos, &ang, 0);
            }
        }
        break;
    case 11:
        if (wk->field_0x208 && wk->field_0x20c) {
            wep = SetWeapon(wk->field_0x208, wk->field_0x20c, &pos, &ang, 0);
            if (wep) {
                wep->setCloth(em);
            }
        }
        break;
    case 3:
        if (wk->field_0x200 && wk->field_0x204) {
            wep = SetWeapon(wk->field_0x200, wk->field_0x204, &pos, &ang, 0);
        }
        break;
    case 10:
        if (wk->field_0x238 && wk->field_0x23c) {
            wep = SetWeapon(wk->field_0x238, wk->field_0x23c, &pos, &ang, 0);
        }
        break;
    case 4:
        if (wk->field_0x210 && wk->field_0x214) {
            wep = SetWeapon(wk->field_0x210, wk->field_0x214, &pos, &ang, 0);
        }
        break;
    case 5:
        if (wk->field_0x1b0 && wk->field_0x1b4) {
            wep = SetWeapon(wk->field_0x1b0, wk->field_0x1b4, &pos, &ang, 0);
        }
        break;
    case 6:
        if (wk->field_0x218 && wk->field_0x21c) {
            wep = SetWeapon(wk->field_0x218, wk->field_0x21c, &pos, &ang, 0);
        }
        break;
    case 15:
        if (wk->field_0x218 && wk->field_0x21c) {
            wep = SetWeapon(wk->field_0x218, wk->field_0x21c, &pos, &ang, 0);
            if (wep) {
                wep->setEffAlways(0xD1, 0);
                wep->setSeAlways(8, 0x60, em->id, 0x13);
            }
        }
        break;
    case 7:
        if (wk->field_0x220 && wk->field_0x224) {
            wep = SetWeapon(wk->field_0x220, wk->field_0x224, &pos, &ang, 0);
        }
        break;
    case 16:
        if (wk->field_0x220 && wk->field_0x224) {
            wep = SetWeapon(wk->field_0x220, wk->field_0x224, &pos, &ang, 0);
        }
        break;
    case 8:
        if (wk->field_0x228 && wk->field_0x22c) {
            wep = SetWeapon(wk->field_0x228, wk->field_0x22c, &pos, &ang, 0);
        }
        break;
    case 12:
        wep = SetWeapon((u32)EmMotion(em, 396), (u32)EmMotion(em, 397), &pos, &ang, 0);
        break;
    case 9:
        wep = SetWeapon((u32)EmMotion(em, 162), (u32)EmMotion(em, 163), &pos, &ang, 0);
        break;
    }
    if (wep) {
        Em10WeaponSeSet(em, wep, type);
        switch (type) {
        case 4:
        case 5:
        case 8:
        case 11:
        case 12:
            break;
        default:
        case 6:
        case 7:
        case 9:
        case 10:
            wep->be_flag |= 0x4000;
            break;
        }
    }
    return wep;
}

static void Em10WeaponParent(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;

    if (wk->wep == NULL) {
        return;
    }
    switch (wk->wep_type) {
    case 0:
    default:
        return;
    case 1:
        pos.x = -843.58f;
        pos.y = 5.81f;
        pos.z = 866.87f;
        ang.x = 0.0f;
        ang.y = RAD(-41.0625f);
        ang.z = 0.0f;
        break;
    case 6:
        pos.x = -403.0f;
        pos.y = -120.94f;
        pos.z = 296.24f;
        ang.x = 0.0f;
        ang.y = RAD(-42.125f);
        ang.z = 0.0f;
        wk->wep->setEffAlways(0x10, 0x49);
        break;
    case 5:
        pos.x = -80.0f;
        pos.y = -35.0f;
        pos.z = -10.0f;
        ang.x = 0.0f;
        ang.y = RAD(-120.0f);
        ang.z = 0.0f;
        break;
    case 2:
    case 3:
    case 7:
    case 9:
    case 10:
    case 15:
    case 16:
        pos.x = -313.85f;
        pos.y = -21.2f;
        pos.z = 102.21f;
        ang.x = 0.0f;
        ang.y = RAD(-59.6f);
        ang.z = 0.0f;
        break;
    case 11:
        pos.x = -86.0f;
        pos.y = -28.0f;
        pos.z = -6.0f;
        ang.x = 0.0f;
        ang.y = RAD(-45.0f);
        ang.z = 0.0f;
        break;
    case 4:
        pos.x = -304.24f;
        pos.y = -17.86f;
        pos.z = -57.43f;
        ang.x = RAD(85.0f);
        ang.y = 0.0f;
        ang.z = RAD(-90.0f);
        break;
    case 8:
        pos.x = -384.25f;
        pos.y = -24.01f;
        pos.z = 17.94f;
        ang.x = RAD(90.0f);
        ang.y = 0.0f;
        ang.z = RAD(-90.0f);
        wk->field_0x3ea = 2;
        break;
    case 12:
        pos.x = 220.0f;
        pos.y = 120.0f;
        pos.z = 25.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        wk->field_0x3ea = 2;
        break;
    case 13:
        pos.x = -540.0f;
        pos.y = -25.0f;
        pos.z = 5.0f;
        ang.x = 0.0f;
        ang.y = RAD(-90.0f);
        ang.z = 0.0f;
        break;
    case 14:
        pos.x = -199.0f;
        pos.y = -27.0f;
        pos.z = 459.0f;
        ang.x = 0.0f;
        ang.y = RAD(-15.0f);
        ang.z = 0.0f;
        break;
    }
    if (em->field_0x4ac & 0x1000000) {
        switch (wk->wep_type) {
        case 1:
            pos.x *= -1.0f;
            ang.y *= -1.0f;
            ang.z *= -1.0f;
            break;
        case 4:
            em->field_0x4ac &= ~0x1000000;
            break;
        case 6:
            em->field_0x4ac &= ~0x1000000;
            break;
        case 8:
            pos.x *= -1.0f;
            ang.y *= -1.0f;
            ang.z *= -1.0f;
            break;
        case 12:
            pos.x *= -1.0f;
            ang.y *= -1.0f;
            ang.z *= -1.0f;
            break;
        default:
            pos.x *= -1.0f;
            ang.z = ang.z * -1.0f + PI;
            break;
        }
    }
    wk->wep->pos = pos;
    wk->wep->ang = ang;
    if (em->field_0x4ac & 0x1000000) {
        wk->wep->setParent(em, 16, 0);
    } else {
        wk->wep->setParent(em, 10, 0);
    }
}

static void Em10Weapon2Init(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;

    if (wk->wep2) {
        return;
    }
    if (!(em->field_0x4ac & 0x2000)) {
        return;
    }
    if (em->field_0x4ac & 0x20000000) {
        if (wk->field_0x3fb == 0) {
            wk->wep2_type = 2;
        } else {
            wk->wep2_type = 11;
        }
    }
    if (em->field_0x4ac & 0x8000000) {
        if (wk->field_0x3fb == 2) {
            wk->wep2_type = 2;
        } else {
            wk->wep2_type = 3;
        }
    }
    if (em->field_0x4ac & 0x4000) {
        wk->wep2_type = 10;
    }
    if (em->field_0x4ac & 0x8000) {
        wk->wep2_type = 8;
    }
    if (em->field_0x4ac & 0x20000) {
        wk->wep2_type = 9;
    }
    wk->wep2 = Em10CreateWeapon(em, wk->wep2_type);
    if (wk->wep2 == NULL) {
        wk->wep2_type = 0;
        return;
    }
    if (em->field_0x11d == 6) {
        wk->wep2->setTransMode(0);
    }
    if (em->field_0x4ac & 0x1000000) {
        pos.x = -140.0f;
        pos.y = -30.0f;
        pos.z = -150.0f;
        ang.x = RAD(-90.0f);
        ang.y = 0.0f;
        ang.z = RAD(72.0f);
    } else {
        pos.x = 140.0f;
        pos.y = -30.0f;
        pos.z = -150.0f;
        ang.x = RAD(90.0f);
        ang.y = 0.0f;
        ang.z = RAD(108.0f);
    }
    wk->wep2->pos = pos;
    wk->wep2->ang = ang;
    wk->wep2->setParent(em, 0x11, 0);
}

static void Em10WeaponSeSet(cEm10* em, cEmWep* wep, u8 type)
{
    if (wep == NULL) {
        return;
    }
    switch (type) {
    case 0:
        return;
    default:
    case 2:
    case 3:
    case 4:
    case 5:
    case 10:
    case 11:
    case 13:
    case 14:
    case 15:
    case 16:
        wep->setSeDamage(8, 0x3F, em->id);
        wep->setSeHit(8, 0xB, em->id);
        wep->setSeFall(8, 0x40, em->id);
        wep->setSeThrow(8, 0x45, em->id, 4);
        wep->setEffDamage(0, 0x18);
        wep->setEffHit(0x10, 0xB);
        wep->setEffWater(1, 0x37);
        break;
    case 7:
        wep->setSeDamage(8, 0x3F, em->id);
        wep->setSeHit(8, 0x46, em->id);
        wep->setSeFall(8, 0x43, em->id);
        wep->setSeThrow(8, 0x42, em->id, 4);
        wep->setEffDamage(0, 0x18);
        wep->setEffHit(0x10, 0xB);
        wep->setEffWater(1, 0x37);
        break;
    case 9:
        break;
    case 1:
    case 6:
        wep->setSeDamage(8, 0x3F, em->id);
        wep->setSeHit(8, 0xB, em->id);
        wep->setSeFall(8, 0x41, em->id);
        wep->setSeThrow(8, 0x45, em->id, 4);
        wep->setEffDamage(0, 0x18);
        wep->setEffHit(0x10, 0xB);
        wep->setEffWater(1, 0x37);
        break;
    case 8:
        wep->setSeDamage(8, 0x3F, em->id);
        wep->setSeHit(8, 0xB, em->id);
        wep->setSeFall(8, 0x41, em->id);
        wep->setSeThrow(8, 0x45, em->id, 4);
        wep->setEffDamage(0, 0x18);
        wep->setEffHit(0x10, 0xB);
        wep->setEffWater(1, 0x37);
        break;
    case 12:
        wep->setSeDamage(8, 0x3F, em->id);
        wep->setSeHit(8, 0xB, em->id);
        wep->setSeFall(8, 0x41, em->id);
        wep->setSeThrow(8, 0x45, em->id, 4);
        wep->setEffDamage(0, 0x18);
        wep->setEffHit(0x10, 0xB);
        wep->setEffWater(1, 0x37);
        break;
    }
}

static void Em10ShieldInit(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;
    cEmShield* shield;

    wk->shield = NULL;
    if (wk->field_0x3fb == 0) {
        return;
    }
    if (!(em->field_0x4ac & 0x80000000)) {
        return;
    }
    if (em->field_0x11d == 10) {
        return;
    }
    if (em->field_0x11d == 13) {
        return;
    }
    if (em->field_0x11d == 2) {
        return;
    }
    if (em->field_0x11d == 22) {
        return;
    }
    if (em->field_0x11d == 24) {
        return;
    }
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    shield = SetShield((u32)EmMotion(em, 355), (u32)EmMotion(em, 356), &pos, &ang);
    if (shield == NULL) {
        return;
    }
    pos.x = -237.0f;
    pos.y = 0.02f;
    pos.z = 14.0f;
    ang.x = 0.0f;
    ang.y = RAD(-90.0f);
    ang.z = 0.0f;
    if (em->field_0x4ac & 0x1000000) {
        pos.x *= -1.0f;
        ang.y = RAD(90.0f);
    }
    shield->pos = pos;
    shield->ang = ang;
    if (em->field_0x4ac & 0x1000000) {
        shield->setParent(em, 10, 0);
    } else {
        shield->setParent(em, 16, 0);
    }
    wk->shield = shield;
}

static void Em10SetHandModel(cEm10* em, u32 type)
{
    EM10_WORK* wk = &em->wk;
    cModelInfo* info;
    u32 right;
    u32 left;

    if (em->field_0x11d == 10) {
        return;
    }
    if (em->field_0x11d == 13) {
        return;
    }
    if (em->field_0x11d == 2) {
        return;
    }
    if (em->field_0x11d == 22) {
        return;
    }
    if (em->field_0x11d == 24) {
        return;
    }
    if (wk->wep) {
        type = 3;
    }
    if (wk->field_0x258 && wk->field_0x25c && wk->field_0x3e2 == type) {
        if (wk->field_0x3e2 == 0 && wk->wep) {
        } else {
            return;
        }
    }
    switch (type) {
    default:
    case 0:
        right = wk->field_0x11c;
        left = wk->field_0x130;
        break;
    case 1:
        right = wk->field_0x120;
        left = wk->field_0x134;
        break;
    case 2:
        if (em->field_0x4ac & 0x1000000) {
            right = wk->field_0x11c;
            left = wk->field_0x138;
        } else {
            right = wk->field_0x124;
            left = wk->field_0x130;
        }
        break;
    }
    if (wk->wep) {
        if (em->field_0x4ac & 0x1000000) {
            left = wk->field_0x13c;
        } else {
            right = wk->field_0x128;
        }
        if (wk->wep_type == 1 || wk->wep_type == 4) {
            right = wk->field_0x128;
            left = wk->field_0x13c;
        }
        if (wk->wep_type == 6) {
            left = wk->field_0x140;
        }
    }
    if (wk->wep_type == 12) {
        right = (u32)EmMotion(em, 398);
    }
    info = ModInfoMgr.create(right, wk->field_0x104);
    if (info) {
        if (wk->field_0x258) {
            em->swapModelInfo(wk->field_0x258->model_data, info);
        } else {
            em->addModel(info);
        }
        wk->field_0x258 = info;
    }
    info = ModInfoMgr.create(left, wk->field_0x104);
    if (info) {
        if (wk->field_0x25c) {
            em->swapModelInfo(wk->field_0x25c->model_data, info);
        } else {
            em->addModel(info);
        }
        wk->field_0x25c = info;
    }
    wk->field_0x3e2 = type;
}

void cEm10::setHand(u32 hand, u32 type)
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;
    cModelInfo* info;
    u32 right;
    u32 left;

    if (type == 10) {
        return;
    }
    if (type == 13) {
        return;
    }
    if (type == 2) {
        return;
    }
    if (type == 22) {
        return;
    }
    if (type == 24) {
        return;
    }
    if (wk->field_0x258 && wk->field_0x25c && wk->field_0x3e2 == type) {
        return;
    }
    switch (type) {
    default:
    case 0:
        right = wk->field_0x11c;
        left = wk->field_0x130;
        break;
    case 1:
        right = wk->field_0x120;
        left = wk->field_0x134;
        break;
    case 2:
        right = wk->field_0x124;
        left = wk->field_0x138;
        break;
    case 3:
        right = wk->field_0x128;
        left = wk->field_0x13c;
        if (wk->wep_type == 6) {
            left = wk->field_0x140;
        }
        if (wk->wep_type == 6) {
            right = wk->field_0x12c;
            left = wk->field_0x13c;
        }
        break;
    }
    if (hand) {
        info = ModInfoMgr.create(right, wk->field_0x104);
        if (info) {
            if (wk->field_0x258) {
                em->swapModelInfo(wk->field_0x258->model_data, info);
            } else {
                em->addModel(info);
            }
            wk->field_0x258 = info;
        }
    } else {
        info = ModInfoMgr.create(left, wk->field_0x104);
        if (info) {
            if (wk->field_0x25c) {
                em->swapModelInfo(wk->field_0x25c->model_data, info);
            } else {
                em->addModel(info);
            }
            wk->field_0x25c = info;
        }
    }
}

static void Em10SetFaceModel(cEm10* em, u32 type)
{
    EM10_WORK* wk = &em->wk;
    cModelInfo* info;
    u32 face;

    if (em->field_0x11d == 10) {
        return;
    }
    if (em->field_0x11d == 13) {
        return;
    }
    if (em->field_0x11d == 2) {
        return;
    }
    if (em->field_0x11d == 22) {
        return;
    }
    switch (type) {
    default:
    case 0:
        face = wk->field_0x10c;
        break;
    case 1:
        if (wk->field_0x3fb == 1 && em->hp > 0) {
            if ((Rnd() & 3) && !(em->field_0x4ac & 0x204000)) {
                cParts* parts = em->getPartsPtr(0x24);
                parts->ang.x = RAD(-40.0f);
                face = wk->field_0x114;
            } else {
                face = wk->field_0x110;
            }
        } else {
            face = wk->field_0x110;
        }
        break;
    }
    info = ModInfoMgr.create(face, wk->field_0x118);
    if (info) {
        if (wk->field_0x260) {
            em->swapModelInfo(wk->field_0x260->model_data, info);
        } else {
            em->addModel(info);
        }
        wk->field_0x260 = info;
        wk->field_0x260->be_flag |= 8;
    }
}

static void Em10SetBodyModel(cEm10* em, u32 type)
{
    EM10_WORK* wk = &em->wk;
    cModelInfo* info;
    u32 body;

    if (em->field_0x11d != 6) {
        return;
    }
    switch (type) {
    default:
    case 0:
        body = wk->field_0x150;
        break;
    case 1:
        body = wk->field_0x14c;
        break;
    }
    info = ModInfoMgr.create(body, wk->field_0x148);
    if (info) {
        if (wk->field_0x268) {
            em->swapModelInfo(wk->field_0x268->model_data, info);
        } else {
            em->addModel(info);
        }
        wk->field_0x268 = info;
    }
}

static void Em10DispSubModel(cEm10* em, u32 disp)
{
    EM10_WORK* wk = &em->wk;
    cModelInfo* info;
    u32 model;

    if (em->field_0x11d != 6) {
        return;
    }
    if (wk->field_0x26c == NULL) {
        model = wk->field_0x154;
        info = ModInfoMgr.create(model, wk->field_0x104);
        if (info) {
            em->addModel(info);
        }
        wk->field_0x26c = info;
    }
    if (disp == 0) {
        wk->field_0x26c->be_flag &= ~8;
    } else {
        wk->field_0x26c->be_flag |= 8;
    }
}

static void Em10HeadModelInit(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (wk->wep_type != 4) {
        return;
    }
    if (wk->field_0x158 == 0) {
        return;
    }
    if (wk->field_0x15c == 0) {
        return;
    }
    cModelInfo* info = ModInfoMgr.create(wk->field_0x158, wk->field_0x15c);
    if (info) {
        if (wk->field_0x270) {
            em->swapModelInfo(wk->field_0x270->model_data, info);
        } else {
            em->addModel(info);
        }
        wk->field_0x270 = info;
    }
    if (em->field_0x11d == 11 || em->field_0x11d == 12) {
        if (wk->field_0x260) {
            wk->field_0x260->be_flag &= ~8;
        }
        EstSet(em, -1, NULL, NULL, 0x10, 0x55, 0, 0, em, NULL);
    }
}

static u32 Em10GetFenceType(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (STA_CK(STATUS_FLAG_44)) {
        return 0;
    }
    if (wk->field_0x364 % 15 != 11) {
        return 0;
    }
    if (wk->field_0x340 == 0 && em->field_0x4ca == 5) {
        return 0;
    }
    Vec start;
    Vec end;
    Vec hit;
    Vec norm;
    start.x = 0.0f;
    start.y = 500.0f;
    start.z = 0.0f;
    end.x = 0.0f;
    end.y = 500.0f;
    end.z = 800.0f;
    PSMTXMultVec(em->field_0x10, &start, &start);
    PSMTXMultVec(em->field_0x10, &end, &end);
    int at = SatMgr.hitCheck(start, end, &hit, &norm, 0, 0);
    if (!(at & 0x20)) {
        return 0;
    }
    float ang = Vu0Atan2f(-norm.x, -norm.z);
    em->ang.y = ang;
    wk->field_0xa0 = em->pos;
    Mtx mat;
    Vec pos;
    Vec p0;
    Vec p1;
    int side = 0;
    PSMTXRotRad(mat, 'y', ang);
    TransMatrix(mat, em->pos);
    p0.x = 300.0f;
    p0.y = 1200.0f;
    p0.z = 0.0f;
    p1.x = 300.0f;
    p1.y = 1200.0f;
    p1.z = 800.0f;
    PSMTXMultVec(mat, &p0, &p0);
    PSMTXMultVec(mat, &p1, &p1);
    if (SatMgr.hitCheck(p0, p1, NULL, NULL, 0, 0x20)) {
        side |= 1;
    }
    p0.x = -300.0f;
    p0.y = 1200.0f;
    p0.z = 0.0f;
    p1.x = -300.0f;
    p1.y = 1200.0f;
    p1.z = 800.0f;
    PSMTXMultVec(mat, &p0, &p0);
    PSMTXMultVec(mat, &p1, &p1);
    if (SatMgr.hitCheck(p0, p1, NULL, NULL, 0, 0x20)) {
        side |= 2;
    }
    if (side == 3) {
        return 0;
    }
    if (side & 1) {
        pos.x = -300.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        PSMTXMultVec(mat, &pos, &wk->field_0xa0);
    }
    if (side & 2) {
        pos.x = 300.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        PSMTXMultVec(mat, &pos, &wk->field_0xa0);
    }
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 1000.0f;
    PSMTXMultVec(mat, &pos, &pos);
    float floor = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
    if (floor < em->pos.y - 500.0f) {
        return 2;
    } else {
        return 1;
    }
    return 1;
}

static bool Em10FenceCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (Em10GetFenceType(em)) {
    case 0:
    default:
        return false;
    case 1:
        em->r_no[0] = 1;
        em->r_no[1] = 0x3C;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    case 2:
        if ((em->field_0x4ac & 0x400) && wk->field_0x340 == 0) {
            return false;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0x43;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        return true;
    }
    return false;
}

static u32 Em10GetWindowType(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (wk->field_0x364 % 15 != 10) {
        return 0;
    }
    if (wk->field_0x340 == 0 && em->field_0x4ca == 5) {
        return 0;
    }
    Vec start;
    Vec end;
    Vec norm;
    Vec cross;
    u16 attr;
    start.x = 0.0f;
    start.y = 400.0f;
    start.z = 0.0f;
    end.x = 0.0f;
    end.y = 400.0f;
    end.z = 1000.0f;
    PSMTXMultVec(em->field_0x10, &start, &start);
    PSMTXMultVec(em->field_0x10, &end, &end);
    if (!ChkWindow(em, &start, &end, (FIELD_ID)1, &attr, &norm, &cross, &wk->window)) {
        return 0;
    }
    if (!wk->window->ChkEnableDamage()) {
        return 0;
    }
    Mtx mat;
    float ang = Vu0Atan2f(-norm.x, -norm.z);
    em->ang.y = ang;
    PSMTXRotRad(mat, 'y', ang);
    TransMatrix(mat, cross);
    start.x = 0.0f;
    start.y = 0.0f;
    start.z = -400.0f;
    PSMTXMultVec(mat, &start, &wk->field_0xa0);
    wk->field_0xa0.y = em->pos.y;
    Vec old = em->pos;
    Vec pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 1000.0f;
    PSMTXMultVec(mat, &pos, &pos);
    float floor = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
    if (floor < em->pos.y - 500.0f) {
        return 2;
    } else {
        if (!(attr & 1)) {
            if ((wk->flag & 0x4000) && wk->window) {
                wk->window->SetBreakAll(&em->pos, 0, cEmWindow::EspBreakType_0);
                wk->window = NULL;
                return 0;
            }
            if (!Em10OtherWaitCk(em)) {
                return 0;
            }
            return 3;
        } else {
            if (!EmRackCk(em, &em->pos, ang)) {
                if (!Em10OtherWaitCk(em)) {
                    return 0;
                }
                return 4;
            }
            if (!EmRackCk(em, &wk->field_0xa0, ang)) {
                if (!Em10OtherWaitCk(em)) {
                    return 0;
                }
                return 4;
            }
            return 1;
        }
    }
    return 0;
}

static bool Em10WindowCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (pG->stage == 1 && pG->room == 1 && (wk->flag & 0x800000)) {
        return false;
    }
    switch (Em10GetWindowType(em)) {
    case 0:
    default:
        return false;
    case 1:
        em->r_no[0] = 1;
        em->r_no[1] = 0x3C;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    case 2:
        em->r_no[0] = 1;
        em->r_no[1] = 0x43;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        return true;
    case 3:
        em->r_no[0] = 1;
        em->r_no[1] = 0x3F;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    case 4:
        em->r_no[0] = 1;
        em->r_no[1] = 0x3D;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

static bool Em10DoorCk(cEm10* em, u32 mode)
{
    EM10_WORK* wk = &em->wk;
    EM_DOOR_WORK* dw;
    cEmDoor* door;

    if (wk->field_0x364 % 15 != 9) {
        return false;
    }
    if (wk->field_0x3a8) {
        mode = 1;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        door = (cEmDoor*)EmMgr.fastAt(i);
        if (!door->isAlive()) {
            continue;
        }
        if (door->id != 0x51) {
            continue;
        }
        if (door->hp <= 0) {
            continue;
        }
        float dis = SQ_DIST(&em->pos, &door->pos);
        if (dis > 6250000.0f) {
            continue;
        }
        dw = &door->wk;
        Vec pos;
        float ang = Muku2(dw->base_ang, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang > RAD(45.0f) && ang < RAD(135.0f)) {
            continue;
        }
        PSMTXMultVec(dw->inv_mat, &em->pos, &pos);
        if (ang < RAD(90.0f)) {
            if (pos.z > 0.0f) {
                continue;
            }
            if (pos.z < -800.0f) {
                continue;
            }
        } else {
            if (pos.z < 0.0f) {
                continue;
            }
            if (pos.z > 800.0f) {
                continue;
            }
        }
        if (pos.x > dw->width) {
            continue;
        }
        if (pos.x < -dw->width) {
            continue;
        }
        if (pos.y > 500.0f) {
            continue;
        }
        if (pos.y < -500.0f) {
            continue;
        }
        switch (door->ckOpen()) {
        default:
        case 0:
            if (wk->flag & 0x4000) {
                door->setOpen(&em->pos, 0, 0, 0);
                return true;
            }
            if (em->pl_dist < 25000000.0f && mode == 0) {
                if (Em10OtherWaitCk(em)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x3D;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return true;
                }
            } else {
                door->setOpen(&em->pos, 0, 0, 0);
            }
            break;
        case 1:
            break;
        case 2:
            if (wk->flag & 0x4000) {
                door->setOpen(&em->pos, 0, 0, 0);
                return true;
            }
            if (Em10OtherWaitCk(em)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x3D;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
            break;
        case 3:
            break;
        }
        return false;
    }
    return false;
}

static bool Em10DoorAtkCk(cEm10* em)
{
    EM_DOOR_WORK* dw;
    cEmDoor* door;
    u32 i;
    s32 ret = 0;

    for (i = 0; i < EmMgr.getArrayNum(); i++) {
        door = (cEmDoor*)EmMgr.fastAt(i);
        if (!(door->be_flag & 1)) {
            continue;
        }
        if (!(door->be_flag & 0x20)) {
            continue;
        }
        if (door->id != 0x51) {
            continue;
        }
        if (door->hp <= 0) {
            continue;
        }
        float dis = SQ_DIST(&em->pos, &door->pos);
        if (dis > 4000000.0f) {
            continue;
        }
        dw = &door->wk;
        Mtx mat;
        Vec pos;
        PSMTXRotRad(mat, 'y', dw->base_ang);
        TransMatrix(mat, door->pos);
        pos.x = -dw->width * 0.5f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        PSMTXMultVec(mat, &pos, &pos);
        TransMatrix(mat, pos);
        float ang = Muku(&em->pos, &pos, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang > RAD(45.0f)) {
            continue;
        }
        PSMTXInverse(mat, mat);
        PSMTXMultVec(mat, &em->pos, &pos);
        if (pos.x > dw->width * 0.5f + 300.0f) {
            continue;
        }
        if (pos.x < -(dw->width * 0.5f + 300.0f)) {
            continue;
        }
        if (pos.y > 500.0f) {
            continue;
        }
        if (pos.y < -500.0f) {
            continue;
        }
        if (pos.z > 800.0f) {
            continue;
        }
        if (pos.z < -800.0f) {
            continue;
        }
        switch (door->ckOpen()) {
        case 1:
            continue;
        }
        return true;
    }
    return false;
}

static int Em10DoorHitCk(cEm10* em, u32 power)
{
    EM_DOOR_WORK* dw;
    cEmDoor* door;
    Mtx mat;
    u32 i;
    s32 ret = 0;

    PSMTXInverse(em->field_0x10, mat);
    for (i = 0; i < EmMgr.getArrayNum(); i++) {
        door = (cEmDoor*)EmMgr.fastAt(i);
        if (!(door->be_flag & 1)) {
            continue;
        }
        if (!(door->be_flag & 0x20)) {
            continue;
        }
        if (door->id != 0x51) {
            continue;
        }
        if (door->hp <= 0) {
            continue;
        }
        float dis = SQ_DIST(&em->pos, &door->pos);
        if (dis > 4000000.0f) {
            continue;
        }
        dw = &door->wk;
        Vec pos;
        s32 hit = 0;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        PSMTXMultVec(dw->mat, &pos, &pos);
        PSMTXMultVec(mat, &pos, &pos);
        if (pos.x < 500.0f && pos.x > -500.0f && pos.y < 500.0f && pos.y > -500.0f && pos.z < 1500.0f && pos.z > 0.0f) {
            hit = 1;
        }
        pos.x = dw->width * 0.5f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        PSMTXMultVec(dw->mat, &pos, &pos);
        PSMTXMultVec(mat, &pos, &pos);
        if (pos.x < 500.0f && pos.x > -500.0f && pos.y < 500.0f && pos.y > -500.0f && pos.z < 1500.0f && pos.z > 0.0f) {
            hit = 1;
        }
        pos.x = -dw->width * 0.5f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        PSMTXMultVec(dw->mat, &pos, &pos);
        PSMTXMultVec(mat, &pos, &pos);
        if (pos.x < 500.0f && pos.x > -500.0f && pos.y < 500.0f && pos.y > -500.0f && pos.z < 1500.0f && pos.z > 0.0f) {
            hit = 1;
        }
        if (!hit) {
            continue;
        }
        switch (door->ckOpen()) {
        default:
        case 0:
            switch (power) {
            case 0:
                door->setShock(0, &em->pos, 0);
                if (ret == 0) {
                    ret = 1;
                }
                break;
            case 1:
                door->setOpen(&em->pos, 0, 0, 0);
                if (ret == 0) {
                    ret = 1;
                }
                break;
            case 2:
                if (door->field_0x11d == 0) {
                    door->setBreak(&em->pos);
                } else {
                    door->setOpen(&em->pos, 0, 0, 0);
                }
                ret = 2;
                break;
            }
            break;
        case 1:
            break;
        case 2:
            switch (power) {
            case 0:
                door->setShock(0, &em->pos, 0);
                if (ret == 0) {
                    ret = 1;
                }
                break;
            case 1:
                if (door->hp > 1) {
                    door->setShock(0, &em->pos, 0);
                    if (ret == 0) {
                        ret = 1;
                    }
                } else {
                    if (door->field_0x11d == 0) {
                        door->setBreak(&em->pos);
                    } else {
                        door->setOpen(&em->pos, 0, 0, 0);
                    }
                    ret = 2;
                }
                break;
            case 2:
                if (door->field_0x11d == 0) {
                    door->setBreak(&em->pos);
                } else {
                    door->setOpen(&em->pos, 0, 0, 0);
                }
                ret = 2;
                break;
            }
            break;
        case 3:
            break;
        }
    }
    return ret;
}

static bool Em10RackCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cEmRack* rack;

    if (wk->field_0x364 % 15 != 8) {
        return false;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        rack = (cEmRack*)EmMgr.fastAt(i);
        if (!(rack->be_flag & 1)) {
            continue;
        }
        if (!(rack->be_flag & 0x20)) {
            continue;
        }
        if (rack->id != 0x55) {
            continue;
        }
        if (rack->hp <= 0) {
            continue;
        }
        float dis = SQ_DIST(&em->pos, &rack->pos);
        if (dis > 4000000.0f) {
            continue;
        }
        float ang = Muku(&em->pos, &rack->pos, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang > RAD(45.0f)) {
            continue;
        }
        Mtx mat;
        Vec pos;
        PSMTXInverse(rack->field_0x10, mat);
        PSMTXMultVec(mat, &em->pos, &pos);
        if (pos.x > 1000.0f) {
            continue;
        }
        if (pos.x < -1000.0f) {
            continue;
        }
        if (pos.y > 500.0f) {
            continue;
        }
        if (pos.y < -500.0f) {
            continue;
        }
        if (pos.z > 1200.0f) {
            continue;
        }
        if (pos.z < -1200.0f) {
            continue;
        }
        if (wk->flag & 0x4000) {
            rack->setDown(&em->pos);
            return true;
        }
        if (!Em10OtherWaitCk(em)) {
            return false;
        }
        Vec pos0 = em->pos;
        Vec pos1 = rack->pos;
        pos0.y = em->pos.y + 1500.0f;
        pos1.y = em->pos.y + 1500.0f;
        if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            continue;
        }
        if (rack->field_0x11d == 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x3E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 0x3D;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return true;
    }
    return false;
}

static bool Em10RackAtkCk(cEm10* em)
{
    cEmRack* rack;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        rack = (cEmRack*)EmMgr.fastAt(i);
        if (!(rack->be_flag & 1)) {
            continue;
        }
        if (!(rack->be_flag & 0x20)) {
            continue;
        }
        if (rack->id != 0x55) {
            continue;
        }
        if (rack->hp <= 0) {
            continue;
        }
        float dis = SQ_DIST(&em->pos, &rack->pos);
        if (dis > 4000000.0f) {
            continue;
        }
        float ang = Muku(&em->pos, &rack->pos, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang > RAD(45.0f)) {
            continue;
        }
        Mtx mat;
        Vec pos;
        PSMTXInverse(rack->field_0x10, mat);
        PSMTXMultVec(mat, &em->pos, &pos);
        if (pos.x > 1000.0f) {
            continue;
        }
        if (pos.x < -1000.0f) {
            continue;
        }
        if (pos.y > 500.0f) {
            continue;
        }
        if (pos.y < -500.0f) {
            continue;
        }
        if (pos.z > 1800.0f) {
            continue;
        }
        if (pos.z < -1800.0f) {
            continue;
        }
        return true;
    }
    return false;
}

static void Em10RackHitCk(cEm10* em, u32 power)
{
    cEmRack* rack;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        rack = (cEmRack*)EmMgr.fastAt(i);
        if (!(rack->be_flag & 1)) {
            continue;
        }
        if (!(rack->be_flag & 0x20)) {
            continue;
        }
        if (rack->id != 0x55) {
            continue;
        }
        if (rack->hp <= 0) {
            continue;
        }
        float dis = SQ_DIST(&em->pos, &rack->pos);
        if (dis > 4000000.0f) {
            continue;
        }
        float ang = Muku(&em->pos, &rack->pos, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang > RAD(45.0f)) {
            continue;
        }
        Mtx mat;
        Vec pos;
        PSMTXInverse(rack->field_0x10, mat);
        PSMTXMultVec(mat, &em->pos, &pos);
        if (pos.x > 1000.0f) {
            continue;
        }
        if (pos.x < -1000.0f) {
            continue;
        }
        if (pos.y > 500.0f) {
            continue;
        }
        if (pos.y < -500.0f) {
            continue;
        }
        if (pos.z > 1800.0f) {
            continue;
        }
        if (pos.z < -1800.0f) {
            continue;
        }
        switch (power) {
        default:
        case 0:
        case 1:
            rack->setShock();
            break;
        case 2:
            rack->setDown(&em->pos);
            break;
        }
        return;
    }
}

static bool Em10LadderClimbCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cObjLadder* ladder;

    if (wk->field_0x364 % 15 != 4) {
        return false;
    }
    if (wk->field_0x340 == 0 && em->field_0x4ca == 5) {
        return false;
    }
    float height = wk->field_0x70.y - em->pos.y;
    if (height < 1000.0f) {
        return false;
    }
    for (ladder = (cObjLadder*)ObjMgr.getActiveWork(); ladder; ladder = (cObjLadder*)ObjMgr.getNext(ladder)) {
        if (ladder->id != 0x13) {
            continue;
        }
        if (!ladder->ckClimb()) {
            continue;
        }
        float dis = SQ_DIST(&em->old_pos, &ladder->pos);
        if (dis > 4000000.0f) {
            continue;
        }
        Mtx mat;
        Vec pos;
        float ang = Muku(&em->old_pos, &ladder->pos, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang > RAD(90.0f)) {
            continue;
        }
        PSMTXRotRad(mat, 'y', ladder->ang.y);
        TransMatrix(mat, ladder->pos);
        PSMTXInverse(mat, mat);
        PSMTXMultVec(mat, &em->pos, &pos);
        if (pos.z > 1000.0f) {
            continue;
        }
        if (pos.z < -500.0f) {
            continue;
        }
        if (pos.x > 800.0f) {
            continue;
        }
        if (pos.x < -800.0f) {
            continue;
        }
        float y = ABSF(pos.y);
        if (y > 500.0f) {
            continue;
        }
        wk->ladder = ladder;
        ladder->setClimb();
        em->r_no[0] = 1;
        em->r_no[1] = 0x40;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

static bool Em10LadderCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if ((pG->stage == 1 && pG->room == 1) || (pG->stage == 1 && pG->room == 0x11) || (pG->stage == 4 && pG->room == 0) ||
        (pG->stage == 5 && pG->room == 0) || (pG->stage == 5 && pG->room == 4)) {
        return false;
    }
    switch (em->id) {
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x16:
    case 0x17:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4C:
    case 0x4D:
    case 0x4F:
        break;
    default:
        return false;
    }
    if (wk->field_0x364 % 15 != 5) {
        return false;
    }
    if (wk->field_0x340 == 0 && em->field_0x4ca == 5) {
        return false;
    }
    float height = wk->field_0x70.y - em->pos.y;
    if (height < 1000.0f) {
        return false;
    }
    Vec pos;
    float ang;
    s8 num;
    if (!SceAtSearchLadder(em, pos, ang, num)) {
        return false;
    }
    float dis = SQ_DIST(&em->pos, &pos);
    if (dis > 1000000.0f) {
        return false;
    }
    float dir = Muku2(em->ang.y, ang, PI);
    dir = ABSF(dir);
    if (dir > RAD(90.0f)) {
        return false;
    }
    dis = SQ_DIST(&em->pos, &pPL->pos);
    if (dis < 4000000.0f) {
        return false;
    }
    cEm* e;
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (!IsGanado(e->id)) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (e == em) {
            continue;
        }
        if (!e->checkStatus(EM_STATUS_5)) {
            continue;
        }
        if (e->r_no[0] != 1) {
            continue;
        }
        if (e->r_no[1] != 0x41) {
            continue;
        }
        dis = SQ_DIST(&em->pos, &e->pos);
        if (dis > 4000000.0f) {
            continue;
        }
        return false;
    }
    wk->field_0x33c = ang;
    wk->field_0xa0 = pos;
    if (em->field_0x11d == 2 || em->field_0x11d == 22) {
        wk->field_0x33c = ang;
        wk->field_0xa0 = pos;
        wk->field_0xa0.y += num * 1000.0f;
        em->r_no[0] = 1;
        em->r_no[1] = 0x45;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x41;
    em->r_no[2] = 0;
    em->r_no[3] = num;
    return true;
}

static bool Em10LadderResetCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cObjLadder* ladder;

    float height = wk->field_0x70.y - em->pos.y;
    if (height < 1000.0f) {
        return false;
    }
    for (ladder = (cObjLadder*)ObjMgr.getActiveWork(); ladder; ladder = (cObjLadder*)ObjMgr.getNext(ladder)) {
        if (ladder->id != 0x13) {
            continue;
        }
        if (!ladder->ckReset()) {
            continue;
        }
        if (!ladder->ckTrans()) {
            continue;
        }
        Vec pos;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 1432.0f;
        PSMTXMultVec(ladder->field_0x10, &pos, &pos);
        float dis = SQ_DIST_XZ(&em->pos, &pos);
        if (dis > 1210000.0f) {
            if (dis < 9000000.0f) {
                em->setGoto(&pos, 9);
                return true;
            }
            continue;
        }
        wk->ladder = ladder;
        ladder->setResetReserve();
        em->r_no[0] = 1;
        em->r_no[1] = 0x42;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

static u32 Em10GetDropType(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec norm;

    if (wk->field_0x364 % 15 != 6) {
        return 0;
    }
    if (wk->field_0x3e4 == 0) {
        if ((wk->flag & 0x8000000) && pSUB) {
            if (wk->field_0x2b4 < 25000000.0f && pSUB->pos.y > em->pos.y - 500.0f) {
                return 0;
            }
        } else {
            if (em->pl_dist < 25000000.0f && pPL->pos.y > em->pos.y - 500.0f) {
                return 0;
            }
        }
    }
    Vec start;
    Vec end;
    start.x = 100.0f;
    start.y = 500.0f;
    start.z = 0.0f;
    if (wk->shield) {
        end.x = 100.0f;
        end.y = 500.0f;
        end.z = 700.0f;
    } else {
        end.x = 100.0f;
        end.y = 500.0f;
        end.z = 500.0f;
    }
    PSMTXMultVec(em->field_0x10, &start, &start);
    PSMTXMultVec(em->field_0x10, &end, &end);
    int at = SatMgr.hitCheck(start, end, NULL, &norm, 0, 0);
    if (at & 0x142010) {
        float ang = Vu0Atan2f(-norm.x, -norm.z);
        float dir = Muku2(em->ang.y, ang, PI);
        dir = ABSF(dir);
        if (dir < RAD(30.0f)) {
            em->ang.y = ang;
            if (at & 0x40000) {
                return 2;
            }
            return 1;
        }
    }
    start.x = -100.0f;
    start.y = 500.0f;
    start.z = 0.0f;
    if (wk->shield) {
        end.x = -100.0f;
        end.y = 500.0f;
        end.z = 700.0f;
    } else {
        end.x = -100.0f;
        end.y = 500.0f;
        end.z = 500.0f;
    }
    PSMTXMultVec(em->field_0x10, &start, &start);
    PSMTXMultVec(em->field_0x10, &end, &end);
    at = SatMgr.hitCheck(start, end, NULL, &norm, 0, 0);
    if (at & 0x142010) {
        float ang = Vu0Atan2f(-norm.x, -norm.z);
        float dir = Muku2(em->ang.y, ang, PI);
        dir = ABSF(dir);
        if (dir < RAD(30.0f)) {
            em->ang.y = ang;
            if (at & 0x40000) {
                return 2;
            }
            return 1;
        }
    }
    return 0;
}

static bool Em10DropCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if ((em->field_0x4ac & 0x400) && wk->field_0x340 == 0) {
        return false;
    }
    if ((pG->field_0x8240[0] & 3) == (em->list_no & 3)) {
        float floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        if (floor < em->pos.y - 350.0f) {
            wk->field_0xa0 = em->pos;
            em->r_no[0] = 1;
            em->r_no[1] = 0x43;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return true;
        }
    }
    if (wk->field_0x378 < 300.0f) {
        return false;
    }
    switch (Em10GetDropType(em)) {
    case 0:
        return false;
    case 1:
        wk->field_0xa0 = em->pos;
        em->r_no[0] = 1;
        em->r_no[1] = 0x43;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    case 2:
        wk->field_0xa0 = em->pos;
        em->r_no[0] = 1;
        em->r_no[1] = 0x43;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        return true;
    }
    return false;
}

static bool Em10JumpCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (Em10BullCk(em)) {
        return true;
    }
    if (pG->room_no != 0x513 && pG->room_no != 0x532) {
        if (wk->field_0x364 % 15 != 7) {
            return false;
        }
    }
    Vec start;
    Vec end;
    Vec norm;
    start.x = 0.0f;
    start.y = 500.0f;
    start.z = 0.0f;
    if (pG->room_no == 0x513 || pG->room_no == 0x532) {
        end.x = 0.0f;
        end.y = 500.0f;
        end.z = 1200.0f;
    } else if (wk->shield) {
        end.x = 0.0f;
        end.y = 500.0f;
        end.z = 700.0f;
    } else {
        end.x = 0.0f;
        end.y = 500.0f;
        end.z = 500.0f;
    }
    PSMTXMultVec(em->field_0x10, &start, &start);
    PSMTXMultVec(em->field_0x10, &end, &end);
    int at;
    if (pG->room_no == 0x513 || pG->room_no == 0x532) {
        at = SatMgr.hitCheck(start, end, NULL, &norm, 0x2000, 0);
    } else {
        at = SatMgr.hitCheck(start, end, NULL, &norm, 0, 0);
    }
    if (!(at & 0x80000)) {
        return false;
    }
    float ang = Vu0Atan2f(-norm.x, -norm.z);
    if (pG->room_no != 0x513 && pG->room_no != 0x532) {
        Mtx mat;
        PSMTXRotRad(mat, 'y', ang);
        TransMatrix(mat, em->pos);
        start.x = 0.0f;
        start.y = 500.0f;
        start.z = 4500.0f;
        start.w = 1.0f;
        PSMTXMultVec(mat, &start, &start);
        float floor = SatMgr.getFloor(&start, NULL, 600.0f, 100000.0f, 0);
        floor = em->pos.y - floor;
        floor = ABSF(floor);
        if (floor > 1000.0f) {
            return false;
        }
    }
    wk->field_0x40f = 0;
    if (pG->field_0x7e70) {
        if (pG->room_no == 0x513 || pG->room_no == 0x532) {
            if (em->pos.y < -7000.0f && em->pos.z > -14000.0f) {
                return false;
            }
            if (em->pos.z >= -22000.0f) {
                Mtx mat;
                float floor = 0.0f;
                float dir = 0.0f;
                u8 ok = 0;
                PSMTXRotRad(mat, 'y', ang);
                TransMatrix(mat, em->pos);
                end.x = 0.0f;
                end.y = 0.0f;
                end.z = 3000.0f;
                end.w = 1.0f;
                PSMTXMultVec(mat, &end, &end);
                floor = SatMgr.getFloor(&end, NULL, 3500.0f, 3500.0f, 0);
                floor = em->pos.y - floor;
                dir = ABSF(em->ang.y);
                if (em->pos.z >= -13500.0f) {
                    if (em->pos.z <= -7000.0f) {
                        if (dir >= 0.0f && dir <= 0.8f && floor >= 1300.0f && floor <= 2800.0f) {
                            float height = em->pos.y - pPL->pos.y;
                            height = ABSF(height);
                            if (height <= 4000.0f) {
                                ok = 1;
                            }
                        }
                    } else {
                        if (dir >= 2.74f && dir <= PI && floor >= -2000.0f && floor <= -500.0f) {
                            ok = 1;
                        }
                    }
                } else if (em->pos.z >= -20000.0f) {
                    if (dir >= 2.34f && dir <= PI && floor >= -500.0f && floor <= 2000.0f) {
                        ok = 1;
                    }
                } else {
                    if (dir >= 0.0f && dir <= 0.4f && floor >= 700.0f && floor <= 2000.0f) {
                        ok = 1;
                    }
                }
                if (ok) {
                    wk->field_0x40f = 1;
                } else {
                    return false;
                }
            }
        }
    }
    em->ang.y = ang;
    em->r_no[0] = 1;
    em->r_no[1] = 0x44;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

static bool Em10BullCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cObjBull* bull;
    cParts* parts;

    if (pG->room_no != 0x30F && pG->room_no != 0x334) {
        return false;
    }
    for (bull = (cObjBull*)ObjMgr.getActiveWork(); bull; bull = (cObjBull*)ObjMgr.getNext(bull)) {
        if (bull->id != 0x3E) {
            continue;
        }
        Mtx mat;
        parts = bull->getPartsPtr(2);
        float ang = Muku(&em->pos, &parts->world, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang > RAD(30.0f)) {
            continue;
        }
        Vec pos;
        ang = GetXZAngle(&em->pos, &parts->world);
        PSMTXRotRad(mat, 'y', ang);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 1500.0f;
        PSMTXMultVec(em->field_0x10, &pos, &pos);
        pos.y = parts->world.y + 500.0f;
        if (!bull->ckBullRide(&pos, NULL, NULL)) {
            continue;
        }
        Mtx inv;
        Vec pos1;
        PSMTXInverse(parts->field_0x10, inv);
        PSMTXMultVec(inv, &em->pos, &pos1);
        if (pos1.x < -1500.0f) {
            continue;
        }
        if (pos1.x > 1500.0f) {
            continue;
        }
        if (pos1.z > -4000.0f) {
            continue;
        }
        em->ang.y = ang;
        wk->field_0x340 = 0;
        em->r_no[0] = 1;
        em->r_no[1] = 0x67;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

static void Em10HidePointCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (Em10HidePointSet(em)) {
        return;
    }
    if (wk->field_0x364 < 450) {
        return;
    }
}

static bool Em10ParasiteAtkCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float height;
    float range;
    Vec pos0;
    Vec pos1;

    switch (em->field_0x11d) {
    default:
        break;
    case 10:
    case 13:
        return false;
    }
    if (wk->parasite_em == NULL && wk->parasite == NULL) {
        return false;
    }
    if (wk->field_0x3c0) {
        return false;
    }
    if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_6)) {
        return false;
    }
    if (wk->parasite && !wk->parasite->ckAtkEnable()) {
        return false;
    }
    if (wk->parasite_em && !wk->parasite_em->ckAtkEnable()) {
        return false;
    }
    if (wk->field_0x3fb == 1) {
        range = 4000000.0f;
    } else {
        range = 9000000.0f;
    }
    if (wk->parasite_em) {
        if (wk->field_0x3ac) {
            range = 1690000.0f;
        } else {
            range = 12250000.0f;
        }
    }
    if (!(wk->flag & 0x8000000)) {
        if (!(wk->flag & 1)) {
            return false;
        }
        if (em->pl_dist > range) {
            return false;
        }
        height = em->pos.y - pPL->pos.y;
        height = ABSF(height);
        if (height > 1500.0f) {
            return false;
        }
        if (wk->pl_ang > RAD(45.0f)) {
            return false;
        }
        pos0 = em->pos;
        pos1 = pPL->pos;
        pos0.y += 1500.0f;
        pos1.y += 1500.0f;
        if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            return false;
        }
    } else {
        if (!(wk->flag & 2)) {
            return false;
        }
        if (wk->field_0x2b4 > 2250000.0f) {
            return false;
        }
        height = em->pos.y - pSUB->pos.y;
        height = ABSF(height);
        if (height > 1500.0f) {
            return false;
        }
        if (wk->field_0x2b0 > RAD(45.0f)) {
            return false;
        }
        pos0 = em->pos;
        pos1 = pSUB->pos;
        pos0.y += 1500.0f;
        pos1.y += 1500.0f;
        if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x4000)) {
            return false;
        }
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x20;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    if (pG->rank < 4) {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 60);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    } else if (pG->stage < 3 && pG->rank < 10) {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 30);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    }
    return true;
}

static bool Em10BowgunAtkCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (wk->wep_type != 8) {
        return false;
    }
    if (wk->wep == NULL) {
        return false;
    }
    if (em->field_0x4ac & 0x40) {
        em->setWeaponFall();
        return false;
    }
    if (pG->stage == 1 && pG->room == 0) {
        return false;
    }
    if (wk->parasite_em) {
        return false;
    }
    if (wk->parasite) {
        return false;
    }
    if (wk->flag & 0x80) {
        return false;
    }
    if (!Em10ShotLineCk(em)) {
        return false;
    }
    if (wk->field_0x3d0 == 0 && !(wk->flag & 0x100)) {
        return false;
    }
    if (Em10LineCk(em)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x17;
        em->r_no[2] = 0;
        em->r_no[3] = Rnd() & 1;
        return true;
    }
    if (em->pl_dist > 900000000.0f) {
        return false;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x21;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

static bool Em10RocketAtkCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (wk->wep_type != 12) {
        return false;
    }
    if (wk->wep == NULL) {
        return false;
    }
    if (pG->stage == 1 && pG->room == 0) {
        return false;
    }
    if (wk->parasite_em) {
        return false;
    }
    if (wk->parasite) {
        return false;
    }
    if (wk->flag & 0x80) {
        return false;
    }
    if (!Em10ShotLineCk(em)) {
        return false;
    }
    if (wk->field_0x3d0 == 0 && !(wk->flag & 0x100)) {
        return false;
    }
    if (Em10LineCk(em)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x17;
        em->r_no[2] = 0;
        em->r_no[3] = Rnd() & 1;
        return true;
    }
    if (em->pl_dist > 900000000.0f) {
        return false;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x22;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

static bool Em10GatlingAtkCk(cEm10* em)
{
    cParts* parts;
    Vec pos;

    if (em->field_0x11d != 2) {
        return false;
    }
    if (!Em10ShotLineCk(em)) {
        return false;
    }
    if (em->pl_dist > 900000000.0f) {
        return false;
    }
    float ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
    ang = ABSF(ang);
    if (ang > RAD(45.0f)) {
        return false;
    }
    Vec dir;
    PSVECSubtract(&pPL->pos, &em->pos, &dir);
    float len = SQRTF(dir.x * dir.x + dir.z * dir.z);
    ang = -Vu0Atan2f(dir.y, len);
    ang = ABSF(ang);
    if (ang > RAD(25.0f)) {
        return false;
    }
    pos = pPL->pos;
    pos.y += 1200.0f;
    parts = em->getPartsPtr(10);
    if (EatMgr.hitCheck(parts->world, pos, NULL, NULL, 0, 0x404000)) {
        return false;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x23;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

static bool Em10ThrowAtkCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;
    Vec pos0;
    Vec pos1;

    if (wk->parasite_em) {
        return false;
    }
    if (wk->parasite) {
        return false;
    }
    if (wk->flag & 0x80) {
        return false;
    }
    switch (wk->wep_type) {
    default:
        return false;
    case 2:
    case 3:
    case 5:
    case 6:
        break;
        break; /* FAKE: a second break, only the code without optimisation shows it */
    }
    if (wk->wep == NULL) {
        return false;
    }
    if (pG->stage == 1 && pG->room == 0) {
        return false;
    }
    if (wk->field_0x3d0 == 0 && (pG->field_0x8240[0] & 0xF) != (em->list_no & 0xF)) {
        return false;
    }
    if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_6)) {
        return false;
    }
    if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_8)) {
        return false;
    }
    if (pG->rank < 4) {
        if (!Em10LineCk(em)) {
            return false;
        }
        if (!Em10DispCk(em)) {
            return false;
        }
    }
    ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
    ang = ABSF(ang);
    if (ang > RAD(45.0f)) {
        return false;
    }
    if (em->field_0x4ac & 0x10000) {
        if (em->pl_dist < 9000000.0f) {
            return false;
        }
        if (em->pl_dist > 100000000.0f) {
            return false;
        }
        ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
        ang = ABSF(ang);
        if (ang > RAD(60.0f)) {
            return false;
        }
    } else {
        if (em->pl_dist < 20250000.0f) {
            return false;
        }
        if (em->pl_dist > 49000000.0f) {
            return false;
        }
        ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
        ang = ABSF(ang);
        if (ang > RAD(22.5f)) {
            return false;
        }
        if (Rnd() & 1) {
            return false;
        }
    }
    pos0 = em->pos;
    pos1 = pPL->pos;
    pos0.y += 1500.0f;
    pos1.y += 1500.0f;
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x4000)) {
        return false;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x24;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    if (pG->rank < 4) {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 60);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    } else if (pG->stage < 3 && pG->rank < 10) {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 30);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    }
    return true;
}

static bool Em10BombAtkCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;
    Vec pos0;
    Vec pos1;

    if (wk->parasite_em) {
        return false;
    }
    if (wk->parasite) {
        return false;
    }
    if (wk->flag & 0x80) {
        return false;
    }
    if (wk->wep_type != 9) {
        return false;
    }
    if (wk->wep == NULL) {
        return false;
    }
    if (wk->field_0x370 == 0) {
        return false;
    }
    if (!(em->field_0x4ac & 0x10000)) {
        return false;
    }
    if (wk->field_0x3d0 == 0 && (pG->field_0x8240[0] & 0xF) != (em->list_no & 0xF)) {
        return false;
    }
    if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_6)) {
        return false;
    }
    if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_8)) {
        return false;
    }
    if (pG->rank < 4) {
        if (Em10LineCk(em) == true) {
            return false;
        }
        if (!Em10DispCk(em)) {
            return false;
        }
    }
    ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
    ang = ABSF(ang);
    if (ang > RAD(45.0f)) {
        return false;
    }
    if (em->pl_dist < 12250000.0f) {
        return false;
    }
    if (em->pl_dist > 225000000.0f) {
        return false;
    }
    ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
    ang = ABSF(ang);
    if (ang > RAD(60.0f)) {
        return false;
    }
    pos0 = em->pos;
    pos1 = pPL->pos;
    pos0.y += 1500.0f;
    pos1.y += 1500.0f;
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x4000)) {
        return false;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x25;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    if (pG->rank < 4) {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 60);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    } else if (pG->stage < 3 && pG->rank < 10) {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 30);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    }
    return true;
}

static bool Em10WepAtkCk_00(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float height;
    float range;
    Vec pos0;
    Vec pos1;

    if (wk->parasite_em) {
        return false;
    }
    if (wk->parasite) {
        return false;
    }
    if (wk->flag & 0x80) {
        return false;
    }
    switch (wk->wep_type) {
    default:
        if (em->field_0x11d == 2) {
            break;
        }
        if (em->field_0x11d == 24) {
            break;
        }
        return false;
    case 2:
    case 3:
    case 5:
    case 7:
    case 10:
    case 11:
    case 15:
    case 16:
        if (wk->wep == NULL) {
            return false;
        }
        break;
    }
    if (wk->field_0x3c0) {
        return false;
    }
    if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_6)) {
        return false;
    }
    if ((wk->flag & 0x8000000) && pSUB && (STA_CK(STATUS_FLAG_48) || em->field_0x11d == 24 || em->field_0x11d == 2)) {
        if (!(wk->flag & 2)) {
            return false;
        }
        if (wk->field_0x2b0 > RAD(45.0f)) {
            return false;
        }
        height = em->pos.y - pSUB->pos.y;
        height = ABSF(height);
        if (height > 1500.0f) {
            return false;
        }
        if (wk->field_0x2b4 > 2250000.0f) {
            return false;
        }
        pos0 = em->pos;
        pos1 = pSUB->pos;
        pos0.y += 1500.0f;
        pos1.y += 1500.0f;
        if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x4000)) {
            return false;
        }
    } else {
        if (!(wk->flag & 1)) {
            return false;
        }
        if (wk->pl_ang > RAD(45.0f)) {
            return false;
        }
        height = em->pos.y - pPL->pos.y;
        height = ABSF(height);
        if (height > 1500.0f) {
            return false;
        }
        range = 2890000.0f;
        if (wk->wep_type == 7 && !(em->field_0x4ac & 0x81300) && wk->parasite_em == NULL && wk->parasite == NULL &&
            (pG->stage != 1 || pG->room != 0x1C)) {
            range = 6250000.0f;
        }
        if (em->pl_dist > range) {
            if (!Em10FrontCk(em)) {
                return false;
            }
            if (em->pl_dist > 16000000.0f) {
                return false;
            }
        }
        if (pG->rank < 4 && !Em10DispCk(em)) {
            return false;
        }
        pos0 = em->pos;
        pos1 = pPL->pos;
        pos0.y += 1500.0f;
        pos1.y += 1500.0f;
        if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x4000)) {
            return false;
        }
    }
    if (pG->rank < 2) {
        if (em->r_no[0] != 1 || em->r_no[1] != 0x1B) {
            if (Rnd() % 10 >= 5) {
                wk->field_0x3c0 = 30;
                em->r_no[0] = 1;
                em->r_no[1] = 0x1B;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
        }
    }
    if (wk->wep_type == 7 && !(em->field_0x4ac & 0x81300) && wk->parasite_em == NULL && wk->parasite == NULL &&
        (pG->stage != 1 || pG->room != 0x1C)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x28;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    } else {
        em->r_no[0] = 1;
        em->r_no[1] = 0x26;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
    if (pG->rank < 4) {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 60);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    } else if (pG->stage < 3 && pG->rank < 10) {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 30);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    }
    return true;
}

static bool Em10WepAtkCk_01(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float height;
    Vec pos0;
    Vec pos1;

    if (wk->parasite_em) {
        return false;
    }
    if (wk->parasite) {
        return false;
    }
    if (wk->flag & 0x80) {
        return false;
    }
    if (wk->shield == NULL) {
        return false;
    }
    if (wk->field_0x3c0) {
        return false;
    }
    if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_6)) {
        return false;
    }
    if ((wk->flag & 0x8000000) && pSUB) {
        if (!(wk->flag & 2)) {
            return false;
        }
        if (wk->field_0x2b0 > RAD(45.0f)) {
            return false;
        }
        height = em->pos.y - pSUB->pos.y;
        height = ABSF(height);
        if (height > 1500.0f) {
            return false;
        }
        if (wk->field_0x2b4 > 4000000.0f) {
            return false;
        }
        pos0 = em->pos;
        pos1 = pSUB->pos;
        pos0.y += 1500.0f;
        pos1.y += 1500.0f;
        if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x4000)) {
            return false;
        }
    } else {
        if (!(wk->flag & 1)) {
            return false;
        }
        if (wk->pl_ang > RAD(45.0f)) {
            return false;
        }
        height = em->pos.y - pPL->pos.y;
        height = ABSF(height);
        if (height > 1500.0f) {
            return false;
        }
        if (em->pl_dist > 4000000.0f) {
            if (!Em10FrontCk(em)) {
                return false;
            }
            if (em->pl_dist > 18490000.0f) {
                return false;
            }
        }
        if (pG->rank < 4 && !Em10DispCk(em)) {
            return false;
        }
        pos0 = em->pos;
        pos1 = pPL->pos;
        pos0.y += 1500.0f;
        pos1.y += 1500.0f;
        if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x4000)) {
            return false;
        }
    }
    if (pG->rank < 2) {
        if (em->r_no[0] != 1 || em->r_no[1] != 0x1B) {
            if (Rnd() % 10 >= 5) {
                wk->field_0x3c0 = 30;
                em->r_no[0] = 1;
                em->r_no[1] = 0x1B;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
        }
    }
    if (wk->wep_type == 11 && (Rnd() & 1)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x26;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    } else {
        em->r_no[0] = 1;
        em->r_no[1] = 0x27;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
    if (pG->rank < 4) {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 60);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    } else if (pG->stage < 3 && pG->rank < 10) {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 30);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    }
    return true;
}

static bool Em10WepAtkCk_02(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float height;
    Vec pos0;
    Vec pos1;

    if (wk->wep_type != 1) {
        return false;
    }
    if (wk->wep == NULL) {
        return false;
    }
    if (wk->field_0x3c0) {
        return false;
    }
    if (wk->parasite_em) {
        return false;
    }
    if (wk->parasite) {
        return false;
    }
    if (wk->flag & 0x80) {
        return false;
    }
    if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_6)) {
        return false;
    }
    if (!(wk->flag & 1)) {
        return false;
    }
    if (wk->pl_ang > RAD(45.0f)) {
        return false;
    }
    height = em->pos.y - pPL->pos.y;
    height = ABSF(height);
    if (height > 1500.0f) {
        return false;
    }
    if (em->pl_dist > 4000000.0f) {
        if (!Em10FrontCk(em)) {
            return false;
        }
        if (em->pl_dist > 20250000.0f) {
            return false;
        }
    }
    if (pG->rank < 4 && !Em10DispCk(em)) {
        return false;
    }
    pos0 = em->pos;
    pos1 = pPL->pos;
    pos0.y += 1500.0f;
    pos1.y += 1500.0f;
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x4000)) {
        return false;
    }
    if (pG->rank < 2) {
        if (em->r_no[0] != 1 || em->r_no[1] != 0x1B) {
            if (Rnd() % 10 >= 5) {
                wk->field_0x3c0 = 30;
                em->r_no[0] = 1;
                em->r_no[1] = 0x1B;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
        }
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x29;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    if (pG->rank < 4) {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 60);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    } else if (pG->stage < 3 && pG->rank < 10) {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 30);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    }
    return true;
}

static bool Em10WepAtkCk_03(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float height;
    Vec pos0;
    Vec pos1;

    if (wk->wep_type != 6) {
        return false;
    }
    if (wk->wep == NULL) {
        return false;
    }
    if (wk->field_0x3c0) {
        return false;
    }
    if (wk->parasite_em) {
        return false;
    }
    if (wk->parasite) {
        return false;
    }
    if (wk->flag & 0x80) {
        return false;
    }
    if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_6)) {
        return false;
    }
    if (!(wk->flag & 1)) {
        return false;
    }
    if (wk->pl_ang > RAD(45.0f)) {
        return false;
    }
    height = em->pos.y - pPL->pos.y;
    height = ABSF(height);
    if (height > 1500.0f) {
        return false;
    }
    if (em->pl_dist > 4000000.0f) {
        if (!Em10FrontCk(em)) {
            return false;
        }
        if (em->pl_dist > 20250000.0f) {
            return false;
        }
    }
    if (pG->rank < 4 && !Em10DispCk(em)) {
        return false;
    }
    pos0 = em->pos;
    pos1 = pPL->pos;
    pos0.y += 1500.0f;
    pos1.y += 1500.0f;
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x4000)) {
        return false;
    }
    if (pG->rank < 2) {
        if (em->r_no[0] != 1 || em->r_no[1] != 0x1B) {
            if (Rnd() % 10 >= 5) {
                wk->field_0x3c0 = 30;
                em->r_no[0] = 1;
                em->r_no[1] = 0x1B;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
        }
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x2A;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    if (pG->rank < 4) {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 60);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    } else if (pG->stage < 3 && pG->rank < 10) {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 30);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    }
    return true;
}

static bool Em10ChainsawAtkCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float height;
    float dis;
    Vec pos0;
    Vec pos1;

    switch (em->field_0x11d) {
    default:
        return false;
    case 10:
    case 13:
        break;
    }
    if (!(wk->flag & 0x100)) {
        return false;
    }
    if (wk->field_0x3c0) {
        return false;
    }
    if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_6)) {
        return false;
    }
    if (!(wk->flag & 1)) {
        return false;
    }
    if (wk->pl_ang > RAD(45.0f)) {
        return false;
    }
    height = em->pos.y - wk->field_0x50.y;
    height = ABSF(height);
    if (height > 1500.0f) {
        return false;
    }
    dis = SQ_DIST_XZ(&em->pos, &wk->field_0x50);
    if (dis > 1960000.0f) {
        return false;
    }
    pos0 = em->pos;
    pos1 = wk->field_0x50;
    pos0.y += 1500.0f;
    pos1.y += 1500.0f;
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x4000)) {
        return false;
    }
    if (wk->field_0x3f3 == 4 || wk->field_0x3f4 == 4) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x59;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x2B;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    if (pG->rank < 4) {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 60);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    } else if (pG->stage < 3 && pG->rank < 10) {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 30);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    }
    return true;
}

static bool Em10ChainsawAtkCk2(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float height;
    Vec pos0;
    Vec pos1;

    switch (em->field_0x11d) {
    default:
        return false;
    case 10:
    case 13:
        break;
    }
    if (!(wk->flag & 0x100)) {
        return false;
    }
    if (wk->field_0x3c0) {
        return false;
    }
    if (wk->field_0x3aa) {
        return false;
    }
    if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_6)) {
        return false;
    }
    if ((wk->flag & 0x8000000) && pSUB) {
        return false;
    }
    height = em->pos.y - pPL->pos.y;
    height = ABSF(height);
    if (height > 1500.0f) {
        return false;
    }
    if (em->pl_dist < 12250000.0f) {
        return false;
    }
    if (em->pl_dist > 225000000.0f) {
        return false;
    }
    if (!(Rnd() & 3) && !STA_CK(STATUS_FLAG_22)) {
        wk->field_0x3aa = 150;
        return false;
    }
    pos0 = em->pos;
    pos1 = pPL->pos;
    pos0.y += 1500.0f;
    pos1.y += 1500.0f;
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    if (em->pl_dist > 25000000.0f || (em->pl_dist > 9000000.0f && Rnd() % 10 >= 5)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x2D;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    } else {
        em->r_no[0] = 1;
        em->r_no[1] = 0x2C;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
    if (pG->rank < 4) {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 60);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    } else if (pG->stage < 3 && pG->rank < 10) {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 30);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
    }
    return true;
}

static bool Em10TorchAtkCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float height;
    Vec pos0;
    Vec pos1;

    if (wk->wep_type != 4) {
        return false;
    }
    if (wk->wep == NULL) {
        return false;
    }
    if (wk->field_0x3c0) {
        return false;
    }
    if (wk->parasite_em) {
        return false;
    }
    if (wk->parasite) {
        return false;
    }
    if (wk->flag & 0x80) {
        return false;
    }
    if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_6)) {
        return false;
    }
    if (!(wk->flag & 0x8000000)) {
        if (!(wk->flag & 1)) {
            return false;
        }
        if (wk->pl_ang > RAD(45.0f)) {
            return false;
        }
        height = em->pos.y - pPL->pos.y;
        height = ABSF(height);
        if (height > 500.0f) {
            return false;
        }
        if (em->pl_dist > 2250000.0f) {
            if (!Em10FrontCk(em)) {
                return false;
            }
            if (em->pl_dist > 16000000.0f) {
                return false;
            }
        }
        if (pG->rank < 4 && !Em10DispCk(em)) {
            return false;
        }
        pos0 = em->pos;
        pos1 = pPL->pos;
        pos0.y += 1500.0f;
        pos1.y += 1500.0f;
        if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            return false;
        }
        if (Rnd() % 100 < 30 || isEffJpn()) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x2F;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 0x31;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        if (pG->rank < 4) {
            Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 60);
            Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
        } else if (pG->stage < 3 && pG->rank < 10) {
            Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 30);
            Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
        }
        return true;
    } else {
        if (!(wk->flag & 2)) {
            return false;
        }
        if (wk->field_0x2b0 > RAD(45.0f)) {
            return false;
        }
        height = em->pos.y - pSUB->pos.y;
        height = ABSF(height);
        if (height > 500.0f) {
            return false;
        }
        if (wk->field_0x2b4 > 2250000.0f) {
            return false;
        }
        pos0 = em->pos;
        pos1 = pSUB->pos;
        pos0.y += 1500.0f;
        pos1.y += 1500.0f;
        if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            return false;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0x2F;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
}

static bool Em10TurnCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Mtx mat;
    Vec pos;

    if (pPL->r_no[0] != 0) {
        return false;
    }
    if (pPL->r_no[1] != 3) {
        return false;
    }
    if (wk->shield) {
        return false;
    }
    if (wk->parasite) {
        return false;
    }
    if (wk->parasite_em) {
        return false;
    }
    if (wk->flag & 0x80) {
        return false;
    }
    float ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
    ang = ABSF(ang);
    if (ang > RAD(45.0f)) {
        return false;
    }
    PSMTXInverse(pPL->field_0x10, mat);
    PSMTXMultVec(mat, &em->pos, &pos);
    if (pos.x > 3000.0f) {
        return false;
    }
    if (pos.x < -3000.0f) {
        return false;
    }
    if (pos.x > -500.0f && pos.x < 500.0f) {
        return false;
    }
    if (pos.z < 1500.0f) {
        return false;
    }
    if (pos.z > 5000.0f) {
        return false;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x16;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

static bool Em10FrontCk(cEm10* em)
{
    Mtx mat;
    Vec pos;

    if (pPL->r_no[0] != 0) {
        return false;
    }
    if (pPL->r_no[1] != 3) {
        return false;
    }
    if (pG->rank < 4) {
        return false;
    }
    float ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
    ang = ABSF(ang);
    if (ang > RAD(45.0f)) {
        return false;
    }
    PSMTXInverse(pPL->field_0x10, mat);
    PSMTXMultVec(mat, &em->pos, &pos);
    if (pos.x > 1500.0f) {
        return false;
    }
    if (pos.x < -1500.0f) {
        return false;
    }
    return true;
}

static bool Em10AimedCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cParts* parts;
    Mtx mat;
    Vec pos;

    if (pPL->r_no[0] != 0) {
        return false;
    }
    if (pPL->r_no[1] != 6) {
        return false;
    }
    if (em->pl_dist > 64000000.0f) {
        return false;
    }
    if (!(wk->flag & 0x100)) {
        return false;
    }
    if (wk->parasite_em) {
        return false;
    }
    if (wk->parasite) {
        return false;
    }
    if (wk->flag & 0x80) {
        return false;
    }
    if (pG->rank < 4) {
        return false;
    }
    if (wk->shield) {
        return false;
    }
    if (em->field_0x11d == 10) {
        return false;
    }
    if (em->field_0x11d == 13) {
        return false;
    }
    if (em->field_0x11d == 2) {
        return false;
    }
    if ((em->field_0x4ac & 0x200) && wk->field_0x3fb == 1) {
        return false;
    }
    if ((em->field_0x4ac & 0x200) && wk->field_0x3fb == 2) {
        return false;
    }
    if (pG->field_0x7ee2 == 0x10) {
        return false;
    }
    if (ItemMgr.bulletNumCurrent() == 0) {
        return false;
    }
    float ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
    ang = ABSF(ang);
    if (ang > RAD(45.0f)) {
        return false;
    }
    parts = pPL->getPartsPtr(10);
    PSMTXInverse(parts->field_0x10, mat);
    parts = em->getPartsPtr(4);
    pos.x = 0.0f;
    pos.y = 150.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    PSMTXMultVec(mat, &pos, &pos);
    if (pos.x > 0.0f) {
        return false;
    }
    if (pos.z > 300.0f) {
        return false;
    }
    if (pos.z < -300.0f) {
        return false;
    }
    if (pos.y > 300.0f) {
        return false;
    }
    if (pos.y < -300.0f) {
        return false;
    }
    return true;
}

static void Em10NeckMove(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Mtx mat;
    cParts* parts;
    cParts* target;
    Vec pos;
    Vec dir;
    float ang;
    float len;

    if (wk->flag & 0x400000) {
        return;
    }
    if (wk->parasite_em || wk->parasite) {
        wk->flag &= ~0x40000;
    }
    parts = em->getPartsPtr(4);
    if (!(wk->flag & 0x8000000)) {
        target = pPL->getPartsPtr(4);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        PSMTXMultVec(target->field_0x10, &pos, &pos);
    } else {
        target = pSUB->getPartsPtr(4);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        PSMTXMultVec(target->field_0x10, &pos, &pos);
    }
    if (wk->flag & 0x40000) {
        ang = Muku(&em->pos, &pos, em->ang.y, RAD(60.0f));
        wk->field_0x32c = wk->field_0x32c * 0.9f + ang * 0.1f;
        PSVECSubtract(&pos, &parts->world, &dir);
        len = SQRTF(dir.x * dir.x + dir.z * dir.z);
        ang = -Vu0Atan2f(dir.y, len);
        if (ang > RAD(45.0f)) {
            ang = RAD(45.0f);
        }
        if (ang < RAD(-45.0f)) {
            ang = RAD(-45.0f);
        }
        wk->field_0x328 = wk->field_0x328 * 0.9f + ang * 0.1f;
    } else {
        wk->field_0x328 *= 0.9f;
        wk->field_0x32c *= 0.9f;
    }
    parts = em->getPartsPtr(3);
    parts->field_0x114 |= 0x40000000;
    parts->field_0x1b0.x = wk->field_0x328;
    parts->field_0x1b0.y = wk->field_0x32c;
    parts->field_0x1b0.z = 0.0f;
    if (wk->flag & 0x2000000) {
        wk->field_0x330 = wk->field_0x330 * 0.9f + -wk->field_0x328 * 0.1f;
    } else {
        wk->field_0x330 *= 0.9f;
    }
    ang = ABSF(wk->field_0x330);
    if (ang < 0.01f) {
        return;
    }
    parts = em->getPartsPtr(13);
    PSMTXRotRad(mat, 'z', wk->field_0x330);
    PSMTXConcat(parts->field_0x50, mat, parts->field_0x50);
}

static void Em10WaistMove(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cParts* parts;
    float ang;

    if (wk->flag & 0x400000) {
        return;
    }
    if (wk->flag & 0x200) {
        Vec pos;
        if (em->field_0x4ac & 0x1000000) {
            pos.x = 300.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
        } else {
            pos.x = -300.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
        }
        PSMTXMultVec(em->field_0x10, &pos, &pos);
        ang = Muku(&pos, &pPL->pos, em->ang.y, RAD(45.0f));
        wk->field_0x334 = wk->field_0x334 * 0.9f + ang * 0.1f;
    } else {
        wk->field_0x334 *= 0.9f;
    }
    ang = wk->field_0x334 * 0.5f;
    parts = em->getPartsPtr(1);
    parts->field_0x114 |= 0x40000000;
    parts->field_0x1b0.x = 0.0f;
    parts->field_0x1b0.y = ang;
    parts->field_0x1b0.z = 0.0f;
    parts = em->getPartsPtr(2);
    parts->field_0x114 |= 0x40000000;
    parts->field_0x1b0.x = 0.0f;
    parts->field_0x1b0.y = ang;
    parts->field_0x1b0.z = 0.0f;
}

static void Em10ScaleMove(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cParts* parts;
    Mtx mat;
    Vec sca;

    if (em->r_no[0] != 3) {
        return;
    }
    if (em->r_no[1] != 3) {
        return;
    }
    PSMTXIdentity(mat);
    sca.x = 1.0f;
    sca.y = wk->field_0x338;
    sca.z = 1.0f;
    ScaleMatrix(mat, sca);
    for (parts = em->parts; parts; parts = parts->next_parts) {
        PSMTXConcat(mat, parts->field_0x10, parts->field_0x10);
        parts->field_0x10[3][0] = parts->world.x;
        parts->field_0x10[3][1] = parts->world.y;
        parts->field_0x10[3][2] = parts->world.z;
    }
}

static bool Em10FindCk(cEm10* em, u32 mode)
{
    EM10_WORK* wk = &em->wk;
    int find = 0;

    if (wk->flag & 0x100) {
        return false;
    }
    if ((em->field_0x11d == 0xA || em->field_0x11d == 0xD) && mode == 2) {
        return false;
    }
    if (wk->flag & 1) {
        float dis = 2.25e8f;
        switch (wk->field_0x340) {
        case 0:
        case 6:
        case 7:
        case 10:
        case 11:
        case 12:
        case 13:
        case 15:
            dis = 2.25e8f;
            break;
        default:
            dis = 3.6e7f;
            break;
        }
        if (em->pl_dist < dis && wk->pl_ang < RAD(60.0f)) {
            find = 1;
        }
        if (STA_CK(STATUS_FLAG_20) && em->pl_dist < 2.5e7f) {
            find = 1;
        }
        if (em->pl_dist < 1.225e7f) {
            find = 1;
        }
        if (mode != 0) {
            float height = em->pos.y - pPL->pos.y;
            height = ABSF(height);
            if (height > 2000.0f) {
                find = 0;
            }
        }
    }
    if (Em10OtherFindCk(em)) {
        find = 1;
    }
    if (!(em->field_0x4ac & 0x10)) {
        switch (wk->field_0x340) {
        case 0:
        case 6:
        case 7:
        case 10:
        case 11:
        case 12:
        case 13:
        case 15:
            if (STA_CK(STATUS_FLAG_22)) {
                float dis;
                float r;
                switch (pG->sound_kind) {
                case 0:
                default:
                    r = 10000.0f;
                case 1:
                    r = 25000.0f;
                }
                dis = SQ_DIST(&em->pos, &pG->sound_pos);
                if (dis < r * r && (wk->flag & 1) && wk->field_0x2c4 < 25000.0f) {
                    find = 1;
                }
            }
            if (STA_CK(STATUS_FLAG_08) && wk->field_0x2c4 < 25000.0f) {
                find = 1;
            }
            break;
        default:
            break;
        }
    }
    if (em->dmg_info.isDamage()) {
        find = 1;
    }
    if (em->field_0x4ac & 0x80) {
        find = 1;
    }
    switch (find) {
    case 0:
    default:
        break;
    case 1:
        Em10FindAct(em);
        return true;
    }
    return false;
}

static bool Em10BattleCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (wk->field_0x340 != 0) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_22)) {
        float dis;
        if (pG->sound_kind == 2) {
            dis = SQ_DIST(&em->pos, &pG->sound_pos);
            if (dis < 4e8f) {
                wk->field_0xb0 = pG->sound_pos;
                wk->field_0x3aa = 0;
                return true;
            }
        }
        if (pG->sound_kind == 1) {
            dis = SQ_DIST(&em->pos, &pG->sound_pos);
            if (dis < 4e8f) {
                wk->field_0xb0 = pG->sound_pos;
                return true;
            }
        }
    }
    if (STA_CK(STATUS_FLAG_20)) {
        float dis = 1.225e7f;
        if (pPL->r_no[0] == 0 && pPL->r_no[1] == 3) {
            dis = 6.4e7f;
        }
        if (em->pl_dist < dis) {
            wk->field_0xb0 = pPL->pos;
            return true;
        }
    }
    if (em->pl_dist < 1000000.0f) {
        wk->field_0xb0 = pPL->pos;
        return true;
    }
    if (STA_CK(STATUS_FLAG_08) && wk->field_0x2c4 < 25000.0f) {
        wk->field_0xb0 = pPL->pos;
        return true;
    }
    return false;
}

static bool Em10OtherWalkCk(cEm10* em)
{
    cEm* e;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (!IsGanado(e->id)) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (e == em) {
            continue;
        }
        if (!e->checkStatus(EM_STATUS_5)) {
            continue;
        }
        if (e->r_no[0] == 1 && e->r_no[1] == 0xD) {
            return false;
        }
    }
    return true;
}

static bool Em10TeleportCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (!STA_CK(STATUS_FLAG_22)) {
        return false;
    }
    switch (em->field_0x4ca) {
    case 0:
    case 2:
    case 6:
    case 7:
        break;
    default:
        return false;
    }
    if (wk->flag & 0x100) {
        return false;
    }
    if (em->field_0x4ac & 0x10) {
        return false;
    }
    if (wk->field_0x340 != 0) {
        return false;
    }
    float dis;
    float r;
    switch (pG->sound_kind) {
    case 0:
    default:
        r = 10000.0f;
    case 1:
        r = 25000.0f;
    }
    dis = SQ_DIST(&em->pos, &pG->sound_pos);
    if (dis > r * r) {
        return false;
    }
    Vec pos = pG->sound_pos;
    float y = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
    if (y == -100000.0f) {
        return false;
    }
    pos.y = y;
    em->setGoto(&pos, 6);
    return true;
}

static bool Em10OtherFindCk(cEm10* em)
{
    cEm* e;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (!IsGanado(e->id)) {
            continue;
        }
        if (e == em) {
            continue;
        }
        if (!e->checkStatus(EM_STATUS_5)) {
            continue;
        }
        float dis;
        int find = 0;
        if (e->r_no[0] == 2) {
            find = 1;
        }
        if (e->hp <= 0) {
            if (e->r_no[0] == 3 && e->r_no[1] != 3) {
                find = 1;
            } else {
                continue;
            }
        }
        if (find) {
            if (pG->stage == 1 && pG->room == 1) {
                return true;
            }
            dis = SQ_DIST(&em->pos, &e->pos);
            if (dis < 9e6f) {
                return true;
            }
            float ang = Muku(&em->pos, &e->pos, em->ang.y, PI);
            ang = ABSF(ang);
            if (ang < RAD(60.0f) && dis < 1e8f) {
                return true;
            }
        }
    }
    return false;
}

static bool Em10NearCk(cEm10* em)
{
    cEm* e;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (!IsGanado(e->id)) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (e == em) {
            continue;
        }
        if (!e->checkStatus(EM_STATUS_5)) {
            continue;
        }
        float dis = SQ_DIST(&em->pos, &e->pos);
        if (dis < 9e6f) {
            return true;
        }
    }
    return false;
}

static void Em10FindCall(cEm10* em)
{
    EM10_WORK* wk;
    cEm* e;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (!IsGanado(e->id)) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (e == em) {
            continue;
        }
        if (!e->checkStatus(EM_STATUS_5)) {
            continue;
        }
        float dis = SQ_DIST_XZ(&em->pos, &e->pos);
        if (em->field_0x4ac & 0x10) {
            if (dis > 1e8f) {
                continue;
            }
        } else {
            if (dis > 6.25e8f) {
                continue;
            }
        }
        wk = &((cEm10*)e)->wk;
        em->setFindPL();
    }
}

static void Em10NextAct(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (wk->wep_type == 0xC) {
        cParts* parts = wk->wep->getPartsPtr(2);
        if (parts->sca.x == 0.0f) {
            em->setWeaponFall();
        }
    }
    if (Em10LostCk(em)) {
        return;
    }
    switch (em->field_0x4bd) {
    case 0x24:
        em->r_no[0] = 1;
        em->r_no[1] = 0x50;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    case 0x25:
        em->r_no[0] = 1;
        em->r_no[1] = 0x50;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        return;
    case 0x2B:
        em->r_no[0] = 1;
        em->r_no[1] = 0x50;
        em->r_no[2] = 0;
        em->r_no[3] = 2;
        return;
    case 0x36:
        em->r_no[0] = 1;
        em->r_no[1] = 0x60;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    case 0x19:
        em->r_no[0] = 1;
        em->r_no[1] = 0x48;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    case 0x3E:
        em->r_no[0] = 1;
        em->r_no[1] = 0x6A;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    case 0x40:
        em->r_no[0] = 1;
        em->r_no[1] = 0x6C;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    case 0x23:
        if (wk->field_0x2cc < em->field_0x4a4) {
            em->field_0x4bd = 0;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 0x4F;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        break;
    case 0x3C:
        if (wk->field_0x2cc < em->field_0x4a4) {
            em->field_0x4bd = 0;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 0x68;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        break;
    }
    if (wk->wep2 && wk->parasite == NULL && wk->parasite_em == NULL) {
        if (wk->wep == NULL || wk->wep_type == 5) {
            em->setWeaponFall();
            em->r_no[0] = 1;
            em->r_no[1] = 0xC;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (Em10BombAct(em)) {
        return;
    }
    if (Em10ChainsawAct(em)) {
        return;
    }
    if (pG->pl_life <= 0) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x1B;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (em->field_0x4ac & 0x80) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x11;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (em->field_0x4ca == 3) {
        if (em->r_no[0] == 1 && em->r_no[1] == 0x1B) {
            return;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0x1B;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->field_0x3fa <= 0 && wk->field_0x2bc > 2.7488937f) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x15;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->wep_type == 8 || wk->wep_type == 0xC) {
        if (em->pl_dist < 9e6f && pG->rank < 10 && !(em->be_flag & 0x20000000)) {
            wk->field_0x3a8 = 120;
            em->r_no[0] = 1;
            em->r_no[1] = 0x11;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->flag & 1) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1B;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (Em10WaitCk(em)) {
        return;
    }
    if (Em10DashCk(em)) {
        return;
    }
    if (em->field_0x11d == 0x16) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x6D;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (!Em10RunCk(em)) {
        wk->field_0x3e1 = Rnd() % 11;
        em->r_no[0] = 1;
        em->r_no[1] = 0x10;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

static bool Em10LostCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (wk->field_0x340) {
    case 0:
        return false;
    case 1:
    case 2:
    case 3:
    case 4:
    default:
        em->r_no[0] = 1;
        em->r_no[1] = 0x13;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

static bool Em10WaitCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int wait = 0;

    if (wk->field_0x3c0 != 0) {
        wait = 1;
    }
    if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_9)) {
        wait = 1;
    }
    if (!wait) {
        return false;
    }
    if (em->field_0x4ca == 3) {
        if (em->r_no[0] == 1 && em->r_no[1] == 0x1B) {
            return true;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0x1B;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    if (em->pl_dist > 4000000.0f) {
        if (em->field_0x4ca == 2 || em->field_0x4ca == 6 || em->field_0x4ca == 7) {
            return false;
        }
        if (em->r_no[0] == 1 && em->r_no[1] == 0x1B) {
            return false;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0x1B;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    if (wk->wep_type == 4) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x1B;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x12;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

static void Em10SlopeMove(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec front;
    Vec back;
    Vec ofs;
    Mtx mat;
    float ang;
    float len;
    float y0;
    float y1;

    if (STA_CK(STATUS_FLAG_13)) {
        return;
    }
    if (wk->flag & 0x400000) {
        return;
    }
    if (wk->flag & 0x400) {
        return;
    }
    if (em->motion.state & 0x40000000) {
        return;
    }
    if (em->hp <= 0) {
        em->atari_info.field_0x14 = 0.0f;
    } else {
        if (wk->shield || em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
            em->atari_info.field_0x14 = em->atari_info.field_0x14 * 0.8f + 800.0f * 0.2f;
        } else {
            em->atari_info.field_0x14 = em->atari_info.field_0x14 * 0.8f + 250.0f * 0.2f;
        }
    }
    em->atari_info.field_0x24 = em->atari_info.field_0x14;
    if (wk->flag & 0x1000000) {
        em->atari_info.field_0x10 = em->atari_info.field_0x10 * 0.7f + 600.0f * 0.3f;
    } else if (wk->shield) {
        em->atari_info.field_0x10 = em->atari_info.field_0x10 * 0.7f + 500.0f * 0.3f;
    } else {
        em->atari_info.field_0x10 = em->atari_info.field_0x10 * 0.7f + 400.0f * 0.3f;
    }
    em->atari_info.field_0x20 = em->atari_info.field_0x10;
    em->atari_info.field_0x14 = em->atari_info.field_0x14 * 0.7f + 250.0f * 0.3f;
    if (wk->flag & 0x1000000) {
        len = em->atari_info.field_0x10 * em->sca.z - 100.0f;
        front.x = 0.0f;
        front.y = 1000.0f;
        front.z = len;
        back.x = 0.0f;
        back.y = 1000.0f;
        back.z = -len;
        PSMTXMultVec(em->field_0x10, &front, &front);
        PSMTXMultVec(em->field_0x10, &back, &back);
        y0 = SatMgr.getFloor(&front, NULL, 600.0f, 100000.0f, 0);
        y1 = SatMgr.getFloor(&back, NULL, 600.0f, 100000.0f, 0);
        if (y0 == -100000.0f) {
            y0 = em->pos.y;
        }
        if (y1 == -100000.0f) {
            y1 = em->pos.y;
        }
        y0 = y0 - y1;
        if (y0 > 1500.0f) {
            y0 = 0.0f;
        }
        if (y0 < -1500.0f) {
            y0 = 0.0f;
        }
        len = SQRTF(SQ_DIST_XZ(&front, &back));
        ang = -Vu0Atan2f(y0, len);
        if (wk->field_0x3b8 != 0) {
            wk->field_0x3b8--;
        }
    } else {
        ang = 0.0f;
        wk->field_0x3b8 = 30;
    }
    wk->field_0x80.x = wk->field_0x80.x * 0.95f + ang * 0.05f;
    RotMatrix(mat, wk->field_0x80);
    len = wk->field_0x80.x;
    if (len > 0.0f) {
        len -= 0.1f;
        if (len < 0.0f) {
            len = 0.0f;
        }
    } else {
        len += 0.1f;
        if (len > 0.0f) {
            len = 0.0f;
        }
    }
    if (wk->field_0x3b8 == 0 || wk->field_0x3b8 == 30) {
        len = 0.0f;
    }
    len *= 150.0f;
    wk->field_0x384 = wk->field_0x384 * 0.9f + len * 0.1f;
    ofs.x = 0.0f;
    ofs.y = 0.0f;
    ofs.z = wk->field_0x384;
    PSMTXMultVecSR(em->field_0x10, &ofs, &ofs);
    PSVECAdd(&em->pos, &ofs, &em->pos);
    PSMTXConcat(em->field_0x10, mat, em->field_0x10);
    TransMatrix(em->field_0x10, em->pos);
}

static void Em10CatchCamera(cEm10* em, u32 no0, float dist, u32 no1)
{
    static float dist_max = 3000.0f;
    EM10_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    cParts* pl_parts;
    cParts* parts;
    Vec pos;

    switch (no0) {
    case 0:
    default:
        pos.x = 500.0f;
        pos.y = 1600.0f;
        pos.z = -2000.0f;
        PSMTXMultVec(pPL->field_0x10, &pos, &wk->field_0xd0);
        break;
    case 1:
        pos.x = 1500.0f;
        pos.y = 1600.0f;
        pos.z = 500.0f;
        PSMTXMultVec(pPL->field_0x10, &pos, &wk->field_0xd0);
        break;
    }
    pl_parts = pPL->getPartsPtr(4);
    parts = em->getPartsPtr(4);
    PSVECAdd(&pl_parts->world, &parts->world, &pos);
    PSVECScale(&pos, &pos, 0.5f);
    {
        float len;
        Vec dir;
        PSVECSubtract(&cam->target, &cam->pos, &dir);
        len = PSVECMag(&dir);
        if (len > dist_max) {
            VECNormalize(&dir, &dir);
            PSVECScale(&dir, &dir, dist_max);
            PSVECAdd(&cam->pos, &dir, &cam->target);
        }
    }
    if (no1 != 0) {
        PosToPos(&cam->target, &pos, &wk->camera.target, dist);
        PosToPos(&cam->pos, &wk->field_0xd0, &wk->camera.pos, dist);
        pos.x = fRand1_1() * 10.0f;
        pos.y = fRand1_1() * 10.0f;
        pos.z = fRand1_1() * 10.0f;
        PSVECAdd(&wk->camera.pos, &pos, &wk->camera.pos);
        PSVECAdd(&wk->camera.target, &pos, &wk->camera.target);
    } else {
        PosToPos(&cam->target, &pos, &wk->camera.target, dist);
        PosToPos(&cam->pos, &wk->field_0xd0, &wk->camera.pos, dist);
    }
    float dis = SQ_DIST(&wk->camera.pos, &wk->camera.target);
    Vec hit;
    if (dis > 100.0f) {
        Vec dir;
        PSVECSubtract(&wk->camera.pos, &wk->camera.target, &dir);
        VECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 250.0f);
        PSVECAdd(&wk->camera.pos, &dir, &wk->camera.pos);
        if (EatMgr.hitCheck(wk->camera.target, wk->camera.pos, &hit, NULL, 0x8000, 0)) {
            wk->camera.pos = hit;
        }
        PSVECSubtract(&wk->camera.pos, &dir, &wk->camera.pos);
    }
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    wk->camera.fovy = 55.0f;
    CameraSetOrientationUp(&wk->camera);
    CamCtrl.SetExtraCamera(&wk->camera);
}

static void Em10WaterCamera(cEm10* em)
{
    static Vec right = { 1300.0f, 500.0f, 0.0f };
    static Vec left = { -1300.0f, 500.0f, 0.0f };
    EM10_WORK* wk = &em->wk;
    cParts* parts;
    Vec pos;
    Vec hit;
    float height;

    if (Rnd() & 1) {
        pos = right;
    } else {
        pos = left;
    }
    PSMTXMultVec(em->field_0x10, &pos, &wk->field_0xd0);
    parts = pPL->getPartsPtr(4);
    pos = parts->world;
    if (GetWaterHeight(em->pos, &height) && wk->field_0xd0.y < height) {
        wk->field_0xd0.y = em->pos.y + 1500.0f;
    }
    if (EatMgr.hitCheck(pos, wk->field_0xd0, &hit, NULL, 0, 0)) {
        Vec dir;
        float len;
        PSVECSubtract(&hit, &pos, &dir);
        len = SQRTF(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        len -= 250.0f;
        VECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, len);
        PSVECAdd(&pos, &dir, &wk->field_0xd0);
    }
    wk->camera.target = pos;
    wk->camera.pos = wk->field_0xd0;
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    wk->camera.fovy = 55.0f;
    CameraSetOrientationUp(&wk->camera);
}

static void Em10HoldCamera(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    cParts* parts = pPL->getPartsPtr(4);
    Vec pos;
    Vec dir;
    float len;
    float dis;
    Vec hit;

    pos = parts->world;
    PSVECSubtract(&wk->field_0xd0, &pos, &dir);
    len = dir.x * dir.x + dir.z * dir.z;
    if (len > 2890000.0f) {
        dir.y = 0.0f;
        VECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 1700.0f);
        PSVECAdd(&pos, &dir, &dir);
        dir.y = wk->field_0xd0.y;
        PosToPos(&wk->field_0xd0, &dir, &wk->field_0xd0, 0.2f);
    }
    PosToPos(&cam->target, &pos, &wk->camera.target, 1.0f);
    PosToPos(&cam->pos, &wk->field_0xd0, &wk->camera.pos, 1.0f);
    dis = SQ_DIST(&wk->camera.pos, &wk->camera.target);
    if (dis > 100.0f) {
        Vec dir;
        PSVECSubtract(&wk->camera.pos, &wk->camera.target, &dir);
        VECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 250.0f);
        PSVECAdd(&wk->camera.pos, &dir, &wk->camera.pos);
        if (EatMgr.hitCheck(wk->camera.target, wk->camera.pos, &hit, NULL, 0x8000, 0)) {
            wk->camera.pos = hit;
        }
        PSVECSubtract(&wk->camera.pos, &dir, &wk->camera.pos);
    }
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    wk->camera.fovy = 55.0f;
    CameraSetOrientationUp(&wk->camera);
    CamCtrl.SetExtraCamera(&wk->camera);
}

static void Em10DieCamera(cEm10* em, u32 no0, u32 no1)
{
    EM10_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    Vec pos;
    Vec target;
    float dis;
    Vec hit;

    switch (no0) {
    case 0:
    default:
        pos.x = 1716.6f;
        pos.y = 3074.7f;
        pos.z = 266.8f;
        target.x = -124.6f;
        target.y = 748.4f;
        target.z = -23.5f;
        wk->camera.fovy = 50.0f;
        break;
    case 1:
        if (isEffJpn()) {
            pos.x = 762.0f;
            pos.y = 1953.0f;
            pos.z = 263.0f;
            target.x = -110.0f;
            target.y = 1083.0f;
            target.z = 212.0f;
        } else {
            pos.x = -651.2f;
            pos.y = 2688.1f;
            pos.z = 147.3f;
            target.x = 174.0f;
            target.y = 887.6f;
            target.z = -17.1f;
        }
        wk->camera.fovy = 50.0f;
        break;
    case 2:
        pos.x = 120.0f;
        pos.y = 1689.9f;
        pos.z = 1118.5f;
        target.x = 9.2f;
        target.y = 1518.8f;
        target.z = -149.1f;
        wk->camera.fovy = 30.0f;
        break;
    case 3:
        if (isEffJpn()) {
            pos.x = -1120.0f;
            pos.y = 1269.0f;
            pos.z = -494.1f;
            target.x = -16.0f;
            target.y = 1288.0f;
            target.z = 90.0f;
        } else {
            pos.x = -87.3f;
            pos.y = 1451.2f;
            pos.z = -543.1f;
            target.x = 15.6f;
            target.y = 1250.6f;
            target.z = 293.6f;
        }
        wk->camera.fovy = 50.0f;
        break;
    case 4:
        pos.x = -957.6f;
        pos.y = 1741.7f;
        pos.z = -87.0f;
        target.x = 104.5f;
        target.y = 1234.5f;
        target.z = 120.06f;
        wk->camera.fovy = 50.0f;
        break;
    }
    PSMTXMultVec(pPL->field_0x10, &pos, &pos);
    PSMTXMultVec(pPL->field_0x10, &target, &target);
    if (no1 != 0) {
        PosToPos(&cam->target, &target, &wk->camera.target, 1.0f);
        PosToPos(&cam->pos, &pos, &wk->camera.pos, 1.0f);
        pos.x = fRand1_1() * 10.0f;
        pos.y = fRand1_1() * 10.0f;
        pos.z = fRand1_1() * 10.0f;
        PSVECAdd(&wk->camera.pos, &pos, &wk->camera.pos);
        PSVECAdd(&wk->camera.target, &pos, &wk->camera.target);
    } else {
        PosToPos(&cam->target, &target, &wk->camera.target, 1.0f);
        PosToPos(&cam->pos, &pos, &wk->camera.pos, 1.0f);
    }
    dis = SQ_DIST(&wk->camera.pos, &wk->camera.target);
    if (dis > 100.0f) {
        Vec dir;
        PSVECSubtract(&wk->camera.pos, &wk->camera.target, &dir);
        VECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 250.0f);
        PSVECAdd(&wk->camera.pos, &dir, &wk->camera.pos);
        if (EatMgr.hitCheck(wk->camera.target, wk->camera.pos, &hit, NULL, 0x8000, 0)) {
            wk->camera.pos = hit;
        }
        PSVECSubtract(&wk->camera.pos, &dir, &wk->camera.pos);
    }
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    CameraSetOrientationUp(&wk->camera);
    CamCtrl.SetExtraCamera(&wk->camera);
}

static void Em10DieCamera2(cEm10* em, u32 no)
{
    EM10_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    Vec pos;
    Vec target;
    float dis;
    Vec hit;

    switch (no) {
    case 0:
    default:
        pos.x = 957.0f;
        pos.y = 1872.0f;
        pos.z = 676.0f;
        target.x = -122.0f;
        target.y = 1622.0f;
        target.z = 49.0f;
        break;
    case 1:
        pos.x = -1105.0f;
        pos.y = 1590.1884f;
        pos.z = -686.0f;
        target.x = -114.0f;
        target.y = 1589.0f;
        target.z = 54.0f;
        break;
    case 2:
        pos.x = -1665.0f;
        pos.y = 1750.1f;
        pos.z = 1387.4f;
        target.x = -39.4f;
        target.y = 1339.7f;
        target.z = 376.8f;
        break;
    case 3:
        pos.x = 1563.0f;
        pos.y = 976.6f;
        pos.z = -693.4f;
        target.x = -71.6f;
        target.y = 1339.7f;
        target.z = 318.0f;
        break;
    }
    wk->camera.fovy = 50.0f;
    PSMTXMultVec(pPL->field_0x10, &pos, &pos);
    PSMTXMultVec(pPL->field_0x10, &target, &target);
    PosToPos(&cam->target, &target, &wk->camera.target, 0.2f);
    PosToPos(&cam->pos, &pos, &wk->camera.pos, 0.2f);
    dis = SQ_DIST(&wk->camera.pos, &wk->camera.target);
    if (dis > 100.0f) {
        Vec dir;
        PSVECSubtract(&wk->camera.pos, &wk->camera.target, &dir);
        VECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 250.0f);
        PSVECAdd(&wk->camera.pos, &dir, &wk->camera.pos);
        if (EatMgr.hitCheck(wk->camera.target, wk->camera.pos, &hit, NULL, 0x8000, 0)) {
            wk->camera.pos = hit;
        }
        PSVECSubtract(&wk->camera.pos, &dir, &wk->camera.pos);
    }
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    CameraSetOrientationUp(&wk->camera);
    CamCtrl.SetExtraCamera(&wk->camera);
}

static void Em10ParasiteInit(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cObj16* obj;
    Vec pos;
    Vec ang;
    u32 mdl;
    u32 tex;
    u32 kind;
    u32 mot0;
    u32 mot1;
    u32 mot2;
    u32 mot3;
    u32 mot4;
    u32 mot5;
    u32 mot6;
    u32 mot7;
    u32 mot8;
    u32 mot9;
    u32 mot10;
    int parts;
    u32 frame;

    if (em->hp <= 0) {
        return;
    }
    em->field_0x4ac |= 0x20;
    em->field_0x4ac &= ~0x80;
    if (wk->field_0x3fb == 1) {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x5B, 0, 0, em, NULL);
    } else {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 8, 0, 0, em, NULL);
    }
    if (Em10ParasiteEmCk(em)) {
        return;
    }
    frame = (*(u16*)EmMotion(em, 595) & 0x3FFF) / 4;
    switch (wk->field_0x3fb) {
    case 0:
    case 2:
    default:
        mdl = (u32)EmMotion(em, 633);
        tex = (u32)EmMotion(em, 634);
        kind = 2;
        mot0 = (u32)EmMotion(em, 635);
        mot1 = (u32)EmMotion(em, 636);
        mot2 = (u32)EmMotion(em, 640);
        mot3 = (u32)EmMotion(em, 642);
        mot4 = (u32)EmMotion(em, 643);
        mot5 = (u32)EmMotion(em, 643);
        mot6 = (u32)EmMotion(em, 643);
        mot7 = (u32)EmMotion(em, 637);
        mot8 = (u32)EmMotion(em, 641);
        mot9 = (u32)EmMotion(em, 638);
        mot10 = (u32)EmMotion(em, 639);
        parts = 1;
        break;
    case 1:
        mdl = (u32)EmMotion(em, 644);
        tex = (u32)EmMotion(em, 645);
        kind = 3;
        mot0 = (u32)EmMotion(em, 646);
        mot1 = (u32)EmMotion(em, 646);
        mot2 = (u32)EmMotion(em, 647);
        mot3 = (u32)EmMotion(em, 648);
        mot4 = (u32)EmMotion(em, 652);
        mot5 = (u32)EmMotion(em, 650);
        mot6 = (u32)EmMotion(em, 653);
        mot7 = (u32)EmMotion(em, 649);
        mot8 = (u32)EmMotion(em, 649);
        mot9 = (u32)EmMotion(em, 651);
        mot10 = (u32)EmMotion(em, 651);
        parts = 0;
        break;
    }
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    wk->parasite = (cObj16*)SetObj16(mdl, tex, em, em, 3, kind, &pos, &ang);
    if (wk->parasite) {
        wk->parasite->setDieEff();
        wk->parasite->setMotData(mot0, mot1, mot2, mot3, mot4, mot5, mot6, mot7, mot8, mot9, mot10);
        EstSet(wk->parasite, 0xFFFFFFFF, NULL, NULL, 0x10, 0xE, 0, wk->field_0x3da, wk->parasite, NULL);
        wk->parasite->setPlDmgMot((u32)EmMotion(em, 378), (u32)EmMotion(em, 379));
    }
    if (pG->room_no >= 0x400 && pG->room_no < 0x405) {
        parts = 0;
    }
    if (parts) {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = RAD(-38.0f);
        ang.y = 0.0f;
        ang.z = 0.0f;
        obj = (cObj16*)SetObj16((u32)EmMotion(em, 593), (u32)EmMotion(em, 594), em, (cEm*)wk->parasite, 0x16, 1, &pos, &ang);
        if (obj) {
            MotSetObj16(obj, (u32)EmMotion(em, 595), 4, 0);
            wk->parasite_parts[0] = obj;
        }
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = RAD(-30.0f);
        obj = (cObj16*)SetObj16((u32)EmMotion(em, 593), (u32)EmMotion(em, 594), em, (cEm*)wk->parasite, 0x18, 1, &pos, &ang);
        if (obj) {
            MotSetObj16(obj, (u32)EmMotion(em, 595), 4, frame * 2);
            wk->parasite_parts[2] = obj;
        }
    }
    SndCall(8, 0x8A, &em->pos, em->id, 0, em);
    wk->field_0x3c0 = 45;
}

static void Em10SetStandMotion(cEm10* em, u32 hokan)
{
    EM10_WORK* wk = &em->wk;
    u32 flag;
    void* mot;
    u32 frame;

    if (em->field_0x4ac & 0x1000000) {
        flag = 0x45;
    } else {
        flag = 5;
    }
    if (em->field_0x11d == 6) {
        flag &= ~1;
    }
    mot = EmMotion(em, 5);
    if (wk->wep) {
        if (wk->wep_type == 1) {
            mot = EmMotion(em, 330);
        }
        if (wk->wep_type == 4) {
            mot = EmMotion(em, 230);
        }
        if (wk->wep_type == 0xB) {
            mot = EmMotion(em, 215);
        }
        if (wk->wep_type == 7) {
            mot = EmMotion(em, 215);
        }
        if (wk->wep_type == 9) {
            mot = EmMotion(em, 215);
        }
        if (wk->wep_type == 6) {
            mot = EmMotion(em, 314);
        }
        if (wk->wep_type == 0xC) {
            mot = EmMotion(em, 380);
        }
    }
    if (wk->shield) {
        mot = EmMotion(em, 357);
    }
    if (em->field_0x11d == 6) {
        mot = EmMotion(em, 164);
    }
    if (em->field_0x11d == 0xA) {
        mot = EmMotion(em, 264);
    }
    if (em->field_0x11d == 0xD) {
        mot = EmMotion(em, 264);
    }
    if (em->field_0x11d == 2) {
        mot = EmMotion(em, 399);
    }
    frame = *(u16*)mot & 0x3FFF;
    frame = Rnd() % frame;
    MotionSetCore(em, &em->motion, mot, NULL, hokan, flag, frame);
}

static void Em10SetWalkMotion(cEm10* em, u32 hokan)
{
    EM10_WORK* wk = &em->wk;
    void* mot;
    void* seq;
    u32 frame;
    u32 flag;
    u32 no;
    u32 type;

    type = 0;
    if (wk->field_0x3fb == 1) {
        type = 8;
    }
    if (em->field_0x11d == 6) {
        type = 7;
    }
    if (wk->wep) {
        if (!(wk->flag & 0x20000000) && (wk->flag & 0x100)) {
            type = 3;
        }
        if (wk->wep_type == 1) {
            type = 4;
        }
        if (wk->wep_type == 4) {
            type = 5;
        }
        if (wk->wep_type == 8 || wk->wep_type == 0xC) {
            type = 6;
        }
        if (wk->wep_type == 6) {
            type = 9;
        }
        if (wk->wep_type == 0xC) {
            type = 12;
        }
    }
    if (wk->shield) {
        type = 10;
    }
    if (em->field_0x11d == 0xA) {
        type = 11;
    }
    if (em->field_0x11d == 0xD) {
        type = 11;
    }
    if (em->field_0x11d == 2) {
        type = 13;
    }
    if (em->field_0x4ac & 0x1000000) {
        flag = 0x45;
    } else {
        flag = 5;
    }
    no = em->list_no % 5;
    if (CheckInWater(em, 0)) {
        no = 1;
    }
    if (SYS_CK(SYSTEM_FLAG_00) || SYS_CK(SYSTEM_FLAG_01)) {
        if (no == 2) {
            no = 1;
        }
        if (no == 4) {
            no = 3;
        }
    }
    switch (type) {
    case 0:
    default:
        switch (wk->field_0x3d4) {
        case 0:
        default:
            mot = EmMotion(em, 8);
            switch (no) {
            case 0:
            default:
                seq = EmMotion(em, 9);
                break;
            case 1:
                seq = EmMotion(em, 10);
                break;
            case 2:
                seq = EmMotion(em, 11);
                break;
            case 3:
                seq = EmMotion(em, 12);
                break;
            case 4:
                seq = EmMotion(em, 13);
                break;
            }
            break;
        case 1:
            mot = EmMotion(em, 14);
            switch (no) {
            case 0:
            default:
                seq = EmMotion(em, 15);
                break;
            case 1:
                seq = EmMotion(em, 16);
                break;
            case 2:
                seq = EmMotion(em, 17);
                break;
            case 3:
                seq = EmMotion(em, 18);
                break;
            case 4:
                seq = EmMotion(em, 19);
                break;
            }
            break;
        }
        break;
    case 3:
        mot = EmMotion(em, 216);
        switch (no) {
        case 0:
        default:
            seq = EmMotion(em, 217);
            break;
        case 1:
            seq = EmMotion(em, 218);
            break;
        case 2:
            seq = EmMotion(em, 219);
            break;
        case 3:
            seq = EmMotion(em, 220);
            break;
        case 4:
            seq = EmMotion(em, 221);
            break;
        }
        break;
    case 4:
        mot = EmMotion(em, 331);
        switch (no) {
        case 0:
        default:
            seq = EmMotion(em, 332);
            break;
        case 1:
            seq = EmMotion(em, 333);
            break;
        case 2:
            seq = EmMotion(em, 334);
            break;
        case 3:
            seq = EmMotion(em, 335);
            break;
        case 4:
            seq = EmMotion(em, 336);
            break;
        }
        break;
    case 5:
        if (wk->flag & 0x100) {
            mot = EmMotion(em, 239);
            seq = EmMotion(em, 240);
        } else {
            mot = EmMotion(em, 237);
            seq = EmMotion(em, 238);
        }
        break;
    case 6:
        mot = EmMotion(em, 294);
        switch (no) {
        case 0:
        default:
            seq = EmMotion(em, 295);
            break;
        case 1:
            seq = EmMotion(em, 296);
            break;
        case 2:
            seq = EmMotion(em, 297);
            break;
        case 3:
            seq = EmMotion(em, 298);
            break;
        case 4:
            seq = EmMotion(em, 299);
            break;
        }
        if (!(wk->flag & 0x100)) {
            mot = EmMotion(em, 292);
            seq = EmMotion(em, 293);
        }
        break;
    case 7:
        mot = EmMotion(em, 168);
        seq = EmMotion(em, 171);
        break;
    case 8:
        mot = EmMotion(em, 206);
        switch (no) {
        case 0:
        default:
            seq = EmMotion(em, 207);
            break;
        case 1:
            seq = EmMotion(em, 208);
            break;
        case 2:
            seq = EmMotion(em, 209);
            break;
        case 3:
            seq = EmMotion(em, 210);
            break;
        case 4:
            seq = EmMotion(em, 211);
            break;
        }
        break;
    case 9:
        mot = EmMotion(em, 315);
        seq = EmMotion(em, 316);
        break;
    case 10:
        mot = EmMotion(em, 358);
        seq = EmMotion(em, 359);
        break;
    case 11:
        mot = EmMotion(em, 265);
        seq = EmMotion(em, 266);
        break;
    case 12:
        mot = EmMotion(em, 381);
        seq = EmMotion(em, 382);
        break;
    case 13:
        mot = EmMotion(em, 400);
        seq = EmMotion(em, 401);
        break;
    }
    frame = (u32)((float)(*(u16*)mot & 0x3FFF) * em->r_no[3] / 256.0f);
    MotionSetCore(em, &em->motion, mot, seq, hokan, flag, frame);
}

static void Em10SetRunMotion(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    void* mot;
    void* seq;
    u32 frame;
    u32 flag;
    u32 no;

    if (em->field_0x4ac & 0x1000000) {
        flag = 0x45;
    } else {
        flag = 5;
    }
    no = em->list_no % 5;
    if (CheckInWater(em, 0)) {
        no = 1;
    }
    if (SYS_CK(SYSTEM_FLAG_00) || SYS_CK(SYSTEM_FLAG_01)) {
        if (no == 2) {
            no = 1;
        }
        if (no == 4) {
            no = 3;
        }
    }
    if (pG->room_no == 0x30F || pG->room_no == 0x334) {
        /* no motion of their own */
    }
    mot = EmMotion(em, 174);
    switch (no) {
    default:
        seq = EmMotion(em, 175);
        break;
    case 1:
        seq = EmMotion(em, 176);
        break;
    case 2:
        seq = EmMotion(em, 177);
        break;
    case 3:
        seq = EmMotion(em, 178);
        break;
    case 4:
        seq = EmMotion(em, 179);
        break;
    }
    if (wk->wep && wk->wep_type == 4) {
        mot = EmMotion(em, 241);
        switch (no) {
        default:
            seq = EmMotion(em, 242);
            break;
        case 1:
            seq = EmMotion(em, 243);
            break;
        case 2:
            seq = EmMotion(em, 244);
            break;
        case 3:
            seq = EmMotion(em, 245);
            break;
        case 4:
            seq = EmMotion(em, 246);
            break;
        }
    }
    if (wk->wep && wk->wep_type == 1) {
        mot = EmMotion(em, 337);
        switch (no) {
        default:
            seq = EmMotion(em, 338);
            break;
        case 1:
            seq = EmMotion(em, 339);
            break;
        case 2:
            seq = EmMotion(em, 340);
            break;
        case 3:
            seq = EmMotion(em, 341);
            break;
        case 4:
            seq = EmMotion(em, 342);
            break;
        }
    }
    if (wk->wep && wk->wep_type == 6) {
        mot = EmMotion(em, 320);
        seq = EmMotion(em, 321);
    }
    if (wk->wep && (wk->wep_type == 7 || wk->wep_type == 0xB || wk->wep_type == 9)) {
        mot = EmMotion(em, 222);
        switch (no) {
        default:
            seq = EmMotion(em, 223);
            break;
        case 1:
            seq = EmMotion(em, 224);
            break;
        case 2:
            seq = EmMotion(em, 225);
            break;
        case 3:
            seq = EmMotion(em, 226);
            break;
        case 4:
            seq = EmMotion(em, 227);
            break;
        }
    }
    if (em->field_0x11d == 6) {
        mot = EmMotion(em, 169);
        seq = EmMotion(em, 172);
    }
    if (wk->shield) {
        mot = EmMotion(em, 360);
        seq = EmMotion(em, 361);
    }
    if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
        mot = EmMotion(em, 269);
        seq = EmMotion(em, 270);
    }
    if (wk->wep && wk->wep_type == 0xC) {
        mot = EmMotion(em, 383);
        seq = EmMotion(em, 384);
    }
    if (em->field_0x11d == 2) {
        mot = EmMotion(em, 402);
        seq = EmMotion(em, 403);
    }
    frame = (u32)((float)(*(u16*)mot & 0x3FFF) * em->r_no[3] / 256.0f);
    MotionSetCore(em, &em->motion, mot, seq, 5, flag, frame);
}

static bool Em10RunCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float dis;
    float ang;
    cEm* e;
    u32 i;
    u32 num;
    u32 max;
    u8 frame;

    if (wk->wep_type == 9 && wk->field_0x370 != 0) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x11;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
        return false;
    }
    if (wk->parasite_em) {
        return false;
    }
    if (wk->parasite) {
        return false;
    }
    if ((em->field_0x4ac & 0x400) && wk->field_0x340 == 0) {
        return false;
    }
    if (em->field_0x4ac & 0x40) {
        return false;
    }
    if (pG->rank < 2) {
        return false;
    }
    if (em->field_0x4ac & 0x80) {
        wk->field_0x3e1 = Rnd() % 3;
        em->r_no[0] = 1;
        em->r_no[1] = 0x11;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    if (em->field_0x4ca == 3) {
        if (em->r_no[0] == 1 && em->r_no[1] == 0x1B) {
            return true;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0x1B;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    if (wk->flag & 0x20000000) {
        wk->field_0x3e1 = Rnd() % 3;
        em->r_no[0] = 1;
        em->r_no[1] = 0x11;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    dis = 1.225e7f;
    if (pG->rank >= 7) {
        dis = 4000000.0f;
    }
    if (em->pl_dist < dis) {
        return false;
    }
    if (wk->field_0x388 != 0) {
        return false;
    }
    if (!(wk->flag & 1)) {
        return false;
    }
    ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
    ang = ABSF(ang);
    if (pG->rank < 7 && ang > RAD(22.5f)) {
        return false;
    }
    num = 0;
    for (i = 0; i < EmMgr.getArrayNum(); i++) {
        e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (!IsGanado(e->id)) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (e == em) {
            continue;
        }
        if (!e->checkStatus(EM_STATUS_5)) {
            continue;
        }
        if (e->pl_dist < 1.225e7f) {
            num++;
        }
    }
    max = 0;
    if (pG->rank >= 4) {
        max = 1;
    }
    if (wk->field_0x3fb != 0) {
        max = 2;
    }
    if (pG->rank >= 7) {
        max = 3;
    }
    if (pG->rank >= 10) {
        max = 6;
    }
    if (num > max) {
        return false;
    }
    frame = MotionRate(&em->motion);
    frame = 0;
    wk->field_0x3e1 = Rnd() % 3;
    em->r_no[0] = 1;
    em->r_no[1] = 0x11;
    em->r_no[2] = 0;
    em->r_no[3] = frame;
    return true;
}

static bool Em10DashCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    EM10_WORK* e_wk;
    u32 num;

    if (Em10LostCk(em)) {
        return true;
    }
    if (em->field_0x4ac & 0x40) {
        return false;
    }
    if (wk->flag & 0x8000000) {
        return false;
    }
    if (em->field_0x11d == 0x16) {
        return false;
    }
    if (em->field_0x4ac & 0x80) {
        wk->field_0x3e1 = Rnd() % 3;
        em->r_no[0] = 1;
        em->r_no[1] = 0x11;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    if (wk->wep_type == 9 && wk->field_0x370 != 0) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x11;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    if ((pG->stage == 1 && pG->room == 1) || (pG->stage == 1 && pG->room == 0x11) || (pG->stage == 4 && pG->room == 0) ||
        (pG->stage == 5 && pG->room == 0) || (pG->stage == 5 && pG->room == 4)) {
        if (pPL->pos.y > 6000.0f && em->pl_dist < 1.44e8f) {
            if (em->pl_dist < 3.6e7f) {
                Vec point[4] = {
                    { 13913.0f, 215.0f, 322.0f },
                    { 10172.0f, 215.0f, 1311.0f },
                    { 14208.0f, 215.0f, -11076.0f },
                    { 23407.0f, 1215.0f, -1110.0f },
                };
                em->setGoto(&point[Rnd() & 3], 12);
                return false;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1B;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return true;
        }
    }
    if (em->field_0x4ca == 3) {
        if (em->r_no[0] == 1 && em->r_no[1] == 0x1B) {
            return true;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0x1B;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    if (Em10ReturnCk(em)) {
        return true;
    }
    if (em->field_0x4ca == 0 && wk->field_0x3ed == 0 && wk->field_0x2cc > em->field_0x4a4 + 2000.0f) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x1B;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    if (wk->flag & 0x8000000) {
        if (Em10OtherDashCk(em)) {
            return true;
        }
        return false;
    }
    if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
        return false;
    }
    num = 0;
    cEm* e;
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (!IsGanado(e->id)) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (e == em) {
            continue;
        }
        if (!e->checkStatus(EM_STATUS_5)) {
            continue;
        }
        e_wk = &((cEm10*)e)->wk;
        if (e_wk->field_0x2c4 < wk->field_0x2c4) {
            num++;
        }
    }
    if (pG->rank < 2 && num == 0) {
        return false;
    }
    if (pG->rank < 4 && num < 2) {
        return false;
    }
    if (num < 4) {
        return false;
    }
    if (em->field_0x4ca == 2 || em->field_0x4ca == 6 || em->field_0x4ca == 7) {
        if (pG->rank < 4) {
            if (wk->field_0x2c4 > 6000.0f) {
                return false;
            }
        } else {
            if (wk->field_0x2c4 > 4000.0f) {
                return false;
            }
        }
    }
    if (num < 8 && wk->field_0x2c4 > 8000.0f) {
        return false;
    }
    if (wk->field_0x2c4 > 12000.0f) {
        return false;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x1B;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

static bool Em10OtherDashCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    EM10_WORK* e_wk;
    u32 num;
    cEm* e;

    if (!(wk->flag & 0x8000000)) {
        return false;
    }
    num = 0;
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (!IsGanado(e->id)) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (e == em) {
            continue;
        }
        if (!e->checkStatus(EM_STATUS_5)) {
            continue;
        }
        e_wk = &((cEm10*)e)->wk;
        if (!(e_wk->flag & 0x8000000)) {
            continue;
        }
        if (e_wk->field_0x2c8 < wk->field_0x2c8) {
            num++;
        }
    }
    if (pG->rank < 4) {
        if (num < 2) {
            return false;
        }
    } else {
        if (num < 4) {
            return false;
        }
    }
    if (em->field_0x4ca == 2 || em->field_0x4ca == 6 || em->field_0x4ca == 7) {
        if (pG->rank < 4) {
            if (wk->field_0x2c8 > 6000.0f) {
                return false;
            }
        } else {
            if (wk->field_0x2c8 > 4000.0f) {
                return false;
            }
        }
    }
    if (num < 8 && wk->field_0x2c8 > 8000.0f) {
        return false;
    }
    if (wk->field_0x2c8 > 12000.0f) {
        return false;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x1B;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

static void Em10FuseMove(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cParts* parts;

    if (wk->wep_type != 4) {
        return;
    }
    if (wk->wep == NULL) {
        return;
    }
    parts = wk->wep->getPartsPtr(1);
    if (pG->field_0x8240[0] & 1) {
        parts->pos.z = 0.0f;
    } else {
        parts->pos.z = 10.0f;
    }
}

static bool Em10AtkHitCk(cEm10* em, Vec* pos0, Vec* pos1, u32 type, u32 flag)
{
    EM10_WORK* wk = &em->wk;
    ATK_INFO atk;
    int hit;
    Vec pos;
    Vec ang;
    cParts* parts;
    float rate;
    Vec dir;
    float len;
    cParts* snd_parts;

    Em10BellHitCk(em, pos0, type);
    if (wk->field_0x3d1 != 0) {
        return false;
    }
    rate = Em10GetDamageRate(em);
    atk = Em10_atk[type];
    switch (type) {
    default:
        atk.field_0x08 = (u16)(atk.field_0x08 * rate);
        break;
    case 13:
        switch (wk->field_0x100) {
        case 0:
            atk.field_0x08 = 640;
            break;
        case 1:
            atk.field_0x08 = 320;
            break;
        default:
            atk.field_0x08 = 160;
            break;
        }
    }
    if ((em->field_0x4ac & 4) && !SYS_CK(SYSTEM_FLAG_1A)) {
        atk.field_0x08 = atk.field_0x08 / 2 + 1;
    }
    if (STA_CK(STATUS_FLAG_32) && pG->rank >= 4) {
        atk.field_0x08 = 9999;
        atk.field_0x0a = 4;
    }
    hit = EmAtkHitCk(&atk, pos0, pos1, 0);
    if (hit) {
        if (pG->rank < 4) {
            wk->field_0x3c0 = 60;
            Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 60);
            Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
        } else if (pG->rank >= 7) {
            wk->field_0x3c0 = 30;
            Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 30);
            Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 90);
        } else {
            wk->field_0x3c0 = 45;
            Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 45);
            Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
        }
        if (hit & 1) {
            switch (type) {
            case 0:
            default:
                EmPlBloodSet2(em, pos0, 1, 0x10, 0xB);
                break;
            case 9:
                EmPlBloodSet2(em, pos0, 1, 0x10, 0x39);
                if (wk->wep && wk->wep_type == 6) {
                    EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x6A, 0, 0, wk->wep, NULL);
                }
                break;
            case 10:
                EmPlBloodSet2(em, pos0, 1, 0x10, 0x6B);
                if (wk->wep && wk->wep_type == 6) {
                    EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x6A, 0, 0, wk->wep, NULL);
                }
                break;
            case 8:
                EmPlBloodSet2(em, pos0, 1, 0x10, 7);
                break;
            case 1:
                EmPlBloodSet2(em, pos0, 1, 0x10, 0x54);
                break;
            case 4:
                EmPlBloodSet2(em, pos0, 1, 0x10, 0x5A);
                break;
            case 2:
                if (em->motion.flag & 0x40) {
                    pPL->dmg_info.pos = em->pos;
                    EmPlBloodSet2(em, pos0, 1, 0x10, 0x66);
                } else {
                    pPL->dmg_info.pos = em->pos;
                    EmPlBloodSet2(em, pos0, 1, 0x10, 0x67);
                }
                EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x10, 0x68, 0, 0, pPL, NULL);
                if (wk->wep && wk->wep_type == 0xB) {
                    EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x69, 0, 0, wk->wep, NULL);
                }
                break;
            case 13:
                if (EmGetDmPos(pPL, &pos, &ang)) {
                    parts = em->getPartsPtr(flag);
                    PSVECSubtract(&parts->world, &parts->field_0xb0, &dir);
                    len = SQRTF(dir.x * dir.x + dir.z * dir.z);
                    ang.x = -Vu0Atan2f(dir.y, len);
                    ang.y = Vu0Atan2f(dir.x, dir.z);
                    ang.z = 0.0f;
                }
                EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 0x10, 0x81, 0, 0, NULL, NULL);
                ang.x = 0.0f;
                ang.z = 0.0f;
                EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 0x10, 0x82, 0, 0, NULL, NULL);
                EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x10, 0x68, 0, 0, pPL, NULL);
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x79, 0, 0, em, NULL);
                break;
            case 3:
                if (wk->wep) {
                    EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0xD1, 1, 0, 0, wk->wep, NULL);
                }
                wk->field_0x3c0 = 90;
                Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 90);
                Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
                break;
            case 12:
                EmPlBloodSet2(em, pos0, 1, 0x10, 0x97);
                if (wk->wep) {
                    EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x9A, 0, 0, wk->wep, NULL);
                }
                break;
            case 18:
                EmPlBloodSet2(em, pos0, 1, 0x10, 0x99);
                break;
            }
            switch (type) {
            default:
                break;
            case 9:
                if (pG->pl_life <= 0) {
                    pG->pl_life = 0;
                    if (isEffJpn()) {
                        PlSetDamageSe(0xD);
                        EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x10, 0xA4, 0, 0, pPL, NULL);
                    } else {
                        Em10PlHeadBreak();
                    }
                }
                break;
            case 2:
                if (pG->pl_life > 0) {
                    PlSetFace(1);
                    SetPlDamage(em, Em10PlDamage_02);
                    len = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
                    len = ABSF(len);
                    if (len < RAD(90.0f)) {
                        pPL->ang.y += Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
                        pPL->r_no[3] = 0;
                    } else {
                        pPL->ang.y += Muku(&em->pos, &pPL->pos, pPL->ang.y, PI);
                        pPL->r_no[3] = 1;
                    }
                    if (em->field_0x4ac & 0x1000000) {
                        if (pPL->r_no[3] != 0) {
                            pPL->r_no[3] = 0;
                        } else {
                            pPL->r_no[3] = 1;
                        }
                    }
                    break;
                }
                break;
            case 3:
                SetPlDamage(em, Em10PlDamage_03);
                break;
            case 4:
                pPL->ang.y += Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
                PlSetDamage(8, 0, 0);
                break;
            case 13:
                if (pG->pl_life <= 0) {
                    if (isEffJpn()) {
                        PlSetDamageSe(0xD);
                        EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x10, 0xA3, 0, 0, pPL, NULL);
                    } else {
                        Em10PlHeadBreak();
                    }
                } else {
                    PlSetFace(1);
                    SetPlDamage(em, Em10PlDamage_02);
                    pPL->r_no[3] = 1;
                    len = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
                    len = ABSF(len);
                    if (len < RAD(90.0f)) {
                        pPL->ang.y += Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
                        pPL->r_no[3] = 0;
                    } else {
                        pPL->ang.y += Muku(&em->pos, &pPL->pos, pPL->ang.y, PI);
                        pPL->r_no[3] = 1;
                    }
                    if (em->field_0x4ac & 0x1000000) {
                        if (pPL->r_no[3] != 0) {
                            pPL->r_no[3] = 0;
                        } else {
                            pPL->r_no[3] = 1;
                        }
                    }
                    break;
                }
                break;
            case 14:
                pPL->ang.y += Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
                PlSetDamage(8, 0, 0);
                VibSetData(DataAdr(pG->field_0x50, 7), 0xD, 1);
                if (pG->pl_life > 0) {
                    EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x79, 0, 0, em, NULL);
                }
                break;
            case 16:
                pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
                PlSetDamage(8, 0, 0);
                break;
            case 12:
                if (pG->pl_life <= 0) {
                    pG->pl_life = 0;
                    if (isEffJpn()) {
                        PlSetDamageSe(0xD);
                        EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x10, 0xA4, 0, 0, pPL, NULL);
                    } else {
                        Em10PlHeadBreak();
                    }
                }
                break;
            case 18:
                pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
                PlSetDamage(8, 0, 0);
                break;
            }
            wk->field_0x3d1 = 1;
            Ctrl12Set(wk->ctrl12, CTRL12_ID_9, 30);
            if (pG->pl_life <= 0) {
                VibSetData(DataAdr(pG->field_0x50, 7), 0xB, 1);
            } else {
                VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
            }
            QuakeExec(0, 0, 5, 22.0f, 2);
            if (wk->wep_type == 7) {
                SndCall(8, 0x46, &em->pos, em->id, 0, em);
            } else {
                switch (type) {
                default:
                    SndCall(8, 0x3E, &em->pos, em->id, 0, em);
                    break;
                case 14:
                    snd_parts = em->getPartsPtr(0);
                    SndCall(6, 0x6E, &snd_parts->world, 0, 0, em);
                    break;
                case 3:
                    snd_parts = pPL->getPartsPtr(0);
                    SndCall(8, 0x46, &snd_parts->world, em->id, 0, pPL);
                    break;
                case 4:
                    if (wk->field_0x3fb == 1) {
                        SndCall(8, 0x3E, &em->pos, em->id, 0, em);
                    } else {
                        SndCall(8, 0xB0, &em->pos, em->id, 0, em);
                    }
                }
            }
        }
        if ((hit & 2) && pSUB) {
            switch (type) {
            case 0:
            default:
                EmSubBloodSet(em, pos0, 1, 0x10, 0xB);
                break;
            case 9:
                EmSubBloodSet(em, pos0, 1, 0x10, 0x39);
                if (pG->field_0x7eed == 2) {
                    break;
                }
                if (wk->wep && wk->wep_type == 6) {
                    EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x6A, 0, 0, wk->wep, NULL);
                }
                break;
            case 10:
                EmSubBloodSet(em, pos0, 1, 0x10, 0x6B);
                if (pG->field_0x7eed == 2) {
                    break;
                }
                if (wk->wep && wk->wep_type == 6) {
                    EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x6A, 0, 0, wk->wep, NULL);
                }
                break;
            case 8:
                EmSubBloodSet(em, pos0, 1, 0x10, 7);
                break;
            case 1:
                EmSubBloodSet(em, pos0, 1, 0x10, 0x54);
                break;
            case 4:
                break;
            case 2:
                if (em->motion.flag & 0x40) {
                    pSUB->dmg_info.pos = em->pos;
                    EmSubBloodSet(em, pos0, 1, 0x10, 0x66);
                } else {
                    pSUB->dmg_info.pos = em->pos;
                    EmSubBloodSet(em, pos0, 1, 0x10, 0x67);
                }
                EstSet(pSUB, 0xFFFFFFFF, NULL, NULL, 0x10, 0x68, 0, 0, pSUB, NULL);
                if (pG->field_0x7eed == 2) {
                    break;
                }
                if (wk->wep && wk->wep_type == 0xB) {
                    EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x69, 0, 0, wk->wep, NULL);
                }
                break;
            case 13:
                if (pG->field_0x7eed == 2) {
                    break;
                }
                if (EmGetDmPos(pSUB, &pos, &ang)) {
                    parts = em->getPartsPtr(flag);
                    PSVECSubtract(&parts->world, &parts->field_0xb0, &dir);
                    len = SQRTF(dir.x * dir.x + dir.z * dir.z);
                    ang.x = -Vu0Atan2f(dir.y, len);
                    ang.y = Vu0Atan2f(dir.x, dir.z);
                    ang.z = 0.0f;
                }
                EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 0x10, 0x81, 0, 0, NULL, NULL);
                ang.x = 0.0f;
                ang.z = 0.0f;
                EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 0x10, 0x82, 0, 0, NULL, NULL);
                EstSet(pSUB, 0xFFFFFFFF, NULL, NULL, 0x10, 0x68, 0, 0, pSUB, NULL);
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x79, 0, 0, em, NULL);
                break;
            case 3:
                if (wk->wep) {
                    EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0xD1, 1, 0, 0, wk->wep, NULL);
                }
                wk->field_0x3c0 = 90;
                Ctrl12Set(wk->ctrl12, CTRL12_ID_6, 90);
                Ctrl12Set(wk->ctrl12, CTRL12_ID_8, 120);
                break;
            case 12:
                EmSubBloodSet(em, pos0, 1, 0x10, 0x97);
                if (pG->field_0x7eed == 2) {
                    break;
                }
                if (wk->wep) {
                    EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x10, 0x9A, 0, 0, wk->wep, NULL);
                }
                break;
            case 18:
                break;
            }
            wk->field_0x3d1 = 1;
            Ctrl12Set(wk->ctrl12, CTRL12_ID_9, 30);
            if (wk->wep_type == 7) {
                SndCall(8, 0x46, &em->pos, em->id, 0, em);
            } else {
                switch (type) {
                default:
                    SndCall(8, 0x3E, &em->pos, em->id, 0, em);
                    break;
                case 14:
                    snd_parts = em->getPartsPtr(0);
                    SndCall(6, 0x6E, &snd_parts->world, 0, 0, em);
                    break;
                case 3:
                    snd_parts = pSUB->getPartsPtr(0);
                    SndCall(8, 0x46, &snd_parts->world, em->id, 0, pPL);
                }
            }
        }
        return true;
    }
    return false;
}

static bool Em10GatlingShoot(cEm10* em)
{
    cParts* parts;
    Vec pos0;
    Vec pos1;
    ATK_INFO atk;
    YARARE_INFO* yarare;
    Vec hit;
    Vec normal;
    u32 attr;

    EstSet(em, 0xFFFFFFFF, NULL, NULL, 0xD0, 0, 0, 0, em, NULL);
    SndCall(6, 9, &em->pos, 0, 0, NULL);
    pos0.x = 0.0f;
    pos0.y = 0.0f;
    pos0.z = -80.0f;
    pos1.x = -50000.0f;
    pos1.y = fRand1_1() * 500.0f;
    pos1.z = fRand1_1() * 500.0f;
    parts = em->getPartsPtr(10);
    PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
    PSMTXMultVec(parts->field_0x10, &pos1, &pos1);
    em->dmg_info.time = 1;
    PlWepHitCheck2(NULL, &pos0, &pos1, 0xC, 3, 6000.0f);
    em->dmg_info.time = 0;
    yarare = EmAtkLineHitCk(&pos0, &pos1, &hit, &normal, &attr);
    if (yarare == NULL) {
        Vec ofs;
        Vec ang;
        float len;
        Vec dir;
        len = SQRTF(normal.x * normal.x + normal.z * normal.z);
        ang.x = -Vu0Atan2f(normal.y, len);
        ang.y = Vu0Atan2f(normal.x, normal.z);
        ang.z = 0.0f;
        PSVECScale(&normal, &ofs, 30.0f);
        PSVECAdd(&hit, &ofs, &hit);
        EstSet(NULL, 0xFFFFFFFF, &hit, &ang, 0xD0, 1, 0, 0, NULL, NULL);
        PSVECSubtract(&hit, &pos0, &dir);
        EspSetGatling(pos0, dir);
        SndCall(6, 10, &hit, 0, 0, NULL);
    }
    if (yarare) {
        VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        parts = pPL->getPartsPtr(0);
        SndCall(8, 0x81, &parts->world, em->id, 0, pPL);
        QuakeExec(0, 0, 5, 22.0f, 2);
        EmPlBloodSet2(em, &pos0, 1, 0xD0, 2);
        atk = Em10_atk[15];
        EmAtkSetDamagePL(yarare, &atk, &pos0, &pos1);
        return true;
    } else {
        /* only the marks on the wall */
    }
    return false;
}

static void Em10BellHitCk(cEm10* em, Vec* pos, u32 type)
{
    ATK_INFO atk;
    cObjBell* obj;
    cParts* parts;

    atk = Em10_atk[type];
    switch (type) {
    default:
        return;
        break;
    case 13:
    case 14:
        break;
    }
    for (obj = (cObjBell*)ObjMgr.getActiveWork(); obj; obj = (cObjBell*)ObjMgr.getNext(obj)) {
        if (obj->id != 0x14) {
            continue;
        }
        if (!obj->ckBreakEnable()) {
            continue;
        }
        parts = obj->getPartsPtr(1);
        Vec bell;
        float dis;
        bell.x = 0.0f;
        bell.y = -650.0f;
        bell.z = 0.0f;
        PSMTXMultVec(parts->field_0x10, &bell, &bell);
        dis = SQ_DIST(&bell, pos);
        if (dis < (atk.field_0x00 + 300.0f) * (atk.field_0x00 + 300.0f)) {
            obj->setBreak();
            SndCall(6, 0xF, &em->pos, 0, 0, em);
        }
    }
}

static bool Em10PushPLCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Mtx inv;
    Vec pos;

    if (pG->pl_life <= 0) {
        return false;
    }
    if (pPL->dmg_info.isDamage()) {
        return false;
    }
    if (wk->field_0x3d1 != 0) {
        return false;
    }
    PSMTXInverse(em->field_0x10, inv);
    PSMTXMultVec(inv, &pPL->pos, &pos);
    if (pos.x > 500.0f) {
        return false;
    }
    if (pos.x < -500.0f) {
        return false;
    }
    if (pos.z > 3500.0f) {
        return false;
    }
    if (pos.z < 0.0f) {
        return false;
    }
    if (pos.y > 1500.0f) {
        return false;
    }
    if (pos.y < -500.0f) {
        return false;
    }
    wk->field_0x3d1 = 1;
    SndCall(8, 0x8F, &pPL->pos, em->id, 0, pPL);
    Ctrl12Set(wk->ctrl12, CTRL12_ID_9, 30);
    SetPlDamage(em, Em10PlDamage_00);
    pPL->dmg_info.set(0, 30);
    return true;
}

static bool Em10RushPLCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Mtx inv;
    Vec pos;
    cDmgInfo* dmg;
    ATK_INFO* atk;
    YARARE_INFO* yarare;

    if (pSUB == NULL) {
        return false;
    }
    if (pSUB->hp <= 0) {
        return false;
    }
    if (pSUB->dmg_info.isDamage()) {
        return false;
    }
    if (wk->field_0x3d2 != 0) {
        return false;
    }
    if (pG->field_0x7eed == 2) {
        return false;
    }
    PSMTXInverse(em->field_0x10, inv);
    PSMTXMultVec(inv, &pSUB->pos, &pos);
    if (pos.x > 500.0f) {
        return false;
    }
    if (pos.x < -500.0f) {
        return false;
    }
    if (pos.z > 3500.0f) {
        return false;
    }
    if (pos.z < 0.0f) {
        return false;
    }
    if (pos.y > 1500.0f) {
        return false;
    }
    if (pos.y < -500.0f) {
        return false;
    }
    wk->field_0x3d2 = 1;
    SndCall(8, 0x8F, &pSUB->pos, em->id, 0, pSUB);
    Ctrl12Set(wk->ctrl12, CTRL12_ID_9, 30);
    EstSet(pSUB, 0xFFFFFFFF, NULL, NULL, 0x10, 0x28, 0, 0, pSUB, NULL);
    dmg = &pSUB->dmg_info;
    pos = pSUB->pos;
    pos.y += 1300.0f;
    atk = &Em10_atk[17];
    yarare = EmAtkHitSubCk2(atk, &pos, &em->pos);
    if (yarare) {
        dmg->set(0, 10, 0x18, em->pos, yarare->field_0x30, yarare);
    }
    return true;
}

static void Em10DownPLCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cEm* e;

    if (wk->ctrl14 == NULL) {
        return;
    }
    if (!wk->ctrl14->ckHitFireBlocked()) {
        return;
    }
    if (pG->pl_life > 0 && !pPL->dmg_info.isDamage()) {
        if (wk->ctrl14->ckHitFire(&pPL->pos)) {
            SndCall(8, 0x8F, &pPL->pos, em->id, 0, pPL);
            Ctrl12Set(wk->ctrl12, CTRL12_ID_9, 30);
            pPL->ang.y += Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
            SetPlDamage(em, Em10PlDamage_00);
            pPL->dmg_info.set(0, 30);
        }
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (!IsGanado(e->id)) {
            continue;
        }
        if (!e->checkStatus(EM_STATUS_5)) {
            continue;
        }
        if (e->dmg_info.isDamage()) {
            continue;
        }
        if (e == em) {
            continue;
        }
        EM10_WORK* e_wk = &((cEm10*)e)->wk;
        if (wk->ctrl14->ckHitFire(&e->pos)) {
            e->dmg_info.set(0, 30);
            e_wk->field_0x390 = 120;
            e->r_no[0] = 2;
            e->r_no[1] = 0xB;
            e->r_no[2] = 0;
            e->r_no[3] = 0;
        }
    }
}

static void Em10PlDamage_00(cPlayer* pl)
{
    int end;
    int damage;
    float rate;

    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.set(0, 30);
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 668), NULL, 3, 1, 0);
        PlSetDamageSe(0);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x10, 0x28, 0, 0, pl, NULL);
        GameAddPoint(LVADD_2);
        VibSetData(DataAdr(pG->field_0x50, 7), 0xB, 1);
        pl->field_0x4d0 = 50;
        pl->r_no[2]++;
    case 1:
        end = MotionMove(pl, NULL);
        if (pl->field_0x4d0 != 0) {
            damage = 10;
            rate = Em10GetDamageRate((cEm10*)pl);
            damage = (int)(damage * rate);
            if ((pl->field_0x4ac & 4) && !SYS_CK(SYSTEM_FLAG_1A)) {
                damage = (damage + 1) / 2;
            }
            LifeDownSet(pPL, damage, 0);
            pl->field_0x4d0--;
            if (pl->field_0x4d0 == 0 && pG->pl_life <= 0) {
                PlSetDamageSe(0xD);
                PlSetDamage(6, 0, 0);
                break;
            }
        }
        if (end) {
            EndPlDamage();
            pl->dmg_info.set(0, 15);
            break;
        }
        break;
    }
    Em10PlDamageCamera(pl, pl->r_no[3]);
    pl->field_0x480 = pl->field_0x484;
}

static void Em10PlDamage_01(cPlayer* pl)
{
    EM10_WORK* wk = &((cEm10*)pPL->field_0x490)->wk;

    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.set(0, 5);
    switch (pl->r_no[2]) {
    case 0:
        if (pl->r_no[3] != 0) {
            MotionSetCore(pl, &pl->motion, (void*)wk->field_0x350, NULL, 3, 5, 0);
        } else {
            MotionSetCore(pl, &pl->motion, (void*)wk->field_0x350, NULL, 3, 1, 0);
        }
        PlSetDamageSe(0);
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL) && pl->r_no[3] == 0) {
            EndPlDamage();
            break;
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void Em10SubDamage()
{
    cPlayer* sub = pSUB;

    sub->dmg_info.time = 2;
    STA_ON(STATUS_FLAG_42);
    switch (sub->r_no[2]) {
    case 0:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 70), NULL, 3, 1, 0);
        sub->r_no[2]++;
    case 1:
        if (MotionMove(sub, NULL)) {
            sub->r_no[2]++;
            break;
        }
        break;
    case 2:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 71), NULL, 3, 1, 0);
        sub->r_no[2]++;
    case 3:
        if (MotionMove(sub, NULL) && sub->r_no[3] == 0) {
            sub->r_no[2]++;
            break;
        }
        break;
    case 4:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 72), NULL, 3, 1, 0);
        sub->r_no[2]++;
    case 5:
        if (MotionMove(sub, NULL)) {
            EndSubDamage();
            break;
        }
        break;
    }
}

static void Em10PlDamage_02(cPlayer* pl)
{
    u32 flag;

    pl->field_0x480 = pl->field_0x490->field_0x480;
    if (pl->r_no[3] == 0) {
        pl->dmg_info.set(0, 2);
    }
    switch (pl->r_no[2]) {
    case 0:
        if (pl->r_no[3] != 0) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 378), NULL, 3, flag, 0);
        PlSetDamageSe(0);
        if (pl->r_no[3] != 0) {
            pl->dmg_info.set(0, 15);
        }
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            if (pl->r_no[3] == 0) {
                pl->dmg_info.set(0, 15);
            }
            break;
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void Em10PlDamage_03(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.set(0, 2);
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 423), NULL, 3, 1, 0);
        PlSetDamageSe(0);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0xD1, 2, 0, 0, pl, NULL);
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            pl->dmg_info.set(0, 15);
            EndPlDamage();
            break;
        }
        if (pl->motion.field_0xd4 > 16.7f && pl->motion.field_0xd4 < 17.3f && pG->pl_life <= 0) {
            pPL->setRno(2, 0, 0, 0);
            break;
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void Em10FindAct(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;

    em->setFindPL();
    if (wk->shield) {
        return;
    }
    if (em->field_0x11d == 0xA) {
        return;
    }
    if (em->field_0x11d == 0xD) {
        return;
    }
    if (em->field_0x11d == 2) {
        return;
    }
    if (wk->wep_type == 8) {
        return;
    }
    if (wk->flag & 0x80) {
        return;
    }
    if (wk->wep2 && wk->parasite == NULL && wk->parasite_em == NULL) {
        if (wk->wep == NULL || wk->wep_type == 5) {
            em->setWeaponFall();
            em->r_no[0] = 1;
            em->r_no[1] = 0xC;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (Em10BombAct(em)) {
        return;
    }
    if (Em10ChainsawAct(em)) {
        return;
    }
    if (Em10OtherWalkCk(em)) {
        if (wk->pl_ang < RAD(90.0f)) {
            ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
            ang = ABSF(ang);
            if (em->pl_dist < 9e6f || (em->pl_dist < 4.9e7f && ang < RAD(45.0f))) {
                Em10NextAct(em);
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0xD;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        } else {
            if (wk->field_0x3fa <= 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x15;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
            }
        }
        return;
    }
    Em10NextAct(em);
}

void cEm10::setWeaponFall()
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    if (wk->wep == NULL) {
        return;
    }
    if (pG->stage == 1 && pG->room == 0 && em->hp > 0) {
        return;
    }
    if (em->field_0x11d == 6) {
        return;
    }
    if (wk->wep_type == 9) {
        return;
    }
    if (!(wk->flag & 0x80) && !(em->field_0x4ac & 0x40)) {
        if (wk->wep_type == 8) {
            return;
        }
        if (em->field_0x11d == 0x18) {
            return;
        }
    }
    switch (wk->wep_type) {
    default:
        break;
    case 6:
    case 7:
    case 11:
    case 15:
    case 16:
        if (em->hp > 300) {
            return;
        }
        break;
    }
    EffectEspDelete(0, wk->field_0x3d8, em, NULL);
    EffectEspgenDelete(0, wk->field_0x3d8, em);
    EffectEfmDelete(0, wk->field_0x3d8, em);
    if (wk->wep_type == 4) {
        if (em->hp <= 0 && (wk->flag & 0x80000000)) {
            EffectEspDelete(0, wk->field_0x3d6, wk->wep, NULL);
            EffectEspgenDelete(0, wk->field_0x3d6, wk->wep);
            EffectEfmDelete(0, wk->field_0x3d6, wk->wep);
            wk->flag &= ~0x80000000;
        }
    } else {
        wk->wep->setFall(0, NULL, 20.0f);
        wk->wep = NULL;
        wk->wep_type = 0;
    }
}

int cEm10::ckFindPL()
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return false;
    }
    if (!em->checkStatus(EM_STATUS_5)) {
        return false;
    }
    if (em->field_0x11d == 6) {
        return false;
    }
    if (wk->flag & 0x100) {
        return true;
    }
    return false;
}

void cEm10::setFindPL()
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if (!em->checkStatus(EM_STATUS_5)) {
        return;
    }
    if (em->field_0x11d == 6) {
        return;
    }
    wk->flag |= 0x100;
    wk->flag &= ~0x800000;
    wk->field_0x368 = 0;
    wk->field_0x3ed = 1;
}

void cEm10::clearFindPL()
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if (!em->checkStatus(EM_STATUS_5)) {
        return;
    }
    if (em->field_0x11d == 6) {
        return;
    }
    wk->flag &= ~0x100;
    wk->flag &= ~0x800000;
    wk->field_0x368 = 0;
}

int cEm10::ckParasite()
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    if (wk->parasite) {
        return true;
    }
    return false;
}

int cEm10::ckBombFire()
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    if (wk->field_0x370 != 0) {
        return true;
    }
    return false;
}

int cEm10::ckShiled()
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    if (wk->shield) {
        return true;
    }
    return false;
}

int cEm10::ckBowgunFire()
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    if (wk->wep_type != 8) {
        return false;
    }
    if (wk->field_0x3f7 == 0) {
        return false;
    }
    return true;
}

int cEm10::ckGoto()
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    return wk->field_0x340;
}

void cEm10::setGoto(tagVec* pos, u32 type)
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    if (wk->flag & 0x4000) {
        return;
    }
    wk->field_0x340 = type;
    wk->field_0xb0 = *(Vec*)pos;
    float y = SatMgr.getFloor(&wk->field_0xb0, NULL, 600.0f, 100000.0f, 0);
    if (y != -100000.0f) {
        wk->field_0xb0.y = y + 50.0f;
    }
    wk->field_0x30 = *(Vec*)pos;
    wk->flag |= 0x4000000;
    if (!(em->field_0x4ac & 0x40)) {
        wk->flag &= ~0x100;
    }
    wk->flag &= ~0x800000;
}

void cEm10::setGotoSwitch(cEmSwitch* sw, u32 type, tagVec* pos)
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    if (wk->flag & 0x4000) {
        return;
    }
    if (type != 0) {
        wk->field_0x340 = 3;
    } else {
        wk->field_0x340 = 4;
    }
    if (pos) {
        wk->field_0xb0 = *(Vec*)pos;
    } else {
        wk->field_0xb0 = sw->pos;
    }
    float y = SatMgr.getFloor(&wk->field_0xb0, NULL, 600.0f, 100000.0f, 0);
    if (y != -100000.0f) {
        wk->field_0xb0.y = y + 50.0f;
    }
    wk->goto_switch = sw;
    wk->field_0x30 = wk->field_0xb0;
    wk->flag |= 0x4000004;
    if (!(em->field_0x4ac & 0x40)) {
        wk->flag &= ~0x100;
    }
    wk->flag &= ~0x800000;
}

void cEm10::setSwitch(cEmSwitch* sw)
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    wk->goto_switch = sw;
}

static void Em10ActBtnCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;
    float height;
    Vec pos0;
    Vec pos1;

    if (em->hp <= 0) {
        return;
    }
    if (pG->field_0x7eea == 1) {
        return;
    }
    switch (pG->field_0x7eea) {
    default:
        if (em->pl_dist > 2250000.0f) {
            return;
        }
        break;
    case 5:
        if (em->pl_dist > 2250000.0f) {
            return;
        }
        break;
    case 4:
        if (em->pl_dist > 4000000.0f) {
            return;
        }
        break;
    }
    ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
    ang = ABSF(ang);
    if (ang > RAD(60.0f)) {
        return;
    }
    if (em->field_0x11d == 0xA) {
        return;
    }
    if (em->field_0x11d == 0xD) {
        return;
    }
    if (em->field_0x11d == 2) {
        return;
    }
    if (em->field_0x11d == 0x16) {
        return;
    }
    height = em->pos.y - pPL->pos.y;
    height = ABSF(height);
    if (height > 700.0f) {
        return;
    }
    pos0 = em->pos;
    pos1 = pPL->pos;
    if (pG->field_0x7eea == 3) {
        pos0.y += 500.0f;
        pos1.y += 500.0f;
    } else {
        pos0.y += 1500.0f;
        pos1.y += 1500.0f;
    }
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return;
    }
    switch (pG->field_0x7eea) {
    default:
        break;
    case 3:
        pos0 = em->pos;
        pos1 = pPL->pos;
        if (pG->field_0x7eea == 3) {
            pos0.y += 500.0f;
            pos1.y += 500.0f;
        } else {
            pos0.y += 1500.0f;
            pos1.y += 1500.0f;
        }
        if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            return;
        }
        break;
    }
    switch (pG->field_0x7eea) {
    default:
        if (wk->flag & 0x40000000) {
            ActBtn.set((ACTION_TYPE)7, (SCE_PRIORITY)0xB, (void*)Em10ActSuplex, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
        } else {
            ActBtn.set((ACTION_TYPE)7, (SCE_PRIORITY)0xB, (void*)Em10ActKick, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
        }
        break;
    case 5:
        if (wk->flag & 0x40000000) {
            ActBtn.set((ACTION_TYPE)0x3D, (SCE_PRIORITY)0xB, (void*)Em10ActSuplex, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
        } else {
            ActBtn.set((ACTION_TYPE)0x3C, (SCE_PRIORITY)0xB, (void*)Em10ActKick, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
        }
        break;
    case 2:
        if (wk->flag & 0x40000000) {
            ActBtn.set((ACTION_TYPE)0x39, (SCE_PRIORITY)0xB, (void*)Em10ActSuplex, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
        } else {
            ActBtn.set((ACTION_TYPE)0x38, (SCE_PRIORITY)0xB, (void*)Em10ActKick, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
        }
        break;
    case 3:
        if (wk->flag & 0x40000000) {
            ActBtn.set((ACTION_TYPE)7, (SCE_PRIORITY)0xB, (void*)Em10ActSuplex, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
        } else {
            if (wk->parasite || wk->parasite_em || (wk->flag & 0x80)) {
                ActBtn.set((ACTION_TYPE)7, (SCE_PRIORITY)0xB, (void*)Em10ActSuplex, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
            } else {
                ActBtn.set((ACTION_TYPE)0x3B, (SCE_PRIORITY)0xB, (void*)Em10ActKick, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
            }
        }
        break;
    case 4:
        ActBtn.set((ACTION_TYPE)7, (SCE_PRIORITY)0xB, (void*)Em10ActKick, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
        break;
    }
}

static void Em10ActKick(cEm* em)
{
    cEm10* target = (cEm10*)em;

    switch (pG->field_0x7eea) {
    default:
        SetPlDamage(target, Em10PlKick);
        break;
    case 5:
        SetPlDamage(target, Em10PlAct_03);
        break;
    case 4:
        SetPlDamage(target, Em10PlRoundKick);
        break;
    case 3:
        target->r_no[0] = 2;
        target->r_no[1] = 0x15;
        target->r_no[2] = 0;
        target->r_no[3] = 0;
        target->dmg_info.set(0, 30);
        pPL->dmg_info.set(0, 30);
        break;
    }
    pPL->dmg_info.set(0, 30);
    if (pSUB && !pSUB->dmg_info.isDamage()) {
        pSUB->dmg_info.set(0, 30);
    }
}

static void Em10ActSuplex(cEm* em)
{
    cEm10* target = (cEm10*)em;

    switch (pG->field_0x7eea) {
    default:
        SetPlDamage(target, Em10PlKick);
        pPL->r_no[3] = 1;
        break;
    case 5:
        SetPlDamage(target, Em10PlKick);
        pPL->r_no[3] = 1;
        break;
    case 4:
        SetPlDamage(target, Em10PlRoundKick);
        break;
    case 3:
        SetPlDamage(target, Em10PlKick);
        pPL->r_no[3] = 1;
        break;
    }
    pPL->dmg_info.set(0, 30);
    if (pSUB && !pSUB->dmg_info.isDamage()) {
        pSUB->dmg_info.set(0, 30);
    }
}

static void Em10PlKick(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.set(0, 30);
    STA_ON(STATUS_FLAG_41);
    switch (pl->r_no[2]) {
    case 0:
        if (pl->r_no[3] != 0) {
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(pG->field_0x58, 37), NULL, 6, 1, 0);
            pl->field_0x4d0 = 17;
            pl->field_0x4d4 = 12;
            pl->field_0x4d8 = 35;
            if (pG->field_0x7eea == 5) {
                pl->field_0x4d0 = 16;
                pl->field_0x4d8 = 48;
                EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x10, 0x93, 0, 0, pl, NULL);
                EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 9, 0, 0, pl, NULL);
                SndCall(1, 0x4D, &pl->pos, 0, 0, pPL);
            }
            if (pG->field_0x7eea == 2) {
                pl->field_0x4d0 = 13;
                EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x10, 0x95, 0, 0, pl, NULL);
                EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 8, 0, 0, pl, NULL);
                SndCall(1, 0x4D, &pl->pos, 0, 0, pPL);
            }
            if (pG->field_0x7eea == 3) {
                pl->field_0x4d0 = 12;
                pl->field_0x4d8 = 50;
                EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x10, 0x92, 0, 0, pl, NULL);
                EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 9, 0, 0, pl, NULL);
                SndCall(1, 0x4D, &pl->pos, 0, 0, pPL);
            }
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 669), NULL, 6, 1, 0);
            pl->field_0x4d0 = 17;
            pl->field_0x4d4 = 10;
            pl->field_0x4d8 = 33;
            if (pG->field_0x7eea == 2) {
                EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x10, 0x94, 0, 0, pl, NULL);
                EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 9, 0, 0, pl, NULL);
                SndCall(1, 0x4D, &pl->pos, 0, 0, pPL);
            }
        }
        GameAddPoint(LVADD_9);
        pl->r_no[3] = Rnd() & 3;
        pl->r_no[2]++;
    case 1:
        if (pl->field_0x4d4 != 0) {
            pl->field_0x4d4--;
            pl->ang.y += Muku(&pl->pos, &pl->field_0x490->pos, pl->ang.y, RAD(11.25f));
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
            if (pl->field_0x4d4 == 0) {
                SndCall(1, 0x11, &pl->pos, 0, 0, pPL);
                SndCall(1, 0x10, &pl->pos, 0, 0, pPL);
            }
        }
        if (pl->field_0x4d0 != 0) {
            pl->field_0x4d0--;
            if (pl->field_0x4d0 == 0) {
                Vec pos;
                pos.x = 0.0f;
                pos.y = 1500.0f;
                pos.z = 300.0f;
                PSMTXMultVec(pPL->field_0x10, &pos, &pos);
                if (PlWepHitCheck3(&pos, 0x14, 1200.0f, 10)) {
                    SndCall(1, 0xF, &pl->pos, 0, 0, pPL);
                }
                pos.x = 0.0f;
                pos.y = 1000.0f;
                pos.z = 300.0f;
                PSMTXMultVec(pPL->field_0x10, &pos, &pos);
                if (PlWepHitCheck3(&pos, 0x14, 1200.0f, 10)) {
                    SndCall(1, 0xF, &pl->pos, 0, 0, pPL);
                }
            }
        }
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 15);
            break;
        }
        if (pl->field_0x4d8 != 0) {
            pl->field_0x4d8--;
        } else {
            if (joyKamae() || (Key.on & 0x10F)) {
                EndPlDamage();
                pl->dmg_info.set(0, 15);
                break;
            }
        }
        break;
    }
    Em10PlDamageCamera(pl, pl->r_no[3]);
    pl->field_0x480 = pl->field_0x484;
}

/* The player's kick that hits all around. */
static void Em10PlRoundKick(cPlayer* pl)
{
    Vec pos;

    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.set(0, 30);
    STA_ON(STATUS_FLAG_41);
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 669), EmMotion(pl, 670), 6, 1, 0);
        pl->field_0x4d4 = 10;
        pl->field_0x4d8 = 66;
        pl->field_0x4dc = 0;
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 8, 0, 0, pl, NULL);
        SndCall(1, 0x4D, &pl->pos, 0, 0, pPL);
        GameAddPoint(LVADD_9);
        pl->r_no[2]++;
    case 1:
        if (pl->field_0x4d4) {
            pl->field_0x4d4--;
            pl->ang.y += Muku(&pl->pos, &pl->field_0x490->pos, pl->ang.y, RAD(11.25f));
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        }
        if (pl->motion.field_0xcc & 4) {
            if (pl->field_0x4dc) {
                SndCall(1, 0x11, &pl->pos, 0, 0, pPL);
                SndCall(1, 0x43, &pl->pos, 0, 0, pPL);
            } else {
                SndCall(1, 0x11, &pl->pos, 0, 0, pPL);
                SndCall(1, 0x10, &pl->pos, 0, 0, pPL);
            }
            pl->field_0x4dc = 1;
        }
        if (pl->motion.field_0xcc & 1) {
            pos.x = 0.0f;
            pos.y = 1500.0f;
            pos.z = 300.0f;
            PSMTXMultVec(pPL->field_0x10, &pos, &pos);
            if (PlWepHitCheck3(&pos, 0x24, 1200.0f, 10)) {
                SndCall(1, 0xF, &pl->pos, 0, 0, pPL);
            }
            pos.x = 0.0f;
            pos.y = 1000.0f;
            pos.z = 300.0f;
            PSMTXMultVec(pPL->field_0x10, &pos, &pos);
            if (PlWepHitCheck3(&pos, 0x24, 1200.0f, 10)) {
                SndCall(1, 0xF, &pl->pos, 0, 0, pPL);
            }
        }
        if (pl->motion.field_0xcc & 2) {
            pos.x = 0.0f;
            pos.y = 1500.0f;
            pos.z = 300.0f;
            PSMTXMultVec(pPL->field_0x10, &pos, &pos);
            if (PlWepHitCheck3(&pos, 0x14, 1200.0f, 10)) {
                SndCall(1, 0xF, &pl->pos, 0, 0, pPL);
            }
            pos.x = 0.0f;
            pos.y = 1000.0f;
            pos.z = 300.0f;
            PSMTXMultVec(pPL->field_0x10, &pos, &pos);
            if (PlWepHitCheck3(&pos, 0x14, 1200.0f, 10)) {
                SndCall(1, 0xF, &pl->pos, 0, 0, pPL);
            }
        }
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 15);
            break;
        }
        if (pl->field_0x4d8) {
            pl->field_0x4d8--;
        } else if (joyKamae() || (Key.on & 0x10F)) {
            EndPlDamage();
            pl->dmg_info.set(0, 15);
            break;
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

/* Offers the knife when the player stands in front of one who is on his knees. */
static void Em10ActBtnCk2(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;
    float dy;
    Vec from;
    Vec to;

    if (em->hp <= 0) {
        return;
    }
    if (pG->field_0x7eea == 1) {
        return;
    }
    if (em->pl_dist > 1000.0f * 1000.0f) {
        return;
    }
    ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
    ang = ABSF(ang);
    if (ang > RAD(60.0f)) {
        return;
    }
    if (em->field_0x11d == 0xA) {
        return;
    }
    if (em->field_0x11d == 0xD) {
        return;
    }
    if (em->field_0x11d == 2) {
        return;
    }
    if (em->field_0x11d == 0x16) {
        return;
    }
    if (pG->field_0x7eea != 4 && wk->field_0x3fb == 0) {
        return;
    }
    dy = em->pos.y - pPL->pos.y;
    dy = ABSF(dy);
    if (dy > 700.0f) {
        return;
    }
    from = em->pos;
    to = pPL->pos;
    from.y += 1500.0f;
    to.y += 1500.0f;
    if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
        return;
    }
    from = em->pos;
    to = pPL->pos;
    from.y += 1500.0f;
    to.y += 1500.0f;
    if (EatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
        return;
    }
    if (pG->field_0x7eea == 4) {
        ActBtn.set((ACTION_TYPE)0x3A, (SCE_PRIORITY)11, (void*)Em10ActKnife, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
    } else {
        ActBtn.set((ACTION_TYPE)0x2C, (SCE_PRIORITY)11, (void*)Em10ActKnife, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
    }
}

/* What the button of Em10ActBtnCk2 does. */
static void Em10ActKnife(cEm* p)
{
    cEm10* em = (cEm10*)p;

    if (em->dmg_info.isDamage()) {
        return;
    }
    if (pG->field_0x7eea == 4) {
        em->r_no[0] = 2;
        em->r_no[1] = 0x14;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        SetPlDamage(em, Em10PlAct_01);
        em->dmg_info.set(0, 30);
        pPL->dmg_info.set(0, 30);
        if (pSUB && !pSUB->dmg_info.isDamage()) {
            pSUB->dmg_info.set(0, 30);
        }
        return;
    }
    em->r_no[0] = 2;
    em->r_no[1] = 0x10;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    SetPlDamage(em, Em10PlAct_00);
    em->dmg_info.set(0, 30);
    pPL->dmg_info.set(0, 30);
    if (pSUB && !pSUB->dmg_info.isDamage()) {
        pSUB->dmg_info.set(0, 30);
    }
}

static void Em10PlAct_00(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.set(0, 30);
    STA_ON(STATUS_FLAG_41);
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 214), NULL, 0, 1, 0);
        GameAddPoint(LVADD_9);
        pl->atari_info.flag |= 4;
        pl->r_no[3] = Rnd() & 1;
        pl->r_no[2]++;
    case 1:
        if (pl->motion.field_0xd4 > 9.7f && pl->motion.field_0xd4 < 10.3f) {
            SndCall(1, 0x11, &pl->pos, 0, 0, pPL);
            SndCall(1, 0x10, &pl->pos, 0, 0, pPL);
        }
        if (pl->motion.field_0xd4 > 60.7f && pl->motion.field_0xd4 < 61.3f) {
            SndCall(1, 0x43, &pl->pos, 0, 0, pPL);
            SndCall(1, 0x44, &pl->pos, 0, 0, pPL);
        }
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 15);
            break;
        }
        if (0) {
            Em10PlActCamera((cEm10*)pl->field_0x490, pl->r_no[3]);
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void Em10PlAct_01(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.set(0, 30);
    STA_ON(STATUS_FLAG_41);
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 692), NULL, 0, 1, 0);
        GameAddPoint(LVADD_9);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 9, 0, 0, pl, NULL);
        pl->atari_info.flag |= 4;
        pl->r_no[3] = Rnd() & 1;
        pl->r_no[2]++;
    case 1:
        if (pl->motion.field_0xd4 > 17.7f && pl->motion.field_0xd4 < 18.3f) {
            SndCall(1, 0x3B, &pl->pos, 0, 0, pPL);
            SndCall(1, 0x3D, &pl->pos, 0, 0, pPL);
        }
        if (pl->motion.field_0xd4 > 35.7f && pl->motion.field_0xd4 < 36.3f) {
            SndCall(5, 2, &pl->pos, 0, 0, pl);
        }
        if ((pl->motion.field_0xd4 > 9.7f && pl->motion.field_0xd4 < 10.3f) || (pl->motion.field_0xd4 > 46.7f && pl->motion.field_0xd4 < 47.3f)) {
            SndCall(5, 3, &pl->pos, 0, 0, pl);
        }
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 15);
            break;
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void Em10PlAct_02(cPlayer* pl)
{
    int end;

    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.set(0, 30);
    STA_ON(STATUS_FLAG_41);
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 697), NULL, 0, 1, 0);
        GameAddPoint(LVADD_9);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 8, 0, 0, pl, NULL);
        SndCall(1, 0x4D, &pl->pos, 0, 0, pPL);
        pl->field_0x958->setTrans(false, 0);
        pl->setRightHand(0);
        pl->setLeftHand(0);
        pl->field_0x4d0 = 30;
        pl->field_0x4d4 = 70;
        pl->r_no[2]++;
    case 1:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
            end = EmCatchMotionMove(pl, 1.0f, 1.0f);
            DmgMgr.set((DMG_TYPE)3, 2, &pl->pos, 1500.0f, 1500.0f);
        } else {
            end = MotionMove(pl, NULL);
        }
        if (pl->field_0x4d4) {
            pl->field_0x4d4--;
        } else if (joyKamae() || (Key.on & 0x10F)) {
            pl->field_0x958->setTrans(true, 0);
            pl->setRightHand(1);
            pl->setLeftHand(99);
            EndPlDamage();
            pl->dmg_info.set(0, 15);
            break;
        }
        if (end) {
            pl->field_0x958->setTrans(true, 0);
            pl->setRightHand(1);
            pl->setLeftHand(99);
            EndPlDamage();
            pl->dmg_info.set(0, 15);
            break;
        }
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

/* The camera for these moves: over one shoulder or over the other. */
static void Em10PlActCamera(cEm10* em, u8 type)
{
    EM10_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    Vec target;
    Vec pos;

    if (type) {
        target.x = -146.0f;
        target.y = 1317.0f;
        target.z = 312.0f;
        pos.x = 1986.0f;
        pos.y = 2053.5f;
        pos.z = -609.0f;
    } else {
        target.x = 146.0f;
        target.y = 1317.0f;
        target.z = 312.0f;
        pos.x = -1986.0f;
        pos.y = 2053.5f;
        pos.z = -609.0f;
    }
    PSMTXMultVec(pPL->field_0x10, &target, &target);
    PSMTXMultVec(pPL->field_0x10, &pos, &pos);
    PosToPos(&cam->target, &target, &wk->camera.target, 0.5f);
    PosToPos(&cam->pos, &pos, &wk->camera.pos, 0.3f);
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    wk->camera.fovy = 50.0f;
    CameraSetOrientationUp(&wk->camera);
    CamCtrl.SetExtraCamera(&wk->camera);
}

static void Em10PlAct_03(cPlayer* pl)
{
    cParts* parts;

    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.set(0, 30);
    STA_ON(STATUS_FLAG_41);
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 692), NULL, 3, 1, 0);
        pl->field_0x4d4 = 12;
        pl->field_0x4d8 = 55;
        GameAddPoint(LVADD_9);
        pl->field_0x4d0 = 17;
        pl->r_no[3] = Rnd() & 3;
        pl->field_0x958->setTrans(false, 0);
        pl->setRightHand(0);
        pl->setLeftHand(0);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x10, 0x91, 0, 0, pl, NULL);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 8, 0, 0, pl, NULL);
        SndCall(1, 0x4D, &pl->pos, 0, 0, pPL);
        pl->r_no[2]++;
    case 1:
        if (pl->field_0x4d4) {
            pl->field_0x4d4--;
            pl->ang.y += Muku(&pl->pos, &pl->field_0x490->pos, pl->ang.y, RAD(11.25f));
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
            if (pl->field_0x4d4 == 0) {
                SndCall(1, 0x11, &pl->pos, 0, 0, pPL);
                SndCall(1, 0x10, &pl->pos, 0, 0, pPL);
            }
        }
        if (pl->motion.field_0xd4 > 12.7f && pl->motion.field_0xd4 < 13.3f) {
            SndCall(1, 0x50, &pl->pos, 0, 0, pl);
        }
        if ((pl->motion.field_0xd4 > 12.7f && pl->motion.field_0xd4 < 13.3f) || (pl->motion.field_0xd4 > 13.7f && pl->motion.field_0xd4 < 14.3f) ||
            (pl->motion.field_0xd4 > 14.7f && pl->motion.field_0xd4 < 15.3f) || (pl->motion.field_0xd4 > 15.7f && pl->motion.field_0xd4 < 16.3f) ||
            (pl->motion.field_0xd4 > 16.7f && pl->motion.field_0xd4 < 17.3f)) {
            parts = pl->getPartsPtr(10);
            if (PlWepHitCheck3(&parts->world, 0x25, 800.0f, 10)) {
                SndCall(1, 0x51, &pl->pos, 0, 0, pPL);
            }
        }
        if (MotionMove(pl, NULL)) {
            pl->field_0x958->setTrans(true, 0);
            pl->setRightHand(1);
            pl->setLeftHand(99);
            EndPlDamage();
            pl->dmg_info.set(0, 15);
            break;
        }
        if (pl->field_0x4d8) {
            pl->field_0x4d8--;
        } else if (joyKamae() || (Key.on & 0x10F)) {
            pl->field_0x958->setTrans(true, 0);
            pl->setRightHand(1);
            pl->setLeftHand(99);
            EndPlDamage();
            pl->dmg_info.set(0, 15);
            break;
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

/* Offers the merchant's shop when the player stands in front of him and no enemy is near. */
static void Em10ActBtnCk3(cEm10* em)
{
    Mtx inv;
    Vec pos;
    float ang;
    float dy;
    cEm* e;

    if (em->field_0x11d != 6) {
        return;
    }
    if (em->hp <= 0) {
        return;
    }
    ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
    ang = ABSF(ang);
    if (ang > RAD(45.0f)) {
        return;
    }
    PSMTXInverse(pPL->field_0x10, inv);
    PSMTXMultVec(inv, &em->pos, &pos);
    switch (pG->room_no) {
    default:
        if (pos.z > 1500.0f) {
            return;
        }
        if (pos.z < 0.0f) {
            return;
        }
        if (pos.x > 700.0f) {
            return;
        }
        if (pos.x < -700.0f) {
            return;
        }
        dy = ABSF(pos.y);
        if (dy > 700.0f) {
            return;
        }
        break;
    case 0x20F:
    case 0x301:
    case 0x305:
        if (em->pl_dist > 1500.0f * 1500.0f) {
            if (pos.z > 3000.0f) {
                return;
            }
            if (pos.z < 0.0f) {
                return;
            }
            if (pos.x > 700.0f) {
                return;
            }
            if (pos.x < -700.0f) {
                return;
            }
        }
        dy = ABSF(pos.y);
        if (dy > 700.0f) {
            return;
        }
        break;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (!IsGanado(e->id)) {
            continue;
        }
        if (e == em) {
            continue;
        }
        if (!e->checkStatus(EM_STATUS_5)) {
            continue;
        }
        if (e->hp > 0) {
            float dis = SQ_DIST(&em->pos, &e->pos);
            if (dis < 10000.0f * 10000.0f) {
                return;
            }
        }
    }
    ActBtn.set((ACTION_TYPE)0, (SCE_PRIORITY)2, (void*)Em10ActShop, em, 0, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
}

/* Opens the shop; the first time the merchant greets the player instead. */
static void Em10ActShop(cEm* p)
{
    cEm10* em = (cEm10*)p;
    EM10_WORK* wk = &em->wk;

    switch (pG->room_no) {
    default:
        if (wk->field_0x3e5) {
            SubScreenOpen((SS_OPEN_FLAG)0x10, SS_ATTR_FLAG_0);
            pPL->dmg_info.time = 30;
            if (pSUB && !pSUB->dmg_info.isDamage()) {
                pSUB->dmg_info.time = 30;
            }
        } else {
            pPL->dmg_info.time = 120;
            if (pSUB && !pSUB->dmg_info.isDamage()) {
                pSUB->dmg_info.time = 120;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x46;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            wk->field_0x3e5 = 1;
        }
        break;
    case 0x20F:
    case 0x305:
        pPL->dmg_info.time = 30;
        if (pSUB && !pSUB->dmg_info.isDamage()) {
            pSUB->dmg_info.time = 30;
        }
        SubScreenOpen((SS_OPEN_FLAG)0x10, SS_ATTR_FLAG_0);
        break;
    }
}

/* A camera beside the player, not in use. */
static void Em10PlDamageCamera(cPlayer* pl, u32 type)
{
    static CAMERA camera = { 0 };
    CAMERA* cam = &pG->camera;
    Vec pos;
    Vec target;

    return;

    switch (type) {
    default:
    case 0:
        pos.x = -2500.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        break;
    case 1:
        pos.x = 2500.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        break;
    case 2:
        pos.x = -2500.0f;
        pos.y = 0.0f;
        pos.z = 1000.0f;
        break;
    case 3:
        pos.x = 2500.0f;
        pos.y = 0.0f;
        pos.z = 1000.0f;
        break;
    }
    PSMTXMultVec(pl->field_0x10, &pos, &pos);
    pos.y += 2000.0f;
    target.x = 0.0f;
    target.y = 1000.0f;
    target.z = 1000.0f;
    PSMTXMultVec(pl->field_0x10, &target, &target);
    PosToPos(&cam->target, &target, &camera.target, 1.0f);
    PosToPos(&cam->pos, &pos, &camera.pos, 1.0f);
    camera.up.x = 0.0f;
    camera.up.y = 1.0f;
    camera.up.z = 0.0f;
    camera.distance = SQRTF(SQ_DIST(&camera.pos, &camera.target));
    camera.fovy = 55.0f;
    CameraSetOrientationUp(&camera);
    CamCtrl.SetExtraCamera(&camera);
}

static void Em10DmgAreaSet(cEm10* em, float r)
{
    if (em->motion.field_0xcc & 0x10) {
        DmgMgr.set((DMG_TYPE)3, 2, &em->pos, 1500.0f, r);
    }
}

/* Whether something has hit the ladder or the shield so that he falls. */
static bool Em10LadderDownCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec pos;
    int hit;
    int down;
    float ang;

    if (em->dmg_info.flag) {
        return false;
    }
    if (em->hp <= 0) {
        return false;
    }
    if (wk->shield && wk->shield->hp > 0) {
        return false;
    }
    if (em->field_0x11d == 0xA) {
        return false;
    }
    if (em->field_0x11d == 0xD) {
        return false;
    }
    if (em->field_0x11d == 2) {
        return false;
    }
    if (em->field_0x4bd == 0x2D) {
        return false;
    }
    if (em->field_0x4bd == 0x37) {
        return false;
    }
    if (em->field_0x4bd == 0x38) {
        return false;
    }
    if (wk->gatling) {
        return false;
    }
    if (em->r_no[0] == 1) {
        if (em->r_no[1] == 0x43) {
            return false;
        }
        if (em->r_no[1] == 0x40) {
            return false;
        }
        if (em->r_no[1] == 0x41) {
            return false;
        }
        if (em->r_no[1] == 0x44) {
            return false;
        }
        if (em->r_no[1] == 0x45) {
            return false;
        }
        if (em->r_no[1] == 0x48) {
            return false;
        }
    }
    if (wk->flag & 0x101B6818) {
        return false;
    }
    if (em->field_0x11d == 6) {
        return false;
    }
    down = 0;
    hit = DmgMgr.hitCheck(&em->pos, &pos);
    if (hit == 3) {
        down = 1;
    }
    if (wk->shield && wk->shield->hp <= 0) {
        pos.x = 0.0f;
        pos.y = 1000.0f;
        pos.z = 1000.0f;
        PSMTXMultVec(em->field_0x10, &pos, &pos);
        down = 1;
    }
    if (!down) {
        return false;
    }
    ang = Muku(&em->pos, &pos, em->ang.y, PI);
    ang = ABSF(ang);
    if (ang < RAD(90.0f)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x3B;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    } else {
        em->r_no[0] = 1;
        em->r_no[1] = 0x3B;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
    }
    wk->field_0xa0 = pos;
    if ((wk->flag & 0x200000) && wk->ladder) {
        wk->ladder->setDown2();
        wk->ladder = NULL;
    }
    return true;
}

/* Neck and arms back to where the motion has them. */
static void Em10HandAngReset(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cParts* parts;

    if (em->hp <= 0) {
        return;
    }
    if (wk->flag & 0x80) {
        return;
    }
    parts = em->getPartsPtr(0x1B);
    parts->ang.x = 0.0f;
    parts->ang.y = 0.0f;
    parts->ang.z = 0.0f;
    parts = em->getPartsPtr(0x1C);
    parts->ang.x = 0.0f;
    parts->ang.y = 0.0f;
    parts->ang.z = 0.0f;
    parts = em->getPartsPtr(0x1D);
    parts->ang.x = 0.0f;
    parts->ang.y = 0.0f;
    parts->ang.z = 0.0f;
    parts = em->getPartsPtr(0x1E);
    parts->ang.x = 0.0f;
    parts->ang.y = 0.0f;
    parts->ang.z = 0.0f;
    parts = em->getPartsPtr(0x1F);
    parts->ang.x = 0.0f;
    parts->ang.y = 0.0f;
    parts->ang.z = 0.0f;
    parts = em->getPartsPtr(0x20);
    parts->ang.x = 0.0f;
    parts->ang.y = 0.0f;
    parts->ang.z = 0.0f;
    parts = em->getPartsPtr(0x21);
    parts->ang.x = 0.0f;
    parts->ang.y = 0.0f;
    parts->ang.z = 0.0f;
}

/* Whether a wall with these attributes stands in the direction ang, over the whole width of a man. */
static bool Em10DownWallCk(cEm10* em, float ang, u32 attr)
{
    Mtx mat;
    Vec from;
    Vec to;
    int hit;

    PSMTXRotRad(mat, 'y', ang);
    TransMatrix(mat, em->pos);
    from.x = 0.0f;
    from.y = 500.0f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = 500.0f;
    to.z = 800.0f;
    PSMTXMultVec(mat, &from, &from);
    PSMTXMultVec(mat, &to, &to);
    hit = SatMgr.hitCheck2(from, to, NULL, NULL, 0, 0);
    if (!(hit & attr)) {
        return false;
    }
    from.x = 300.0f;
    from.y = 500.0f;
    from.z = 0.0f;
    to.x = 300.0f;
    to.y = 500.0f;
    to.z = 800.0f;
    PSMTXMultVec(mat, &from, &from);
    PSMTXMultVec(mat, &to, &to);
    hit = SatMgr.hitCheck2(from, to, NULL, NULL, 0, 0);
    if (!(hit & attr)) {
        return false;
    }
    from.x = -300.0f;
    from.y = 500.0f;
    from.z = 0.0f;
    to.x = -300.0f;
    to.y = 500.0f;
    to.z = 800.0f;
    PSMTXMultVec(mat, &from, &from);
    PSMTXMultVec(mat, &to, &to);
    hit = SatMgr.hitCheck2(from, to, NULL, NULL, 0, 0);
    if (!(hit & attr)) {
        return false;
    }
    return true;
}

/* Falls against a wall that is near: turns him so that it fits. */
static bool Em10DownAngSet(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec from;
    Vec to;
    Vec normal;
    int hit;
    u32 attr = 0x182810;
    float ang;

    switch (em->field_0x4bd) {
    default:
        break;
    case 0x37:
        wk->field_0x33c = em->ang.y;
        em->hp = 0;
        em->be_flag |= 0x10000;
        em->r_no[0] = 2;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        return true;
    case 0x2D:
        wk->field_0x33c = em->ang.y;
        if (Rnd() & 1) {
            wk->field_0x33c += RAD(90.0f);
        } else {
            wk->field_0x33c -= RAD(90.0f);
        }
        wk->field_0x33c = LIMIT_ANGLE(wk->field_0x33c);
        em->hp = 0;
        em->be_flag |= 0x10000;
        em->r_no[0] = 2;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        return true;
    case 0x2C:
    case 0x31:
        wk->field_0x33c = em->ang.y;
        if (Rnd() & 1) {
            wk->field_0x33c += RAD(90.0f);
        } else {
            wk->field_0x33c -= RAD(90.0f);
        }
        wk->field_0x33c = LIMIT_ANGLE(wk->field_0x33c);
        em->hp = 0;
        em->be_flag |= 0x10000;
        if (em->r_no[2] < 4) {
            em->r_no[0] = 2;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
        } else {
            em->r_no[0] = 2;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 2;
        }
        return true;
    case 0x27:
    case 0x28:
    case 0x29:
        wk->field_0x33c = em->ang.y;
        if (Rnd() & 1) {
            wk->field_0x33c += RAD(90.0f);
        } else {
            wk->field_0x33c -= RAD(90.0f);
        }
        wk->field_0x33c = LIMIT_ANGLE(wk->field_0x33c);
        em->hp = 0;
        EmSetDie(em);
        em->be_flag |= 0x10000;
        em->r_no[0] = 2;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        return true;
    }
    if (wk->wep_type == 4) {
        if (Rnd() % 3) {
            return false;
        }
    }
    if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
        return false;
    }
    if (em->field_0x11d == 2) {
        return false;
    }
    if (em->field_0x11d == 0x16) {
        return false;
    }
    if (pG->stage == 5 && pG->room == 2 && (em->field_0x4ac & 0x10000000)) {
        return false;
    }
    if (pG->room_no == 0x51B) {
        return false;
    }
    if (pG->rank >= 7) {
        if (Rnd() % 100 > 75) {
            return false;
        }
    }
    if (pG->rank == 10) {
        return false;
    }
    from = em->pos;
    from.y += 500.0f;
    to.x = 0.0f;
    to.y = 500.0f;
    to.z = 800.0f;
    PSMTXMultVec(em->field_0x10, &to, &to);
    hit = SatMgr.hitCheck(from, to, NULL, &normal, 0, 0);
    if (hit & attr) {
        ang = Vu0Atan2f(-normal.x, -normal.z);
        if (Em10DownWallCk(em, ang, attr)) {
            wk->field_0x33c = Vu0Atan2f(-normal.x, -normal.z);
            em->r_no[0] = 2;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            return true;
        }
    }
    to.x = 800.0f;
    to.y = 500.0f;
    to.z = 0.0f;
    PSMTXMultVec(em->field_0x10, &to, &to);
    hit = SatMgr.hitCheck(from, to, NULL, &normal, 0, 0);
    if (hit & attr) {
        ang = Vu0Atan2f(-normal.x, -normal.z);
        if (Em10DownWallCk(em, ang, attr)) {
            wk->field_0x33c = Vu0Atan2f(-normal.x, -normal.z);
            em->r_no[0] = 2;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            return true;
        }
    }
    to.x = -800.0f;
    to.y = 500.0f;
    to.z = 0.0f;
    PSMTXMultVec(em->field_0x10, &to, &to);
    hit = SatMgr.hitCheck(from, to, NULL, &normal, 0, 0);
    if (hit & attr) {
        ang = Vu0Atan2f(-normal.x, -normal.z);
        if (Em10DownWallCk(em, ang, attr)) {
            wk->field_0x33c = Vu0Atan2f(-normal.x, -normal.z);
            em->r_no[0] = 2;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            return true;
        }
    }
    to.x = 0.0f;
    to.y = 500.0f;
    to.z = -800.0f;
    PSMTXMultVec(em->field_0x10, &to, &to);
    hit = SatMgr.hitCheck(from, to, NULL, &normal, 0, 0);
    if (hit & attr) {
        ang = Vu0Atan2f(-normal.x, -normal.z);
        if (Em10DownWallCk(em, ang, attr)) {
            wk->field_0x33c = Vu0Atan2f(normal.x, normal.z);
            em->r_no[0] = 2;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return true;
        }
    }
    return false;
}

/* The sound of a step that the motion asks for, and the splash in water. */
static void Em10FootSe(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    u32 no;
    int se;
    int parts_no;
    cParts* parts;
    Vec pos;

    if (em->field_0x11d == 0xA || em->field_0x11d == 0xD || wk->wep_type == 0xB) {
        if (wk->field_0x3f5) {
            wk->field_0x3f5--;
            if (wk->field_0x3f5 == 0) {
                parts = em->getPartsPtr(0);
                SndCall(8, 0xA0, &parts->world, em->id, 0, em);
            }
        }
    }
    if (!em->motion.se_no) {
        return;
    }
    no = em->motion.se_no - 1;
    if (CheckInWater(em, 0)) {
        parts = em->getPartsPtr(0);
        switch (no) {
        default:
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 0x77:
            em->motion.se_no = 0;
            return;
        }
    }
    switch (em->field_0x11d) {
    default:
        switch (no) {
        default:
            return;
        case 0:
            se = 0x10;
            parts_no = 0x15;
            if (wk->wep_type == 0xB) {
                wk->field_0x3f5 = 1;
            }
            break;
        case 1:
            se = 0x11;
            parts_no = 0x19;
            if (wk->wep_type == 0xB) {
                wk->field_0x3f5 = 1;
            }
            break;
        case 2:
            se = 0x12;
            parts_no = 0x15;
            if (wk->wep_type == 0xB) {
                parts = em->getPartsPtr(0);
                SndCall(8, 0xA4, &parts->world, em->id, 0, em);
            }
            break;
        case 3:
            se = 0x13;
            parts_no = 0x19;
            if (wk->wep_type == 0xB) {
                parts = em->getPartsPtr(0);
                SndCall(8, 0xA4, &parts->world, em->id, 0, em);
            }
            break;
        }
        break;
    case 0xA:
    case 0xD:
        switch (no) {
        default:
            return;
        case 0:
            se = 0x18;
            parts_no = 0x15;
            wk->field_0x3f5 = 1;
            break;
        case 1:
            se = 0x19;
            parts_no = 0x19;
            wk->field_0x3f5 = 1;
            break;
        case 2:
            se = 0x1A;
            parts_no = 0x15;
            parts = em->getPartsPtr(0);
            SndCall(8, 0xA4, &parts->world, em->id, 0, em);
            break;
        case 3:
            se = 0x1B;
            parts_no = 0x19;
            parts = em->getPartsPtr(0);
            SndCall(8, 0xA4, &parts->world, em->id, 0, em);
            break;
        case 4:
            em->motion.se_no = 0;
            parts = em->getPartsPtr(0);
            SndCall(6, 0x6F, &parts->world, 0, 0, em);
            return;
        case 5:
            em->motion.se_no = 0;
            parts = em->getPartsPtr(0);
            SndCall(6, 0x70, &parts->world, 0, 0, em);
            return;
        }
        break;
    }
    em->motion.se_no = 0;
    parts = em->getPartsPtr(parts_no);
    SndCall(5, se, &parts->world, 0, 0, em);
    if (ChkWaterEffectEnable(em->pos)) {
        pos = parts->world;
        pos.y = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
        EstSet(NULL, 0xFFFFFFFF, &pos, NULL, 0x10, 0x3A, 0, 0, NULL, NULL);
    }
}

/* False while another one near him is in the states 3D or 3F. */
static bool Em10OtherWaitCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cEm* e;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (!IsGanado(e->id)) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (e == em) {
            continue;
        }
        if (!e->checkStatus(EM_STATUS_5)) {
            continue;
        }
        wk = &((cEm10*)e)->wk;
        if (e->r_no[0] != 1) {
            continue;
        }
        if (e->r_no[1] != 0x3D && e->r_no[1] != 0x3F) {
            continue;
        }
        float dis = SQ_DIST(&em->pos, &e->pos);
        if (dis > 3000.0f * 3000.0f) {
            continue;
        }
        return false;
    }
    return true;
}

/* Whether another one stands between him and the player. */
static bool Em10LineCk(cEm10* em)
{
    cEm* e;
    Mtx mat;
    Vec pos;
    float ang;

    ang = GetXZAngle(&em->pos, &pPL->pos);
    PSMTXRotRad(mat, 'y', ang);
    TransMatrix(mat, em->pos);
    PSMTXInverse(mat, mat);
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (!IsGanado(e->id)) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (e == em) {
            continue;
        }
        if (!e->checkStatus(EM_STATUS_5)) {
            continue;
        }
        PSMTXMultVec(mat, &e->pos, &pos);
        if (em->pl_dist < pos.z * pos.z) {
            continue;
        }
        if (pos.z < 0.0f) {
            continue;
        }
        if (pos.y > 1500.0f) {
            continue;
        }
        if (pos.y < -1500.0f) {
            continue;
        }
        if (pos.x > 250.0f) {
            continue;
        }
        if (pos.x < -250.0f) {
            continue;
        }
        return true;
    }
    return false;
}

int cEm10::checkThrow()
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    if (!wk->field_0x3ba) {
        return false;
    }
    return true;
}

int cEm10::ckResetEnable()
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    if (!wk->field_0x3ec) {
        return false;
    }
    return true;
}

void cEm10::chgSet(u8 no)
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    wk->field_0x3cc = no;
    em->field_0x4bd = no;
}

/* Puts him back to the place where he began, with all his life. */
void cEm10::setReset()
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;
    float scale;

    if (em->field_0x4ca == 6 || em->field_0x4ca == 7) {
        em->field_0x4ac |= 0x80;
    }
    em->field_0x188 = 1.0f;
    em->be_flag |= 2;
    em->be_flag &= ~0x10000;
    em->atari_info.flag |= 0x300;
    em->atari_info.flag &= ~8;
    Em10SetFaceModel(em, 0);
    switch (em->list_no & 0xF) {
    default:
        scale = fRand1_1() * 0.01f + 1.03f;
        break;
    case 0:
        scale = fRand1_1() * 0.01f + 1.01f;
        break;
    case 4:
        scale = fRand1_1() * 0.01f + 1.01f;
        break;
    case 7:
        scale = 1.1f;
        break;
    case 9:
        scale = fRand1_1() * 0.01f + 1.01f;
        break;
    case 11:
        scale = fRand1_1() * 0.01f + 1.01f;
        break;
    }
    if (em->field_0x11d == 6) {
        scale = 1.05f;
    }
    em->sca.x = scale;
    em->sca.y = scale;
    em->sca.z = scale;
    wk->field_0xc0 = em->sca;
    cParts* parts = em->getPartsPtr(0x1B);
    parts->sca.x = 1.0f;
    parts->sca.y = 1.0f;
    parts->sca.z = 1.0f;
    em->pos = wk->field_0x10;
    em->old_pos = em->pos;
    em->ang.x = 0.0f;
    em->ang.y = wk->field_0x298;
    em->ang.z = 0.0f;
    em->hp = em->max_hp;
    wk->field_0x20 = wk->field_0x10;
    em->field_0x4bd = wk->field_0x3cc;
    if (wk->field_0x274) {
        wk->field_0x274->be_flag |= 8;
    }
    if (wk->field_0x278) {
        wk->field_0x278->be_flag |= 8;
    }
    if (wk->field_0x27c) {
        wk->field_0x27c->be_flag |= 8;
    }
    if (wk->field_0x280) {
        wk->field_0x280->be_flag |= 8;
    }
    if (wk->field_0x288) {
        wk->field_0x288->be_flag |= 8;
    }
    if (wk->field_0x28c) {
        wk->field_0x28c->be_flag |= 8;
    }
    if (wk->field_0x290) {
        wk->field_0x290->be_flag |= 8;
    }
    if (wk->field_0x294) {
        wk->field_0x294->be_flag |= 8;
    }
    Em10WeaponInit(em);
    Em10ShieldInit(em);
    for (cModelInfo* info = em->model_info; info; info = info->next_info) {
        info->color.r = 0xFF;
        info->color.g = 0xFF;
        info->color.b = 0xFF;
    }
    Em10SetInit(em);
    em->yarare.field_0x2c = 1;
    MotionMove(em, NULL);
    Em10_R0_Move(em);
    em->partsWorldCalc();
    for (cParts* p = em->parts; p; p = p->next_parts) {
        p->field_0xb0 = p->field_0xa0 = p->world;
    }
}

void cEm10::setEvtMotion(u32 mot0, u32 seq0, u32 mot1, u32 seq1)
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    wk->evt_mot[0] = mot0;
    wk->evt_seq[0] = seq0;
    wk->evt_mot[1] = mot1;
    wk->evt_seq[1] = seq1;
}

void cEm10::setGondolaMotion(u32 mot0, u32 mot1, u32 mot2, u32 mot3)
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    wk->field_0x344 = mot0;
    wk->field_0x348 = mot1;
    wk->field_0x34c = mot2;
    wk->field_0x350 = mot3;
}

void cEm10::setR11DMotion(u32 mot)
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    wk->field_0x344 = mot;
}

void cEm10::setDrill(u32 mot0, u32 mot1, cObj* obj, u32 no)
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    wk->field_0x344 = mot0;
    wk->field_0x348 = mot1;
    wk->field_0x2e0 = obj;
    wk->field_0x100 = no;
}

/* Puts him behind the large gun, with the motions for it. */
void cEm10::setGatling(cObjGatling* gatling, u32 mot0, u32 mot1, u32 mot2, u32 mot3)
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    if (!gatling) {
        return;
    }
    wk->field_0x344 = mot0;
    wk->field_0x348 = mot1;
    wk->field_0x34c = mot2;
    wk->field_0x350 = mot3;
    wk->gatling = gatling;
    wk->field_0x3cd = 1;
    em->be_flag |= 0x10000;
    r_no[0] = 1;
    r_no[1] = 0x5F;
    r_no[2] = 0;
    r_no[3] = 0;
    gatling->setRide(this);
}

void cEm10::setGatlingMode(u8 mode)
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    wk->field_0x3cd = mode;
}

void cEm10::setUFOCatch(u32 mot0, u32 mot1)
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    wk->field_0x344 = mot0;
    wk->field_0x348 = mot1;
    r_no[0] = 1;
    r_no[1] = 0x65;
    r_no[2] = 0;
    r_no[3] = 0;
}

/* Takes him away with everything he carries. */
void cEm10::setLost()
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    em->atari_info.off();
    EmSetDie(em);
    EmReserveDropItem(em);
    em->clearStatus(EM_STATUS_5);
    Em10ParasiteLost(em, 1, 1);
    if (wk->parasite_em) {
        wk->parasite_em->setHide();
        wk->parasite_em = NULL;
    }
    wk->field_0x338 = 1.0f;
    if (wk->wep) {
        wk->wep->setLost();
        wk->wep = NULL;
        wk->wep_type = 0;
    }
    if (wk->wep2) {
        wk->wep2->setLost();
        wk->wep2 = NULL;
        wk->wep2_type = 0;
    }
    if (wk->chain) {
        if (wk->chain->isAlive()) {
            ObjMgr.destroy(wk->chain);
        }
        wk->chain = NULL;
    }
    em->be_flag &= ~2;
    wk->flag |= 0x400000;
    wk->field_0x3ec = 1;
}

/* Aims to the side: mixes the motion mot with mot_l or mot_r. */
static void Em10AimMotionSet(cEm10* em, void* mot, void* mot_l, void* mot_r, void* seq, void* seq_l, void* seq_r, u32 flag)
{
    EM10_WORK* wk = &em->wk;
    float ratio = ABSF(wk->field_0x39c);
    void* side_mot;
    void* side_seq;

    MotionSetCore(em, &em->motion, mot, seq, wk->field_0x3a0, flag, wk->field_0x3a4);
    if (wk->field_0x39c < 0.0f) {
        side_mot = mot_l;
        side_seq = seq_l;
    } else {
        side_mot = mot_r;
        side_seq = seq_r;
    }
    MotionSetCore(em, &wk->motion2, side_mot, side_seq, wk->field_0x3a0, flag, wk->field_0x3a4);
    em->field_0x310 = &wk->motion2;
    em->field_0x310->blend_ratio = ratio * (1.0f / 256.0f);
    if (wk->field_0x3a0) {
        wk->field_0x3a0--;
    }
    wk->field_0x3a4++;
    if (wk->field_0x3a4 >= em->motion.field_0xdc) {
        wk->field_0x3a4 = 0;
    }
}

/* Looks for a corner of the room from which he can aim at the player. */
static bool Em10AimAngSet(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Mtx mat;
    Vec pos;
    float dis;
    float ang;
    float ang_abs;

    if (!pG->emi) {
        return false;
    }
    for (u32 i = 0; i < pG->emi->num; i++) {
        EMI_POINT* emi = &pG->emi->point[i];
        switch (emi->type) {
        case 1:
            switch (emi->kind) {
            case 0: {
                static Vec ofs = { 2000.0f, 0.0f, 0.0f };

                dis = SQ_DIST(&emi->pos, &em->pos);
                if (dis > 2500.0f * 2500.0f) {
                    break;
                }
                if (dis < 1500.0f * 1500.0f) {
                    break;
                }
                ang = Muku(&emi->pos, &pPL->pos, emi->ang, PI);
                ang_abs = ABSF(ang);
                if (ang_abs > RAD(60.0f)) {
                    break;
                }
                dis = SQ_DIST(&emi->pos, &pPL->pos);
                if (dis < 5000.0f * 5000.0f) {
                    break;
                }
                PSMTXRotRad(mat, 'y', emi->ang);
                TransMatrix(mat, emi->pos);
                PSMTXMultVec(mat, &ofs, &pos);
                dis = SQ_DIST(&pos, &em->pos);
                if (dis > 1200.0f * 1200.0f) {
                    break;
                }
                em->ang.y = emi->ang;
                em->r_no[0] = 1;
                em->r_no[1] = 0x17;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                return true;
            }
            case 1: {
                static Vec ofs = { -2000.0f, 0.0f, 0.0f };

                dis = SQ_DIST(&emi->pos, &em->pos);
                if (dis > 2500.0f * 2500.0f) {
                    break;
                }
                if (dis < 1500.0f * 1500.0f) {
                    break;
                }
                ang = Muku(&emi->pos, &pPL->pos, emi->ang, PI);
                ang_abs = ABSF(ang);
                if (ang_abs > RAD(60.0f)) {
                    break;
                }
                dis = SQ_DIST(&emi->pos, &pPL->pos);
                if (dis < 5000.0f * 5000.0f) {
                    break;
                }
                PSMTXRotRad(mat, 'y', emi->ang);
                TransMatrix(mat, emi->pos);
                PSMTXMultVec(mat, &ofs, &pos);
                dis = SQ_DIST(&pos, &em->pos);
                if (dis > 1200.0f * 1200.0f) {
                    break;
                }
                em->ang.y = emi->ang;
                em->r_no[0] = 1;
                em->r_no[1] = 0x17;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
            case 2:
                if (wk->wep_type != 8) {
                    break;
                }
                dis = SQ_DIST(&emi->pos, &em->pos);
                if (dis > 1500.0f * 1500.0f) {
                    break;
                }
                ang = Muku(&emi->pos, &pPL->pos, emi->ang, PI);
                ang_abs = ABSF(ang);
                if (ang_abs > RAD(60.0f)) {
                    break;
                }
                dis = SQ_DIST(&emi->pos, &pPL->pos);
                if (dis < 5000.0f * 5000.0f) {
                    break;
                }
                em->ang.y = emi->ang;
                em->r_no[0] = 1;
                em->r_no[1] = 0x1A;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            default:
                break;
            }
        }
    }
    return false;
}

/* The same for a corner he already stands at. */
static bool Em10TurnSet(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float dis;
    float ang;
    float ang_abs;

    if (!pG->emi) {
        return false;
    }
    for (u32 i = 0; i < pG->emi->num; i++) {
        EMI_POINT* emi = &pG->emi->point[i];
        switch (emi->type) {
        case 1:
            switch (emi->kind) {
            case 0:
                dis = SQ_DIST(&emi->pos, &em->pos);
                if (dis > 1000.0f * 1000.0f) {
                    break;
                }
                ang = Muku(&emi->pos, &pPL->pos, emi->ang, PI);
                ang_abs = ABSF(ang);
                if (ang_abs > RAD(60.0f)) {
                    break;
                }
                dis = SQ_DIST(&emi->pos, &pPL->pos);
                if (dis < 5000.0f * 5000.0f) {
                    break;
                }
                em->ang.y = emi->ang;
                em->r_no[0] = 1;
                em->r_no[1] = 0x18;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            case 1:
                dis = SQ_DIST(&emi->pos, &em->pos);
                if (dis > 1000.0f * 1000.0f) {
                    break;
                }
                ang = Muku(&emi->pos, &pPL->pos, emi->ang, PI);
                ang_abs = ABSF(ang);
                if (ang_abs > RAD(60.0f)) {
                    break;
                }
                dis = SQ_DIST(&emi->pos, &pPL->pos);
                if (dis < 5000.0f * 5000.0f) {
                    break;
                }
                em->ang.y = emi->ang;
                em->r_no[0] = 1;
                em->r_no[1] = 0x18;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                return true;
            case 2:
                if (wk->wep_type != 8) {
                    break;
                }
                dis = SQ_DIST(&emi->pos, &em->pos);
                if (dis > 1000.0f * 1000.0f) {
                    break;
                }
                ang = Muku(&emi->pos, &pPL->pos, emi->ang, PI);
                ang_abs = ABSF(ang);
                if (ang_abs > RAD(60.0f)) {
                    break;
                }
                dis = SQ_DIST(&emi->pos, &pPL->pos);
                if (dis < 5000.0f * 5000.0f) {
                    break;
                }
                em->ang.y = emi->ang;
                em->r_no[0] = 1;
                em->r_no[1] = 0x1A;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            default:
                break;
            }
        }
    }
    return false;
}

/* Steps back when the player is near and nothing is in the way. */
static bool Em10BackCk(cEm10* em, u8 type)
{
    Vec pos;
    Vec pl_pos;
    float dis;
    float ang;

    if ((pG->field_0x8240[0] & 7) != (em->list_no & 7)) {
        return false;
    }
    if (type) {
        pos.x = -2000.0f;
        pos.y = 2000.0f;
        pos.z = 0.0f;
        PSMTXMultVec(em->field_0x10, &pos, &pos);
    } else {
        pos.x = -2000.0f;
        pos.y = 2000.0f;
        pos.z = 0.0f;
        PSMTXMultVec(em->field_0x10, &pos, &pos);
    }
    ang = Muku(&pos, &pPL->pos, em->ang.y, PI);
    ang = ABSF(ang);
    if (ang > RAD(90.0f)) {
        return false;
    }
    dis = SQ_DIST_XZ(&pos, &pPL->pos);
    if (dis > 13000.0f * 13000.0f) {
        return false;
    }
    pl_pos = pPL->pos;
    pl_pos.y += 2000.0f;
    if (EatMgr.hitCheck(pos, pl_pos, NULL, NULL, 0, 0)) {
        return false;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x17;
    em->r_no[2] = 0;
    em->r_no[3] = type;
    return true;
}

/* Shows as many arrows on the crossbow as are left. */
static void Em10ArrowDisp(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (!wk->wep) {
        return;
    }
    if (wk->wep_type != 8) {
        return;
    }
    cParts* parts = wk->wep->getPartsPtr(4);
    parts->sca.x = 1.0f;
    parts->sca.y = 1.0f;
    parts->sca.z = 1.0f;
    parts = wk->wep->getPartsPtr(1);
    if (wk->field_0x3ea < 3) {
        parts->sca.x = 0.0f;
        parts->sca.y = 0.0f;
        parts->sca.z = 0.0f;
    } else {
        parts->sca.x = 1.0f;
        parts->sca.y = 1.0f;
        parts->sca.z = 1.0f;
    }
    parts = wk->wep->getPartsPtr(2);
    if (wk->field_0x3ea < 2) {
        parts->sca.x = 0.0f;
        parts->sca.y = 0.0f;
        parts->sca.z = 0.0f;
    } else {
        parts->sca.x = 1.0f;
        parts->sca.y = 1.0f;
        parts->sca.z = 1.0f;
    }
    parts = wk->wep->getPartsPtr(3);
    if (wk->field_0x3ea < 1) {
        parts->sca.x = 0.0f;
        parts->sca.y = 0.0f;
        parts->sca.z = 0.0f;
    } else {
        parts->sca.x = 1.0f;
        parts->sca.y = 1.0f;
        parts->sca.z = 1.0f;
    }
}

/* Calls out when he stands behind the player. */
static void Em10BattleVoice(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;

    if (Ctrl12Ck(wk->ctrl12, CTRL12_ID_C)) {
        return;
    }
    if (wk->field_0x3c0) {
        return;
    }
    if (em->pl_dist > 3000.0f * 3000.0f) {
        return;
    }
    if (wk->pl_ang > RAD(90.0f)) {
        return;
    }
    if (wk->wep_type == 4) {
        return;
    }
    ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
    ang = ABSF(ang);
    if (ang < RAD(90.0f)) {
        return;
    }
    if (!(wk->flag & 1)) {
        return;
    }
    Em10CallVoice(em, wk->field_0x40c, 8);
    Ctrl12Set(wk->ctrl12, CTRL12_ID_C, 300);
    wk->field_0x3c2 = Rnd() % 120 + 120;
}

/* How much life a hit takes: by the weapon, the place and who he is. */
static int Em10GetDamage(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    YARARE_INFO* yarare = em->dmg_info.yarare;
    int dmg;
    u8 is_near = 0;

    if (yarare->field_0x30 < 6000.0f * 6000.0f) {
        is_near = 1;
    }
    dmg = 100;
    if (em->dmg_info.kind < 0x31) {
        dmg = GetWepDmVal(em, em->dmg_info.kind, is_near);
    }
    if (wk->field_0x3fb == 1 && dmg > 0) {
        dmg = (u32)(dmg * (1.0f / 1.8f)) + 1;
    }
    if (wk->field_0x3fb == 2 && dmg > 0) {
        dmg = (u32)(dmg * (1.0f / 2.2f)) + 1;
    }
    if (em->field_0x11d == 2 && dmg > 0) {
        dmg = (u32)(dmg * (1.0f / 1.5f)) + 1;
    }
    if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
        switch (em->dmg_info.kind) {
        case 0xD:
        case 0x12:
            break;
        default:
            if (Em10HeadShotCk(em, yarare->field_0x2e)) {
                if (dmg > 0) {
                    dmg = dmg / 32 + 1;
                }
            } else if (yarare->field_0x2e == 0x25) {
                dmg *= 2;
            } else if (dmg > 0) {
                dmg = dmg / 8 + 1;
            }
            break;
        }
    } else if (Em10HeadShotCk(em, yarare->field_0x2e)) {
        switch (em->dmg_info.kind) {
        case 0xD:
        case 0x12:
            break;
        default:
            if (dmg > 0) {
                dmg = dmg / 4 + 1;
            }
            break;
        }
    } else if (yarare->field_0x2e == 5) {
        float ratio = 1.2f;

        switch (em->dmg_info.kind) {
        case 9:
        case 10:
            ratio = 5.0f;
            break;
        }
        switch (em->dmg_info.kind) {
        default:
            if (Rnd() % 12 == 6) {
                ratio = 10.0f;
            }
            break;
        case 0:
        case 14:
        case 16:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 31:
        case 32:
        case 34:
        case 35:
        case 36:
        case 37:
        case 42:
            break;
        }
        if (pG->field_0x7ee2 == 2 && pG->field_0x7ee5 >= 6) {
            if (Rnd() % 9 >= 6) {
                ratio = 10.0f;
            }
        }
        switch (em->dmg_info.kind) {
        case 7:
        case 8:
        case 0x21:
            if (is_near) {
                if (Rnd() % 3 == 1) {
                    ratio = 10.0f;
                }
            }
            break;
        }
        if (wk->parasite || wk->parasite_em) {
            ratio *= 2.0f;
        }
        if (wk->wep_type == 4) {
            ratio = 1.2f;
        }
        if (em->field_0x11d == 2) {
            ratio = 1.2f;
        }
        dmg = (int)(dmg * ratio);
    } else if (wk->parasite || wk->parasite_em) {
        if (dmg > 0) {
            dmg = (u32)(dmg * 0.6666f) + 1;
        }
    }
    if (em->field_0x11d == 6) {
        dmg = 0;
    }
    if (wk->wep_type == 4) {
        switch (em->dmg_info.kind) {
        case 13:
        case 15:
        case 18:
        case 46:
            break;
        default:
            if (dmg > 1000) {
                dmg = 1000;
            }
            break;
        case 11:
            dmg /= 2;
            break;
        }
    }
    if (em->field_0x11d == 2 && em->dmg_info.kind == 11) {
        dmg /= 2;
    }
    if (dmg > 9999) {
        dmg = 9999;
    }
    return dmg;
}

/* Looks for the walking statue and joins it. */
static bool Em10RobotCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cEm* e;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (e->id != 0x3B) {
            continue;
        }
        EM3B_WORK* robo = &((cEm3b*)e)->wk;
        robo->rider = em;
        wk->field_0x2d8 = e;
        return true;
    }
    return false;
}

/* Takes a free parasite from the list of enemies for his head. */
static bool Em10ParasiteEmCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cEm25* e;

    wk->parasite_em = NULL;
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        e = (cEm25*)EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (e->id != 0x25) {
            continue;
        }
        if (!e->ckParent()) {
            continue;
        }
        if (!e->ckHide()) {
            continue;
        }
        e->setParent(em, 3, NULL, NULL);
        wk->parasite_em = e;
        return true;
    }
    return false;
}

static void Em10ParasiteEmFree(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (!wk->parasite_em) {
        return;
    }
    wk->parasite_em->hp = 1000;
    if (wk->flag & 0x20) {
        wk->parasite_em->setGoOut(1);
    } else {
        wk->parasite_em->setGoOut(0);
    }
    wk->parasite_em = NULL;
}

/* The voice for a hit: no, or die_no when it was the last one. */
static void Em10DamageVoice(cEm10* em, u8 no, u8 die_no)
{
    EM10_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        if (!(wk->flag & 0x80)) {
            Em10CallVoice(em, die_no, 8);
        }
        if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
            return;
        }
        if (wk->parasite_em || wk->parasite) {
            SndStop(wk->field_0x318, 0);
            SndStop(wk->field_0x31c, 0);
            wk->field_0x318 = Ctrl11SetSe2(wk->ctrl11, em, Rnd() % 20 + 20, 0x89, 6, 8);
            wk->field_0x3c2 = Rnd() % 120 + 120;
        }
    } else {
        if (!(wk->flag & 0x80)) {
            Em10SetVoice(em, no);
        }
        if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
            return;
        }
    }
}

/* Whether his head bursts when he dies. */
static bool Em10HeadBreakCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    u32 num;

    if (!(em->field_0x4ac & 0x100000)) {
        return false;
    }
    if (em->hp > 0) {
        return false;
    }
    if (wk->flag & 0x80) {
        return false;
    }
    num = 2;
    if (pG->rank < 2) {
        num = 1;
    }
    if (Ctrl12CntCk(wk->ctrl12, CTRL12_ID_CNT_4, num)) {
        return false;
    }
    if (em->field_0x11d != 8 && Rnd() % 10 >= 5) {
        return false;
    }
    if (!Em10HeadBreak(em, 2, 0)) {
        return false;
    }
    return true;
}

/* The splash when he falls into water. */
static void Em10DownEffSet(cEm10* em, u32 no)
{
    EM10_WORK* wk = &em->wk;

    if (!CheckInWater(em, 4)) {
        return;
    }
    if (wk->field_0x3dd) {
        return;
    }
    cParts* parts = em->getPartsPtr(0);
    switch (no) {
    default:
    case 0:
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 1, 0x34, 0, 0, em, NULL);
        SndCall(6, 0x11, &parts->world, 0, 0, em);
        wk->field_0x3dd = 5;
        break;
    case 1:
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 1, 0x33, 0, 0, em, NULL);
        SndCall(6, 0x16, &parts->world, 0, 0, em);
        wk->field_0x3dd = 10;
        break;
    }
}

/* Finds the way out of the room that is most on the player's side. */
static void Em10RouteAngSet(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    SCE_AT_DATA* at;
    Vec target;
    float dis = 0.0f;
    float ang = 0.0f;
    float dir;
    float ang2;
    float dis2;
    int found = -1;

    if (pG->emi) {
        for (u32 i = 0; i < pG->emi->num; i++) {
            EMI_POINT* emi = &pG->emi->point[i];
            if (emi->type != 5) {
                continue;
            }
            if (emi->kind != 0) {
                continue;
            }
            if (emi->field_0x17 != 0) {
                continue;
            }
            if (!RouteCkConnectPosCk(&em->pos, &emi->pos)) {
                continue;
            }
            if (found == -1) {
                found = 1;
                target = emi->pos;
                dis = SQ_DIST(&em->pos, &emi->pos);
                dir = GetXZAngle(&em->pos, &emi->pos);
                ang = Muku(&em->pos, &pPL->pos, dir, PI);
                ang = ABSF(ang);
                continue;
            }
            dis2 = SQ_DIST(&em->pos, &emi->pos);
            dir = GetXZAngle(&em->pos, &emi->pos);
            ang2 = Muku(&em->pos, &pPL->pos, dir, PI);
            ang2 = ABSF(ang2);
            if (ang2 < RAD(90.0f) && ang < ang2) {
                dis = dis2;
                ang = ang2;
                target = emi->pos;
                continue;
            }
            if (ang < RAD(90.0f)) {
                dis = dis2;
                ang = ang2;
                target = emi->pos;
                continue;
            }
            if (dis2 < dis) {
                dis = dis2;
                ang = ang2;
                target = emi->pos;
                continue;
            }
        }
        if (found != -1) {
            wk->field_0x30 = target;
            return;
        }
    }
    found = -1;
    at = sceAtSetOtStart();
    while (true) {
        Vec center;

        at = sceAtGetOtAddr(at);
        if (!at) {
            break;
        }
        if (!(at->flag & 1)) {
            continue;
        }
        if (at->type != 1) {
            continue;
        }
        AreaGetCenterPos(center, at->area);
        if (found == -1) {
            found = 1;
            target = center;
            dis = SQ_DIST(&em->pos, &center);
            dir = GetXZAngle(&em->pos, &center);
            ang = Muku(&em->pos, &pPL->pos, dir, PI);
            ang = ABSF(ang);
            continue;
        }
        dis2 = SQ_DIST(&em->pos, &center);
        dir = GetXZAngle(&em->pos, &center);
        ang2 = Muku(&em->pos, &pPL->pos, dir, PI);
        ang2 = ABSF(ang2);
        if (ang2 < RAD(90.0f) && ang < ang2) {
            dis = dis2;
            ang = ang2;
            target = center;
            continue;
        }
        if (ang < RAD(90.0f)) {
            dis = dis2;
            ang = ang2;
            target = center;
            continue;
        }
        if (dis2 < dis) {
            dis = dis2;
            ang = ang2;
            target = center;
            continue;
        }
    }
    if (found == -1) {
        wk->field_0x30.x = 0.0f;
        wk->field_0x30.y = 0.0f;
        wk->field_0x30.z = 0.0f;
        return;
    }
    target.y += 300.0f;
    wk->field_0x30 = target;
}

/* Near the lower end of a way: the target is its upper end. */
static void Em10JumpPointCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float dy;
    float dis;
    int no = -1; /* never used */
    u32 i;
    u32 j;

    if (!pG->emi) {
        return;
    }
    for (i = 0; i < pG->emi->num; i++) {
        EMI_POINT* emi = &pG->emi->point[i];
        if (emi->type != 5) {
            continue;
        }
        switch (emi->kind) {
        case 0:
        default:
            break;
        case 1:
            dis = SQ_DIST_XZ(&em->pos, &emi->pos);
            dy = em->pos.y - emi->pos.y;
            dy = ABSF(dy);
            if (dis < 4000.0f * 4000.0f && dy < 1000.0f) {
                for (j = 0; j < pG->emi->num; j++) {
                    EMI_POINT* emi2 = &pG->emi->point[j];
                    if (emi2->type != 5) {
                        continue;
                    }
                    if (emi2->kind != 0) {
                        continue;
                    }
                    if (emi2->field_0x16 != emi->field_0x16) {
                        continue;
                    }
                    wk->field_0x30 = emi2->pos;
                    return;
                }
            }
            break;
        }
    }
}

/* Goes to a place to hide when one is near. */
static bool Em10HidePointSet(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float dis;

    if (!pG->emi) {
        return false;
    }
    if (wk->flag & 0x4000) {
        return false;
    }
    switch (em->field_0x4ca) {
    default:
        return false;
    case 1:
    case 3:
        break;
    }
    for (u32 i = 0; i < pG->emi->num; i++) {
        EMI_POINT* emi = &pG->emi->point[i];
        if (emi->type != 12) {
            continue;
        }
        dis = SQ_DIST(&em->pos, &emi->pos);
        if (dis > 3000.0f * 3000.0f) {
            continue;
        }
        wk->flag |= 0x20000000;
        wk->field_0x40 = em->pos;
        em->r_no[0] = 1;
        em->r_no[1] = 0x1B;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

/* The player has left the area and enough of them are here: he goes after him. */
static bool Em10AreaOutCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    u32 i;
    u32 j;
    float dis;

    if (!pG->emi) {
        return false;
    }
    if (wk->field_0x340) {
        return false;
    }
    for (i = 0; i < pG->emi->num; i++) {
        EMI_POINT* emi = &pG->emi->point[i];
        EMI_POINT* emi2;
        if (emi->type != 15) {
            continue;
        }
        if (emi->kind != 0) {
            continue;
        }
        dis = SQ_DIST(&em->pos, &emi->pos);
        if (dis > 3000.0f * 3000.0f) {
            continue;
        }
        bool found = false;
        for (j = 0; j < pG->emi->num; j++) {
            emi2 = &pG->emi->point[j];
            if (emi2->type != 15) {
                continue;
            }
            if (emi2->kind != 2) {
                continue;
            }
            if (emi2->field_0x17 != emi->field_0x17) {
                continue;
            }
            dis = SQ_DIST(&emi2->pos, &pPL->pos);
            if (dis < 3000.0f * 3000.0f) {
                found = true;
                break;
            }
        }
        if (!found) {
            continue;
        }
        u32 num = 0;
        for (j = 0; j < EmMgr.getArrayNum(); j++) {
            cEm* e = EmMgr.fastAt(j);
            if (!e->isAlive()) {
                continue;
            }
            if (!IsGanado(e->id)) {
                continue;
            }
            if (e->hp <= 0) {
                continue;
            }
            if (e == em) {
                continue;
            }
            dis = SQ_DIST(&e->pos, &emi->pos);
            if (dis > 5000.0f * 5000.0f) {
                continue;
            }
            if (e->r_no[0] == 1 && e->r_no[1] == 0x13) {
                continue;
            }
            num++;
        }
        if (num < emi->field_0x16) {
            return false;
        }
        for (j = 0; j < pG->emi->num; j++) {
            emi2 = &pG->emi->point[j];
            if (emi2->type != 15) {
                continue;
            }
            if (emi2->kind != 1) {
                continue;
            }
            if (emi2->field_0x17 != emi->field_0x17) {
                continue;
            }
            if (!(em->field_0x4ac & 0x40)) {
                wk->flag &= ~0x100;
            }
            em->setGoto(&emi2->pos, 12);
            return true;
        }
    }
    return false;
}

/* The rings and the spray where he stands and walks in water. */
static void Em10WaterEffSet(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float dis;

    if (wk->flag & 0x400000) {
        return;
    }
    if (!CheckInWater(em, 4)) {
        return;
    }
    if (wk->field_0x3db) {
        wk->field_0x3db--;
    } else {
        wk->field_0x3db = 8;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 1, 0x30, 0, 0, em, NULL);
    }
    dis = SQ_DIST_XZ(&em->pos, &em->old_pos);
    if (dis > 15.0f * 15.0f) {
        if (wk->field_0x3dc) {
            wk->field_0x3dc--;
        } else {
            wk->field_0x3dc = 5;
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 1, 0x31, 0, 0, em, NULL);
            if (!(pG->field_0x8240[0] & 3)) {
                SndCall(6, 0x11, &em->pos, 0, 0, em);
            }
        }
    }
}

/* Too far away from his place: goes back to it. */
static bool Em10ReturnCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float dis;

    if (wk->flag & 0x20000000) {
        return false;
    }
    switch (em->field_0x4ca) {
    default:
        return false;
    case 1:
    case 3:
        break;
    }
    if (em->hp < em->max_hp / 2) {
        return false;
    }
    if (wk->field_0x2c4 < 3000.0f) {
        return false;
    }
    if (wk->field_0x2cc < em->field_0x4a4) {
        return false;
    }
    dis = SQ_DIST(&em->pos, &wk->field_0x20);
    if (dis < 2500.0f * 2500.0f) {
        if (em->r_no[0] != 1 || em->r_no[1] != 0x1B) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1B;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return true;
        }
        return false;
    }
    wk->flag |= 0x20000000;
    wk->field_0x40 = em->pos;
    em->r_no[0] = 1;
    em->r_no[1] = 0x1B;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

/* Without a head: the neck hangs down and swings, more when he moves fast. */
static void Em10BreathMove(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cParts* parts;
    Mtx mat;
    float ang;
    float width;
    float speed;
    float ratio;

    if (!(wk->flag & 0x80)) {
        return;
    }
    if (wk->field_0x3fb != 1) {
        return;
    }
    parts = em->getPartsPtr(0x24);
    if ((wk->flag & 0x01000000) && !(wk->flag & 0x20) && em->hp <= 0) {
        parts->ang.x = parts->ang.x * 0.9f + RAD(100.0f) * 0.1f;
    } else {
        parts->ang.x = parts->ang.x * 0.9f + RAD(-40.0f) * 0.1f;
    }
    if (em->hp > 0) {
        speed = sqrtf(SQ_DIST(&parts->world, &parts->field_0xb0));
        if (speed > 25.0f) {
            speed = 25.0f;
        }
        ratio = speed * 0.02f + 0.5f;
        width = ratio * RAD(30.0f);
        ang = SINF(wk->field_0x374) * width;
        PSMTXRotRad(mat, 'y', ang);
        PSMTXConcat(parts->field_0x10, mat, parts->field_0x10);
        width = ratio * RAD(10.0f);
        wk->field_0x374 += width;
        parts = em->getPartsPtr(0x1B);
        PSMTXConcat(parts->field_0x10, mat, parts->field_0x10);
        if (wk->parasite) {
            parts->sca.x *= 0.9f;
            if (parts->sca.x < 0.1f) {
                parts->sca.x = 0.1f;
            }
            parts->sca.y = parts->sca.x;
            parts->sca.z = parts->sca.x;
        }
    }
}

/* Whether he can be seen on the screen, his feet or his head. */
static bool Em10DispCk(cEm10* em)
{
    Vec scr;
    cParts* parts;
    Vec pos;

    pos = em->pos;
    if (GetScreenPos(pos, &scr)) {
        if (scr.x > 0.0f && scr.x < 512.0f && scr.y > 0.0f && scr.y < 448.0f) {
            return true;
        }
    }
    int no = 4;
    if (pG->field_0x7eea == 2 && em->field_0x11d == 0x18) {
        no = 2;
    }
    parts = em->getPartsPtr(no);
    pos = parts->world;
    if (GetScreenPos(pos, &scr)) {
        if (scr.x > 0.0f && scr.x < 512.0f && scr.y > 0.0f && scr.y < 448.0f) {
            return true;
        }
    }
    return false;
}

/* Whether nothing stands between him and the player, for 5 m at most. */
static bool Em10ShotLineCk(cEm10* em)
{
    Vec from;
    Vec to;
    Vec dir;
    float dis;
    u32 attr = 0x404000;

    from.x = em->pos.x;
    from.y = em->pos.y + 1500.0f;
    from.z = em->pos.z;
    to.x = pPL->pos.x;
    to.y = pPL->pos.y + 1500.0f;
    to.z = pPL->pos.z;
    dis = SQ_DIST(&from, &to);
    if (dis > 5000.0f * 5000.0f) {
        PSVECSubtract(&to, &from, &dir);
        if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
            dir.x = dir.y = dir.z = 0.0f;
        } else {
            PSVECNormalize(&dir, &dir);
        }
        PSVECScale(&dir, &dir, 5000.0f);
        PSVECAdd(&from, &dir, &to);
    }
    if (!EatMgr.hitCheck(from, to, NULL, NULL, 0, attr)) {
        return true;
    }
    return false;
}

/* Whether the way is free for 5 m in front of him, at both shoulders. */
static bool Em10ThrowLineCk(cEm10* em)
{
    Vec from;
    Vec to;
    u32 attr = 0x404000;

    from.x = 300.0f;
    from.y = 2000.0f;
    from.z = 0.0f;
    to.x = 300.0f;
    to.y = 2000.0f;
    to.z = 5000.0f;
    PSMTXMultVec(em->field_0x10, &from, &from);
    PSMTXMultVec(em->field_0x10, &to, &to);
    if (EatMgr.hitCheck(from, to, NULL, NULL, 0, attr)) {
        return false;
    }
    from.x = -300.0f;
    from.y = 2000.0f;
    from.z = 0.0f;
    to.x = -300.0f;
    to.y = 2000.0f;
    to.z = 5000.0f;
    PSMTXMultVec(em->field_0x10, &from, &from);
    PSMTXMultVec(em->field_0x10, &to, &to);
    if (EatMgr.hitCheck(from, to, NULL, NULL, 0, attr)) {
        return false;
    }
    return true;
}

/* The time until the next attack, longer when the game goes easy on the player. */
static void Em10AtkWaitSet(cEm10* em, u32 flag)
{
    EM10_WORK* wk = &em->wk;
    int time = 30;

    if (pG->rank < 4) {
        time = 45;
    }
    if (pG->rank < 2) {
        time = 75;
    }
    wk->field_0x3c0 = time;
    if (flag) {
        Ctrl12Set(wk->ctrl12, CTRL12_ID_6, time);
        Ctrl12Set(wk->ctrl12, CTRL12_ID_8, time);
    }
}

/* Lights or throws the dynamite in his hand. */
static bool Em10BombAct(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (!(wk->flag & 0x100)) {
        return false;
    }
    if (wk->wep && wk->wep_type == 4 && !(wk->flag & 0x80000000)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x0E;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    if (wk->wep && wk->wep_type == 9 && wk->field_0x370 == 0) {
        if (wk->field_0x2c4 < 15000.0f || em->field_0x4ca == 2 || em->field_0x4ca == 6 || em->field_0x4ca == 7) {
            if (wk->flag & 1) {
                if (em->field_0x4ac & 0x10000) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x0F;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return true;
                }
                if (em->pos.y > pPL->pos.y - 500.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x0F;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return true;
                }
            }
        }
    }
    return false;
}

/* What the ones with a chainsaw do next. */
static bool Em10ChainsawAct(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float dis;

    switch (em->field_0x11d) {
    default:
        return false;
    case 0xA:
    case 0xD:
        break;
    }
    if (!(wk->flag & 0x100)) {
        if (!Em10BattleCk(em)) {
            return false;
        }
        em->setFindPL();
        wk->field_0x388 = 0;
    }
    if (wk->field_0x3f3 == 2 && wk->field_0x3f4 == 2) {
        if (Em10BattleCk(em) && !(wk->flag & 0x08000000)) {
            if (Em10ChainsawAtkCk2(em)) {
                return true;
            }
            dis = SQ_DIST_XZ(&em->pos, &wk->field_0x50);
            if (dis > 4000.0f * 4000.0f) {
                if (em->r_no[0] != 1 || em->r_no[1] != 0x11) {
                    Em10CallVoice(em, 0x71, 6);
                    wk->field_0x3e1 = 0;
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x11;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return true;
                }
            }
        }
        return false;
    }
    if (Em10ChainsawAtkCk2(em)) {
        return true;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x59;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

static bool Em10ChainsawWaitCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    switch (em->field_0x11d) {
    default:
        return false;
    case 0xA:
    case 0xD:
        break;
    }
    if (Em10BattleCk(em)) {
        wk->field_0x3ae = 150;
    }
    if (wk->field_0x3ae) {
        wk->field_0x3ae--;
        if (wk->field_0x3ae == 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x5D;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return true;
        }
    }
    return false;
}

/* The player loses his head: it flies away as an object of its own. */
static void Em10PlHeadBreak()
{
    Vec pos;
    Vec speed;
    cParts* parts;
    cObj* obj;
    u32 model;

    if (isEffJpn()) {
        return;
    }
    SndCall(1, 0x3E, &pPL->pos, 0, 0, pPL);
    EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x10, 0x45, 0, 0, pPL, NULL);
    pPL->setHead(0);
    parts = pPL->getPartsPtr(3);
    if (pG->field_0x7eea == 2) {
        pos.x = 0.0f;
        pos.y = 84.0f;
        pos.z = 0.0f;
    } else {
        pos.x = 0.0f;
        pos.y = 68.0f;
        pos.z = 28.0f;
    }
    speed.x = 0.0f;
    speed.y = 50.0f;
    speed.z = -25.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    PSMTXMultVecSR(pPL->field_0x10, &speed, &speed);
    if (pG->field_0x7eea == 2) {
        model = DataAdr(pG->field_0x58, 13);
    } else if (pG->field_0x7eed == 2 && pG->field_0x7eea == 0) {
        model = DataAdr(pG->field_0x58, 137);
    } else {
        model = DataAdr(pG->field_0x58, 7);
    }
    obj = SetObj01(DataAdr(pG->field_0x58, 12), model, &pos, &pPL->ang, &speed, 10.0f, 150.0f, 1000, 0x11);
    if (obj) {
        obj->light_info.flag = 1;
        Obj01SetEst(obj, 0xFFFFFFFF, 0xFFFFFFFF, 4, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
    }
    EstSet(obj, 0xFFFFFFFF, NULL, NULL, 0x10, 0x46, 0, 0, obj, NULL);
}

/* Throws the bomb in his hand as far as the player is away. */
static void Em10BombThrow(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    u32 time;
    Vec speed;
    float dis;

    if (!wk->wep) {
        return;
    }
    if (wk->wep_type != 9) {
        return;
    }
    dis = SQRTF(em->pl_dist);
    if (pG->rank >= 7) {
        dis += 1000.0f;
    }
    if (dis < 4000.0f) {
        dis = 4000.0f;
    }
    time = Rnd() % 10 + 50;
    if (pPL->pos.y < em->pos.y - 1000.0f) {
        if (pPL->pos.y < em->pos.y - 3000.0f) {
            dis *= 1.0f / 65.0f;
            time = Rnd() % 15 + 70;
        } else {
            dis *= 1.0f / 55.0f;
            time = Rnd() % 15 + 60;
        }
    } else {
        dis *= 1.0f / 45.0f;
    }
    speed.x = fRand1_1() * 5.0f + 20.0f;
    speed.y = fRand1_1() * 5.0f + 50.0f;
    speed.z = dis + fRand1_1() * 5.0f;
    PSMTXMultVecSR(em->field_0x10, &speed, &speed);
    wk->wep->setBombThrow(&speed, time);
    wk->wep = NULL;
    wk->field_0x370 = 0;
    wk->wep_type = 0;
    wk->field_0x3ba = 10;
    return;
}

/* A gondola that he can get on. */
static cObjGondola* Em10GetGondola(cEm10* em)
{
    cObjGondola* obj;

    for (obj = (cObjGondola*)ObjMgr.getActiveWork(); obj; obj = (cObjGondola*)ObjMgr.getNext(obj)) {
        if (obj->id != 0x35) {
            continue;
        }
        if (!obj->ckRide()) {
            continue;
        }
        return obj;
    }
    return NULL;
}

/* The chain at the arm of the ones with a chainsaw. */
static void Em10ChainInit(cEm10* em)
{
    static u8 parts_no[] = { 1, 2, 3, 4 };
    static u8 prev[] = { 0xFF, 1, 2, 3 };
    static u8 next[] = { 2, 3, 4, 0xFF };
    EM10_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;

    switch (em->field_0x11d) {
    default:
        return;
    case 0xA:
    case 0xD:
        break;
    }
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    wk->chain2 = SetChain((u32)EmMotion(em, 549), (u32)EmMotion(em, 550), &pos, &ang);
    if (!wk->chain2) {
        return;
    }
    wk->cloth.num = 4;
    wk->cloth.parts_no = parts_no;
    wk->cloth.left = 0;
    wk->cloth.right = 0;
    wk->cloth.left2 = 0;
    wk->cloth.right2 = 0;
    wk->cloth.parent_no = prev;
    wk->cloth.child_no = next;
    wk->cloth.limit_ang = NULL;
    wk->cloth.wind_phase = 0;
    wk->cloth.wind_rate = 0;
    wk->cloth.at = em10ChainAt;
    wk->cloth.gravity_tbl = 0;
    wk->cloth.resist_tbl = 0;
    wk->cloth.at_num = 5;
    wk->cloth.at_em = em;
    wk->cloth.gravity = 25.0f;
    wk->cloth.resist = 0.9f;
    wk->cloth.repeat = 0;
    wk->cloth.wind_ang = 0.0f;
    wk->cloth.spring = 0.1f;
    wk->cloth.move_rate = 0.0f;
    wk->cloth.flag = 0;
    wk->cloth.parts = 0;
    wk->chain2->setChain(&wk->cloth);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    wk->chain2->setParent(em, 0x25, &pos, 1);
}

CLOTH_AT em10ChainAt[] = {
    { 0, 1, 1, 1.0f, 200.0f }, { 0, 1, 2, 0.5f, 200.0f }, { 0, 2, 2, 1.0f, 200.0f },
    { 0, 2, 3, 0.5f, 170.0f }, { 0, 3, 3, 1.0f, 150.0f },
};

/* The chain of the one with the large saw. */
static void Em10ChainInit2(cEm10* em)
{
    static u8 parts_no[] = { 2, 3, 4, 5, 6, 7, 8, 9 };
    static u8 prev[] = { 0xFF, 2, 3, 4, 5, 6, 7, 8 };
    static u8 next[] = { 3, 4, 5, 6, 7, 8, 9, 0xFF };
    static float weight[] = { 0.3f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f };
    EM10_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;

    switch (em->field_0x11d) {
    default:
        return;
    case 2:
        break;
    }
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    wk->chain = SetChain((u32)EmMotion(em, 557), (u32)EmMotion(em, 558), &pos, &ang);
    if (!wk->chain) {
        return;
    }
    wk->cloth.num = 8;
    wk->cloth.parts_no = parts_no;
    wk->cloth.left = 0;
    wk->cloth.right = 0;
    wk->cloth.left2 = 0;
    wk->cloth.right2 = 0;
    wk->cloth.parent_no = prev;
    wk->cloth.child_no = next;
    wk->cloth.limit_ang = weight;
    wk->cloth.wind_phase = 0;
    wk->cloth.wind_rate = 0;
    wk->cloth.at = NULL;
    wk->cloth.gravity_tbl = 0;
    wk->cloth.resist_tbl = 0;
    wk->cloth.at_num = 0;
    wk->cloth.at_em = em;
    wk->cloth.gravity = 25.0f;
    wk->cloth.resist = 0.9f;
    wk->cloth.repeat = 0;
    wk->cloth.wind_ang = 0.0f;
    wk->cloth.spring = 0.1f;
    wk->cloth.move_rate = 0.0f;
    wk->cloth.flag = 0;
    wk->cloth.parts = 0;
    wk->chain->setChain(&wk->cloth);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    wk->chain->setParent(em, 0x23, &pos, 1);
}

/* Moves the two halves of the mask apart and together again: 1 = open, 3 = close, for each side. */
static void Em10ChainMove(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cParts* parts_l;
    cParts* parts_r;
    cParts* parts;
    Vec pos_l;
    Vec pos_r;
    Vec sca_l;
    Vec sca_r;
    Vec dir;
    float dis;
    float speed = 0.0f;
    float sca_speed = 0.0f;
    int se = 0;

    switch (em->field_0x11d) {
    default:
        return;
    case 0xA:
    case 0xD:
        break;
    }
    switch (wk->field_0x3f3) {
    case 0:
        pos_r.x = 160.0f;
        pos_r.y = 0.0f;
        pos_r.z = -120.0f;
        sca_r.x = 0.4f;
        sca_r.y = 1.0f;
        sca_r.z = 0.6f;
        speed = 999.0f;
        sca_speed = 1.0f;
        wk->field_0x3f3 = 4;
        break;
    case 1:
        if (!se) {
            se = 1;
            parts = em->getPartsPtr(0);
            SndCall(6, 0x6C, &parts->world, 0, 0, em);
        }
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x75, 0, 0, em, NULL);
        wk->field_0x3f3++;
    case 2:
        pos_r.x = 359.22f;
        pos_r.y = 0.0f;
        pos_r.z = -106.02f;
        sca_r.x = 1.0f;
        sca_r.y = 1.0f;
        sca_r.z = 1.0f;
        speed = 50.0f;
        sca_speed = 0.1f;
        break;
    case 3:
        if (!se) {
            se = 1;
            parts = em->getPartsPtr(0);
            SndCall(6, 0x6D, &parts->world, 0, 0, em);
        }
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x7B, 0, 0, em, NULL);
        wk->field_0x3f3++;
    case 4:
        pos_r.x = 160.0f;
        pos_r.y = 0.0f;
        pos_r.z = -120.0f;
        sca_r.x = 0.4f;
        sca_r.y = 1.0f;
        sca_r.z = 0.6f;
        speed = 50.0f;
        sca_speed = 0.1f;
        break;
    }
    switch (wk->field_0x3f4) {
    case 0:
        pos_l.x = -160.0f;
        pos_l.y = 0.0f;
        pos_l.z = -120.0f;
        sca_l.x = 0.4f;
        sca_l.y = 1.0f;
        sca_l.z = 0.6f;
        speed = 999.0f;
        sca_speed = 1.0f;
        wk->field_0x3f4 = 4;
        break;
    case 1:
        if (!se) {
            se = 1;
            parts = em->getPartsPtr(0);
            SndCall(6, 0x6C, &parts->world, 0, 0, em);
        }
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x71, 0, 0, em, NULL);
        wk->field_0x3f4++;
    case 2:
        pos_l.x = -359.22f;
        pos_l.y = 0.0f;
        pos_l.z = -106.02f;
        sca_l.x = 1.0f;
        sca_l.y = 1.0f;
        sca_l.z = 1.0f;
        speed = 50.0f;
        sca_speed = 0.1f;
        break;
    case 3:
        if (!se) {
            se = 1;
            parts = em->getPartsPtr(0);
            SndCall(6, 0x6D, &parts->world, 0, 0, em);
        }
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x10, 0x7A, 0, 0, em, NULL);
        wk->field_0x3f4++;
    case 4:
        pos_l.x = -160.0f;
        pos_l.y = 0.0f;
        pos_l.z = -120.0f;
        sca_l.x = 0.4f;
        sca_l.y = 1.0f;
        sca_l.z = 0.6f;
        speed = 50.0f;
        sca_speed = 0.1f;
        break;
    }
    parts_l = em->getPartsPtr(0x22);
    PSVECSubtract(&pos_l, &parts_l->pos, &dir);
    dis = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
    if (dis < speed * speed) {
        parts_l->pos = pos_l;
    } else {
        VECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, speed);
        PSVECAdd(&parts_l->pos, &dir, &parts_l->pos);
    }
    PSVECSubtract(&sca_l, &parts_l->sca, &dir);
    dis = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
    if (dis < sca_speed * sca_speed) {
        parts_l->sca = sca_l;
    } else {
        VECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, sca_speed);
        PSVECAdd(&parts_l->sca, &dir, &parts_l->sca);
    }
    parts_r = em->getPartsPtr(0x23);
    PSVECSubtract(&pos_r, &parts_r->pos, &dir);
    dis = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
    if (dis < speed * speed) {
        parts_r->pos = pos_r;
    } else {
        VECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, speed);
        PSVECAdd(&parts_r->pos, &dir, &parts_r->pos);
    }
    PSVECSubtract(&sca_r, &parts_r->sca, &dir);
    dis = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
    if (dis < sca_speed * sca_speed) {
        parts_r->sca = sca_r;
    } else {
        VECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, sca_speed);
        PSVECAdd(&parts_r->sca, &dir, &parts_r->sca);
    }
}

/* Whether the place no that was hit is one where it hurts him less. */
static bool Em10HeadShotCk(cEm10* em, u32 no)
{
    EM10_WORK* wk = &em->wk;

    if ((em->field_0x4ac & 0x200) && wk->field_0x3fb == 1 && no == 5 && !wk->parasite) {
        return true;
    }
    if ((em->field_0x4ac & 0x200) && wk->field_0x3fb == 2 && no == 5 && !wk->parasite) {
        return true;
    }
    switch (em->field_0x11d) {
    default:
        return false;
    case 10:
        switch (no) {
        default:
            return false;
        case 3:
        case 9:
        case 15:
        case 20:
        case 24:
            return true;
        }
    case 13:
        if (no == 0x25) {
            return false;
        }
        return true;
    case 24:
        switch (no) {
        default:
            return false;
        case 2:
        case 8:
        case 14:
        case 20:
        case 24:
            return true;
        }
    }
    return false;
}

/* Takes the parasite away: type 0 = it bursts, else at once. */
static void Em10ParasiteLost(cEm10* em, u32 type, u32 flag)
{
    EM10_WORK* wk = &em->wk;
    u32 i;
    cParts* parts;

    if (!wk->parasite) {
        return;
    }
    if (type != 2) {
        if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
            return;
        }
    }
    EffectEspDelete(0, wk->field_0x3da, wk->parasite, NULL);
    EffectEspgenDelete(0, wk->field_0x3da, wk->parasite);
    EffectEfmDelete(0, wk->field_0x3da, wk->parasite);
    SndStop(wk->field_0x318, 0);
    SndStop(wk->field_0x31c, 0);
    if (type) {
        wk->parasite->clearLostWait();
        wk->parasite = NULL;
        for (i = 0; i < 5; i++) {
            if (wk->parasite_parts[i]) {
                wk->parasite_parts[i]->clearLostWait();
                wk->parasite_parts[i] = NULL;
            }
        }
        return;
    }
    wk->field_0x318 = Ctrl11SetSe2(wk->ctrl11, em, Rnd() % 20 + 20, 0x89, 6, 8);
    wk->field_0x3c2 = Rnd() % 120 + 120;
    if (wk->field_0x3fb == 1) {
        parts = wk->parasite->getPartsPtr(9);
        EstSet(NULL, 0xFFFFFFFF, &parts->world, NULL, 0x10, 0x80, 0, 0, NULL, NULL);
    } else {
        parts = em->getPartsPtr(3);
        EstSet(NULL, 0xFFFFFFFF, &parts->world, NULL, 0x10, 0x27, 0, 0, NULL, NULL);
    }
    if (!isEffJpn() || flag == 1) {
        Em10ParasiteFree(em);
    } else {
        EM10_WORK* wk = &em->wk;
        wk->parasite->clearLostJpn();
    }
}

static void Em10ParasiteFree(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (!wk->parasite) {
        return;
    }
    wk->parasite->clearLostWait();
    wk->parasite = NULL;
    for (u32 i = 0; i < 5; i++) {
        if (wk->parasite_parts[i]) {
            wk->parasite_parts[i]->clearLostWait();
            wk->parasite_parts[i] = NULL;
        }
    }
}

/* Gives him a weapon when he has none. */
void cEm10::setWeapon(u32 model, u32 tpl, u32 type)
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    if (wk->wep) {
        return;
    }
    Vec pos;
    Vec ang;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    wk->wep = SetWeapon(model, tpl, &pos, &ang, 0);
    if (!wk->wep) {
        return;
    }
    wk->wep_type = type;
    Em10WeaponSeSet(em, wk->wep, wk->wep_type);
    Em10WeaponParent(em);
}

int cEm10::ckWeapon()
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    if (wk->wep) {
        return true;
    }
    return false;
}

int cEm10::ckTakeAway()
{
    cEm10* em = this;
    EM10_WORK* wk = &em->wk;

    if (wk->flag & 0x4000) {
        return true;
    }
    return false;
}

int cEm10::ckR305BomberEnable()
{
    cEm10* em = this;

    if (em->r_no[0] != 1) {
        return false;
    }
    if (em->r_no[1] != 0x6A) {
        return false;
    }
    if (em->r_no[2] != 1) {
        return false;
    }
    return true;
}

/* The splash when he falls through the surface of water. */
static void Em10LandEffSet(cEm10* em)
{
    Vec hit;
    int attr;
    int type;
    u32* info;

    attr = EatMgr.hitCheck(em->old_pos, em->pos, &hit, NULL, 0, 0);
    if (attr) {
        type = EatGetEffectType(attr);
        info = (u32*)EatMgr.getEffInfo((EAT_EFFECT_TYPE)type);
        if (info && (*info & 1)) {
            if (pG->room_no == 0x311) {
                EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 3, 0, 0, NULL, NULL);
                SndCall(6, 0xA, &em->pos, 0, 0, em);
            } else {
                EstSetEm10WaterFall(em);
                SndCall(6, 0x16, &em->pos, 0, 0, em);
            }
        }
    }
}

static float Em10GetDamageRate(cEm10* em)
{
    float rate = 1.0f;

    switch (em->field_0x11d) {
    default:
        rate = 1.0f;
        break;
    case 7:
        rate = 1.1f;
        break;
    case 8:
        rate = 1.5f;
        break;
    case 9:
        rate = 1.3f;
        break;
    case 14:
        rate = 1.6f;
        break;
    case 15:
        rate = 1.6f;
        break;
    case 16:
        rate = 1.6f;
        break;
    case 17:
        rate = 1.6f;
        break;
    case 18:
        rate = 1.6f;
        break;
    case 19:
        rate = 1.6f;
        break;
    case 20:
        rate = 1.6f;
        break;
    case 21:
        rate = 1.6f;
        break;
    case 23:
        rate = 1.6f;
        break;
    case 24:
        rate = 1.6f;
        break;
    case 25:
        rate = 1.6f;
        break;
    case 10:
        rate = 1.0f;
        break;
    case 13:
        rate = 1.0f;
        break;
    case 2:
        rate = 1.0f;
        break;
    case 22:
        rate = 1.0f;
        break;
    }
    return rate;
}

/* The large saw: turns and sounds as long as field_0x3e0 is set anew. */
static void Em10SawMove(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    cParts* parts;

    if (em->field_0x11d != 2) {
        return;
    }
    if (wk->field_0x3e0) {
        if (!wk->field_0x398) {
            wk->field_0x398 = SndCall(6, 0x24, &em->pos, 0, 0, em);
        }
        parts = em->getPartsPtr(0x22);
        parts->ang.x += RAD(20.0f);
    } else if (wk->field_0x398) {
        SndStop(wk->field_0x398, 0);
        SndCall(6, 0x25, &em->pos, 0, 0, em);
        wk->field_0x398 = 0;
    }
    wk->field_0x3e0 = 0;
}

void Em1fClothSet(cEm* em, CLOTH_INFO* cloth)
{
    static u8 parts_no[] = { 0x22, 0x23, 0x24, 0x25, 0x26, 0x27 };
    static u8 prev[] = { 0xFF, 0x22, 0x23, 0x24, 0x25, 0x26 };
    static u8 next[] = { 0x23, 0x24, 0x25, 0x26, 0x27, 0xFF };
    static float weight[] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

    cloth->num = 6;
    cloth->parts_no = parts_no;
    cloth->left = 0;
    cloth->right = 0;
    cloth->left2 = 0;
    cloth->right2 = 0;
    cloth->parent_no = prev;
    cloth->child_no = next;
    cloth->limit_ang = weight;
    cloth->wind_phase = 0;
    cloth->wind_rate = 0;
    cloth->at = em1fClothAt;
    cloth->gravity_tbl = 0;
    cloth->resist_tbl = 0;
    cloth->at_num = 1;
    cloth->at_em = em;
    cloth->gravity = 20.0f;
    cloth->resist = 0.1f;
    cloth->repeat = 0;
    cloth->wind_ang = 0.0f;
    cloth->spring = 0.05f;
    cloth->move_rate = 0.0f;
    cloth->flag = 0x100;
    cloth->parts = 0;
    PenClothSet(em, cloth, 100.0f);
}

CLOTH_AT em1fClothAt[] = {
    { 0, 1, 1, 1.0f, 250.0f, { 0.0f, 0.0f, 100.0f } },
};

void Em1fClothMove(cEm* em, CLOTH_INFO* cloth)
{
    PenClothMove(em, cloth);
    em->be_flag &= ~0xC00000;
    em->be_flag &= ~0x200000;
}

/* Counts his points in the mode "The Mercenaries", once. */
static void Em10MercPointSet(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int type;

    if (wk->point_set) {
        return;
    }
    wk->point_set = 1;
    switch (em->field_0x11d) {
    default:
        type = 0;
        break;
    case 0:
        type = 0;
        break;
    case 1:
        type = 0;
        break;
    case 2:
        type = 8;
        break;
    case 3:
        type = 0;
        break;
    case 4:
        type = 0;
        break;
    case 5:
        type = 4;
        break;
    case 6:
        type = 4;
        break;
    case 7:
        type = 3;
        break;
    case 8:
        type = 4;
        break;
    case 9:
        type = 3;
        break;
    case 10:
        type = 5;
        break;
    case 11:
        type = 1;
        break;
    case 12:
        type = 1;
        break;
    case 13:
        type = 5;
        break;
    case 14:
        type = 6;
        break;
    case 15:
        type = 6;
        break;
    case 16:
        type = 6;
        break;
    case 17:
        type = 6;
        break;
    case 18:
        type = 6;
        break;
    case 19:
        type = 6;
        break;
    case 20:
        type = 6;
        break;
    case 21:
        type = 6;
        break;
    case 22:
        type = 2;
        break;
    case 23:
        type = 6;
        break;
    case 24:
        type = 6;
        break;
    case 25:
        type = 6;
        break;
    }
    if (em->field_0x4ac & 0x10000000) {
        type = 2;
    }
    MercSysSetPoint((MERCE_TYPE)type, 0);
}
