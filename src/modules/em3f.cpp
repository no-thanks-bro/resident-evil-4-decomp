/* The boss of room 51d in Ada's story, with a long arm and a parasite. It may be Saddler, who is in the texts, but
   nothing ties him to the number. */
#include "new.h"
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
#include "light.h"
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
#include "sce_sys.h"
#include "ps2snd.h"
#include "ps2mtx.h"
#include "ps2sofdec.h"
#include "quake.h"
#include "rnd.h"
#include "roomdata.h"
#include "route.h"
#include "sscrn.h"
#include "obj41.h"
#include "em3f.h"

static void Em3f_R0_Init(cEm3f* em);
static void Em3f_R0_Move(cEm3f* em);
static void Em3f_R1_ck_none(cEm3f* em);
static void Em3f_R1_00(cEm3f* em);
static void Em3f_R1_01(cEm3f* em);
static void Em3f_R1_02(cEm3f* em);
static void Em3f_R1_03(cEm3f* em);
static void Em3f_R1_04(cEm3f* em);
static void Em3f_R1_05(cEm3f* em);
static void Em3f_R1_06(cEm3f* em);
static void Em3f_R1_07(cEm3f* em);
static void Em3f_R1_08(cEm3f* em);
static void Em3f_R1_09(cEm3f* em);
static void Em3f_R1_0A(cEm3f* em);
static void Em3f_R1_ck_0B(cEm3f* em);
static void Em3f_R1_0B(cEm3f* em);
static void Em3f_R1_0C(cEm3f* em);
static void Em3f_R1_0D(cEm3f* em);
static void Em3f_R1_0E(cEm3f* em);
static void Em3f_R1_0F(cEm3f* em);
static void Em3f_R1_11(cEm3f* em);
static void Em3f_R1_12(cEm3f* em);
static void Em3f_R1_13(cEm3f* em);
static void Em3f_R1_10(cEm3f* em);
static void Em3f_R1_ck_14(cEm3f* em);
static void Em3f_R1_14(cEm3f* em);
static void Em3f_R1_15(cEm3f* em);
static void Em3f_R1_16(cEm3f* em);
static void Em3f_R1_ck_17(cEm3f* em);
static void Em3f_R1_17(cEm3f* em);
static void Em3f_R1_18(cEm3f* em);
static void Em3f_R1_19(cEm3f* em);
static void Em3f_R1_1A(cEm3f* em);
static void Em3f_R1_1B(cEm3f* em);
static void Em3f_R0_Damage(cEm3f* em);
static void Em3f_R1_Dm_00(cEm3f* em);
static void Em3f_R1_Dm_01(cEm3f* em);
static void Em3f_R1_Dm_02(cEm3f* em);
static void Em3f_R1_Dm_03(cEm3f* em);
static void Em3f_R1_Dm_04(cEm3f* em);
static void Em3f_R1_Dm_05(cEm3f* em);
static void Em3f_R1_Dm_06(cEm3f* em);
static void Em3f_R1_Dm_07(cEm3f* em);
static void Em3f_R1_Dm_08(cEm3f* em);
static void Em3f_R0_Die(cEm3f* em);
static void Em3f_R1_Die_00(cEm3f* em);
static void Em3fRouteCk(cEm3f* em);
static void Em3fModelSet(cEm3f* em);
static void Em3fDamageCk(cEm3f* em);
static int Em3fNextAct(cEm3f* em);
static int Em3fAttackCk(cEm3f* em);
static int Em3fComboCk(cEm3f* em);
static int Em3fDieCk(cEm3f* em);
static int Em3fAtkGaugeUp(cEm3f* em);
static void Em3fAtkGaugeAdd(cEm3f* em, float f0);
static void Em3fAtkGaugeClear(cEm3f* em);
static void Em3fAtkWaitClear(cEm3f* em);
static void Em3fAtkWaitSet(cEm3f* em);
static void Em3fAtkWaitMove(cEm3f* em);
static int Em3fAtkWaitSub(cEm3f* em, float f0);
static int Em3fAtkWaitCk(cEm3f* em);
static int Em3fAtkModeCk(cEm3f* em);
static int Em3fAimedCk(cEm3f* em);
static int Em3fSetMode(cEm3f* em, s16 mode, u8 flag);
static int Em3fPlHitCk(cEm3f* em);
static int Em3fUpAtkCk(cEm3f* em);
static int Em3fDownAtkCk(cEm3f* em);
static int Em3fLowerCk(cEm3f* em);
static int Em3fJumpUpCk(cEm3f* em);
static int Em3fWallCk(cEm3f* em);
static int Em3fJumpDownCk(cEm3f* em);
static int Em3fBehindCk(cEm3f* em);
static void Em3fSetTurnPos(cEm3f* em, Vec pos);
static void Em3fSetTurnAng(cEm3f* em, float f0);
static void Em3fSetTurnTime(cEm3f* em, float f0);
static int Em3fTurnMove(cEm3f* em);
static void Em3fNeckMove(cEm3f* em);
static void Em3fWaistMove(cEm3f* em);
static void Em3fWaistReset(cEm3f* em);
static void Em3fAimAngSet(cEm3f* em);
static void Em3fAimMotionSet(cEm3f* em, void* mot, void* mot_u, void* mot_d, void* seq, void* seq_u, void* seq_d, int flag, int hokan);
static int Em3fRushHitCk(cEm3f* em);
static int Em3fGunShoot(cEm3f* em);
static int Em3fJumpHitCk(cEm3f* em);
static void Em3fBlendMove(cEm3f* em);
static void Em3fHeadDamageAdd(cEm3f* em, float f0);
static void Em3fHeadDamageClear(cEm3f* em);
static int Em3fHeadDamageCk(cEm3f* em, float f0);
static void Em3fDamageAdd(cEm3f* em, float f0);
static void Em3fDamageClear(cEm3f* em);
static int Em3fDamageFullCk(cEm3f* em);
static void Em3fDamageMove(cEm3f* em);
static int Em3fDispCk(cEm3f* em);
static int Em3fPlAboveCk(cEm3f* em);
static int Em3fPlBelowCk(cEm3f* em);
static int Em3fHeightCk(cEm3f* em, u8 type);
static void Em3fPlPosSet(cEm3f* em);
static void Em3fSpeedMove(cEm3f* em);
static void Em3fSpeedMove2(cEm3f* em);
static void Em3fSpeedUp(cEm3f* em, float f0, float f1);
static void Em3fSpeedDown(cEm3f* em, float f0, float f1);
static void Em3fSpeedClear(cEm3f* em);
static void Em3fSpeedPos(cEm3f* em);
static void Em3fRangeNear(cEm3f* em);
static void Em3fRangeMiddle(cEm3f* em);
static void Em3fRangeRnd(cEm3f* em);
static void Em3fSeClear(cEm3f* em);
static int Em3fSeSet(cEm3f* em, u8 no, float frame, u8 flag, u8 kind);
static void Em3fSeMove(cEm3f* em);
static void Em3fBloodSet(cEm3f* em);
static void Em3fAtkTimeSet(cEm3f* em, float start, float end, u8 type, u8 flag);
static float Em3fAtkStartGet(cEm3f* em, float start, float end);
static float Em3fAtkStartGet2(cEm3f* em, float start);
static int Em3fButtonCk(cEm3f* em);
static void Em3fAvoidSet(cEm3f* em);
static void Em3fPlPosFix(cEm3f* em);
static void Em3fPlEmPosSet(cPlayer* pl);
static void Em3fActAvoid_00(cEm* em);
static void Em3fPlAvoid_00(cPlayer* pl);
static void Em3fActAvoid_01(cEm* em);
static void Em3fPlAvoid_01(cPlayer* pl);
static void Em3fActAvoid_02(cEm* em);
static void Em3fPlAvoid_02(cPlayer* pl);
static void Em3fActAvoid_03(cEm* em);
static void Em3fPlAvoid_03(cPlayer* pl);
static void Em3fActCounter(cEm* em);
static void Em3fPlCounter(cPlayer* pl);
static void Em3fPlDamage_00(cPlayer* pl);
static void Em3fPlDamage_01(cPlayer* pl);
static void Em3fPlDamage_02(cPlayer* pl);
static void Em3fPlDamage_03(cPlayer* pl);
static void Em3fPlDamage_04(cPlayer* pl);
static void Em3fPlDamage_05(cPlayer* pl);
static void Em3fPlWepSet(cPlayer* pl);
static void Em3fPlWepDelete(cPlayer* pl);
static void Em3fWepLight();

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
    { 300.0f, 8, 800 },
    { 650.0f, 8, 800 },
};

static ATK_INFO Em3f_rush_atk = { 800.0f, 8, 1000 };

static ATK_INFO Em3f_jump_atk = { 600.0f, 8, 800 };

/* The weapon the player holds while it has him. */
static cObjWep* Em3f_pl_wep = NULL;

/* For each state a check and the state itself. */
static Em3fFunc Em3f_R1_tbl[] = {
    Em3f_R1_ck_none, Em3f_R1_00,
    Em3f_R1_ck_none, Em3f_R1_01,
    Em3f_R1_ck_none, Em3f_R1_02,
    Em3f_R1_ck_none, Em3f_R1_03,
    Em3f_R1_ck_none, Em3f_R1_04,
    Em3f_R1_ck_none, Em3f_R1_05,
    Em3f_R1_ck_none, Em3f_R1_06,
    Em3f_R1_ck_none, Em3f_R1_07,
    Em3f_R1_ck_none, Em3f_R1_08,
    Em3f_R1_ck_none, Em3f_R1_09,
    Em3f_R1_ck_none, Em3f_R1_0A,
    Em3f_R1_ck_0B, Em3f_R1_0B,
    Em3f_R1_ck_none, Em3f_R1_0C,
    Em3f_R1_ck_none, Em3f_R1_0D,
    Em3f_R1_ck_none, Em3f_R1_0E,
    Em3f_R1_ck_none, Em3f_R1_0F,
    Em3f_R1_ck_none, Em3f_R1_10,
    Em3f_R1_ck_none, Em3f_R1_11,
    Em3f_R1_ck_none, Em3f_R1_12,
    Em3f_R1_ck_none, Em3f_R1_13,
    Em3f_R1_ck_14, Em3f_R1_14,
    Em3f_R1_ck_none, Em3f_R1_15,
    Em3f_R1_ck_none, Em3f_R1_16,
    Em3f_R1_ck_17, Em3f_R1_17,
    Em3f_R1_ck_none, Em3f_R1_18,
    Em3f_R1_ck_none, Em3f_R1_19,
    Em3f_R1_ck_none, Em3f_R1_1A,
    Em3f_R1_ck_none, Em3f_R1_1B,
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

static u16 Em3f_pl_se_damage_06[] = {
    1,
    20, 5, 5,
};

extern "C" void _prolog()
{
    EmInitFunc = Em3fInit;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em3fInit(cEm* em)
{
    new (em) cEm3f;
}

void cEm3f::move()
{
    cEm3f* em = this;
    EM3F_WORK* wk = &em->wk;
    float dist;

    if (em->r_no[0] != 0) {
        if (Em3fDieCk(em) == 0) {
            Em3fDamageMove(em);
            Em3fDamageCk(em);
        }
    }
    wk->flag &= 0xF76EE8EE;
    if (em->r_no[0] != 0) {
        Em3fRouteCk(em);
    }
    Em3f_R0_tbl[em->r_no[0]](em);
    RotMatrix(em->mat, em->ang);
    TransMatrix(em->mat, em->pos);
    Em3fNeckMove(em);
    Em3fWaistMove(em);
    em->partsWorldCalc();
    dist = SQRTF(SQ_DIST_XZ(&em->old_pos, &em->pos));
    EmAtCheck(em);
    em->atari_info.move();
    if (wk->flag & 0x10) {
        SatMgr.checkAir(em, 0x1C2810);
    } else {
        SatMgr.check(em, 0);
    }
    em->parts_tbl = (s32)Em3f_parts_tbl;
    Em3fClothMove1(em, &wk->cloth);
    Em3fClothMove2(em, &wk->cloth2);
    Em3fClothReset(em);
    if (SQRTF(SQ_DIST_XZ(&em->pos, &em->old_pos)) < dist * 0.5f) {
        wk->stop_count++;
    } else {
        wk->stop_count = 0;
    }
    if (em->r_no[0] != 0) {
        Em3fSeMove(em);
    }
    if (wk->flag & 0x20000000) {
        wk->light_time++;
        if (wk->light_time >= 5) {
            wk->light_time = 0;
        }
    }
    if (wk->time < 99999.0f) {
        wk->time += 1.0f;
    }
}

static void Em3f_R0_Init(cEm3f* em)
{
    em->route_ck = 1;
    EM3F_WORK* wk = &em->wk;

    Em3fModelSet(em);
    EspDataLoad(DataAdr(em->motion_data, 4), 0x34, ESP_DATALOAD_FLG_0);
    wk->est_del_id = EspPullCoreKind();
    Em3fClothSet1(em, &wk->cloth);
    Em3fClothSet2(em, &wk->cloth2);
    em->motion.attach_camera = (ATTACH_CAMERA*)mem_alloc(0xD0, NULL, 0, 1, 0xD, 0x10);
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 2);
    em->target_kind = 5;
    em->target.x = 0.0f;
    em->target.y = 0.0f;
    em->target.z = 0.0f;
    em->atari_info.init(0.0f, 0.0f, 0.0f, 450.0f, 550.0f, 550.0f, 800.0f, 1, 0x2000, 0xA);
    YarareInit(em, 0.0f, -100.0f, -50.0f, 300.0f, 380.0f, 1, 1);
    YarareAdd(em, &wk->yarare[0], 0.0f, -40.0f, 10.0f, 150.0f, 115.0f, 5, 1);
    YarareAdd(em, &wk->yarare[1], -250.0f, 0.0f, 0.0f, 130.0f, 250.0f, 6, 3);
    YarareAdd(em, &wk->yarare[2], 0.0f, 0.0f, 0.0f, 130.0f, 250.0f, 0xC, 3);
    YarareAdd(em, &wk->yarare[3], -300.0f, 0.0f, 0.0f, 130.0f, 300.0f, 9, 3);
    YarareAdd(em, &wk->yarare[4], 0.0f, 0.0f, 0.0f, 130.0f, 300.0f, 0xF, 3);
    YarareAdd(em, &wk->yarare[5], 0.0f, -100.0f, 0.0f, 200.0f, 200.0f, 0x14, 1);
    YarareAdd(em, &wk->yarare[6], 0.0f, -100.0f, 0.0f, 200.0f, 200.0f, 0x18, 1);
    YarareAdd(em, &wk->yarare[7], 0.0f, 0.0f, 0.0f, 200.0f, 200.0f, 0x15, 1);
    YarareAdd(em, &wk->yarare[8], 0.0f, 0.0f, 0.0f, 200.0f, 200.0f, 0x19, 1);
    YarareAdd(em, &wk->yarare[9], 0.0f, 0.0f, 50.0f, 110.0f, 0.0f, 0x23, 4);
    em->sca.x = 1.0f;
    em->sca.y = 1.0f;
    em->sca.z = 1.0f;
    em->hp = em->max_hp;
    em->pl_dist = 100000000.0f;
    wk->est_id = 0x34;
    wk->route_ang = 0.0f;
    wk->route_ang_abs = 0.0f;
    wk->dist_kind = 4;
    wk->route_kind = 4;
    wk->mode = -1;
    wk->mode_old = -2;
    wk->mode_old2 = -3;
    wk->neck_ang_x = wk->neck_ang_y = 0.0f;
    wk->gun_hit = 0;
    wk->shot_num = 0;
    wk->gun_hit_pl = 0;
    wk->obj_damage = 0;
    wk->blend_step = 0;
    wk->jump_time = 0.0f;
    wk->hp_rate = 1.0f;
    wk->die_end = 0;
    wk->die_start = 0;
    wk->die_wait = 0;
    wk->side = 0;
    wk->combo = 0;
    wk->blood_count = 0;
    wk->movie_init = 0;
    Em3fAtkWaitClear(em);
    Em3fSpeedClear(em);
    Em3fDamageClear(em);
    Em3fHeadDamageClear(em);
    Em3fSeClear(em);
    Em3fRangeMiddle(em);
    wk->light_time = 0;
    Em3f_pl_wep = NULL;
    if (pG->room_no == 0x51D) {
        Em3fSetMode(em, 0, 0);
    } else {
        Em3fSetMode(em, 1, 0);
    }
    Em3f_R0_Move(em);
}

static void Em3f_R0_Move(cEm3f* em)
{
    Em3f_R1_tbl[em->r_no[1] * 2](em);
    Em3f_R1_tbl[em->r_no[1] * 2 + 1](em);
}

static void Em3f_R1_ck_none(cEm3f* em)
{
}

static void Em3f_R1_00(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 72), NULL, 0, 5, 0);
        MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 80), 0);
        MotSetObj41(wk->mode, wk->arm[1], DataAdr(em->motion_data, 96), 0);
        wk->time = 0.0f;
        em->r_no[2]++;
    case 1:
        if (em->em_flag & 1) {
            em->r_no[2]++;
        } else if (em->em_flag & 2) {
            em->r_no[2]++;
        }
        break;
    case 2:
        if (pG->room_no != 0x51D) {
            if (MotionMove(em, NULL) || (em->em_flag & 2)) {
                Em3fSetMode(em, 1, 0);
            }
        } else {
            MotionMove(em, NULL);
            if (em->em_flag & 2) {
                MotionSetCore(em, &em->motion, EmMotion(em, 14), NULL, 0, 1, 0);
                MotionMove(em, NULL);
                em->be_flag |= BE_CLOTH_RESET;
                Em3fSetMode(em, 1, 0);
            }
        }
        break;
    }
}

