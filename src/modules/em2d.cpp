#include "include_asm.h"
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em2d.h"
#include "em10.h"
#include "act_btn.h"
#include "atari.h"
#include "ctrl11.h"
#include "ctrl12.h"
#include "dmg.h"
#include "debug.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_set.h"
#include "em_door.h"
#include "esp_array.h"
#include "esp_sub.h"
#include "espgen.h"
#include "est.h"
#include "game.h"
#include "geometry.h"
#include "item.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "obj.h"
#include "obj01.h"
#include "obj08.h"
#include "pad.h"
#include "pen_cloth.h"
#include "pl_wep.h"
#include "pl_sub.h"
#include "player.h"
#include "pl_npc.h"
#include "ps2snd.h"
#include "ps2mtx.h"
#include "quake.h"
#include "rnd.h"
#include "roomdata.h"
#include "route.h"
#include "sce_com.h"
#include "sub.h"

/* The functions of this file in their order; Em2d_R1_1B = the state r_no[1] 0x1B. */
void Em2dDamageCk(cEm2d* em);
void Em2dSetInit(cEm2d* em);
void Em2d_R0_Init(cEm2d* em);
void Em2d_R0_Move(cEm2d* em);
void Em2d_R1_ck_none(cEm2d* em);
void Em2d_R1_00(cEm2d* em);
void Em2d_R1_01(cEm2d* em);
void Em2d_R1_02(cEm2d* em);
void Em2d_R1_03(cEm2d* em);
void Em2d_R1_04(cEm2d* em);
void Em2d_R1_05(cEm2d* em);
void Em2d_R1_06(cEm2d* em);
void Em2d_R1_07(cEm2d* em);
void Em2d_R1_08(cEm2d* em);
void Em2dPlDie_00(cPlayer* pl);
void Em2d_R1_09(cEm2d* em);
void Em2d_R1_ck_0A(cEm2d* em);
void Em2d_R1_0A(cEm2d* em);
void Em2d_R1_0B(cEm2d* em);
void Em2dPlCatch_00(cPlayer* pl);
void Em2d_R1_0C(cEm2d* em);
void Em2dPlCatch_01(cPlayer* pl);
void Em2d_R1_0D(cEm2d* em);
void Em2dKickBtnSet(cEm2d* em);
void Em2dActKick(cEm* em);
void Em2dPlKick(cPlayer* pl);
void Em2d_R1_0E(cEm2d* em);
void Em2d_R1_0F(cEm2d* em);
void Em2d_R1_10(cEm2d* em);
void Em2d_R1_11(cEm2d* em);
void Em2d_R1_12(cEm2d* em);
void Em2d_R1_13(cEm2d* em);
void Em2d_R1_14(cEm2d* em);
void Em2d_R1_15(cEm2d* em);
void Em2d_R1_29(cEm2d* em);
void Em2d_R1_16(cEm2d* em);
void Em2d_R1_17(cEm2d* em);
void Em2d_R1_18(cEm2d* em);
void Em2d_R1_19(cEm2d* em);
void Em2d_R1_1A(cEm2d* em);
void Em2d_R1_1B(cEm2d* em);
void Em2d_R1_1C(cEm2d* em);
void Em2d_R1_1D(cEm2d* em);
void Em2d_R1_1E(cEm2d* em);
void Em2d_R1_1F(cEm2d* em);
void Em2d_R1_20(cEm2d* em);
void Em2d_R1_21(cEm2d* em);
void Em2d_R1_22(cEm2d* em);
void Em2d_R1_23(cEm2d* em);
void Em2d_R1_ck_24(cEm2d* em);
void Em2d_R1_24(cEm2d* em);
void Em2d_R1_25(cEm2d* em);
void Em2d_R1_26(cEm2d* em);
void Em2dPlCatch_02(cPlayer* pl);
void Em2d_R1_27(cEm2d* em);
void Em2d_R1_28(cEm2d* em);
void Em2d_R0_Damage(cEm2d* em);
void Em2d_R1_Dm_00(cEm2d* em);
void Em2d_R1_Dm_01(cEm2d* em);
void Em2d_R1_Dm_02(cEm2d* em);
void Em2d_R1_Dm_03(cEm2d* em);
void Em2d_R1_Dm_04(cEm2d* em);
void Em2d_R1_Dm_05(cEm2d* em);
void Em2d_R1_Dm_06(cEm2d* em);
void Em2d_R0_Die(cEm2d* em);
void Em2d_R1_Die_00(cEm2d* em);
void Em2d_R1_Die_01(cEm2d* em);
void Em2d_R1_Die_02(cEm2d* em);
void Em2d_R1_Die_03(cEm2d* em);
void Em2d_R1_Die_04(cEm2d* em);
void Em2d_R1_Die_05(cEm2d* em);
void Em2dRouteCk(cEm2d* em);
int Em2dGetDmVal(cEm2d* em);
int Em2dAtkHitCk(cEm2d* em, u32 type, u32 flag);
void Em2dScaleMove(cEm2d* em);
bool Em2dAimedCk(cEm2d* em);
void Em2dCeilingMove(cEm2d* em);
bool Em2dWallMove(cEm2d* em, float rate);
void Em2dFloorMove(cEm2d* em);
void Em2dWaitMove(cEm2d* em);
bool Em2dCatchCk(cEm2d* em);
bool Em2dFlyCatchCk(cEm2d* em);
bool Em2dLandHitCk(cEm2d* em);
bool Em2dCatchCamera(cEm2d* em, u32 type, float rate);
void Em2dDieCamera(cPlayer* pl);
bool Em2dFlyNearCk(cEm2d* em);
void Em2dDmgSet(cEm2d* em, float rad);
bool Em2dDmgHitCk(cEm2d* em);
void Em2dPlHeadBreak();
void Em2dPlVoiceStop(cPlayer* pl);
void Em2dAcidSet(cEm2d* em, u32 type);
float Em2dGetAngle(cEm2d* em, Vec* pos);
bool Em2dJumpLineCk(cEm2d* em);
bool Em2dThrowLineCk(cEm2d* em);
bool Em2dPlDieCk();
void Em2dDoorCk(cEm2d* em);
void Em2dFootMove(cEm2d* em);
void Em2dFootEffSet(cEm2d* em, u32 parts);
void Em2dHandEffSet(cEm2d* em, u32 parts);
void Em2dBodyEffSet(cEm2d* em, u32 parts);
bool Em2dFallCk(cEm2d* em);
bool Em2dSideCk(cEm2d* em);
bool Em2dBackJumpCk(cEm2d* em);
bool Em2dRndCk(cEm2d* em);
bool Em2dFlyCk(cEm2d* em);
void Em2dEffMove(cEm2d* em);
bool Em2dScreenCk(cEm2d* em);
bool Em2dWallCkL(cEm2d* em);
bool Em2dWallCkR(cEm2d* em);
void Em2dFlyMove(cEm2d* em);
bool Em2dAttackCk(cEm2d* em);
bool Em2dAttackNumCk(cEm2d* em);
bool Em2dAreaCk(cEm2d* em);
void Em2dWingSeMove(cEm2d* em);
bool Em2dFieldCk(cEm2d* em);

