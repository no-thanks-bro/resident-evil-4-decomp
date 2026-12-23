#include "include_asm.h"
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "act_btn.h"
#include "atari.h"
#include "ctrl11.h"
#include "ctrl12.h"
#include "ctrl14.h"
#include "dmg.h"
#include "debug.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "EtcModel.h"
#include "em_atck.h"
#include "em_door.h"
#include "em_set.h"
#include "em_shield.h"
#include "em_switch.h"
#include "em_wep.h"
#include "em_window.h"
#include "esp_array.h"
#include "esp_call.h"
#include "esp_sub.h"
#include "espgen.h"
#include "espgen42.h"
#include "est.h"
#include "foot_shadow.h"
#include "game.h"
#include "geometry.h"
#include "sub.h"
#include "math.h"
#include "item.h"
#include "motion.h"
#include "obj.h"
#include "pad.h"
#include "pl_wep.h"
#include "obj10.h"
#include "obj12.h"
#include "obj13.h"
#include "obj15.h"
#include "obj16.h"
#include "obj1d.h"
#include "obj_wep.h"
#include "pl_sub.h"
#include "player.h"
#include "pl_npc.h"
#include "sce_at.h"
#include "sce_com.h"
#include "ps2snd.h"
#include "ps2mtx.h"
#include "quake.h"
#include "rnd.h"
#include "roomdata.h"
#include "route.h"
#include "obj41.h"
#include "em3f.h"

void Em3f_R0_Init(cEm3f* em);
void Em3f_R0_Move(cEm3f* em);
void Em3f_R1_ck_none(cEm3f* em);
void Em3f_R1_00(cEm3f* em);
void Em3f_R1_01(cEm3f* em);
void Em3f_R1_02(cEm3f* em);
void Em3f_R1_03(cEm3f* em);
void Em3f_R1_04(cEm3f* em);
void Em3f_R1_05(cEm3f* em);
void Em3f_R1_06(cEm3f* em);
void Em3f_R1_07(cEm3f* em);
void Em3f_R1_08(cEm3f* em);
void Em3f_R1_09(cEm3f* em);
void Em3f_R1_0A(cEm3f* em);
void Em3f_R1_ck_0B(cEm3f* em);
void Em3f_R1_0B(cEm3f* em);
void Em3f_R1_0C(cEm3f* em);
void Em3f_R1_0D(cEm3f* em);
void Em3f_R1_0E(cEm3f* em);
void Em3f_R1_0F(cEm3f* em);
void Em3f_R1_11(cEm3f* em);
void Em3f_R1_12(cEm3f* em);
void Em3f_R1_13(cEm3f* em);
void Em3f_R1_10(cEm3f* em);
void Em3f_R1_ck_14(cEm3f* em);
void Em3f_R1_14(cEm3f* em);
void Em3f_R1_15(cEm3f* em);
void Em3f_R1_16(cEm3f* em);
void Em3f_R1_ck_17(cEm3f* em);
void Em3f_R1_17(cEm3f* em);
void Em3f_R1_18(cEm3f* em);
void Em3f_R1_19(cEm3f* em);
void Em3f_R1_1A(cEm3f* em);
void Em3f_R1_1B(cEm3f* em);
void Em3f_R0_Damage(cEm3f* em);
void Em3f_R1_Dm_00(cEm3f* em);
void Em3f_R1_Dm_01(cEm3f* em);
void Em3f_R1_Dm_02(cEm3f* em);
void Em3f_R1_Dm_03(cEm3f* em);
void Em3f_R1_Dm_04(cEm3f* em);
void Em3f_R1_Dm_05(cEm3f* em);
void Em3f_R1_Dm_06(cEm3f* em);
void Em3f_R1_Dm_07(cEm3f* em);
void Em3f_R1_Dm_08(cEm3f* em);
void Em3f_R0_Die(cEm3f* em);
void Em3f_R1_Die_00(cEm3f* em);
void Em3fRouteCk(cEm3f* em);
void Em3fModelSet(cEm3f* em);
void Em3fDamageCk(cEm3f* em);
int Em3fNextAct(cEm3f* em);
int Em3fAttackCk(cEm3f* em);
int Em3fComboCk(cEm3f* em);
int Em3fDieCk(cEm3f* em);
int Em3fAtkGaugeUp(cEm3f* em);
void Em3fAtkGaugeAdd(cEm3f* em, float f0);
void Em3fAtkGaugeClear(cEm3f* em);
void Em3fAtkWaitClear(cEm3f* em);
void Em3fAtkWaitSet(cEm3f* em);
void Em3fAtkWaitMove(cEm3f* em);
int Em3fAtkWaitSub(cEm3f* em, float f0);
int Em3fAtkWaitCk(cEm3f* em);
int Em3fAtkModeCk(cEm3f* em);
int Em3fAimedCk(cEm3f* em);
int Em3fSetMode(cEm3f* em, s16 mode, u8 flag);
int Em3fPlHitCk(cEm3f* em);
int Em3fUpAtkCk(cEm3f* em);
int Em3fDownAtkCk(cEm3f* em);
int Em3fLowerCk(cEm3f* em);
int Em3fJumpUpCk(cEm3f* em);
int Em3fWallCk(cEm3f* em);
int Em3fJumpDownCk(cEm3f* em);
int Em3fBehindCk(cEm3f* em);
void Em3fSetTurnPos(cEm3f* em, Vec pos);
void Em3fSetTurnAng(cEm3f* em, float f0);
void Em3fSetTurnTime(cEm3f* em, float f0);
int Em3fTurnMove(cEm3f* em);
void Em3fNeckMove(cEm3f* em);
void Em3fWaistMove(cEm3f* em);
void Em3fWaistReset(cEm3f* em);
void Em3fAimAngSet(cEm3f* em);
void Em3fAimMotionSet(cEm3f* em, void* mot, void* mot_u, void* mot_d, void* seq, void* seq_u, void* seq_d, int flag, int hokan);
int Em3fRushHitCk(cEm3f* em);
int Em3fGunShoot(cEm3f* em);
int Em3fJumpHitCk(cEm3f* em);
void Em3fBlendMove(cEm3f* em);
void Em3fHeadDamageAdd(cEm3f* em, float f0);
void Em3fHeadDamageClear(cEm3f* em);
int Em3fHeadDamageCk(cEm3f* em, float f0);
void Em3fDamageAdd(cEm3f* em, float f0);
void Em3fDamageClear(cEm3f* em);
int Em3fDamageFullCk(cEm3f* em);
void Em3fDamageMove(cEm3f* em);
int Em3fDispCk(cEm3f* em);
int Em3fPlAboveCk(cEm3f* em);
int Em3fPlBelowCk(cEm3f* em);
int Em3fHeightCk(cEm3f* em, u8 type);
void Em3fPlPosSet(cEm3f* em);
void Em3fSpeedMove(cEm3f* em);
void Em3fSpeedMove2(cEm3f* em);
void Em3fSpeedUp(cEm3f* em, float f0, float f1);
void Em3fSpeedDown(cEm3f* em, float f0, float f1);
void Em3fSpeedClear(cEm3f* em);
void Em3fSpeedPos(cEm3f* em);
void Em3fRangeNear(cEm3f* em);
void Em3fRangeMiddle(cEm3f* em);
void Em3fRangeRnd(cEm3f* em);
void Em3fSeClear(cEm3f* em);
int Em3fSeSet(cEm3f* em, u8 no, u8 flag, u8 kind, float frame);
void Em3fSeMove(cEm3f* em);
void Em3fBloodSet(cEm3f* em);
void Em3fAtkTimeSet(cEm3f* em, u8 type, u8 flag, float start, float end);
float Em3fAtkStartGet(cEm3f* em, float start, float end);
float Em3fAtkStartGet2(cEm3f* em, float start);
int Em3fButtonCk(cEm3f* em);
void Em3fAvoidSet(cEm3f* em);
void Em3fPlPosFix(cEm3f* em);
void Em3fPlEmPosSet(cPlayer* pl);
void Em3fActAvoid_00(cEm* em);
void Em3fPlAvoid_00(cPlayer* pl);
void Em3fActAvoid_01(cEm* em);
void Em3fPlAvoid_01(cPlayer* pl);
void Em3fActAvoid_02(cEm* em);
void Em3fPlAvoid_02(cPlayer* pl);
void Em3fActAvoid_03(cEm* em);
void Em3fPlAvoid_03(cPlayer* pl);
void Em3fActCounter(cEm* em);
void Em3fPlCounter(cPlayer* pl);
void Em3fPlDamage_00(cPlayer* pl);
void Em3fPlDamage_01(cPlayer* pl);
void Em3fPlDamage_02(cPlayer* pl);
void Em3fPlDamage_03(cPlayer* pl);
void Em3fPlDamage_04(cPlayer* pl);
void Em3fPlDamage_05(cPlayer* pl);
void Em3fPlWepSet(cPlayer* pl);
void Em3fPlWepDelete(cPlayer* pl);
void Em3fWepLight();