static void Em3f_R1_01(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    wk->flag |= 0x100;
    Em3fAtkWaitMove(em);
    switch (em->r_no[2]) {
    case 0:
        wk->time = 0.0f;
        em->r_no[2]++;
    case 1:
        MotionSetCore(em, &em->motion, EmMotion(em, 14), NULL, 5, 5, 0);
        MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 80), 0);
        MotSetObj41(wk->mode, wk->arm[1], DataAdr(em->motion_data, 96), 0);
        em->r_no[2]++;
        break;
    case 2:
        MotionMove(em, NULL);
        Em3fNextAct(em);
        break;
    }
}

static void Em3f_R1_02(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    Em3fAtkWaitMove(em);
    if (Em3fAtkWaitCk(em) == 1) {
        Em3fAtkGaugeUp(em);
    }
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 73), NULL, 5, 5, 0);
        MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 80), 0);
        MotSetObj41(wk->mode, wk->arm[1], DataAdr(em->motion_data, 96), 0);
        Em3fSeClear(em);
        Em3fSeSet(em, 0x39, 10.0f, 0, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
        }
        break;
    }
}

static void Em3f_R1_03(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    wk->flag |= 0x100;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 19), NULL, 5, 5, 0);
        Em3fSeClear(em);
        Em3fSeSet(em, 0, 11.0f, 1, 0);
        Em3fSeSet(em, 1, 28.0f, 1, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (em->motion.hokan_count == 0) {
            em->ang.y += Muku(&em->pos, &wk->route_pos, em->ang.y, RAD(3.0f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        MotionMove(em, NULL);
        Em3fBlendMove(em);
        Em3fNextAct(em);
        break;
    }
}

static void Em3f_R1_04(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    wk->flag |= 0x100;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 15), NULL, 5, 5, 0);
        Em3fSeClear(em);
        Em3fSeSet(em, 0, 10.0f, 1, 0);
        Em3fSeSet(em, 1, 26.0f, 1, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (em->motion.hokan_count == 0) {
            em->ang.y += Muku(&em->pos, &wk->route_pos, em->ang.y, RAD(4.0f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        MotionMove(em, NULL);
        Em3fBlendMove(em);
        Em3fNextAct(em);
        break;
    }
}

static void Em3f_R1_05(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 70), NULL, 5, 5, 0);
        Em3fSeClear(em);
        Em3fSeSet(em, 0x36, 12.0f, 0, 0);
        Em3fSeSet(em, 0x35, 13.0f, 0, 0);
        Em3fSeSet(em, 0, 22.0f, 0, 0);
        Em3fSeSet(em, 1, 25.0f, 0, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
        }
        break;
    }
}

/* It runs at the player until it is near him, at a wall, or for 150 frames. */
static void Em3f_R1_06(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    u8 flag;

    wk->flag |= 0x100;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 21), NULL, 5, 5, 0);
        Em3fSpeedClear(em);
        EstSet(em, -1, NULL, NULL, wk->est_id, 0xB, 0, 0, em, NULL);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (em->motion.hokan_count == 0) {
            em->ang.y += Muku(&em->pos, &wk->route_pos, em->ang.y, RAD(18.0f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 22), NULL, 0, 5, 0);
            Em3fSeClear(em);
            Em3fSeSet(em, 0x34, 0.0f, 0, 1);
            Em3fSeSet(em, 0x20, 0.0f, 0, 0);
            em->r_no[2]++;
        }
        break;
    case 2:
        em->ang.y += Muku(&em->pos, &wk->route_pos, em->ang.y, RAD(18.0f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        RouteCkPosToPosDis(&em->pos, &pPL->pos);
        Em3fSpeedMove(em);
        Em3fSpeedPos(em);
        if ((SQRTF(SQ_DIST_XZ(&em->pos, &pPL->pos)) < 2500.0f && Em3fHeightCk(em, 4) == 1) || Em3fWallCk(em) == 1
            || wk->time >= 150.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 23), NULL, 2, 5, 0);
            EstSet(em, -1, NULL, NULL, wk->est_id, 0xD, 0, 0, em, NULL);
            em->r_no[2]++;
        } else {
            EstSet(em, -1, NULL, NULL, wk->est_id, 0xC, 0, 0, em, NULL);
        }
        break;
    case 3:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
        }
        Em3fSpeedDown(em, 50.0f, 0.0f);
        Em3fSpeedPos(em);
        if (Em3fWallCk(em) == 1) {
            Em3fSetMode(em, 8, 0);
        } else if ((wk->flag & 1) && wk->dist_kind < 2) {
            flag = 2;
            if (wk->combo) {
                flag |= 4;
            }
            Em3fSetMode(em, 0x14, flag);
            return;
        }
        break;
    }
    if (wk->mode == 6 && em->r_no[2] == 2) {
        wk->flag |= 0x20000000;
    } else {
        wk->flag &= ~0x20000000;
    }
}

static void Em3f_R1_07(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 18), NULL, 5, 5, 0);
        Em3fSeClear(em);
        Em3fSeSet(em, 0, 19.0f, 0, 0);
        Em3fSeSet(em, 1, 40.0f, 0, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 4, 0);
        }
        break;
    }
}

static void Em3f_R1_08(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 16), NULL, 5, 5, 0);
        Em3fSeClear(em);
        Em3fSeSet(em, 0x36, 15.0f, 0, 0);
        Em3fSeSet(em, 0x35, 18.0f, 0, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        MotionMove(em, NULL);
        if (wk->time >= 35.0f) {
            EstSet(em, -1, NULL, NULL, wk->est_id, 0xF, 0, 0, em, NULL);
            SndCall(8, 4, &em->pos, em->id, 0, em);
            em->r_no[2]++;
        }
        break;
    case 2:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
        }
        break;
    }
    if (wk->time < 45.0f) {
        em->atari_info.offSca();
        wk->flag |= 0x10010;
    } else {
        em->atari_info.on();
    }
}

static void Em3f_R1_09(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 20), NULL, 5, 5, 0);
        Em3fSeClear(em);
        Em3fSeSet(em, 0x36, 13.0f, 0, 0);
        Em3fSeSet(em, 0x35, 14.0f, 0, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        MotionMove(em, NULL);
        if (wk->time >= 36.0f) {
            EstSet(em, -1, NULL, NULL, wk->est_id, 0xF, 0, 0, em, NULL);
            SndCall(8, 4, &em->pos, em->id, 0, em);
            em->r_no[2]++;
        }
        break;
    case 2:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
        }
        break;
    }
    if (wk->time < 40.0f) {
        em->atari_info.offSca();
        wk->flag |= 0x10010;
    } else {
        em->atari_info.on();
    }
    Em3fTurnMove(em);
}

static void Em3f_R1_0A(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 17), NULL, 5, 5, 0);
        MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 75), 1);
        EstSet(em, -1, NULL, NULL, wk->est_id, 0xE, 0, 0, em, NULL);
        Em3fSeClear(em);
        Em3fSeSet(em, 0x16, 14.0f, 0, 0);
        Em3fSeSet(em, 0x17, 23.0f, 0, 0);
        Em3fSeSet(em, 0x36, 35.0f, 0, 0);
        Em3fSeSet(em, 0x35, 36.0f, 0, 0);
        Em3fSeSet(em, 4, 61.0f, 0, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
            return;
        }
        break;
    }
    if (wk->time < 64.0f) {
        em->atari_info.offSca();
        wk->flag |= 0x10010;
    } else {
        em->atari_info.on();
    }
    Em3fTurnMove(em);
}

static void Em3f_R1_ck_0B(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if (em->r_no[2] != 0 && wk->obj_damage) {
        Em3fSetMode(em, 0x1B, 0);
    }
}

/* It strikes with the arm. */
static void Em3f_R1_0B(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    int disp;

    switch (em->r_no[2]) {
    case 0:
        Em3fAimAngSet(em);
        Em3fAimMotionSet(em, EmMotion(em, 27), EmMotion(em, 68), EmMotion(em, 69), NULL, NULL, NULL, 1, 5);
        MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 76), 1);
        Em3fAtkTimeSet(em, 19.0f, 44.0f, 4, 1);
        Em3fSeClear(em);
        Em3fSeSet(em, 0x1F, 18.0f, 0, 0);
        Em3fSeSet(em, 0x15, 36.0f, 0, 0);
        Em3fSeSet(em, 0x16, 37.0f, 0, 0);
        Em3fSeSet(em, 0x17, 60.0f, 0, 0);
        Em3fSeSet(em, 0x26, 70.0f, 0, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->avoid == 1) {
                if (Em3fComboCk(em) == 1) {
                    break;
                }
                Em3fRangeNear(em);
            }
            if (Em3fPlHitCk(em) == 1) {
                Em3fSetMode(em, 2, 0);
            } else {
                Em3fSetMode(em, 1, 0);
            }
        } else if (Em3fButtonCk(em) == 1) {
            disp = 3;
            if (wk->side) {
                disp = 4;
            }
            ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_11, (void*)Em3fActAvoid_01, em, 3, (ActionButton::DISP_FLAG)disp, ACTION_FUNC_TYPE_CALL, NULL);
        }
        break;
    }
    if (wk->time < 40.0f) {
        wk->flag |= 0x200;
    } else if (wk->time < 63.0f) {
        wk->flag |= 0x400;
    }
    if (wk->time >= 25.0f && wk->time < 43.0f) {
        wk->flag |= 0x10000000;
    } else {
        wk->flag &= ~0x10000000;
    }
    if (wk->time >= 21.0f && wk->time < 44.0f) {
        wk->flag |= 0x20000000;
    } else {
        wk->flag &= ~0x20000000;
    }
}

static void Em3f_R1_0C(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        Em3fAimAngSet(em);
        Em3fAimMotionSet(em, EmMotion(em, 24), EmMotion(em, 25), EmMotion(em, 26), NULL, NULL, NULL, 1, 5);
        MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 77), 1);
        Em3fSetTurnAng(em, RAD(3.0f));
        Em3fSetTurnTime(em, 55.0f);
        Em3fSeClear(em);
        Em3fSeSet(em, 0x14, 15.0f, 0, 0);
        Em3fSeSet(em, 0x15, 68.0f, 0, 0);
        Em3fSeSet(em, 0x16, 69.0f, 0, 0);
        Em3fSeSet(em, 0x17, 99.0f, 0, 0);
        Em3fSeSet(em, 0x26, 121.0f, 0, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (MotionMove(em, NULL)) {
            if (Em3fPlHitCk(em) == 1) {
                Em3fSetMode(em, 2, 0);
            } else {
                Em3fSetMode(em, 1, 0);
            }
        }
        break;
    }
    if (wk->time < 68.0f) {
        wk->flag |= 0x200;
        Em3fSetTurnPos(em, pPL->pos);
        Em3fTurnMove(em);
    } else if (wk->time < 115.0f) {
        wk->flag |= 0x400;
    }
    if (wk->time >= 15.0f && wk->time < 65.0f) {
        wk->flag |= 0x20000000;
    } else {
        wk->flag &= ~0x20000000;
    }
}