typedef void (*Em2dFunc)(cEm2d* em);

/* By r_no[0]. */
static Em2dFunc Em2d_R0_tbl[] = { Em2d_R0_Init, Em2d_R0_Move, Em2d_R0_Damage, Em2d_R0_Die };

/* By r_no[1]: two functions for every state, a check and an action. */
static Em2dFunc Em2d_R1_tbl[] = {
    /* 00 */ Em2d_R1_ck_none, Em2d_R1_00,
    /* 01 */ Em2d_R1_ck_none, Em2d_R1_01,
    /* 02 */ Em2d_R1_ck_none, Em2d_R1_02,
    /* 03 */ Em2d_R1_ck_none, Em2d_R1_03,
    /* 04 */ Em2d_R1_ck_none, Em2d_R1_04,
    /* 05 */ Em2d_R1_ck_none, Em2d_R1_05,
    /* 06 */ Em2d_R1_ck_none, Em2d_R1_06,
    /* 07 */ Em2d_R1_ck_none, Em2d_R1_07,
    /* 08 */ Em2d_R1_ck_none, Em2d_R1_08,
    /* 09 */ Em2d_R1_ck_none, Em2d_R1_09,
    /* 0A */ Em2d_R1_ck_0A, Em2d_R1_0A,
    /* 0B */ Em2d_R1_ck_none, Em2d_R1_0B,
    /* 0C */ Em2d_R1_ck_none, Em2d_R1_0C,
    /* 0D */ Em2d_R1_ck_none, Em2d_R1_0D,
    /* 0E */ Em2d_R1_ck_none, Em2d_R1_0E,
    /* 0F */ Em2d_R1_ck_none, Em2d_R1_0F,
    /* 10 */ Em2d_R1_ck_none, Em2d_R1_10,
    /* 11 */ Em2d_R1_ck_none, Em2d_R1_11,
    /* 12 */ Em2d_R1_ck_none, Em2d_R1_12,
    /* 13 */ Em2d_R1_ck_none, Em2d_R1_13,
    /* 14 */ Em2d_R1_ck_none, Em2d_R1_14,
    /* 15 */ Em2d_R1_ck_none, Em2d_R1_15,
    /* 16 */ Em2d_R1_ck_none, Em2d_R1_16,
    /* 17 */ Em2d_R1_ck_none, Em2d_R1_17,
    /* 18 */ Em2d_R1_ck_none, Em2d_R1_18,
    /* 19 */ Em2d_R1_ck_none, Em2d_R1_19,
    /* 1A */ Em2d_R1_ck_none, Em2d_R1_1A,
    /* 1B */ Em2d_R1_ck_none, Em2d_R1_1B,
    /* 1C */ Em2d_R1_ck_none, Em2d_R1_1C,
    /* 1D */ Em2d_R1_ck_none, Em2d_R1_1D,
    /* 1E */ Em2d_R1_ck_none, Em2d_R1_1E,
    /* 1F */ Em2d_R1_ck_none, Em2d_R1_1F,
    /* 20 */ Em2d_R1_ck_none, Em2d_R1_20,
    /* 21 */ Em2d_R1_ck_none, Em2d_R1_21,
    /* 22 */ Em2d_R1_ck_none, Em2d_R1_22,
    /* 23 */ Em2d_R1_ck_none, Em2d_R1_23,
    /* 24 */ Em2d_R1_ck_24, Em2d_R1_24,
    /* 25 */ Em2d_R1_ck_none, Em2d_R1_25,
    /* 26 */ Em2d_R1_ck_none, Em2d_R1_26,
    /* 27 */ Em2d_R1_ck_none, Em2d_R1_27,
    /* 28 */ Em2d_R1_ck_none, Em2d_R1_28,
    /* 29 */ Em2d_R1_ck_none, Em2d_R1_29,
};