typedef void (*Em3fFunc)(cEm3f*);

/* Two parts of the ground of room 0x51D, below the walk. */
#define EM3F_AREA_A(p) ((p).x >= 1200.0f && (p).x <= 4300.0f && (p).z >= -12800.0f && (p).z <= -11100.0f)
#define EM3F_AREA_B(p) ((p).x >= 0.0f && (p).x <= 1100.0f && (p).z >= -11100.0f && (p).z <= -4500.0f)

static Em3fFunc Em3f_R0_tbl[] = {
    Em3f_R0_Init, Em3f_R0_Move, Em3f_R0_Damage, Em3f_R0_Die,
};

static Em3fFunc Em3f_R1_Die_tbl[] = {
    Em3f_R1_Die_00,
};

/* The parts of the shadow model for those of the model. */
static u16 Em3f_parts_tbl[] = {
    0, 1, 2, 3, 4, 11, 12, 13, 14, 15, 16, 5,
    6, 7, 8, 9, 10, 17, 22, 23, 24, 25, 18, 19,
    20, 21, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35,
    36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
    48, 49, 50, 51, 52, 53,
};

static ATK_INFO Em3f_gun_atk[] = {
    { 0.0f, 0x300F, 8, 0, 800 },
    { 0.0f, 0x650F, 8, 0, 800 },
};

static ATK_INFO Em3f_rush_atk = { 0.0f, 0x800F, 8, 0, 1000 };

static ATK_INFO Em3f_jump_atk = { 0.0f, 0x600F, 8, 0, 800 };

/* The weapon the player holds while it has him. */
static cObjWep* Em3f_pl_wep = NULL;

/* For each state a check and the state itself. */
static Em3fFunc Em3f_R1_tbl[][2] = {
    { Em3f_R1_ck_none, Em3f_R1_00 },
    { Em3f_R1_ck_none, Em3f_R1_01 },
    { Em3f_R1_ck_none, Em3f_R1_02 },
    { Em3f_R1_ck_none, Em3f_R1_03 },
    { Em3f_R1_ck_none, Em3f_R1_04 },
    { Em3f_R1_ck_none, Em3f_R1_05 },
    { Em3f_R1_ck_none, Em3f_R1_06 },
    { Em3f_R1_ck_none, Em3f_R1_07 },
    { Em3f_R1_ck_none, Em3f_R1_08 },
    { Em3f_R1_ck_none, Em3f_R1_09 },
    { Em3f_R1_ck_none, Em3f_R1_0A },
    { Em3f_R1_ck_0B, Em3f_R1_0B },
    { Em3f_R1_ck_none, Em3f_R1_0C },
    { Em3f_R1_ck_none, Em3f_R1_0D },
    { Em3f_R1_ck_none, Em3f_R1_0E },
    { Em3f_R1_ck_none, Em3f_R1_0F },
    { Em3f_R1_ck_none, Em3f_R1_10 },
    { Em3f_R1_ck_none, Em3f_R1_11 },
    { Em3f_R1_ck_none, Em3f_R1_12 },
    { Em3f_R1_ck_none, Em3f_R1_13 },
    { Em3f_R1_ck_14, Em3f_R1_14 },
    { Em3f_R1_ck_none, Em3f_R1_15 },
    { Em3f_R1_ck_none, Em3f_R1_16 },
    { Em3f_R1_ck_17, Em3f_R1_17 },
    { Em3f_R1_ck_none, Em3f_R1_18 },
    { Em3f_R1_ck_none, Em3f_R1_19 },
    { Em3f_R1_ck_none, Em3f_R1_1A },
    { Em3f_R1_ck_none, Em3f_R1_1B },
};

static Em3fFunc Em3f_R1_Dm_tbl[] = {
    Em3f_R1_Dm_00, Em3f_R1_Dm_01, Em3f_R1_Dm_02, Em3f_R1_Dm_03, Em3f_R1_Dm_04,
    Em3f_R1_Dm_05, Em3f_R1_Dm_06, Em3f_R1_Dm_07, Em3f_R1_Dm_08,
};