/* The arm goes into the ground and comes out where the player is, one to four times. */
static void Em3f_R1_0D(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    void (*act)(cEm*);
    int disp;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 43), NULL, 5, 5, 0);
        EstSet(em, -1, NULL, NULL, wk->est_id, 0x16, 0, 0, em, NULL);
        wk->arm_ground = 0;
        Em3fSeClear(em);
        Em3fSeSet(em, 0x13, 8.0f, 0, 0);
        Em3fSeSet(em, 0x16, 29.0f, 0, 0);
        Em3fSeSet(em, 0x15, 30.0f, 0, 0);
        Em3fSeSet(em, 0x2F, 35.0f, 0, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        MotionMove(em, NULL);
        if (wk->time >= 35.0f) {
            em->r_no[2]++;
        }
        break;
    case 2:
        if (MotionMove(em, NULL)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 44), NULL, 0, 5, 0);
            Em3fAtkTimeSet(em, 0.0f, 999.0f, 1, 0);
            wk->wait = Em3fAtkStartGet2(em, 25.0f);
            if (wk->hp_rate < 0.25f) {
                wk->count = 4;
            } else if (wk->hp_rate < 0.5f) {
                wk->count = 3;
            } else if (wk->hp_rate < 0.75f) {
                wk->count = 2;
            } else {
                wk->count = 1;
            }
            em->r_no[2]++;
        }
        break;
    case 3:
        EstSet(em, -1, NULL, NULL, wk->est_id, 0x17, 0, 0, em, NULL);
        MotionMove(em, NULL);
        if (wk->avoid == 1) {
            wk->wait = 0.0f;
        } else {
            wk->wait -= 1.0f;
        }
        if (wk->wait <= 0.0f) {
            wk->arm_ground = 1;
            MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 90), 1);
            if (wk->count >= 2) {
                wk->wait = 36.0f;
            } else {
                wk->wait = 28.0f;
            }
            em->r_no[2]++;
        }
        break;
    case 4:
        EstSet(em, -1, NULL, NULL, wk->est_id, 0x17, 0, 0, em, NULL);
        MotionMove(em, NULL);
        wk->wait -= 1.0f;
        if (wk->wait <= 0.0f) {
            wk->count--;
            if (wk->count <= 0 || wk->pl_hit || ((wk->flag & 1) && wk->dist_kind <= 0)) {
                wk->arm_ground = 0;
                EstSet(em, -1, NULL, NULL, wk->est_id, 0x18, 0, 0, em, NULL);
                MotionSetCore(em, &em->motion, EmMotion(em, 45), NULL, 0, 5, 0);
                MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 91), 1);
                Em3fSeClear(em);
                Em3fSeSet(em, 0x17, 10.0f, 0, 0);
                Em3fSeSet(em, 0x26, 22.0f, 0, 0);
                em->r_no[2]++;
            } else {
                Em3fAtkTimeSet(em, 0.0f, 999.0f, 2, 0);
                wk->wait = Em3fAtkStartGet2(em, 25.0f);
                em->r_no[2] = 3;
            }
        }
        break;
    case 5:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
        }
        break;
    }
    if (wk->mode == 0xD && em->r_no[2] == 3 && Em3fButtonCk(em) == 1) {
        act = Em3fActAvoid_00;
        disp = 3;
        if (wk->side) {
            disp = 4;
            if (wk->count < 2) {
                act = Em3fActAvoid_03;
            } else {
                act = Em3fActAvoid_02;
            }
        }
        ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_11, (void*)act, em, 3, (ActionButton::DISP_FLAG)disp, ACTION_FUNC_TYPE_CALL, NULL);
    }
    if (em->r_no[2] >= 2 && em->r_no[2] <= 4) {
        QuakeExec(0, 0, 20, 15.0f, 2);
    }
}

/* It strikes up through the walk. */
static void Em3f_R1_0E(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    void (*act)(cEm*);
    int disp;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 14), NULL, 5, 5, 0);
        if (wk->mode_old != 0xE) {
            Em3fAtkTimeSet(em, 0.0f, 10.0f, 1, 0);
            if (wk->hp_rate < 0.25f) {
                wk->count = 4;
            } else if (wk->hp_rate < 0.5f) {
                wk->count = 3;
            } else if (wk->hp_rate < 0.75f) {
                wk->count = 2;
            } else {
                wk->count = 1;
            }
        } else {
            Em3fAtkTimeSet(em, 0.0f, 10.0f, 2, 0);
        }
        wk->wait = Em3fAtkStartGet2(em, 15.0f);
        wk->time = 0.0f;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->avoid == 1) {
            wk->wait = 0.0f;
        } else {
            wk->wait -= 1.0f;
        }
        if (wk->wait <= 0.0f) {
            wk->count--;
            MotionSetCore(em, &em->motion, EmMotion(em, 41), NULL, 5, 5, 0);
            MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 85), 1);
            EstSet(em, -1, NULL, NULL, wk->est_id, 0x14, 0, 0, em, NULL);
            Em3fSeClear(em);
            Em3fSeSet(em, 0x15, 7.0f, 0, 0);
            Em3fSeSet(em, 0x16, 8.0f, 0, 0);
            Em3fSeSet(em, 0x26, 22.0f, 0, 0);
            Em3fSeSet(em, 0x17, 35.0f, 0, 0);
            em->r_no[2]++;
        }
        wk->time = 0.0f;
        break;
    case 2:
        MotionMove(em, NULL);
        if (em->motion.frame >= 39.0f) {
            if (wk->count <= 0 || wk->pl_hit) {
                if (em->motion.end_state) {
                    Em3fSetMode(em, 1, 0);
                }
            } else if (Em3fUpAtkCk(em) == 1) {
                Em3fSetMode(em, 0xE, 1);
            } else {
                wk->count = 0;
            }
        }
        break;
    }
    if (Em3fButtonCk(em) == 1) {
        Em3fPlPosSet(em);
        act = Em3fActAvoid_00;
        disp = 3;
        if (wk->side) {
            disp = 4;
            if (wk->count < 2) {
                act = Em3fActAvoid_03;
            } else {
                act = Em3fActAvoid_02;
            }
        }
        ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_11, (void*)act, em, 3, (ActionButton::DISP_FLAG)disp, ACTION_FUNC_TYPE_CALL, NULL);
    }
}

/* It strikes down from the walk. */
static void Em3f_R1_0F(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    void (*act)(cEm*);
    int disp;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 14), NULL, 5, 5, 0);
        if (wk->mode_old != 0xF) {
            Em3fAtkTimeSet(em, 0.0f, 15.0f, 1, 0);
            if (wk->hp_rate < 0.25f) {
                wk->count = 4;
            } else if (wk->hp_rate < 0.5f) {
                wk->count = 3;
            } else if (wk->hp_rate < 0.75f) {
                wk->count = 2;
            } else {
                wk->count = 1;
            }
        } else {
            Em3fAtkTimeSet(em, 0.0f, 15.0f, 2, 0);
        }
        wk->wait = Em3fAtkStartGet2(em, 15.0f);
        wk->time = 0.0f;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->avoid == 1) {
            wk->wait = 0.0f;
        } else {
            wk->wait -= 1.0f;
        }
        if (wk->wait <= 0.0f) {
            wk->count--;
            MotionSetCore(em, &em->motion, EmMotion(em, 42), NULL, 5, 5, 0);
            MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 86), 1);
            EstSet(em, -1, NULL, NULL, wk->est_id, 0x15, 0, 0, em, NULL);
            Em3fSeClear(em);
            Em3fSeSet(em, 0x15, 7.0f, 0, 0);
            Em3fSeSet(em, 0x16, 8.0f, 0, 0);
            Em3fSeSet(em, 0x26, 22.0f, 0, 0);
            Em3fSeSet(em, 0x17, 35.0f, 0, 0);
            em->r_no[2]++;
        }
        wk->time = 0.0f;
        break;
    case 2:
        MotionMove(em, NULL);
        if (em->motion.frame >= 46.0f) {
            if (wk->count <= 0 || wk->pl_hit) {
                if (em->motion.end_state) {
                    Em3fSetMode(em, 1, 0);
                }
            } else if (Em3fDownAtkCk(em) == 1) {
                Em3fSetMode(em, 0xF, 1);
            } else {
                wk->count = 0;
            }
        }
        break;
    }
    if (Em3fButtonCk(em) == 1) {
        Em3fPlPosSet(em);
        act = Em3fActAvoid_00;
        disp = 3;
        if (wk->side) {
            disp = 4;
            if (wk->count < 2) {
                act = Em3fActAvoid_03;
            } else {
                act = Em3fActAvoid_02;
            }
        }
        ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_11, (void*)act, em, 3, (ActionButton::DISP_FLAG)disp, ACTION_FUNC_TYPE_CALL, NULL);
    }
}

/* It shoots 20 times. */
static void Em3f_R1_11(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (wk->movie_init == 0) {
            wk->movie_init = 1;
            Sofdec.Initialize("movie/r51d_ev.sfd", 0);
            SceSleep(1);
        }
        Em3fAimAngSet(em);
        Em3fAimMotionSet(em, EmMotion(em, 31), EmMotion(em, 34), EmMotion(em, 37), NULL, NULL, NULL, 1, 5);
        wk->shot_num = 20;
        wk->gun_hit = 0;
        wk->gun_hit_pl = 0;
        Em3fSeClear(em);
        Em3fSeSet(em, 0x18, 10.0f, 0, 0);
        Em3fSeSet(em, 0x14, 15.0f, 0, 0);
        EstSet(em, -1, NULL, NULL, wk->est_id, 0x28, 0, 0, em, NULL);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (MotionMove(em, NULL)) {
            Em3fAimAngSet(em);
            Em3fAimMotionSet(em, EmMotion(em, 32), EmMotion(em, 35), EmMotion(em, 38), NULL, NULL, NULL, 1, 0);
            Em3fSeClear(em);
            Em3fSeSet(em, 0x37, 0.0f, 0, 0);
            Em3fSeSet(em, 0x2A, 0.0f, 1, 0);
            wk->shot_time = 2.0f;
            EstSet(em, -1, NULL, NULL, wk->est_id, 0x2A, 0, 0, em, NULL);
            em->r_no[2] = 0xA;
        }
        break;
    case 0xA:
        EstSet(em, -1, NULL, NULL, wk->est_id, 0x29, 0, 0, em, NULL);
        if (MotionMove(em, NULL)) {
            wk->shot_num--;
            if (wk->shot_num <= 0) {
                Em3fAimMotionSet(em, EmMotion(em, 33), EmMotion(em, 36), EmMotion(em, 39), NULL, NULL, NULL, 1, 0);
                EstSet(em, -1, NULL, NULL, wk->est_id, 0x2B, 0, 0, em, NULL);
                em->r_no[2] = 0x14;
            } else {
                Em3fAimAngSet(em);
                Em3fAimMotionSet(em, EmMotion(em, 32), EmMotion(em, 35), EmMotion(em, 38), NULL, NULL, NULL, 1, 0);
                wk->shot_time = 2.0f;
                EstSet(em, -1, NULL, NULL, wk->est_id, 0x2A, 0, 0, em, NULL);
            }
        } else {
            wk->shot_time -= 1.0f;
            if (wk->shot_time == 0.0f) {
                Em3fGunShoot(em);
            }
        }
        break;
    case 0x14:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
        }
        break;
    }
    if (wk->time >= 30.0f && wk->time < 80.0f) {
        wk->flag |= 0x20000000;
    } else {
        wk->flag &= ~0x20000000;
    }
    if (wk->mode == 0x11 && em->r_no[2] < 0x14) {
        Em3fSetTurnPos(em, pPL->pos);
        Em3fSetTurnAng(em, RAD(180.0f) / 70.0f);
        Em3fSetTurnTime(em, 999.0f);
        Em3fTurnMove(em);
    }
}

static void Em3f_R1_12(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    wk->flag |= 0x100;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 40), NULL, 5, 5, 0);
        MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 89), 1);
        EstSet(em, -1, NULL, NULL, wk->est_id, 0x13, 0, 0, em, NULL);
        Em3fSeClear(em);
        Em3fSeSet(em, 0x15, 18.0f, 0, 0);
        Em3fSeSet(em, 0x16, 19.0f, 0, 0);
        Em3fSeSet(em, 0x26, 40.0f, 0, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (MotionMove(em, NULL)) {
            if (Em3fPlHitCk(em) == 1) {
                Em3fSetMode(em, 2, 0);
            } else {
                Em3fSetMode(em, 1, 0);
            }
        }
        break;
    }
}

static void Em3f_R1_13(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    wk->flag |= 0x100;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 71), NULL, 5, 5, 0);
        MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 92), 1);
        Em3fSetTurnAng(em, RAD(3.0f));
        Em3fSetTurnTime(em, 20.0f);
        Em3fSeClear(em);
        Em3fSeSet(em, 0x13, 0.0f, 0, 0);
        Em3fSeSet(em, 0x1F, 1.0f, 0, 0);
        Em3fSeSet(em, 0x16, 17.0f, 0, 0);
        Em3fSeSet(em, 0x15, 18.0f, 0, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (MotionMove(em, NULL)) {
            if (Em3fPlHitCk(em) == 1) {
                Em3fSetMode(em, 2, 0);
            } else {
                Em3fSetMode(em, 1, 0);
            }
        }
        break;
    }
    Em3fSetTurnPos(em, pPL->pos);
    Em3fTurnMove(em);
}