/* The same after a hit. */
static Em2dFunc Em2d_R1_Dm_tbl[] = {
    Em2d_R1_Dm_00, Em2d_R1_Dm_01, Em2d_R1_Dm_02, Em2d_R1_Dm_03, Em2d_R1_Dm_04, Em2d_R1_Dm_05, Em2d_R1_Dm_06,
};

/* The same for its death. */
static Em2dFunc Em2d_R1_Die_tbl[] = {
    Em2d_R1_Die_00, Em2d_R1_Die_01, Em2d_R1_Die_02, Em2d_R1_Die_03, Em2d_R1_Die_04, Em2d_R1_Die_05,
};

INCLUDE_ASM(_prolog);

INCLUDE_ASM(_epilog);

INCLUDE_ASM(_unresolved);

INCLUDE_ASM(Em2dInit__FP3cEm);

INCLUDE_ASM(Em2dDamageCk__FP5cEm2d);

INCLUDE_ASM(move__5cEm2d);

INCLUDE_ASM(Em2dSetInit__FP5cEm2d);

INCLUDE_ASM(Em2d_R0_Init__FP5cEm2d);

INCLUDE_ASM(Em2d_R0_Move__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_ck_none__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_00__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_01__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_02__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_03__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_04__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_05__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_06__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_07__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_08__FP5cEm2d);

INCLUDE_ASM(Em2dPlDie_00__FP7cPlayer);

INCLUDE_ASM(Em2d_R1_09__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_ck_0A__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_0A__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_0B__FP5cEm2d);

INCLUDE_ASM(Em2dPlCatch_00__FP7cPlayer);

INCLUDE_ASM(Em2d_R1_0C__FP5cEm2d);

INCLUDE_ASM(Em2dPlCatch_01__FP7cPlayer);

INCLUDE_ASM(Em2d_R1_0D__FP5cEm2d);

INCLUDE_ASM(Em2dKickBtnSet__FP5cEm2d);

INCLUDE_ASM(Em2dActKick__FP3cEm);

INCLUDE_ASM(Em2dPlKick__FP7cPlayer);

INCLUDE_ASM(Em2d_R1_0E__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_0F__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_10__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_11__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_12__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_13__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_14__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_15__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_29__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_16__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_17__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_18__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_19__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_1A__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_1B__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_1C__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_1D__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_1E__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_1F__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_20__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_21__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_22__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_23__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_ck_24__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_24__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_25__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_26__FP5cEm2d);

INCLUDE_ASM(Em2dPlCatch_02__FP7cPlayer);

INCLUDE_ASM(Em2d_R1_27__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_28__FP5cEm2d);