/* r_no[0] and r_no[1] for each mode. */
static u8 Em3f_mode_tbl[][2] = {
    { 1, 0 }, { 1, 1 }, { 1, 2 }, { 1, 3 }, { 1, 4 }, { 1, 5 }, { 1, 6 }, { 1, 7 },
    { 1, 8 }, { 1, 9 }, { 1, 10 }, { 1, 11 }, { 1, 12 }, { 1, 13 }, { 1, 14 }, { 1, 15 },
    { 1, 16 }, { 1, 17 }, { 1, 18 }, { 1, 19 }, { 1, 20 }, { 1, 21 }, { 1, 22 }, { 1, 23 },
    { 1, 24 }, { 1, 25 }, { 1, 26 }, { 1, 27 }, { 2, 0 }, { 2, 1 }, { 2, 2 }, { 2, 3 },
    { 2, 4 }, { 2, 5 }, { 2, 6 }, { 2, 7 }, { 2, 8 }, { 3, 0 },
};

/* The sounds of the motions of the player: how many, then frame, bank and number of each. */
static u16 Em3f_pl_se_avoid_00[] = {
    2,
    0, 1, 72,
    14, 1, 73,
};

static u16 Em3f_pl_se_avoid_01[] = {
    2,
    1, 1, 67,
    2, 1, 68,
};

static u16 Em3f_pl_se_avoid_02[] = {
    4,
    8, 1, 67,
    9, 1, 68,
    24, 5, 13,
    26, 5, 14,
};

static u16 Em3f_pl_se_avoid_03[] = {
    3,
    8, 1, 67,
    9, 1, 68,
    27, 5, 73,
};

static u16 Em3f_pl_se_counter[] = {
    5,
    0, 1, 77,
    15, 1, 16,
    58, 5, 13,
    60, 5, 14,
    71, 5, 2,
};

static u16 Em3f_pl_se_damage_00[] = {
    5,
    9, 5, 5,
    70, 1, 67,
    71, 1, 68,
    83, 5, 13,
    85, 5, 14,
};

static u16 Em3f_pl_se_damage_01[] = {
    3,
    8, 1, 9,
    9, 5, 5,
    56, 1, 8,
};

static u16 Em3f_pl_se_damage_02[] = {
    1,
    62, 1, 12,
};

static u16 Em3f_pl_se_damage_03[] = {
    3,
    30, 1, 16,
    58, 5, 13,
    60, 5, 14,
};

static u16 Em3f_pl_se_damage_04[] = {
    1,
    61, 1, 13,
};

static u16 Em3f_pl_se_damage_05[] = {
    1,
    1, 1, 9,
};

INCLUDE_ASM(_prolog);

INCLUDE_ASM(_epilog);

INCLUDE_ASM(_unresolved);

INCLUDE_ASM(Em3fInit__FP3cEm);

INCLUDE_ASM(move__5cEm3f);

INCLUDE_ASM(Em3f_R0_Init__FP5cEm3f);

INCLUDE_ASM(Em3f_R0_Move__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_ck_none__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_00__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_01__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_02__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_03__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_04__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_05__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_06__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_07__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_08__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_09__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_0A__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_ck_0B__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_0B__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_0C__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_0D__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_0E__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_0F__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_11__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_12__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_13__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_10__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_ck_14__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_14__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_15__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_16__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_ck_17__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_17__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_18__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_19__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_1A__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_1B__FP5cEm3f);

INCLUDE_ASM(Em3f_R0_Damage__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_Dm_00__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_Dm_01__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_Dm_02__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_Dm_03__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_Dm_04__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_Dm_05__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_Dm_06__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_Dm_07__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_Dm_08__FP5cEm3f);

INCLUDE_ASM(Em3f_R0_Die__FP5cEm3f);

INCLUDE_ASM(Em3f_R1_Die_00__FP5cEm3f);

INCLUDE_ASM(Em3fRouteCk__FP5cEm3f);

INCLUDE_ASM(Em3fModelSet__FP5cEm3f);

INCLUDE_ASM(Em3fDamageCk__FP5cEm3f);

INCLUDE_ASM(Em3fNextAct__FP5cEm3f);

INCLUDE_ASM(Em3fAttackCk__FP5cEm3f);

/* After an attack: another one behind it, the more likely the less life it has. */
int Em3fComboCk(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    float rnd;
    int ret;

    if (wk->combo >= 2) {
        return 0;
    }
    ret = 0;
    rnd = fRand0_1();
    if (wk->combo == 0) {
        rnd *= 1.2f;
    }
    if (rnd < wk->hp_rate) {
        return 0;
    }
    if (wk->flag & 1) {
        if (wk->dist_kind >= 4) {
            ret = Em3fSetMode(em, 6, 4);
        } else if (wk->dist_kind >= 2) {
            ret = Em3fSetMode(em, 0x10, 4);
        } else {
            ret = Em3fSetMode(em, 0x14, 4);
        }
    }
    return ret;
}

int Em3fDieCk(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    if (wk->flag & 0x10000) {
        return 0;
    }
    if (em->hp <= 0) {
        Em3fSetMode(em, 0x25, 0);
        return 1;
    }
    return 0;
}

/* The gauge goes up, faster at a higher rank, near the player and with little life. 1 = it is full. */
int Em3fAtkGaugeUp(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    float rate;
    float add;
    float hp_add;
    float aim_add;
    float gauge;

    switch (pG->rank) {
    case 0:
    case 1:
        rate = 0.3f;
        break;
    case 2:
    case 3:
        rate = 0.6f;
        break;
    case 4:
    case 5:
    case 6:
        rate = 1.0f;
        break;
    case 7:
    case 8:
    case 9:
        rate = 1.3f;
        break;
    case 10:
    default:
        rate = 1.6f;
        break;
    }
    switch (wk->dist_kind) {
    case 0:
        add = 5.0f;
        break;
    case 1:
        add = 3.0f;
        break;
    case 2:
        add = 2.0f;
        break;
    case 3:
        add = 1.0f;
        break;
    default:
        add = 0.5f;
        break;
    }
    hp_add = (1.0f - wk->hp_rate) * 3.0f;
    aim_add = 0.0f;
    if (Em3fAimedCk(em) == 1) {
        aim_add = 2.0f;
    }
    gauge = (add + hp_add + aim_add) * rate;
    if (wk->mode == 1) {
        switch (wk->range) {
        case 0:
            if (wk->pl_len <= 2100.0f) {
                gauge += 2.5f;
            }
            break;
        case 1:
            if (wk->pl_len <= 4000.0f) {
                gauge += 2.0f;
            }
            break;
        case 2:
            if (wk->pl_len <= 7000.0f) {
                gauge += 1.5f;
            }
            break;
        }
    }
    Em3fAtkGaugeAdd(em, gauge);
    if (wk->atk_gauge >= 100.0f) {
        return 1;
    }
    return 0;
}