/* It runs at him with the head first. */
static void Em3f_R1_10(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    int type;
    int disp;
    float wait;
    float floor;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 28), NULL, 3, 1, 0);
        Em3fSetTurnPos(em, pPL->pos);
        Em3fSetTurnAng(em, RAD(18.0f));
        Em3fSetTurnTime(em, 999.0f);
        Em3fSpeedClear(em);
        type = 4;
        if (wk->combo) {
            type = 2;
        }
        Em3fAtkTimeSet(em, 8.0f, 999.0f, type, 0);
        wait = 35.0f;
        if (wk->combo) {
            wait = 27.0f;
        }
        wk->wait = Em3fAtkStartGet2(em, wait);
        EstSet(em, -1, NULL, NULL, wk->est_id, 0x10, 0, 0, em, NULL);
        Em3fSeClear(em);
        Em3fSeSet(em, 0x34, 0.0f, 0, 1);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        MotionMove(em, NULL);
        wk->wait -= 1.0f;
        if (wk->avoid == 1 || wk->wait <= 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 74), NULL, 0, 5, 0);
            em->r_no[2]++;
        }
        Em3fSetTurnPos(em, pPL->pos);
        Em3fTurnMove(em);
        break;
    case 2:
        if (MotionMove(em, NULL)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 29), NULL, 0, 5, 0);
            Em3fSeClear(em);
            Em3fSeSet(em, 0x20, 0.0f, 0, 0);
            Em3fSeSet(em, 0x15, 0.0f, 0, 0);
            wk->wait = 10.0f;
            em->r_no[2]++;
        }
        break;
    case 3:
        MotionMove(em, NULL);
        wk->wait -= 1.0f;
        if (wk->wait <= 0.0f || Em3fRushHitCk(em) == 1) {
            EstSet(em, -1, NULL, NULL, wk->est_id, 0x12, 0, 0, em, NULL);
            MotionSetCore(em, &em->motion, EmMotion(em, 30), NULL, 0, 5, 0);
            em->r_no[2]++;
        } else {
            Em3fSpeedMove2(em);
            Em3fSpeedPos(em);
            floor = SatMgr.getFloor(&em->pos, &em->floor_normal, 900.0f, 100000.0f, 0);
            if (ABSF(floor - em->pos.y) < 1000.0f) {
                em->pos.y = floor;
            }
        }
        break;
    case 4:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
        } else if (em->motion.seq_frame >= 20.0f && em->motion.seq_frame <= 30.0f && wk->dist_kind < 2) {
            MotionSetCore(em, &em->motion, EmMotion(em, 70), NULL, 5, 5, 9);
            em->r_no[2]++;
        }
        break;
    case 5:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
            return;
        }
        break;
    }
    if (wk->mode == 0x10 && (em->r_no[2] == 2 || em->r_no[2] == 3)) {
        EstSet(em, -1, NULL, NULL, wk->est_id, 0x11, 0, 0, em, NULL);
    }
    if (wk->mode == 0x10 && em->r_no[2] < 4) {
        wk->flag |= 0x20000000;
    } else {
        wk->flag &= ~0x20000000;
    }
    if (wk->mode == 0x10 && em->r_no[2] < 4 && Em3fButtonCk(em) == 1) {
        disp = 3;
        if (wk->side) {
            disp = 4;
        }
        ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_11, (void*)Em3fActAvoid_00, em, 3, (ActionButton::DISP_FLAG)disp, ACTION_FUNC_TYPE_CALL, NULL);
    }
}

/* 1 = the blow hits the player, 2 = he is held: with his last life in another way. */
static void Em3f_R1_ck_14(cEm3f* em)
{
    int hit;

    if (em->hp <= 0) {
        return;
    }
    if (em->r_no[2] == 0) {
        return;
    }
    hit = Em3fJumpHitCk(em);
    if (hit == 1) {
        em->r_no[2] = 0x14;
        SndCall(1, 0x4B, &pPL->pos, 0, 0, NULL);
    } else if (hit == 2) {
        if (LifeDownSet2(pPL, 9999, 0, 0) <= 0) {
            Em3fSetMode(em, 0x16, 0);
            pG->pl_life = 1;
        } else {
            Em3fSetMode(em, 0x15, 0);
        }
    }
}

static void Em3f_R1_14(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    int type;
    void (*act)(cEm*);
    int disp;
    float start;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 50), NULL, 5, 5, 0);
        Em3fSetTurnPos(em, pPL->pos);
        Em3fSetTurnAng(em, RAD(18.0f));
        Em3fSetTurnTime(em, 28.0f);
        type = 5;
        if (wk->combo) {
            type = 2;
        }
        Em3fAtkTimeSet(em, 4.0f, 28.0f, type, 1);
        em->atari_info.set(810.0f, 550.0f, 10);
        EstSet(em, -1, NULL, NULL, wk->est_id, 0x1B, 0, 0, em, NULL);
        Em3fSeClear(em);
        Em3fSeSet(em, 0x15, 23.0f, 0, 0);
        Em3fSeSet(em, 0x1F, 24.0f, 0, 0);
        Em3fSeSet(em, 0x28, 31.0f, 0, 0);
        if (wk->mode_old != 6) {
            Em3fSeSet(em, 0x13, 2.0f, 0, 0);
        }
        wk->time = 0.0f;
        em->r_no[2] = 0xA;
        break;
    case 0xA:
        MotionMove(em, NULL);
        if (em->motion.seq_frame >= 52.0f && em->motion.seq_frame <= 60.0f && wk->dist_kind < 2) {
            em->atari_info.set(450.0f, 550.0f, 0);
            MotionSetCore(em, &em->motion, EmMotion(em, 70), NULL, 10, 5, 9);
            em->r_no[2] = 0x1E;
        } else if (em->motion.end_state) {
            if (wk->avoid == 1) {
                if (Em3fComboCk(em) == 1) {
                    return;
                }
            }
            em->atari_info.set(450.0f, 550.0f, 0);
            Em3fSetMode(em, 1, 0);
            return;
        } else if (Em3fButtonCk(em) == 1) {
            disp = 3;
            if (wk->side) {
                disp = 4;
            }
            act = Em3fActAvoid_00;
            if (em->pos.y >= 2000.0f || Em3fHeightCk(em, 0) == 0) {
                act = Em3fActAvoid_02;
            }
            ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_11, (void*)act, em, 3, (ActionButton::DISP_FLAG)disp, ACTION_FUNC_TYPE_CALL, NULL);
        }
        break;
    case 0x14:
        MotionMove(em, NULL);
        if (em->motion.seq_frame >= 52.0f && em->motion.seq_frame <= 60.0f && wk->dist_kind < 2 && pG->pl_life > 1) {
            em->atari_info.set(450.0f, 550.0f, 0);
            MotionSetCore(em, &em->motion, EmMotion(em, 70), NULL, 10, 5, 9);
            em->r_no[2] = 0x1E;
        } else if (em->motion.end_state) {
            em->atari_info.set(450.0f, 550.0f, 0);
            Em3fSetMode(em, 1, 0);
        }
        break;
    case 0x1E:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
            return;
        }
        break;
    }
    start = 6.0f;
    if (wk->mode_old == 6) {
        start = 0.0f;
    }
    if (wk->time >= start && wk->time < 28.0f) {
        wk->flag |= 0x20000000;
    } else {
        wk->flag &= ~0x20000000;
    }
    if (wk->mode_old == 6) {
        Em3fSpeedDown(em, 50.0f, 0.0f);
        Em3fSpeedPos(em);
    }
    Em3fSetTurnPos(em, pPL->pos);
    Em3fTurnMove(em);
}

/* It has caught the player. */
static void Em3f_R1_15(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    wk->flag |= 0x10000;
    switch (em->r_no[2]) {
    case 0:
        em->dmg_info.set(0, 0);
        VibSetData(DataAdr(pG->core_data, 7), 7, 1);
        PlSetDamageSe(0);
        MotionSetCore(em, &em->motion, EmMotion(em, 51), NULL, 0, 1, 0);
        em->atari_info.off();
        SetPlDamage(em, Em3fPlDamage_00);
        Em3fPlPosFix(em);
        EstSet(em, -1, NULL, NULL, wk->est_id, 0x1C, 0, 0, em, NULL);
        Em3fSeClear(em);
        Em3fSeSet(em, 0x15, 0.0f, 0, 0);
        Em3fSeSet(em, 0x1F, 1.0f, 0, 0);
        Em3fSeSet(em, 0x32, 9.0f, 0, 0);
        wk->time = 1.0f;
        em->r_no[2] = 0xA;
    case 0xA:
        MotionMove(em, NULL);
        if (wk->time >= 7.0f) {
            em->r_no[2] = 0x14;
            QuakeExec(0, 0, 5, 20.0f, 2);
        }
        break;
    case 0x14:
        MotionMove(em, NULL);
        if (em->motion.seq_frame >= 30.0f) {
            em->atari_info.on();
            em->atari_info.set(450.0f, 550.0f, 0);
            if (wk->dist_kind < 2) {
                MotionSetCore(em, &em->motion, EmMotion(em, 70), NULL, 5, 5, 9);
                em->r_no[2] = 0x1E;
                break;
            }
        }
        if (em->motion.end_state) {
            Em3fSetMode(em, 1, 0);
        }
        break;
    case 0x1E:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
            return;
        }
        break;
    }
    em->catch_pos = em->pos;
}

/* The same when it kills him. */
static void Em3f_R1_16(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    wk->flag |= 0x10000;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 52), NULL, 0, 1, 0);
        em->atari_info.off();
        SetPlDamage(em, Em3fPlDamage_01);
        Em3fPlPosFix(em);
        EstSet(em, -1, NULL, NULL, wk->est_id, 0x1D, 0, 0, em, NULL);
        Em3fSeClear(em);
        Em3fSeSet(em, 0x15, 0.0f, 0, 0);
        Em3fSeSet(em, 0x1F, 1.0f, 0, 0);
        Em3fSeSet(em, 0x32, 9.0f, 0, 0);
        Em3fSeSet(em, 0x15, 62.0f, 0, 0);
        Em3fSeSet(em, 0x38, 63.0f, 0, 0);
        wk->time = 1.0f;
        em->r_no[2] = 0xA;
    case 0xA:
        MotionMove(em, NULL);
        if (wk->time >= 7.0f) {
            pG->pl_life = 0;
            em->r_no[2] = 0x14;
            QuakeExec(0, 0, 5, 20.0f, 2);
        }
        break;
    case 0x14:
        MotionMove(em, NULL);
        if (wk->time >= 7.0f) {
            em->r_no[2] = 0x1E;
        }
        break;
    case 0x1E:
        MotionMove(em, NULL);
        break;
    }
    em->catch_pos = em->pos;
}

/* The arm catches the player when nothing is between them. */
static void Em3f_R1_ck_17(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if (em->r_no[2] == 0) {
        return;
    }
    if (wk->obj_damage) {
        Em3fSetMode(em, 0x1B, 0);
        return;
    }
    if (wk->time >= 28.0f && wk->time < 34.0f && (wk->flag & 1) && Em3fHeightCk(em, 0) == 1) {
        Mtx mat;
        Vec pos;
        Vec pos2;
        Vec ang;
        Vec hit;
        Vec hit_n;

        ang.x = ang.z = 0.0f;
        ang.w = 1.0f;
        ang.y = GetXZAngle(&em->pos, &pPL->pos);
        pos = em->pos;
        pos.y += 1000.0f;
        pos2.x = pos2.y = 0.0f;
        pos2.z = 3500.0f;
        pos2.w = 1.0f;
        PSMTXIdentity(mat);
        RotMatrix(mat, ang);
        PSMTXMultVec(mat, &pos2, &pos2);
        PSVECAdd(&pos, &pos2, &pos2);
        if (EatMgr.hitCheck(pos, pos2, &hit, &hit_n, 0, 0x4000) == 0) {
            wk->flag |= 0x8000000;
            if (Obj41CatchCk(wk->arm[0]) == 1) {
                Em3fSetMode(em, 0x18, 0);
                return;
            }
        }
    }
    if (wk->time < 24.0f) {
        wk->flag |= 0x200;
    } else if (wk->time < 40.0f) {
        wk->flag |= 0x400;
    }
    if (wk->time >= 8.0f && wk->time < 22.0f) {
        wk->flag |= 0x10000000;
    } else {
        wk->flag &= ~0x10000000;
    }
    if (wk->time >= 6.0f && wk->time < 25.0f) {
        wk->flag |= 0x20000000;
    } else {
        wk->flag &= ~0x20000000;
    }
}

static void Em3f_R1_17(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    int disp;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 46), NULL, 5, 5, 0);
        MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 81), 1);
        Em3fAtkTimeSet(em, 4.0f, 25.0f, 4, 1);
        Em3fSeClear(em);
        Em3fSeSet(em, 0x19, 0.0f, 0, 0);
        Em3fSeSet(em, 0x13, 1.0f, 0, 0);
        Em3fSeSet(em, 0x15, 17.0f, 0, 0);
        Em3fSeSet(em, 0x16, 18.0f, 0, 0);
        Em3fSeSet(em, 0x17, 40.0f, 0, 0);
        Em3fSeSet(em, 0x26, 60.0f, 0, 0);
        wk->time = 0.0f;
        em->r_no[2] = 0xA;
        break;
    case 0xA:
        if (MotionMove(em, NULL)) {
            if (wk->avoid == 1) {
                if (Em3fComboCk(em) == 1) {
                    break;
                }
                Em3fRangeNear(em);
            }
            Em3fSetMode(em, 1, 0);
        } else if (Em3fButtonCk(em) == 1) {
            disp = 3;
            if (wk->side) {
                disp = 4;
            }
            ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_11, (void*)Em3fActAvoid_01, em, 3, (ActionButton::DISP_FLAG)disp, ACTION_FUNC_TYPE_CALL, NULL);
        }
        break;
    }
}

/* The arm holds the player up; he can get free with the button. */
static void Em3f_R1_18(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    Vec ang;
    u32 count;
    u32 num;

    wk->flag |= 0x10000;
    switch (em->r_no[2]) {
    case 0:
        em->dmg_info.set(0, 0);
        PlGachaInit();
        VibSetData(DataAdr(pG->core_data, 7), 7, 1);
        PlSetDamageSe(0);
        MotionSetCore(em, &em->motion, EmMotion(em, 47), NULL, 0, 1, 0);
        MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 82), 1);
        MotSetObj41(wk->mode, wk->arm[1], DataAdr(em->motion_data, 93), 0);
        MotionMove(wk->arm[0], NULL);
        MotionMove(wk->arm[1], NULL);
        em->atari_info.off();
        SetPlDamage(em, Em3fPlDamage_02);
        ang = em->ang;
        ang.y = GetXZAngle(&em->pos, &pPL->pos);
        em->setAng(ang);
        Em3fWaistReset(em);
        Em3fPlPosFix(em);
        EstSet(em, -1, NULL, NULL, wk->est_id, 0x19, 0, 0, em, NULL);
        Em3fSeClear(em);
        Em3fSeSet(em, 0x23, 5.0f, 0, 0);
        Em3fSeSet(em, 0x24, 24.0f, 0, 0);
        Em3fSeSet(em, 0x1C, 60.0f, 0, 0);
        Em3fSeSet(em, 0x27, 71.0f, 0, 0);
        wk->time = 1.0f;
        em->r_no[2] = 0xA;
    case 0xA:
        LifeDownSet2(pPL, 9, 0, 1);
        if (pG->pl_life > 1) {
            PlGachaMove();
        }
        MotionMove(em, NULL);
        if (em->motion.frame >= 120.0f) {
            count = PlGachaGet();
            num = pG->rank * 5 + 40;
            if (num > 90) {
                num = 90;
            }
            if (count < num || pG->pl_life <= 1) {
                Em3fSetMode(em, 0x1A, 0);
            } else {
                Em3fSetMode(em, 0x19, 0);
            }
        }
        break;
    }
    em->catch_pos = em->pos;
    if (wk->time >= 101.0f) {
        Em3fBloodSet(em);
    }
}