INCLUDE_ASM(Em2d_R0_Damage__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Dm_00__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Dm_01__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Dm_02__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Dm_03__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Dm_04__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Dm_05__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Dm_06__FP5cEm2d);

INCLUDE_ASM(Em2d_R0_Die__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Die_00__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Die_01__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Die_02__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Die_03__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Die_04__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Die_05__FP5cEm2d);

INCLUDE_ASM(Em2dRouteCk__FP5cEm2d);

INCLUDE_ASM(Em2dGetDmVal__FP5cEm2d);

INCLUDE_ASM(Em2dAtkHitCk__FP5cEm2dUiUi);

INCLUDE_ASM(Em2dScaleMove__FP5cEm2d);

INCLUDE_ASM(Em2dAimedCk__FP5cEm2d);

INCLUDE_ASM(Em2dCeilingMove__FP5cEm2d);

INCLUDE_ASM(Em2dWallMove__FP5cEm2df);

INCLUDE_ASM(Em2dFloorMove__FP5cEm2d);

INCLUDE_ASM(Em2dWaitMove__FP5cEm2d);

INCLUDE_ASM(Em2dCatchCk__FP5cEm2d);

INCLUDE_ASM(Em2dFlyCatchCk__FP5cEm2d);

INCLUDE_ASM(Em2dLandHitCk__FP5cEm2d);

INCLUDE_ASM(Em2dCatchCamera__FP5cEm2dUif);

INCLUDE_ASM(Em2dDieCamera__FP7cPlayer);

INCLUDE_ASM(Em2dFlyNearCk__FP5cEm2d);

INCLUDE_ASM(Em2dDmgSet__FP5cEm2df);

INCLUDE_ASM(Em2dDmgHitCk__FP5cEm2d);

INCLUDE_ASM(Em2dPlHeadBreak__Fv);

INCLUDE_ASM(Em2dPlVoiceStop__FP7cPlayer);

INCLUDE_ASM(Em2dAcidSet__FP5cEm2dUi);

INCLUDE_ASM(Em2dGetAngle__FP5cEm2dP6tagVec);

INCLUDE_ASM(Em2dJumpLineCk__FP5cEm2d);

INCLUDE_ASM(Em2dThrowLineCk__FP5cEm2d);

INCLUDE_ASM(Em2dPlDieCk__Fv);

INCLUDE_ASM(Em2dDoorCk__FP5cEm2d);

INCLUDE_ASM(Em2dFootMove__FP5cEm2d);

INCLUDE_ASM(Em2dFootEffSet__FP5cEm2dUi);

INCLUDE_ASM(Em2dHandEffSet__FP5cEm2dUi);

INCLUDE_ASM(Em2dBodyEffSet__FP5cEm2dUi);

INCLUDE_ASM(Em2dFallCk__FP5cEm2d);

INCLUDE_ASM(Em2dSideCk__FP5cEm2d);

INCLUDE_ASM(Em2dBackJumpCk__FP5cEm2d);

INCLUDE_ASM(Em2dRndCk__FP5cEm2d);

INCLUDE_ASM(Em2dFlyCk__FP5cEm2d);

INCLUDE_ASM(ckFindPL__5cEm2d);

INCLUDE_ASM(Em2dEffMove__FP5cEm2d);

INCLUDE_ASM(Em2dScreenCk__FP5cEm2d);

INCLUDE_ASM(Em2dWallCkL__FP5cEm2d);

INCLUDE_ASM(Em2dWallCkR__FP5cEm2d);

INCLUDE_ASM(Em2dFlyMove__FP5cEm2d);

INCLUDE_ASM(Em2dAttackCk__FP5cEm2d);

INCLUDE_ASM(Em2dAttackNumCk__FP5cEm2d);

INCLUDE_ASM(ckReset__5cEm2d);

INCLUDE_ASM(setReset__5cEm2dP6tagVecT1);

INCLUDE_ASM(Em2dGetCeiling__FP3cEm);

INCLUDE_ASM(Em2dAreaCk__FP5cEm2d);

INCLUDE_ASM(Em2dWingSeMove__FP5cEm2d);

INCLUDE_ASM(Em2dFieldCk__FP5cEm2d);

/* inline functions */
INCLUDE_ASM(beginEvent__5cUnitUi);

INCLUDE_ASM(endEvent__5cUnitUi);

INCLUDE_ASM(_$_5cEm2d);

INCLUDE_ASM(__tf5cEm2d);

INCLUDE_ASM(__tf5cUnit);

INCLUDE_ASM(_$_5cUnit);

INCLUDE_ASM(__dl__5cUnitPvUi);