void Em3fAtkGaugeAdd(cEm3f* em, float add)
{
    EM3F_WORK* wk = &em->wk;

    wk->atk_gauge += add;
}

void Em3fAtkGaugeClear(cEm3f* em)
{
    em->wk.atk_gauge = 0.0f;
}

void Em3fAtkWaitClear(cEm3f* em)
{
    em->wk.atk_wait = 0.0f;
}

/* The time until the next attack: 30 to 60 frames, by the rank. */
void Em3fAtkWaitSet(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    float rank;

    rank = pG->rank;
    if (rank < 0.0f) {
        rank = 0.0f;
    }
    if (rank > 10.0f) {
        rank = 10.0f;
    }
    rank = 10.0f - rank;
    wk->atk_wait = rank * 3.0f + 30.0f;
}

void Em3fAtkWaitMove(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    float sub;

    sub = 1.0f;
    if (wk->route_kind >= 5) {
        sub = 3.0f;
    } else if (wk->dist_kind >= 4) {
        sub = 2.5f;
    } else if (wk->dist_kind >= 3) {
        sub = 2.0f;
    } else if (wk->dist_kind >= 2) {
        sub = 1.5f;
    }
    sub += 1.0f - wk->hp_rate;
    if (Em3fAimedCk(em) == 1) {
        sub += 1.0f;
    }
    Em3fAtkWaitSub(em, sub);
}

int Em3fAtkWaitSub(cEm3f* em, float sub)
{
    EM3F_WORK* wk = &em->wk;

    wk->atk_wait -= sub;
    if (wk->atk_wait <= 0.0f) {
        wk->atk_wait = 0.0f;
        return 1;
    }
    return 0;
}

int Em3fAtkWaitCk(cEm3f* em)
{
    if (em->wk.atk_wait <= 0.0f) {
        return 1;
    }
    return 0;
}

/* 1 = an attack that hits do not stop. */
int Em3fAtkModeCk(cEm3f* em)
{
    switch (em->wk.mode) {
    case 6:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x14:
    case 0x17:
        return 1;
    }
    return 0;
}

/* 1 = the player aims at it. */
int Em3fAimedCk(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    cEm* target;

    if (pPL->r_no[0] != 0) {
        return 0;
    }
    if (pPL->r_no[1] != 6) {
        return 0;
    }
    if (pG->field_0x7ee2 == 0x10) {
        return 0;
    }
    if (ItemMgr.bulletNumCurrent() == 0) {
        return 0;
    }
    if (wk->pl_ang_abs >= RAD(90.0f)) {
        return 0;
    }
    target = pPL->field_0x958->field_0x34->field_0x430;
    if (target) {
        if (target == em) {
            return 1;
        }
    }
    return 0;
}

/* What it does next. flag: 1 = also when it is the same, 2 = without an end of the light on the head, 4 = one attack behind the other. */
int Em3fSetMode(cEm3f* em, s16 mode, u8 flag)
{
    EM3F_WORK* wk = &em->wk;
    u8* tbl;

    if (mode >= 0x26) {
        return 0;
    }
    if (!(flag & 1)) {
        if (wk->mode == mode) {
            wk->combo = 0;
            return 0;
        }
    }
    if (flag & 4) {
        wk->combo++;
    } else {
        wk->combo = 0;
    }
    wk->mode_old2 = wk->mode_old;
    wk->mode_old = wk->mode;
    wk->mode = mode;
    tbl = Em3f_mode_tbl[mode];
    em->r_no[0] = tbl[0];
    em->r_no[1] = tbl[1];
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    wk->flag &= ~0x10000000;
    wk->flag &= ~0x40000000;
    wk->flag &= ~0x80000000;
    wk->yarare[9].field_0x2c &= ~0x1;
    em->target_kind = 5;
    em->target.x = 0.0f;
    em->target.y = 0.0f;
    em->target.z = 0.0f;
    wk->obj_damage = 0;
    wk->blend_step = 0;
    wk->pl_hit = 0;
    if (!(flag & 2)) {
        wk->flag &= ~0x20000000;
        Em3fHeadDamageClear(em);
    } else {
        wk->light_time = 5;
    }
    if (wk->se_handle) {
        SndStop(wk->se_handle, 0);
        wk->se_handle = 0;
    }
    return 1;
}

/* 1 = the player was hit and it has a reason to laugh: the more life, the more often. */
int Em3fPlHitCk(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    if (wk->pl_hit == 0) {
        return 0;
    }
    if (wk->hp_rate < fRand0_1()) {
        return 0;
    }
    return 1;
}

/* 1 = from below it reaches the player on the walk above it. */
int Em3fUpAtkCk(cEm3f* em)
{
    if (pG->room_no != 0x51D) {
        return 0;
    }
    if (Em3fPlAboveCk(em) == 0) {
        return 0;
    }
    if (EM3F_AREA_A(em->pos)) {
        if (EM3F_AREA_A(pPL->pos)) {
            return 1;
        }
        if (EM3F_AREA_B(pPL->pos)) {
            return 1;
        }
    }
    if (EM3F_AREA_B(em->pos)) {
        if (EM3F_AREA_B(pPL->pos)) {
            return 1;
        }
        if (EM3F_AREA_A(pPL->pos)) {
            return 1;
        }
    }
    return 0;
}

/* 1 = from the walk it reaches the player below. */
int Em3fDownAtkCk(cEm3f* em)
{
    if (pG->room_no != 0x51D) {
        return 0;
    }
    if (Em3fPlBelowCk(em) == 0) {
        return 0;
    }
    if (EM3F_AREA_A(em->pos)) {
        if (EM3F_AREA_A(pPL->pos)) {
            return 1;
        }
        if (EM3F_AREA_B(pPL->pos)) {
            return 1;
        }
    }
    if (EM3F_AREA_B(em->pos)) {
        if (EM3F_AREA_B(pPL->pos)) {
            return 1;
        }
        if (EM3F_AREA_A(pPL->pos)) {
            return 1;
        }
    }
    return 0;
}