/* He has got free. */
static void Em3f_R1_19(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    wk->flag |= 0x10000;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 48), NULL, 0, 1, 0);
        MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 83), 1);
        MotSetObj41(wk->mode, wk->arm[1], DataAdr(em->motion_data, 94), 0);
        MotionMove(wk->arm[0], NULL);
        MotionMove(wk->arm[1], NULL);
        em->atari_info.on();
        EstSet(em, -1, NULL, NULL, wk->est_id, 0x1A, 0, 0, em, NULL);
        SetPlDamage(em, Em3fPlDamage_03);
        Em3fPlPosFix(em);
        Em3fSeClear(em);
        Em3fSeSet(em, 0x25, 35.0f, 0, 0);
        Em3fSeSet(em, 0x12, 36.0f, 0, 0);
        Em3fSeSet(em, 0x19, 41.0f, 0, 0);
        Em3fSeSet(em, 0x1D, 50.0f, 0, 0);
        Em3fSeSet(em, 0x10, 69.0f, 0, 0);
        wk->time = 1.0f;
        em->r_no[2] = 0xA;
    case 0xA:
        MotionMove(em, NULL);
        if (wk->time >= 35.0f) {
            LifeDownSet2(em, 75, 0, 0);
            em->r_no[2] = 0x14;
        }
        break;
    case 0x14:
        MotionMove(em, NULL);
        if (wk->time >= 70.0f) {
            em->r_no[2] = 0x1E;
        }
        break;
    case 0x1E:
        wk->flag &= ~0x10000;
        MotionMove(em, NULL);
        if (em->motion.end_state) {
            Em3fSetMode(em, 1, 0);
        }
        break;
    }
    if (wk->mode == 0x19 && em->r_no[2] <= 0xA) {
        Em3fBloodSet(em);
    }
    em->catch_pos = em->pos;
}

/* He has not. */
static void Em3f_R1_1A(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    wk->flag |= 0x10000;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 49), NULL, 0, 1, 0);
        MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 84), 1);
        MotSetObj41(wk->mode, wk->arm[1], DataAdr(em->motion_data, 95), 0);
        MotionMove(wk->arm[0], NULL);
        MotionMove(wk->arm[1], NULL);
        SetPlDamage(em, Em3fPlDamage_04);
        Em3fPlPosFix(em);
        Em3fSeClear(em);
        Em3fSeSet(em, 0x15, 57.0f, 0, 0);
        Em3fSeSet(em, 0x1E, 58.0f, 0, 0);
        wk->time = 1.0f;
        em->r_no[2] = 0xA;
    case 0xA:
        MotionMove(em, NULL);
        if (wk->time >= 56.0f) {
            pG->pl_life = 0;
            VibSetData(DataAdr(pG->core_data, 7), 0xB, 1);
            em->r_no[2] = 0x14;
        }
        break;
    case 0x14:
        MotionMove(em, NULL);
        break;
    }
    Em3fBloodSet(em);
    em->catch_pos = em->pos;
}

/* The arm was hit. */
static void Em3f_R1_1B(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 59), NULL, 5, 5, 0);
        MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 88), 1);
        Em3fSeClear(em);
        Em3fSeSet(em, 8, 0.0f, 0, 0);
        Em3fSeSet(em, 0x17, 1.0f, 0, 0);
        Em3fSeSet(em, 0x26, 40.0f, 0, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
        }
        break;
    }
}

static void Em3f_R0_Damage(cEm3f* em)
{
    em->wk.flag |= 0x1000;
    Em3f_R1_Dm_tbl[em->r_no[1]](em);
}

static void Em3f_R1_Dm_00(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 53), NULL, 5, 0x41, 0);
        Em3fSeClear(em);
        Em3fSeSet(em, 8, 0.0f, 0, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
        }
        break;
    }
}

static void Em3f_R1_Dm_01(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 53), NULL, 5, 5, 0);
        Em3fSeClear(em);
        Em3fSeSet(em, 8, 0.0f, 0, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
        }
        break;
    }
}

static void Em3f_R1_Dm_02(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 54), NULL, 5, 5, 0);
        Em3fSeClear(em);
        Em3fSeSet(em, 8, 0.0f, 0, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
        }
        break;
    }
}

static void Em3f_R1_Dm_03(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 54), NULL, 5, 0x41, 0);
        Em3fSeClear(em);
        Em3fSeSet(em, 8, 0.0f, 0, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
        }
        break;
    }
}

static void Em3f_R1_Dm_04(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    wk->flag |= 0x100;
    Em3fAtkWaitMove(em);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 60), NULL, 0, 5, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
        }
        break;
    }
}

static void Em3f_R1_Dm_05(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    wk->flag |= 0x100;
    Em3fAtkWaitMove(em);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 61), NULL, 0, 5, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
        }
        break;
    }
}

/* It is down for some time, the less the higher the rank; the parasite can be hit then. */
static void Em3f_R1_Dm_06(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    int count;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 55), NULL, 5, 5, 0);
        Em3fSeClear(em);
        Em3fSeSet(em, 0xB, 0.0f, 0, 0);
        Em3fSeSet(em, 0x27, 1.0f, 0, 0);
        GameAddPoint(LVADD_9);
        if (wk->mode_old == 0xB || wk->mode_old == 0x17) {
            MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 87), 1);
            Em3fSeSet(em, 0x26, 10.0f, 0, 0);
        }
        wk->time = 0.0f;
        em->r_no[2] = 0xA;
        break;
    case 0xA:
        if (MotionMove(em, NULL)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 56), NULL, 0, 5, 0);
            em->r_no[2] = 0x14;
            switch (pG->rank) {
            case 0:
            case 1:
                count = 5;
                break;
            case 2:
            case 3:
                count = 4;
                break;
            case 4:
            case 5:
            case 6:
                count = 3;
                break;
            case 7:
            case 8:
            case 9:
                count = 2;
                break;
            case 10:
            default:
                count = 1;
                break;
            }
            wk->count = count;
            if (count <= 0) {
                wk->count = 1;
            }
            Em3fAtkTimeSet(em, 0.0f, 9999.0f, 3, 0);
            Em3fSeClear(em);
            Em3fSeSet(em, 0xC, 0.0f, 1, 0);
        }
        break;
    case 0x14:
        if (MotionMove(em, NULL)) {
            wk->count--;
            if (wk->count <= 0) {
                MotionSetCore(em, &em->motion, EmMotion(em, 57), NULL, 0, 5, 0);
                em->r_no[2] = 0x1E;
            }
        }
        Em3fBloodSet(em);
        break;
    case 0x1E:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
        }
        break;
    }
    if (wk->mode == 0x22 && em->r_no[2] == 0x14) {
        wk->flag |= 0x40000000;
        wk->flag |= 0x80000000;
        wk->yarare[9].flag |= 0x1;
        em->target_kind = 0x23;
    } else {
        wk->flag &= ~0x40000000;
        wk->flag &= ~0x80000000;
        wk->yarare[9].flag &= ~0x1;
        em->target_kind = 5;
    }
    em->target.x = 0.0f;
    em->target.y = 0.0f;
    em->target.z = 0.0f;
    if (Em3fButtonCk(em) == 1) {
        ActBtn.set(ACTION_TYPE_CUT, SCE_PRIORITY_11, (void*)Em3fActCounter, em, 3, ActionButton::BTN_A_14, ACTION_FUNC_TYPE_CALL, NULL);
    }
}

static void Em3f_R1_Dm_07(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 58), NULL, 0, 5, 0);
        GameAddPoint(LVADD_9);
        Em3fSeClear(em);
        Em3fSeSet(em, 0x10, 0.0f, 0, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
        }
        break;
    }
}

static void Em3f_R1_Dm_08(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 67), NULL, 0, 5, 0);
        EstSet(em, -1, NULL, NULL, wk->est_id, 0x23, 0, 0, em, NULL);
        Em3fSeClear(em);
        Em3fSeSet(em, 0x25, 19.0f, 0, 0);
        Em3fSeSet(em, 0x12, 20.0f, 0, 0);
        Em3fSeSet(em, 0x10, 40.0f, 0, 0);
        wk->time = 0.0f;
        em->r_no[2]++;
        break;
    case 1:
        MotionMove(em, NULL);
        if (wk->time >= 19.0f) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionMove(em, NULL);
        if (wk->time >= 39.0f) {
            LifeDownSet2(em, 500, 0, 0);
            em->r_no[2]++;
        }
        break;
    case 3:
        if (MotionMove(em, NULL)) {
            Em3fSetMode(em, 1, 0);
        }
        break;
    }
    if (wk->mode == 0x24 && em->r_no[2] < 2) {
        Em3fBloodSet(em);
    }
}

static void Em3f_R0_Die(cEm3f* em)
{
    em->route_ck = 0;
    Em3f_R1_Die_tbl[em->r_no[1]](em);
}

static void Em3f_R1_Die_00(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    SubScreenWait(0x14);
    switch (em->r_no[2]) {
    case 0:
        wk->die_wait = 1;
        if (wk->die_start == 0) {
            break;
        }
        KeyStop(0x540EFCF1000);
        wk->str_id = SndStrReq(1, 0x113, 0x80000003, 0, 0, 0.0f);
        CamCtrl.clearAttachCamera();
        MotionSetCore(em, &em->motion, EmMotion(em, 64), NULL, 0, 5, 0);
        MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 80), 0);
        MotSetObj41(wk->mode, wk->arm[1], DataAdr(em->motion_data, 96), 0);
        EstSet(em, -1, NULL, NULL, wk->est_id, 0x2E, 1, wk->est_del_id, em, NULL);
        wk->time = 1.0f;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->atari_info.off();
            em->r_no[2]++;
        }
        break;
    case 2:
        Flg_off(pG->stop_flag, 0);
        SndStrReq(wk->str_id, 8, 0, 0);
        wk->die_end = 1;
        break;
    }
}

/* The way to the player and where he is. */
static void Em3fRouteCk(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    cParts* parts;
    Vec pos;
    Vec pl_pos;
    Vec hit;
    Vec hit_n;

    if (em->hp <= 0) {
        return;
    }
    if (RouteCkToPos(em, &pPL->pos, &wk->route_pos, 0, NULL) == 1) {
        wk->flag |= 1;
        em->route_point = -1;
        em->route_goal = -1;
    }
    wk->route_ang = Muku(&em->pos, &wk->route_pos, em->ang.y, PI);
    wk->route_ang_abs = ABSF(wk->route_ang);
    wk->route_len = RouteCkPosToPosDis(&em->pos, &pPL->pos);
    wk->pl_len = SQRTF(em->pl_dist);
    if (wk->route_len < 3600.0f) {
        wk->route_kind = 0;
    } else if (wk->route_len < 8750.0f) {
        wk->route_kind = 1;
    } else if (wk->route_len < 14000.0f) {
        wk->route_kind = 2;
    } else if (wk->route_len < 19500.0f) {
        wk->route_kind = 3;
    } else if (wk->route_len < 33000.0f) {
        wk->route_kind = 4;
    } else {
        wk->route_kind = 5;
    }
    if (wk->pl_len < 900.0f) {
        wk->dist_kind = 0;
    } else if (wk->pl_len < 2500.0f) {
        wk->dist_kind = 1;
    } else if (wk->pl_len < 4000.0f) {
        wk->dist_kind = 2;
    } else if (wk->pl_len < 6500.0f) {
        wk->dist_kind = 3;
    } else if (wk->pl_len < 11000.0f) {
        wk->dist_kind = 4;
    } else {
        wk->dist_kind = 5;
    }
    if (wk->pl_ang_abs <= RAD(80.0f)) {
        wk->flag |= 0x100000;
    }
    parts = em->getPartsPtr(7);
    pos = parts->world;
    pl_pos = pPL->pos;
    pl_pos.y += 1500.0f;
    wk->pl_ang = Muku(&pos, &pl_pos, em->ang.y, PI);
    wk->pl_ang_abs = ABSF(wk->pl_ang);
    wk->pl_height = em->pos.y - pPL->pos.y;
    if (EatMgr.hitCheck(pos, pl_pos, &hit, &hit_n, 0, 0x4000) == 0) {
        wk->flag |= 0x800000;
    }
    wk->hp_rate = (float)em->hp / (float)em->max_hp;
}

static void Em3fModelSet(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    cModelInfo* info;

    em->modelInit(DataAdr(em->motion_data, 8), DataAdr(em->motion_data, 5));
    wk->add_model = ModInfoMgr.create(DataAdr(em->motion_data, 9), DataAdr(em->motion_data, 5));
    if (wk->add_model) {
        em->addModel(wk->add_model);
    }
    info = ModInfoMgr.create(DataAdr(em->motion_data, 10), DataAdr(em->motion_data, 5));
    if (info) {
        em->addModel(info);
    }
    info = ModInfoMgr.create(DataAdr(em->motion_data, 11), DataAdr(em->motion_data, 5));
    if (info) {
        em->addModel(info);
    }
    wk->arm[0] = SetObj41(em, 0);
    wk->arm[1] = SetObj41(em, 1);
}