int Em3fLowerCk(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    if (pG->room_no != 0x51D) {
        return 0;
    }
    if (em->pos.y >= -300.0f) {
        return 0;
    }
    if (wk->flag & 1) {
        return 0;
    }
    switch (wk->range) {
    case 0:
        if (wk->route_kind < 3) {
            return 1;
        }
        break;
    case 1:
        if (wk->route_kind < 4) {
            return 1;
        }
        break;
    case 2:
        if (wk->route_kind < 5) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Up to the walk: it stands at the edge and the player is above. */
int Em3fJumpUpCk(cEm3f* em)
{
    int area;
    int ret;

    if (pG->room_no != 0x51D) {
        return 0;
    }
    area = 0;
    if (Em3fPlAboveCk(em) == 1) {
        if (em->pos.x >= 1100.0f && em->pos.x <= 11400.0f && em->pos.z >= -10100.0f && em->pos.z <= -10050.0f) {
            area = 1;
        }
        if (em->pos.x >= 2100.0f && em->pos.x <= 2150.0f && em->pos.z >= -11100.0f && em->pos.z <= -4300.0f) {
            area = 2;
        }
    }
    if (area == 0) {
        return 0;
    }
    if (!(Rnd() & 8)) {
        return 0;
    }
    ret = Em3fSetMode(em, 0xA, 0);
    if (ret == 1) {
        Mtx mat;
        Vec ang;
        Vec pos;

        if (area == 1) {
            ang.x = 0.0f;
            ang.y = PI;
            ang.z = 0.0f;
        } else {
            ang.x = 0.0f;
            ang.y = RAD(-90.0f);
            ang.z = 0.0f;
        }
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 10000.0f;
        PSMTXIdentity(mat);
        RotMatrix(mat, ang);
        PSMTXMultVec(mat, &pos, &pos);
        PSVECAdd(&em->pos, &pos, &pos);
        Em3fSetTurnPos(em, pos);
        Em3fSetTurnAng(em, RAD(12.0f));
        Em3fSetTurnTime(em, 20.0f);
    }
    return ret;
}

int Em3fWallCk(cEm3f* em)
{
    Vec pos;
    Vec pos2;
    Vec hit;

    if (pG->room_no != 0x51D) {
        return 0;
    }
    pos.x = 0.0f;
    pos.y = 500.0f;
    pos.z = 0.0f;
    pos2.x = 0.0f;
    pos2.y = 500.0f;
    pos2.z = 850.0f;
    PSMTXMultVec(em->field_0x10, &pos, &pos);
    PSMTXMultVec(em->field_0x10, &pos2, &pos2);
    if (SatMgr.hitCheck(pos, pos2, NULL, &hit, 0, 0) & 0x100000) {
        return 1;
    }
    return 0;
}

/* Down from the walk, behind the player. */
int Em3fJumpDownCk(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    int area;
    int ret;

    if (pG->room_no != 0x51D) {
        return 0;
    }
    ret = 0;
    area = 0;
    if (Em3fPlBelowCk(em) == 1) {
        if (EM3F_AREA_A(em->pos)) {
            area = 1;
        }
        if (EM3F_AREA_B(em->pos)) {
            area = 2;
        }
    }
    if (area == 0) {
        return ret;
    }
    wk->jump_time += 1.0f;
    if (wk->jump_time < fRand0_1() * 180.0f) {
        return 0;
    }
    ret = Em3fSetMode(em, 9, 0);
    if (ret == 1) {
        Mtx mat;
        Vec ang;
        Vec pos;

        wk->jump_time = 0.0f;
        if (area == 1) {
            ang.x = 0.0f;
            ang.y = 0.0f;
            ang.z = 0.0f;
        } else {
            ang.x = 0.0f;
            ang.y = RAD(90.0f);
            ang.z = 0.0f;
        }
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 10000.0f;
        PSMTXIdentity(mat);
        RotMatrix(mat, ang);
        PSMTXMultVec(mat, &pos, &pos);
        PSVECAdd(&em->pos, &pos, &pos);
        Em3fSetTurnPos(em, pos);
        Em3fSetTurnAng(em, RAD(18.0f));
        Em3fSetTurnTime(em, 10.0f);
    }
    return ret;
}

/* The player or the way is behind it: it turns round. */
int Em3fBehindCk(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    int ret;

    ret = 0;
    if (wk->flag & 1) {
        if (wk->pl_ang_abs >= RAD(120.0f)) {
            if (wk->mode_old != 7 && wk->mode_old != 0x12) {
                if (wk->mode_old2 != 1) {
                    if (wk->pl_len <= 3500.0f) {
                        ret = Em3fSetMode(em, 0x12, 0);
                    } else {
                        ret = Em3fSetMode(em, 7, 0);
                    }
                }
            }
        }
    } else {
        if (wk->route_ang_abs >= RAD(120.0f)) {
            if (wk->mode_old != 7 && wk->mode_old != 0x12) {
                if (wk->mode_old2 != 1) {
                    ret = Em3fSetMode(em, 7, 0);
                }
            }
        }
    }
    return ret;
}

void Em3fSetTurnPos(cEm3f* em, Vec pos)
{
    em->wk.turn_pos = pos;
}

void Em3fSetTurnAng(cEm3f* em, float ang)
{
    em->wk.turn_ang = ang;
}

void Em3fSetTurnTime(cEm3f* em, float time)
{
    em->wk.turn_time = time;
}

int Em3fTurnMove(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    if (wk->turn_time > 0.0f) {
        wk->turn_time -= 1.0f;
        em->ang.y += Muku(&em->pos, &wk->turn_pos, em->ang.y, wk->turn_ang);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        return 1;
    }
    return 0;
}

void Em3fNeckMove(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    cParts* parts;

    if (wk->flag & 0x100) {
        wk->neck_ang_y = wk->neck_ang_y * 0.9f + Muku(&em->pos, &pPL->pos, em->ang.y, RAD(60.0f)) * 0.1f;
    } else {
        wk->neck_ang_y *= 0.9f;
    }
    parts = em->getPartsPtr(3);
    parts->field_0x114 |= 0x40000000;
    parts->field_0x1b0.x = wk->neck_ang_x;
    parts->field_0x1b0.y = wk->neck_ang_y;
    parts->field_0x1b0.z = 0.0f;
}

void Em3fWaistMove(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    cParts* parts;

    if (wk->flag & 0x200) {
        wk->waist_ang = wk->waist_ang * 0.9f + Muku(&em->pos, &pPL->pos, em->ang.y, RAD(80.0f)) * 0.1f;
    } else if (!(wk->flag & 0x400)) {
        wk->waist_ang *= 0.9f;
    }
    parts = em->getPartsPtr(1);
    parts->field_0x114 |= 0x40000000;
    parts->field_0x1b0.x = 0.0f;
    parts->field_0x1b0.y = wk->waist_ang;
    parts->field_0x1b0.z = 0.0f;
}

void Em3fWaistReset(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    cParts* parts;

    parts = em->getPartsPtr(1);
    wk->waist_ang = 0.0f;
    parts->field_0x1b0.x = 0.0f;
    parts->field_0x1b0.y = 0.0f;
    parts->field_0x1b0.z = 0.0f;
}

/* How far up or down it has to aim. */
void Em3fAimAngSet(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    Vec pl_pos;
    Vec pos;
    Vec dir;
    cParts* parts;
    float max;
    float pitch;
    float ang;

    switch (wk->mode) {
    case 0x11:
        parts = em->getPartsPtr(0xA);
        pl_pos = pPL->pos;
        pl_pos.y += 600.0f;
        pos = parts->world;
        max = RAD(60.0f);
        break;
    case 0xB:
        pl_pos = pPL->pos;
        pos = em->pos;
        max = RAD(50.0f);
        break;
    case 0xC:
    default:
        pl_pos = pPL->pos;
        pos = em->pos;
        max = RAD(60.0f);
        break;
    }
    PSVECSubtract(&pl_pos, &pos, &dir);
    pitch = -Vu0Atan2f(dir.y, SQRTF(dir.x * dir.x + dir.z * dir.z));
    ang = 256.0f / max * pitch;
    if (ang > 255.0f) {
        ang = 255.0f;
    }
    if (ang < -255.0f) {
        ang = -255.0f;
    }
    wk->aim_ang = ang;
}

/* The motion, and the one for up or down that is mixed into it. */
void Em3fAimMotionSet(cEm3f* em, void* mot, void* mot_u, void* mot_d, void* seq, void* seq_u, void* seq_d, int flag, int hokan)
{
    EM3F_WORK* wk = &em->wk;
    MOTION_INFO* motion2;
    float rate;
    void* mot2;
    void* seq2;

    rate = ABSF(wk->aim_ang);
    wk->aim_hokan = hokan;
    wk->aim_frame = 0;
    MotionSetCore(em, &em->motion, mot, seq, wk->aim_hokan, flag, wk->aim_frame);
    if (wk->aim_ang < 0.0f) {
        mot2 = mot_u;
        seq2 = seq_u;
    } else {
        mot2 = mot_d;
        seq2 = seq_d;
    }
    motion2 = &wk->motion2;
    MotionSetCore(em, motion2, mot2, seq2, wk->aim_hokan, flag, wk->aim_frame);
    em->field_0x310 = motion2;
    motion2->blend_ratio = rate / 256.0f;
    if (wk->aim_hokan) {
        wk->aim_hokan--;
    }
    wk->aim_frame++;
    if (wk->aim_frame >= em->motion.field_0xdc) {
        wk->aim_frame = 0;
    }
}

INCLUDE_ASM(Em3fRushHitCk__FP5cEm3f);

INCLUDE_ASM(Em3fGunShoot__FP5cEm3f);

INCLUDE_ASM(Em3fJumpHitCk__FP5cEm3f);

/* The motion of a hit is mixed in quickly and taken out again. */
void Em3fBlendMove(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    if (em->field_0x310 != &wk->motion2) {
        return;
    }
    switch (wk->blend_step) {
    case 1:
        em->field_0x310->blend_ratio += 0.5f;
        if (em->field_0x310->blend_ratio >= 1.0f) {
            wk->blend_step = 2;
            em->field_0x310->blend_ratio = 1.0f;
        }
        break;
    case 2:
        em->field_0x310->blend_ratio += -0.1f;
        if (em->field_0x310->blend_ratio <= 0.0f) {
            wk->blend_step = 0;
            em->field_0x310->blend_ratio = 0.0f;
        }
        break;
    default:
        wk->blend_step = 0;
        em->field_0x310->blend_ratio = 0.0f;
        em->field_0x310 = NULL;
        break;
    }
}

void Em3fHeadDamageAdd(cEm3f* em, float damage)
{
    EM3F_WORK* wk = &em->wk;

    wk->head_damage += damage;
}

void Em3fHeadDamageClear(cEm3f* em)
{
    em->wk.head_damage = 0.0f;
}

/* While its head can be hit: 1 = it has taken enough there. */
int Em3fHeadDamageCk(cEm3f* em, float damage)
{
    EM3F_WORK* wk = &em->wk;
    YARARE_INFO* yarare;
    float max;
    int hit;

    yarare = em->dmg_info.yarare;
    if (!(wk->flag & 0x20000000)) {
        return 0;
    }
    if (yarare == NULL) {
        return 0;
    }
    hit = 0;
    max = 75.0f;
    switch (wk->mode) {
    case 6:
        max = 100.0f;
        hit = 1;
        break;
    case 0x14:
        if (wk->mode_old == 6) {
            max = 100.0f;
            hit = 1;
            break;
        }
    default:
        if (yarare->field_0x2e == 5) {
            hit = 1;
        }
        break;
    }
    if (hit) {
        Em3fHeadDamageAdd(em, damage);
        if (wk->head_damage >= max) {
            return 1;
        }
    }
    return 0;
}

void Em3fDamageAdd(cEm3f* em, float damage)
{
    EM3F_WORK* wk = &em->wk;

    wk->damage += damage;
}

void Em3fDamageClear(cEm3f* em)
{
    em->wk.damage = 0.0f;
}

int Em3fDamageFullCk(cEm3f* em)
{
    float max = 125.0f;

    if (em->wk.damage >= max) {
        return 1;
    }
    return 0;
}

void Em3fDamageMove(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if (wk->flag & 0x1000) {
        return;
    }
    wk->damage -= 0.2f;
    if (wk->damage <= 0.0f) {
        wk->damage = 0.0f;
    }
}

/* 1 = some part of it is on the screen. */
int Em3fDispCk(cEm3f* em)
{
    Vec screen;
    Vec pos;

    pos = em->pos;
    if (GetScreenPos(pos, &screen)) {
        if (screen.x > 0.0f && screen.x < 512.0f && screen.y > 0.0f && screen.y < 448.0f) {
            return 1;
        }
    }
    pos = em->getPartsPtr(4)->world;
    if (GetScreenPos(pos, &screen)) {
        if (screen.x > 0.0f && screen.x < 512.0f && screen.y > 0.0f && screen.y < 448.0f) {
            return 1;
        }
    }
    pos = em->getPartsPtr(8)->world;
    if (GetScreenPos(pos, &screen)) {
        if (screen.x > 0.0f && screen.x < 512.0f && screen.y > 0.0f && screen.y < 448.0f) {
            return 1;
        }
    }
    pos = em->getPartsPtr(0xE)->world;
    if (GetScreenPos(pos, &screen)) {
        if (screen.x > 0.0f && screen.x < 512.0f && screen.y > 0.0f && screen.y < 448.0f) {
            return 1;
        }
    }
    return 0;
}

int Em3fPlAboveCk(cEm3f* em)
{
    if (em->pos.y <= -300.0f && pPL->pos.y >= 2000.0f) {
        return 1;
    }
    return 0;
}

int Em3fPlBelowCk(cEm3f* em)
{
    if (em->pos.y >= 2000.0f && pPL->pos.y <= -300.0f) {
        return 1;
    }
    return 0;
}

/* 1 = the player is about as high as it is; type: how exactly. */
int Em3fHeightCk(cEm3f* em, u8 type)
{
    EM3F_WORK* wk = &em->wk;
    float height;
    float max;

    height = ABSF(wk->pl_height);
    if (em->pos.y <= -300.0f && pPL->pos.y <= -300.0f && height <= 100.0f) {
        return 1;
    }
    if (em->pos.y >= 2000.0f && pPL->pos.y >= 2000.0f && height <= 100.0f) {
        return 1;
    }
    if (type != 0) {
        max = 0.0f;
        switch (type) {
        case 1:
            max = 300.0f;
            break;
        case 2:
            max = 650.0f;
            break;
        case 3:
            max = 1000.0f;
            break;
        case 4:
            max = 1500.0f;
            break;
        }
        if (height <= max) {
            return 1;
        }
    }
    return 0;
}

/* To the place of the player, when he is on the ground at the walk. */
void Em3fPlPosSet(cEm3f* em)
{
    if (EM3F_AREA_A(pPL->pos)) {
        em->pos.x = pPL->pos.x;
        em->pos.z = pPL->pos.z;
    }
    if (EM3F_AREA_B(pPL->pos)) {
        em->pos.x = pPL->pos.x;
        em->pos.z = pPL->pos.z;
    }
}

void Em3fSpeedMove(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    if ((wk->flag & 1) && wk->pl_ang_abs <= RAD(60.0f)) {
        Em3fSpeedUp(em, 200.0f, 400.0f);
    } else {
        Em3fSpeedDown(em, 50.0f, 0.0f);
    }
}

void Em3fSpeedMove2(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    if (((wk->flag & 1) && wk->pl_ang_abs <= RAD(45.0f)) || wk->avoid == 1) {
        Em3fSpeedUp(em, 250.0f, 500.0f);
    } else {
        Em3fSpeedDown(em, 100.0f, 0.0f);
    }
}

void Em3fSpeedUp(cEm3f* em, float add, float max)
{
    EM3F_WORK* wk = &em->wk;

    wk->speed += add;
    if (wk->speed > max) {
        wk->speed = max;
    }
}

void Em3fSpeedDown(cEm3f* em, float sub, float min)
{
    EM3F_WORK* wk = &em->wk;

    wk->speed -= sub;
    if (wk->speed < min) {
        wk->speed = min;
    }
}

void Em3fSpeedClear(cEm3f* em)
{
    em->wk.speed = 0.0f;
}

/* Forward by its speed. */
void Em3fSpeedPos(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    Mtx mat;
    Vec pos;

    if (wk->speed <= 0.0f) {
        return;
    }
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = wk->speed;
    PSMTXIdentity(mat);
    RotMatrix(mat, em->ang);
    PSMTXMultVec(mat, &pos, &pos);
    PSVECAdd(&em->pos, &pos, &em->pos);
}

void Em3fRangeNear(cEm3f* em)
{
    em->wk.range = 0;
}

void Em3fRangeMiddle(cEm3f* em)
{
    em->wk.range = 1;
}

/* How near it goes to the player next; with little life it stays closer to him or far away. */
void Em3fRangeRnd(cEm3f* em)
{
    u8 tbl0[16] = { 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0 };
    u8 tbl1[16] = { 2, 1, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 1, 2 };
    u8 tbl2[16] = { 2, 1, 0, 1, 2, 0, 1, 1, 1, 1, 0, 2, 1, 0, 1, 2 };
    u8 tbl3[16] = { 2, 1, 1, 1, 2, 1, 2, 1, 1, 2, 1, 2, 1, 1, 1, 2 };
    EM3F_WORK* wk = &em->wk;
    u32 rnd;
    u8 range;

    rnd = Rnd() & 0xF;
    if (wk->hp_rate < 0.25f) {
        range = tbl0[rnd];
    } else if (wk->hp_rate < 0.5f) {
        range = tbl1[rnd];
    } else if (wk->hp_rate < 0.75f) {
        range = tbl2[rnd];
    } else {
        range = tbl3[rnd];
    }
    switch (range) {
    case 0:
        wk->range = 0;
        break;
    case 1:
        wk->range = 1;
        break;
    case 2:
        wk->range = 2;
        break;
    }
}

void Em3fSeClear(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    int i;

    for (i = 0; i < 8; i++) {
        wk->se_motion[i] = NULL;
        wk->se_frame[i] = 0.0f;
        wk->se_no[i] = 0;
        wk->se_done[i] = 0;
        wk->se_flag[i] = 0;
        wk->se_kind[i] = 0;
    }
    wk->se_num = 0;
}

/* One more sound for the motion it has now. */
int Em3fSeSet(cEm3f* em, u8 no, u8 flag, u8 kind, float frame)
{
    EM3F_WORK* wk = &em->wk;
    u8 i;

    if (wk->se_num >= 8) {
        return 0;
    }
    i = wk->se_num;
    em->wk.se_motion[i] = em->motion.data;
    em->wk.se_no[i] = no;
    em->wk.se_frame[i] = frame;
    em->wk.se_done[i] = 0;
    em->wk.se_flag[i] = flag;
    em->wk.se_kind[i] = kind;
    wk->se_num++;
    return 1;
}

INCLUDE_ASM(Em3fSeMove__FP5cEm3f);

/* Blood, every second time. */
void Em3fBloodSet(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    wk->blood_count++;
    if (wk->blood_count & 1) {
        EstSet(em, -1, NULL, NULL, wk->est_id, 0xA, 0, 0, em, NULL);
    }
}

/* Which of the two motions of an attack it takes, and from when to when the player can get out of its way. */
void Em3fAtkTimeSet(cEm3f* em, u8 type, u8 flag, float start, float end)
{
    EM3F_WORK* wk = &em->wk;
    float rnd;

    switch (type) {
    case 0:
    case 3:
        wk->side = 0;
        break;
    case 1:
        wk->side = Rnd() & 1;
        break;
    case 2:
        wk->side ^= 1;
        break;
    case 4:
        rnd = fRand0_1();
        if (wk->hp_rate < 0.3f) {
            if (rnd >= 0.5f) {
                wk->side = 1;
            } else {
                wk->side = 0;
            }
        } else if (wk->hp_rate < 0.7f) {
            if (rnd >= 0.75f) {
                wk->side = 1;
            } else {
                wk->side = 0;
            }
        } else {
            wk->side = 0;
        }
        break;
    case 5:
        if (wk->hp_rate < 0.3f) {
            if (fRand0_1() >= 0.75f) {
                wk->side = 1;
            } else {
                wk->side = 0;
            }
        } else {
            wk->side = 0;
        }
        break;
    }
    if (flag & 1) {
        start = Em3fAtkStartGet(em, start, end);
    }
    wk->avoid = 0;
    wk->atk_start = start;
    wk->atk_end = end;
}

/* The higher the rank and the less life it has, the later the player can react; 12 frames are left to him. */
float Em3fAtkStartGet(cEm3f* em, float start, float end)
{
    EM3F_WORK* wk = &em->wk;
    float add;

    add = ((1.0f - wk->hp_rate) * 10.0f + pG->rank) * 0.5f;
    if (end - (start + add) < 12.0f) {
        start = end - 12.0f;
    } else {
        start += add;
    }
    return start;
}

float Em3fAtkStartGet2(cEm3f* em, float start)
{
    EM3F_WORK* wk = &em->wk;
    float sub;

    sub = ((1.0f - wk->hp_rate) * 10.0f + pG->rank) * 0.5f;
    if (start - sub < 12.0f) {
        start = 12.0f;
    } else {
        start -= sub;
    }
    return start;
}

/* 1 = the player can get out of the way of the attack now. */
int Em3fButtonCk(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    if (wk->avoid != 0) {
        return 0;
    }
    if (wk->time < wk->atk_start) {
        return 0;
    }
    if (wk->time > wk->atk_end) {
        return 0;
    }
    if (pPL->dmg_info.isDamage()) {
        return 0;
    }
    if (pG->pl_life <= 0) {
        return 0;
    }
    if (em->hp <= 0) {
        return 0;
    }
    switch (wk->mode) {
    default:
        return 0;
    case 0xB:
        if (wk->pl_ang_abs >= RAD(90.0f)) {
            return 0;
        }
        if (wk->pl_len >= 6700.0f) {
            return 0;
        }
        if (wk->aim_ang <= -200.0f) {
            return 0;
        }
        if (wk->aim_ang >= 200.0f) {
            return 0;
        }
        break;
    case 0x17:
        if (wk->pl_ang_abs >= RAD(90.0f)) {
            return 0;
        }
        if (Em3fHeightCk(em, 2) == 0) {
            return 0;
        }
        if (wk->pl_len >= 4000.0f) {
            return 0;
        }
        return 1;
    case 0x14:
        if (wk->pl_ang_abs >= RAD(90.0f)) {
            return 0;
        }
        if (Em3fHeightCk(em, 4) == 0) {
            return 0;
        }
        if (wk->pl_len >= 2700.0f) {
            return 0;
        }
        return 1;
    case 0xD:
        break;
    case 0xE:
        if (Em3fUpAtkCk(em) == 0) {
            return 0;
        }
        break;
    case 0xF:
        if (Em3fDownAtkCk(em) == 0) {
            return 0;
        }
        break;
    case 0x10:
        if (wk->flag & 1) {
            if (wk->dist_kind >= 5) {
                return 0;
            }
        } else {
            return 0;
        }
        break;
    case 0x22:
        if (!(wk->flag & 0x40000000)) {
            return 0;
        }
        if (!(wk->flag & 1)) {
            return 0;
        }
        if (Em3fHeightCk(em, 0) == 0) {
            return 0;
        }
        if (wk->pl_len >= 3500.0f) {
            return 0;
        }
        if (wk->pl_ang_abs >= RAD(65.0f)) {
            return 0;
        }
        return 1;
    }
    return 1;
}

/* He gets out of the way. */
void Em3fAvoidSet(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    wk->avoid = 1;
    if (wk->mode == 0x10) {
        wk->field_0xb8 = 10.0f;
    }
}

void Em3fPlPosFix(cEm3f* em)
{
    pPL->setPos(em->pos);
    pPL->setAng(em->ang);
}

void Em3fPlEmPosSet(cPlayer* pl)
{
    pl->setPos(pl->field_0x490->pos);
    pl->setAng(pl->field_0x490->ang);
}

INCLUDE_ASM(Em3fActAvoid_00__FP3cEm);

INCLUDE_ASM(Em3fPlAvoid_00__FP7cPlayer);

INCLUDE_ASM(Em3fActAvoid_01__FP3cEm);

INCLUDE_ASM(Em3fPlAvoid_01__FP7cPlayer);

INCLUDE_ASM(Em3fActAvoid_02__FP3cEm);

INCLUDE_ASM(Em3fPlAvoid_02__FP7cPlayer);

INCLUDE_ASM(Em3fActAvoid_03__FP3cEm);

INCLUDE_ASM(Em3fPlAvoid_03__FP7cPlayer);

INCLUDE_ASM(Em3fActCounter__FP3cEm);

INCLUDE_ASM(Em3fPlCounter__FP7cPlayer);

INCLUDE_ASM(Em3fPlDamage_00__FP7cPlayer);

INCLUDE_ASM(Em3fPlDamage_01__FP7cPlayer);

INCLUDE_ASM(Em3fPlDamage_02__FP7cPlayer);

INCLUDE_ASM(Em3fPlDamage_03__FP7cPlayer);

INCLUDE_ASM(Em3fPlDamage_04__FP7cPlayer);

INCLUDE_ASM(Em3fPlDamage_05__FP7cPlayer);

INCLUDE_ASM(Em3fPlWepSet__FP7cPlayer);

INCLUDE_ASM(Em3fPlWepDelete__FP7cPlayer);

INCLUDE_ASM(Em3fWepLight__Fv);

/* inline functions */
INCLUDE_ASM(create__t8cManager1Z6cLightUi);

INCLUDE_ASM(create__t8cManager1Z6cLight);

INCLUDE_ASM(create__t8cManager1Z6cLightUiUi);

INCLUDE_ASM(create__t8cManager1Z4cObjUi);

INCLUDE_ASM(beginEvent__5cUnitUi);

INCLUDE_ASM(endEvent__5cUnitUi);

INCLUDE_ASM(_$_5cEm3f);

INCLUDE_ASM(__tf5cEm3f);

INCLUDE_ASM(__tf5cUnit);

INCLUDE_ASM(_$_5cUnit);

INCLUDE_ASM(__dl__5cUnitPvUi);