/* What a hit does: less at the arms and legs, blood, and the state it goes into. */
static void Em3fDamageCk(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    YARARE_INFO* yarare;
    int near;
    int damage;
    int head;
    int side;
    float len;
    float rate;
    float add;
    float gauge;
    u32 blood[2];

    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == WEP_KNIFE) {
        em->dmg_info.time = 0x11;
    }
    yarare = em->dmg_info.yarare;
    near = 0;
    damage = 0;
    if (yarare == NULL) {
        return;
    }
    if (yarare->dist2 <= 4410000.0f) {
        near = 1;
    }
    if (em->dmg_info.kind <= WEP_ADA_BOW) {
        damage = GetWepDmVal(em, em->dmg_info.kind, 1);
    }
    len = SQRTF(yarare->dist2) - 2100.0f;
    if (yarare->parts_no != 5 && yarare->parts_no != 0x23) {
        rate = 0.5f;
        if (len > 0.0f) {
            rate = 0.5f - len / 5000.0f;
            if (rate < 0.25f) {
                rate = 0.25f;
            }
        }
        damage = damage * rate;
    }
    LifeDownSet2(em, damage, 0, 0);
    blood[1] = -1;
    blood[0] = -1;
    switch (em->dmg_info.kind) {
    case WEP_KNIFE:
        if (yarare->parts_no == 0x23) {
            blood[0] = 9;
        } else {
            blood[0] = 8;
        }
        break;
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        return;
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_MACHINEGUN:
        if (yarare->parts_no == 0x23) {
            blood[0] = 6;
            blood[1] = 7;
        } else {
            blood[0] = 2;
            blood[1] = 3;
        }
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (near) {
            if (yarare->parts_no == 0x23) {
                blood[0] = 5;
            } else {
                blood[0] = 1;
            }
        } else {
            if (yarare->parts_no == 0x23) {
                blood[0] = 4;
            } else {
                blood[0] = 0;
            }
        }
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_LAUNCHER:
    case WEP_MAGNUM:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_HUNK_HAND_GRE:
    case WEP_WESKER_GOVERNMENT:
    case WEP_KLAUSER_BLADE:
        if (yarare->parts_no == 0x23) {
            blood[0] = 5;
        } else {
            blood[0] = 1;
        }
        break;
    default:
        if (yarare->parts_no == 0x23) {
            blood[0] = 4;
        } else {
            blood[0] = 0;
        }
        break;
    }
    if (blood[0] != -1) {
        EmDmBloodSet2(em, wk->est_id, blood[0], 0, 0, 0);
    }
    if (blood[1] != -1) {
        EmDmBloodSet2(em, wk->est_id, blood[1], 0, 0, 0);
    }
    SndCall(8, 5, &em->pos, em->id, 0, em);
    if (wk->mode != 0x11 && em->hp > 0) {
        switch (em->dmg_info.kind) {
        case WEP_FN57:
        case WEP_RUGER:
        case WEP_MAUSER:
        case WEP_XD9:
        case WEP_CIVILIAN:
        case WEP_VP70:
            if (wk->gun_hit < 40) {
                wk->gun_hit += 2;
            } else {
                wk->gun_hit = 40;
            }
            break;
        case WEP_MACHINEGUN:
        case WEP_TOMPSON:
        case WEP_KLAUSER_MACHINEGUN:
        case WEP_HUNK_MACHINEGUN:
        case WEP_ADA_MACHINEGUN:
            if (wk->gun_hit < 40) {
                wk->gun_hit++;
            } else {
                wk->gun_hit = 40;
            }
            break;
        }
        if (wk->gun_hit >= 40) {
            Em3fAtkGaugeAdd(em, 100.0f);
            Em3fAtkWaitClear(em);
        }
    }
    head = 0;
    if ((wk->flag & 0x80000000) && yarare->parts_no == 0x23) {
        LifeDownSet2(em, 150, 0, 0);
        head = 1;
    }
    if (wk->flag & 0x10000) {
        return;
    }
    if (Em3fDieCk(em) == 1) {
        return;
    }
    if (head) {
        Em3fSetMode(em, 0x23, 0);
        return;
    }
    if (em->dmg_info.kind == WEP_KNIFE || em->dmg_info.kind == WEP_KNIFE_26) {
        return;
    }
    if (Em3fHeadDamageCk(em, damage) == 1) {
        Em3fSetMode(em, 0x22, 0);
        Em3fAtkGaugeAdd(em, 100.0f);
        Em3fAtkWaitClear(em);
        MotSetObj41(wk->mode, wk->arm[0], DataAdr(em->motion_data, 80), 0);
        MotSetObj41(wk->mode, wk->arm[1], DataAdr(em->motion_data, 96), 0);
        EmDmBloodSet2(em, wk->est_id, 0x32, 0, 0, 0);
        Em3fHeadDamageClear(em);
        return;
    }
    if (wk->flag & 0x1000) {
        return;
    }
    add = damage;
    if (add <= 0.0f) {
        return;
    }
    if (Em3fAtkModeCk(em) == 1) {
        return;
    }
    Em3fDamageAdd(em, add);
    if (Em3fDamageFullCk(em) == 0) {
        if (Em3fAtkWaitCk(em) == 1) {
            switch (wk->dist_kind) {
            case 0:
                gauge = 5.0f;
                break;
            case 1:
                gauge = 4.0f;
                break;
            case 2:
                gauge = 3.0f;
                break;
            case 3:
                gauge = 2.0f;
                break;
            default:
                gauge = 1.0f;
                break;
            }
            Em3fAtkGaugeAdd(em, gauge);
        } else {
            Em3fAtkWaitClear(em);
        }
        side = 0;
        switch (yarare->parts_no) {
        case 6:
        case 9:
        case 0x14:
        case 0x15:
            side = 1;
            break;
        case 0xC:
        case 0xF:
        case 0x18:
        case 0x19:
            side = 2;
            break;
        }
        switch (wk->mode) {
        case 1:
            if (side == 1) {
                Em3fSetMode(em, 0x20, 0);
            } else if (side == 2) {
                Em3fSetMode(em, 0x21, 0);
            } else {
                Em3fSetMode(em, 0x20, 0);
            }
            break;
        case 3:
            if (side == 1) {
                MotionSetCore(em, &wk->motion2, EmMotion(em, 65), NULL, 0, 0, em->motion.seq_frame);
            } else if (side == 2) {
                MotionSetCore(em, &wk->motion2, EmMotion(em, 66), NULL, 0, 0, em->motion.seq_frame);
            } else {
                MotionSetCore(em, &wk->motion2, EmMotion(em, 65), NULL, 0, 0, em->motion.seq_frame);
            }
            em->blend_motion = &wk->motion2;
            em->blend_motion->blend_ratio = 0.0f;
            wk->blend_step = 1;
            break;
        case 4:
            if (side == 1) {
                MotionSetCore(em, &wk->motion2, EmMotion(em, 62), NULL, 0, 0, em->motion.seq_frame);
            } else if (side == 2) {
                MotionSetCore(em, &wk->motion2, EmMotion(em, 63), NULL, 0, 0, em->motion.seq_frame);
            } else {
                MotionSetCore(em, &wk->motion2, EmMotion(em, 62), NULL, 0, 0, em->motion.seq_frame);
            }
            em->blend_motion = &wk->motion2;
            em->blend_motion->blend_ratio = 0.0f;
            wk->blend_step = 1;
            break;
        }
    } else {
        Em3fDamageClear(em);
        Em3fAtkGaugeAdd(em, 100.0f);
        Em3fAtkWaitClear(em);
        if (ABSF(Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI)) < RAD(90.0f)) {
            switch (yarare->parts_no) {
            case 6:
            case 9:
                Em3fSetMode(em, 0x1C, 0);
                break;
            case 0xC:
            case 0xF:
                Em3fSetMode(em, 0x1D, 0);
                break;
            case 5:
                Em3fSetMode(em, 0x1D, 0);
                break;
            default:
                Em3fSetMode(em, 0x1F, 0);
                break;
            }
        } else {
            switch (yarare->parts_no) {
            case 6:
            case 9:
                Em3fSetMode(em, 0x1E, 0);
                break;
            case 0xC:
            case 0xF:
                Em3fSetMode(em, 0x1F, 0);
                break;
            default:
                Em3fSetMode(em, 0x1E, 0);
                break;
            }
        }
    }
}

/* What it does next while it stands or walks. 1 = something else than that. */
static int Em3fNextAct(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    int ret;

    if (Em3fJumpUpCk(em) == 1) {
        return 1;
    }
    if (Em3fWallCk(em) == 1) {
        return Em3fSetMode(em, 8, 0);
    }
    if (Em3fJumpDownCk(em) == 1) {
        return 1;
    }
    ret = Em3fBehindCk(em);
    if (ret == 1) {
        return 1;
    }
    if (Em3fAtkWaitCk(em) == 1) {
        ret = Em3fAttackCk(em);
    }
    if (ret == 1) {
        Em3fAtkGaugeClear(em);
        Em3fAtkWaitSet(em);
        Em3fRangeRnd(em);
        return 1;
    }
    if (wk->atk_wait > 0.0f) {
        Em3fSetMode(em, 1, 0);
    } else if (Em3fHeightCk(em, 4) == 1 && wk->pl_ang_abs < RAD(70.0f) && (wk->flag & 1)) {
        switch (wk->range) {
        case 0:
            if (wk->pl_len <= 2100.0f) {
                Em3fSetMode(em, 1, 0);
            } else {
                Em3fSetMode(em, 4, 0);
            }
            break;
        case 1:
            if (wk->pl_len <= 4000.0f) {
                Em3fSetMode(em, 1, 0);
            } else {
                Em3fSetMode(em, 4, 0);
            }
            break;
        case 2:
            if (wk->pl_len <= 7000.0f) {
                Em3fSetMode(em, 1, 0);
            } else {
                Em3fSetMode(em, 4, 0);
            }
            break;
        }
    } else {
        Em3fSetMode(em, 4, 0);
    }
    /* FAKE: the same result both ways; without the test `ret` and `wk` change registers */
    if (ret == 1) {
        return 0;
    }
    return 0;
}

/* Which attack, by the distance. */
static int Em3fAttackCk(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    int ret;

    ret = 0;
    if (Em3fUpAtkCk(em) == 1) {
        ret = Em3fSetMode(em, 0xE, 0);
        if (ret == 1) {
            return 1;
        }
    }
    if (Em3fDownAtkCk(em) == 1) {
        ret = Em3fSetMode(em, 0xF, 0);
        if (ret == 1) {
            return 1;
        }
    }
    if (Em3fAtkGaugeUp(em) == 0) {
        return 0;
    }
    if (wk->gun_hit >= 40) {
        ret = Em3fSetMode(em, 0x11, 0);
        if (ret == 1) {
            return 1;
        }
    }
    if (Em3fLowerCk(em) == 1) {
        ret = Em3fSetMode(em, 0xD, 0);
        if (ret == 1) {
            return 1;
        }
    }
    switch (wk->dist_kind) {
    case 0:
        if (ret == 0 && (wk->flag & 1)) {
            ret = Em3fSetMode(em, 0x14, 0);
        }
        break;
    case 1:
        if (wk->hp_rate < fRand0_1()) {
            if (ret == 0 && (wk->flag & 0x100000) && (wk->flag & 1) && Em3fHeightCk(em, 4) == 1) {
                ret = Em3fSetMode(em, 0x14, 0);
            }
        }
        if (ret == 0 && (wk->flag & 0x800000) && (wk->flag & 0x100000) && Em3fHeightCk(em, 1) == 1) {
            ret = Em3fSetMode(em, 0x13, 0);
        }
        if (ret == 0 && (wk->flag & 0x800000) && (wk->flag & 0x100000)) {
            ret = Em3fSetMode(em, 0xB, 0);
        }
        if (ret == 0 && wk->route_kind >= 1 && wk->range == 0) {
            ret = Em3fSetMode(em, 6, 0);
        }
        break;
    case 2:
        if (ret == 0 && (wk->flag & 0x100000) && (wk->flag & 1) && Em3fHeightCk(em, 1) == 1) {
            ret = Em3fSetMode(em, 0x17, 0);
        }
        if (ret == 0 && (wk->flag & 0x800000) && (wk->flag & 0x100000)) {
            ret = Em3fSetMode(em, 0xB, 0);
        }
        if (ret == 0 && wk->route_kind >= 2 && wk->range <= 1) {
            ret = Em3fSetMode(em, 6, 0);
        }
        break;
    case 3:
        if (wk->hp_rate < fRand0_1()) {
            if (ret == 0 && (wk->flag & 0x100000) && (wk->flag & 1) && Em3fHeightCk(em, 4) == 1 && Em3fDispCk(em) == 1) {
                ret = Em3fSetMode(em, 0x10, 0);
            }
        }
        if (ret == 0 && (wk->flag & 0x800000) && (wk->flag & 0x100000)) {
            ret = Em3fSetMode(em, 0xB, 0);
        }
        if (ret == 0 && wk->route_kind >= 3) {
            ret = Em3fSetMode(em, 6, 0);
        }
        break;
    case 4:
        if (wk->hp_rate < fRand0_1()) {
            if (ret == 0 && (wk->flag & 0x100000) && (wk->flag & 1) && Em3fDispCk(em) == 1) {
                ret = Em3fSetMode(em, 6, 0);
            }
        }
        if (ret == 0 && (wk->flag & 0x800000) && (wk->flag & 0x100000) && Em3fDispCk(em) == 1) {
            ret = Em3fSetMode(em, 0xC, 0);
        }
        if (ret == 0 && wk->route_kind >= 4) {
            ret = Em3fSetMode(em, 6, 0);
        }
        break;
    case 5:
        if (ret == 0) {
            ret = Em3fSetMode(em, 6, 0);
        }
        break;
    }
    return ret == 1;
}

/* After an attack: another one behind it, the more likely the less life it has. */
static int Em3fComboCk(cEm3f* em)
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

static int Em3fDieCk(cEm3f* em)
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
static int Em3fAtkGaugeUp(cEm3f* em)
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

static void Em3fAtkGaugeAdd(cEm3f* em, float add)
{
    EM3F_WORK* wk = &em->wk;

    wk->atk_gauge += add;
}

static void Em3fAtkGaugeClear(cEm3f* em)
{
    em->wk.atk_gauge = 0.0f;
}

static void Em3fAtkWaitClear(cEm3f* em)
{
    em->wk.atk_wait = 0.0f;
}

/* The time until the next attack: 30 to 60 frames, by the rank. */
static void Em3fAtkWaitSet(cEm3f* em)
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

static void Em3fAtkWaitMove(cEm3f* em)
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

static int Em3fAtkWaitSub(cEm3f* em, float sub)
{
    EM3F_WORK* wk = &em->wk;

    wk->atk_wait -= sub;
    if (wk->atk_wait <= 0.0f) {
        wk->atk_wait = 0.0f;
        return 1;
    }
    return 0;
}

static int Em3fAtkWaitCk(cEm3f* em)
{
    if (em->wk.atk_wait <= 0.0f) {
        return 1;
    }
    return 0;
}

/* 1 = an attack that hits do not stop. */
static int Em3fAtkModeCk(cEm3f* em)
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
static int Em3fAimedCk(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    cEm* target;

    if (pPL->r_no[0] != PL_R0_MOVE) {
        return 0;
    }
    if (pPL->r_no[1] != PL_R1_WEAPON) {
        return 0;
    }
    if (pG->wep_no == WEP_KNIFE) {
        return 0;
    }
    if (ItemMgr.bulletNumCurrent() == 0) {
        return 0;
    }
    if (wk->pl_ang_abs >= RAD(90.0f)) {
        return 0;
    }
    target = pPL->wep->obj->target_em;
    if (target) {
        if (target == em) {
            return 1;
        }
    }
    return 0;
}

/* What it does next. flag: 1 = also when it is the same, 2 = without an end of the light on the head, 4 = one attack behind the other. */
static int Em3fSetMode(cEm3f* em, s16 mode, u8 flag)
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
    wk->yarare[9].flag &= ~0x1;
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
static int Em3fPlHitCk(cEm3f* em)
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
static int Em3fUpAtkCk(cEm3f* em)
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
static int Em3fDownAtkCk(cEm3f* em)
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

static int Em3fLowerCk(cEm3f* em)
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
static int Em3fJumpUpCk(cEm3f* em)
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

static int Em3fWallCk(cEm3f* em)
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
    PSMTXMultVec(em->mat, &pos, &pos);
    PSMTXMultVec(em->mat, &pos2, &pos2);
    if (SatMgr.hitCheck(pos, pos2, NULL, &hit, 0, 0) & 0x100000) {
        return 1;
    }
    return 0;
}

/* Down from the walk, behind the player. */
static int Em3fJumpDownCk(cEm3f* em)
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
static int Em3fBehindCk(cEm3f* em)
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

static void Em3fSetTurnPos(cEm3f* em, Vec pos)
{
    em->wk.turn_pos = pos;
}

static void Em3fSetTurnAng(cEm3f* em, float ang)
{
    em->wk.turn_ang = ang;
}

static void Em3fSetTurnTime(cEm3f* em, float time)
{
    em->wk.turn_time = time;
}

static int Em3fTurnMove(cEm3f* em)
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

static void Em3fNeckMove(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    cParts* parts;

    if (wk->flag & 0x100) {
        wk->neck_ang_y = wk->neck_ang_y * 0.9f + Muku(&em->pos, &pPL->pos, em->ang.y, RAD(60.0f)) * 0.1f;
    } else {
        wk->neck_ang_y *= 0.9f;
    }
    parts = em->getPartsPtr(3);
    parts->flag |= 0x40000000;
    parts->add_ang.x = wk->neck_ang_x;
    parts->add_ang.y = wk->neck_ang_y;
    parts->add_ang.z = 0.0f;
}

static void Em3fWaistMove(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    cParts* parts;

    if (wk->flag & 0x200) {
        wk->waist_ang = wk->waist_ang * 0.9f + Muku(&em->pos, &pPL->pos, em->ang.y, RAD(80.0f)) * 0.1f;
    } else if (!(wk->flag & 0x400)) {
        wk->waist_ang *= 0.9f;
    }
    parts = em->getPartsPtr(1);
    parts->flag |= 0x40000000;
    parts->add_ang.x = 0.0f;
    parts->add_ang.y = wk->waist_ang;
    parts->add_ang.z = 0.0f;
}

static void Em3fWaistReset(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    cParts* parts;

    parts = em->getPartsPtr(1);
    wk->waist_ang = 0.0f;
    parts->add_ang.x = 0.0f;
    parts->add_ang.y = 0.0f;
    parts->add_ang.z = 0.0f;
}

/* How far up or down it has to aim. */
static void Em3fAimAngSet(cEm3f* em)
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
static void Em3fAimMotionSet(cEm3f* em, void* mot, void* mot_u, void* mot_d, void* seq, void* seq_u, void* seq_d, int flag, int hokan)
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
    em->blend_motion = motion2;
    motion2->blend_ratio = rate / 256.0f;
    if (wk->aim_hokan) {
        wk->aim_hokan--;
    }
    wk->aim_frame++;
    if (wk->aim_frame >= em->motion.seq_max_frame) {
        wk->aim_frame = 0;
    }
}

/* 1 = it has run into the player. */
static int Em3fRushHitCk(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    Vec pos;
    ATK_INFO atk;

    if (pG->pl_life <= 0) {
        return 0;
    }
    if (pPL->dmg_info.isDamage()) {
        return 0;
    }
    pos.x = 0.0f;
    pos.y = 1000.0f;
    pos.z = 500.0f;
    PSMTXMultVec(em->mat, &pos, &pos);
    atk = Em3f_rush_atk;
    if (EmAtkHitCk(&atk, &pos, &pos, 0) & 1) {
        pPL->ang.y = GetXZAngle(&em->getPartsPtr(0xA)->older_world, &pPL->pos);
        SetPlDamage(em, Em3fPlDamage_05);
        EstSet(em, -1, NULL, NULL, wk->est_id, 0x2C, 0, 0, em, NULL);
        SndCall(8, 0x32, &em->pos, em->id, 0, em);
        return 1;
    }
    return 0;
}

/* One shot: at the player, at who stands in the way, or into the wall. */
static int Em3fGunShoot(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    cParts* parts;
    Vec pos;
    Vec pos2;
    Vec hit;
    Vec hit_n;
    u32 attr;
    YARARE_INFO* yarare;
    int hit2;
    float rnd_x;
    float rnd_z;

    parts = em->getPartsPtr(0xA);
    if (parts == NULL) {
        return 0;
    }
    if (pG->pl_life <= 0) {
        return 0;
    }
    if (pPL->dmg_info.isDamage()) {
        return 0;
    }
    rnd_x = fRand1_1();
    rnd_z = fRand1_1();
    pos.x = -68.0f;
    pos.y = -6.0f;
    pos.z = 10.0f;
    pos2.x = rnd_x * 1000.0f;
    pos2.y = -50000.0f;
    pos2.z = rnd_z * 1000.0f;
    PSMTXMultVec(parts->mat, &pos, &pos);
    PSMTXMultVec(parts->mat, &pos2, &pos2);
    yarare = NULL;
    hit2 = 0;
    if (wk->gun_hit_pl == 0) {
        yarare = EmAtkLineHitCk(&pos, &pos2, &hit, &hit_n, &attr);
        if (yarare == NULL) {
            Vec tmp;
            ATK_INFO atk;

            tmp.x = 0.0f;
            tmp.y = 1200.0f;
            tmp.z = 400.0f;
            PSMTXMultVec(em->mat, &tmp, &tmp);
            atk = Em3f_gun_atk[1];
            hit2 = EmAtkHitCk2(&atk, &tmp, &tmp);
        }
    }
    if (yarare == NULL && hit2 == 0) {
        Vec ang;
        Vec dir;

        attr = SatMgr.hitCheck(pos, pos2, &hit, &hit_n, 0x400000, 0);
        if (!(attr & 0x1000000)) {
            return 0;
        }
        ang.x = -Vu0Atan2f(hit_n.y, SQRTF(hit_n.x * hit_n.x + hit_n.z * hit_n.z));
        ang.y = Vu0Atan2f(hit_n.x, hit_n.z);
        ang.z = 0.0f;
        PSVECSubtract(&hit, &pos, &dir);
        EspSetGatling(pos, dir);
        SndCall(8, 0x2C, &hit, em->id, 0, em);
        return 0;
    }
    ATK_INFO atk;
    wk->gun_hit_pl = 1;
    VibSetData(DataAdr(pG->core_data, 7), 7, 1);
    QuakeExec(0, 0, 5, 20.0f, 2);
    EmPlBloodSet2(em, &hit, 1, 0xFF, 0xFF);
    atk = Em3f_gun_atk[0];
    if (yarare == NULL) {
        yarare = pPL->dmg_info.yarare;
        atk = Em3f_gun_atk[1];
    }
    EmAtkSetDamagePL(yarare, &atk, &pos, &pos2);
    EstSet(em, -1, NULL, NULL, wk->est_id, 0x2C, 0, 0, em, NULL);
    SndCall(8, 0x2B, &yarare->hit_pos, em->id, 0, em);
    return 1;
}

/* The blow behind the run. 1 = it hits the player, 2 = it catches him. */
static int Em3fJumpHitCk(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    Vec pos;

    if (pG->pl_life <= 0) {
        return 0;
    }
    if (pPL->dmg_info.isDamage()) {
        return 0;
    }
    pos.x = 0.0f;
    pos.y = 1000.0f;
    pos.z = 600.0f;
    PSMTXMultVec(em->mat, &pos, &pos);
    if (wk->pl_ang_abs >= RAD(90.0f) || Em3fHeightCk(em, 0) == 0) {
        if (wk->time >= 23.0f && wk->time < 29.0f && em->r_no[2] == 0xA) {
            ATK_INFO atk;

            Em3fSetTurnAng(em, RAD(6.0f));
            atk = Em3f_jump_atk;
            if (EmAtkHitCk(&atk, &pos, &pos, 0) & 1) {
                cParts* parts = em->getPartsPtr(8);

                VibSetData(DataAdr(pG->core_data, 7), 7, 1);
                QuakeExec(0, 0, 5, 20.0f, 2);
                EmPlBloodSet2(em, &parts->world, 1, 0xFF, 0xFF);
                return 1;
            }
        }
    } else {
        if (wk->time >= 23.0f && wk->time < 29.0f && em->r_no[2] == 0xA) {
            Vec pl_pos;

            Em3fSetTurnAng(em, RAD(6.0f));
            pl_pos = pPL->pos;
            pl_pos.y += 1000.0f;
            if (SQ_DIST(&pos, &pl_pos) < 360000.0f) {
                return 2;
            }
        }
    }
    return 0;
}

/* The motion of a hit is mixed in quickly and taken out again. */
static void Em3fBlendMove(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    if (em->blend_motion != &wk->motion2) {
        return;
    }
    switch (wk->blend_step) {
    case 1:
        em->blend_motion->blend_ratio += 0.5f;
        if (em->blend_motion->blend_ratio >= 1.0f) {
            wk->blend_step = 2;
            em->blend_motion->blend_ratio = 1.0f;
        }
        break;
    case 2:
        em->blend_motion->blend_ratio += -0.1f;
        if (em->blend_motion->blend_ratio <= 0.0f) {
            wk->blend_step = 0;
            em->blend_motion->blend_ratio = 0.0f;
        }
        break;
    default:
        wk->blend_step = 0;
        em->blend_motion->blend_ratio = 0.0f;
        em->blend_motion = NULL;
        break;
    }
}

static void Em3fHeadDamageAdd(cEm3f* em, float damage)
{
    EM3F_WORK* wk = &em->wk;

    wk->head_damage += damage;
}

static void Em3fHeadDamageClear(cEm3f* em)
{
    em->wk.head_damage = 0.0f;
}

/* While its head can be hit: 1 = it has taken enough there. */
static int Em3fHeadDamageCk(cEm3f* em, float damage)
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
        if (yarare->parts_no == 5) {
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

static void Em3fDamageAdd(cEm3f* em, float damage)
{
    EM3F_WORK* wk = &em->wk;

    wk->damage += damage;
}

static void Em3fDamageClear(cEm3f* em)
{
    em->wk.damage = 0.0f;
}

static int Em3fDamageFullCk(cEm3f* em)
{
    float max = 125.0f;

    if (em->wk.damage >= max) {
        return 1;
    }
    return 0;
}

static void Em3fDamageMove(cEm3f* em)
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
static int Em3fDispCk(cEm3f* em)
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

static int Em3fPlAboveCk(cEm3f* em)
{
    if (em->pos.y <= -300.0f && pPL->pos.y >= 2000.0f) {
        return 1;
    }
    return 0;
}

static int Em3fPlBelowCk(cEm3f* em)
{
    if (em->pos.y >= 2000.0f && pPL->pos.y <= -300.0f) {
        return 1;
    }
    return 0;
}

/* 1 = the player is about as high as it is; type: how exactly. */
static int Em3fHeightCk(cEm3f* em, u8 type)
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
static void Em3fPlPosSet(cEm3f* em)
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

static void Em3fSpeedMove(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    if ((wk->flag & 1) && wk->pl_ang_abs <= RAD(60.0f)) {
        Em3fSpeedUp(em, 200.0f, 400.0f);
    } else {
        Em3fSpeedDown(em, 50.0f, 0.0f);
    }
}

static void Em3fSpeedMove2(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    if (((wk->flag & 1) && wk->pl_ang_abs <= RAD(45.0f)) || wk->avoid == 1) {
        Em3fSpeedUp(em, 250.0f, 500.0f);
    } else {
        Em3fSpeedDown(em, 100.0f, 0.0f);
    }
}

static void Em3fSpeedUp(cEm3f* em, float add, float max)
{
    EM3F_WORK* wk = &em->wk;

    wk->speed += add;
    if (wk->speed > max) {
        wk->speed = max;
    }
}

static void Em3fSpeedDown(cEm3f* em, float sub, float min)
{
    EM3F_WORK* wk = &em->wk;

    wk->speed -= sub;
    if (wk->speed < min) {
        wk->speed = min;
    }
}

static void Em3fSpeedClear(cEm3f* em)
{
    em->wk.speed = 0.0f;
}

/* Forward by its speed. */
static void Em3fSpeedPos(cEm3f* em)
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

static void Em3fRangeNear(cEm3f* em)
{
    em->wk.range = 0;
}

static void Em3fRangeMiddle(cEm3f* em)
{
    em->wk.range = 1;
}

/* How near it goes to the player next; with little life it stays closer to him or far away. */
static void Em3fRangeRnd(cEm3f* em)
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

static void Em3fSeClear(cEm3f* em)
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
static int Em3fSeSet(cEm3f* em, u8 no, float frame, u8 flag, u8 kind)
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

static void Em3fSeMove(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    int i;
    u32 handle;

    for (i = 0; i < wk->se_num; i++) {
        if (wk->se_motion[i] && wk->se_motion[i] == em->motion.data) {
            if (wk->se_done[i]) {
                if ((wk->se_flag[i] & 1) && wk->se_frame[i] >= em->motion.frame) {
                    wk->se_done[i] = 0;
                } else {
                    continue;
                }
            }
            if (wk->se_frame[i] <= em->motion.frame) {
                handle = SndCall(8, wk->se_no[i], &em->pos, em->id, 0, em);
                if (wk->se_kind[i] == 1) {
                    wk->se_handle = handle;
                }
                wk->se_done[i] = 1;
            }
        }
    }
}

/* Blood, every second time. */
static void Em3fBloodSet(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    wk->blood_count++;
    if (wk->blood_count & 1) {
        EstSet(em, -1, NULL, NULL, wk->est_id, 0xA, 0, 0, em, NULL);
    }
}

/* Which of the two motions of an attack it takes, and from when to when the player can get out of its way. */
static void Em3fAtkTimeSet(cEm3f* em, float start, float end, u8 type, u8 flag)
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
static float Em3fAtkStartGet(cEm3f* em, float start, float end)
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

static float Em3fAtkStartGet2(cEm3f* em, float start)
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
static int Em3fButtonCk(cEm3f* em)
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
static void Em3fAvoidSet(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;

    wk->avoid = 1;
    if (wk->mode == 0x10) {
        wk->wait = 10.0f;
    }
}

static void Em3fPlPosFix(cEm3f* em)
{
    pPL->setPos(em->pos);
    pPL->setAng(em->ang);
}

static void Em3fPlEmPosSet(cPlayer* pl)
{
    pl->setPos(pl->catch_em->pos);
    pl->setAng(pl->catch_em->ang);
}

static void Em3fActAvoid_00(cEm* em)
{
    SetPlDamage(em, Em3fPlAvoid_00);
    Em3fAvoidSet((cEm3f*)em);
}

static void Em3fPlAvoid_00(cPlayer* pl)
{
    pl->motion_data = pl->catch_em->motion_data;
    pl->dmg_info.set(0, 30);
    switch (pl->r_no[2]) {
    case 0: {
        GameAddPoint(LVADD_11);
        EM3F_WORK* wk = &((cEm3f*)pPL->catch_em)->wk;

        EstSet(pl, -1, NULL, NULL, wk->est_id, 0x26, 0, 0, pl, NULL);
        EstSet(pl, -1, NULL, NULL, wk->est_id, 0x2C, 0, 0, pl, NULL);
        em3fPlSEReset();
        if (Rnd() & 1) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 99), NULL, 5, 0x41, 0);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 99), NULL, 5, 1, 0);
        }
        pl->r_no[2]++;
    }
    case 1:
        if (MotionMove(pPL, NULL)) {
            EndPlDamage();
        }
        break;
    }
    em3fPlSECtrl(Em3f_pl_se_avoid_00);
    pl->motion_data = pl->org_motion_data;
}

static void Em3fActAvoid_01(cEm* em)
{
    SetPlDamage(em, Em3fPlAvoid_01);
    Em3fAvoidSet((cEm3f*)em);
}

static void Em3fPlAvoid_01(cPlayer* pl)
{
    pl->motion_data = pl->catch_em->motion_data;
    pl->dmg_info.set(0, 30);
    switch (pl->r_no[2]) {
    case 0: {
        cEm3f* em = (cEm3f*)pPL->catch_em;
        EM3F_WORK* wk = &em->wk;

        GameAddPoint(LVADD_11);
        EstSet(pl, -1, NULL, NULL, wk->est_id, 0x2C, 0, 0, pl, NULL);
        em3fPlSEReset();
        pl->ang.y += Muku(&pl->pos, &em->pos, pPL->ang.y, PI);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 100), NULL, 5, 1, 0);
        pl->r_no[2]++;
    }
    case 1:
        if (MotionMove(pPL, NULL)) {
            EndPlDamage();
        }
        break;
    }
    em3fPlSECtrl(Em3f_pl_se_avoid_01);
    pl->motion_data = pl->org_motion_data;
}

static void Em3fActAvoid_02(cEm* em)
{
    SetPlDamage(em, Em3fPlAvoid_02);
    Em3fAvoidSet((cEm3f*)em);
}

static void Em3fPlAvoid_02(cPlayer* pl)
{
    pl->motion_data = pl->catch_em->motion_data;
    pl->dmg_info.set(0, 30);
    switch (pl->r_no[2]) {
    case 0: {
        cEm3f* em = (cEm3f*)pPL->catch_em;
        EM3F_WORK* wk = &em->wk;

        GameAddPoint(LVADD_11);
        EstSet(pl, -1, NULL, NULL, wk->est_id, 0x2C, 0, 0, pl, NULL);
        em3fPlSEReset();
        if (wk->mode == 0x14) {
            pl->ang.y += Muku(&pl->pos, &em->pos, pPL->ang.y, PI);
        }
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 101), NULL, 5, 1, 0);
        pl->r_no[2]++;
    }
    case 1:
        if (MotionMove(pPL, NULL)) {
            EndPlDamage();
        }
        break;
    }
    em3fPlSECtrl(Em3f_pl_se_avoid_02);
    pl->motion_data = pl->org_motion_data;
}

static void Em3fActAvoid_03(cEm* em)
{
    SetPlDamage(em, Em3fPlAvoid_03);
    Em3fAvoidSet((cEm3f*)em);
}

static void Em3fPlAvoid_03(cPlayer* pl)
{
    pl->motion_data = pl->catch_em->motion_data;
    pl->dmg_info.set(0, 30);
    switch (pl->r_no[2]) {
    case 0:
        GameAddPoint(LVADD_11);
        EstSet(pl, -1, NULL, NULL, ((cEm3f*)pPL->catch_em)->wk.est_id, 0x2C, 0, 0, pl, NULL);
        em3fPlSEReset();
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 102), NULL, 5, 1, 0);
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pPL, NULL)) {
            EndPlDamage();
        }
        break;
    }
    em3fPlSECtrl(Em3f_pl_se_avoid_03);
    pl->motion_data = pl->org_motion_data;
}

/* He runs up to it and hits what is on its head. */
static void Em3fActCounter(cEm* em)
{
    Vec ang;

    SetPlDamage(em, Em3fPlCounter);
    Em3fSetMode((cEm3f*)em, 0x24, 0);
    ang = em->ang;
    ang.y = GetXZAngle(&em->pos, &pPL->pos);
    em->setAng(ang);
    Em3fAvoidSet((cEm3f*)em);
}

static void Em3fPlCounter(cPlayer* pl)
{
    int end;

    end = 0;
    pl->motion_data = pPL->catch_em->motion_data;
    pl->dmg_info.set(0, 30);
    switch (pl->r_no[2]) {
    case 0:
        GameAddPoint(LVADD_9);
        em3fPlSEReset();
        pl->atari_info.off();
        Em3fPlWepSet(pl);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 106), NULL, 0, 1, 0);
        Em3fPlEmPosSet(pl);
        EstSet(pl, -1, NULL, NULL, ((cEm3f*)pPL->catch_em)->wk.est_id, 0x22, 0, 0, pl, NULL);
        pl->r_no[2]++;
    case 1:
        MotionMove(pl, NULL);
        if (pPL->motion.frame >= 35.0f) {
            pl->atari_info.on();
            pl->r_no[2]++;
        }
        break;
    case 2:
        if (MotionMove(pl, NULL)) {
            end = 1;
        }
        break;
    }
    if (end == 1) {
        pl->atari_info.on();
        EndPlDamage();
        pl->dmg_info.set(0, 30);
        Em3fPlWepDelete(pl);
    }
    em3fPlSECtrl(Em3f_pl_se_counter);
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

static void Em3fPlDamage_00(cPlayer* pl)
{
    pG->status_flag[1] |= 0x8000;
    pl->motion_data = pPL->catch_em->motion_data;
    pl->dmg_info.time = 10;
    switch (pl->r_no[2]) {
    case 0:
        pl->atari_info.off();
        PlSetFace(1);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 107), NULL, 0, 1, 0);
        Em3fPlEmPosSet(pl);
        em3fPlSEReset();
        EstSet(pl, -1, NULL, NULL, ((cEm3f*)pPL->catch_em)->wk.est_id, 0x24, 0, 0, pl, NULL);
        pl->r_no[2] = 0xA;
    case 0xA:
    case 0x14:
    case 0x1E:
        if (*(u16*)pPL->catch_em->r_no == 0x1501) {
            pl->r_no[2] = pl->catch_em->r_no[2];
        }
        if (MotionMove(pl, NULL)) {
            pl->atari_info.on();
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        } else if (pPL->motion.frame >= 35.0f) {
            pl->atari_info.on();
        }
        break;
    }
    em3fPlSECtrl(Em3f_pl_se_damage_00);
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

static void Em3fPlDamage_01(cPlayer* pl)
{
    pG->status_flag[1] |= 0x8000;
    pl->motion_data = pPL->catch_em->motion_data;
    pl->dmg_info.time = 10;
    switch (pl->r_no[2]) {
    case 0:
        pl->atari_info.off();
        PlSetFace(1);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 108), NULL, 0, 1, 0);
        Em3fPlEmPosSet(pl);
        em3fPlSEReset();
        EstSet(pl, -1, NULL, NULL, ((cEm3f*)pPL->catch_em)->wk.est_id, 0x25, 0, 0, pl, NULL);
        pl->r_no[2] = 0xA;
    case 0xA:
    case 0x14:
    case 0x1E:
        MotionMove(pl, NULL);
        pl->r_no[2] = pl->catch_em->r_no[2];
        if (*(u16*)pPL->catch_em->r_no != 0x1601) {
            pl->atari_info.on();
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    }
    em3fPlSECtrl(Em3f_pl_se_damage_01);
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

static void Em3fPlDamage_02(cPlayer* pl)
{
    pG->status_flag[1] |= 0x8000;
    pl->motion_data = pPL->catch_em->motion_data;
    pl->dmg_info.time = 10;
    switch (pl->r_no[2]) {
    case 0:
        pl->atari_info.off();
        PlSetFace(1);
        Em3fPlWepSet(pl);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 103), NULL, 0, 1, 0);
        Em3fPlEmPosSet(pl);
        em3fPlSEReset();
        pl->r_no[2] = 0xA;
    case 0xA:
        MotionMove(pl, NULL);
        pl->r_no[2] = pl->catch_em->r_no[2];
        if (*(u16*)pPL->catch_em->r_no != 0x1801) {
            pl->atari_info.on();
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            Em3fPlWepDelete(pl);
        }
        break;
    }
    em3fPlSECtrl(Em3f_pl_se_damage_02);
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

static void Em3fPlDamage_03(cPlayer* pl)
{
    int end;

    pG->status_flag[1] |= 0x8000;
    pl->motion_data = pPL->catch_em->motion_data;
    pl->dmg_info.time = 2;
    switch (pl->r_no[2]) {
    case 0:
        pl->atari_info.off();
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 104), NULL, 0, 1, 0);
        Em3fPlEmPosSet(pl);
        Em3fPlWepSet(pl);
        EstSet(pl, -1, NULL, NULL, ((cEm3f*)pPL->catch_em)->wk.est_id, 0x20, 0, 0, pl, NULL);
        em3fPlSEReset();
        pl->r_no[2] = 0xA;
    case 0xA:
    case 0x14:
    case 0x1E:
        pl->r_no[2] = pl->catch_em->r_no[2];
        end = 0;
        if (MotionMove(pl, NULL)) {
            end = 1;
        }
        if (*(u16*)pPL->catch_em->r_no != 0x1901) {
            end = 1;
        }
        if (end == 1) {
            pl->atari_info.on();
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            Em3fPlWepDelete(pl);
        }
        break;
    }
    em3fPlSECtrl(Em3f_pl_se_damage_03);
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

static void Em3fPlDamage_04(cPlayer* pl)
{
    pG->status_flag[1] |= 0x8000;
    pl->motion_data = pPL->catch_em->motion_data;
    pl->dmg_info.time = 2;
    switch (pl->r_no[2]) {
    case 0:
        pl->atari_info.off();
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 105), NULL, 0, 1, 0);
        Em3fPlEmPosSet(pl);
        Em3fPlWepSet(pl);
        em3fPlSEReset();
        EstSet(pl, -1, NULL, NULL, ((cEm3f*)pPL->catch_em)->wk.est_id, 0x21, 0, 0, pl, NULL);
        pl->r_no[2] = 0xA;
    case 0xA:
    case 0x14:
        MotionMove(pl, NULL);
        pl->r_no[2] = pl->catch_em->r_no[2];
        if (*(u16*)pPL->catch_em->r_no != 0x1A01) {
            pl->atari_info.on();
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            Em3fPlWepDelete(pl);
        }
        break;
    }
    em3fPlSECtrl(Em3f_pl_se_damage_04);
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

/* Run into by it: he flies until he meets a wall or the ground. */
static void Em3fPlDamage_05(cPlayer* pl)
{
    MOTION_INFO* motion;

    pl->motion_data = pPL->catch_em->motion_data;
    pl->dmg_info.time = 2;
    switch (pl->r_no[2]) {
    case 0:
        PlSetFace(1);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 109), NULL, 0, 1, 0);
        em3fPlSEReset();
        pl->work0 = 1;
        pl->r_no[2]++;
        break;
    case 1:
        if (MotionMove(pl, NULL)) {
            pl->r_no[2]++;
        } else if (pl->work0) {
            pl->work0--;
        } else if (pl->wall_normal.x != 0.0f || pl->wall_normal.y != 0.0f || pl->wall_normal.z != 0.0f) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 110), NULL, 0, 1, 0);
            em3fPlSEReset();
            VibSetData(DataAdr(pG->core_data, 7), 7, 1);
            QuakeExec(0, 0, 5, 20.0f, 2);
            SndCall(8, 0x32, &pl->pos, pPL->catch_em->id, 0, pPL->catch_em);
            pl->r_no[2]++;
        }
        break;
    case 2:
        if (MotionMove(pl, NULL)) {
            if (pG->pl_life > 0) {
                MotionSetCore(pl, &pl->motion, EmMotion(pl, 111), NULL, 0, 1, 0);
                MotionMove(pl, NULL);
                pl->r_no[2]++;
            }
        }
        break;
    case 3:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
        }
        break;
    }
    motion = &pl->motion;
    if (motion->data == EmMotion(pl, 109)) {
        em3fPlSECtrl(Em3f_pl_se_damage_05);
    } else if (motion->data == EmMotion(pl, 110)) {
        em3fPlSECtrl(Em3f_pl_se_damage_06);
    }
    pl->motion_data = pl->org_motion_data;
}

/* The knife in his hand while he counters or gets free. */
static void Em3fPlWepSet(cPlayer* pl)
{
    cParts* parts;

    if (Em3f_pl_wep) {
        return;
    }
    Em3f_pl_wep = (cObjWep*)ObjMgr.cManager<cObj>::create(cObjMgr::ID_WEP);
    if (Em3f_pl_wep) {
        Em3f_pl_wep->modelInit(DataAdr(pl->motion_data, 98), DataAdr(pl->motion_data, 97));
        Em3f_pl_wep->atari_info.flag &= ~0x300;
        Em3f_pl_wep->parts->parent = pPL->getPartsPtr(10);
        Em3f_pl_wep->light_info.init2(1, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 0.0f, 0.0f }, 1);
        Em3f_pl_wep->parent_model = pPL;
        parts = Em3f_pl_wep->getPartsPtr(1);
        parts->ang.x = RAD(-178.0f);
        parts->ang.y = RAD(-27.0f);
        parts->ang.z = RAD(-179.0f);
        Em3fWepLight();
    }
    pl->wep->obj->setDisp(1, 0);
    pl->wep->obj->setDisp(2, 0);
    pl->wep->setTrans(0, 0);
}

static void Em3fPlWepDelete(cPlayer* pl)
{
    if (Em3f_pl_wep) {
        if (pG->pl_type == 2) {
            pPL->setRightHand(1);
        }
        ObjMgr.destroy(Em3f_pl_wep);
        Em3f_pl_wep = NULL;
    }
    pl->wep->obj->setDisp(1, 1);
    pl->wep->obj->setDisp(2, 1);
    pl->wep->setTrans(1, 0);
}

static void Em3fWepLight()
{
    if (pG->pl_type == 2) {
        pPL->setRightHand(11);
    }
}
