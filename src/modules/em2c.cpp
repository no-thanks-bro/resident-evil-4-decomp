#include "include_asm.h"
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em2c.h"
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
#include "esp_call.h"
#include "esp_sub.h"
#include "espgen.h"
#include "est.h"
#include "game.h"
#include "geometry.h"
#include "item.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "obj.h"
#include "obj01.h"
#include "obj08.h"
#include "obj_wep.h"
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
#include "TexRender.h"

/* The functions of this file in their order; Em2c_R1_1B = the state r_no[1] 0x1B. */
void Em2cInit(cEm* em);
static void Em2cDamageCk(cEm2c* em);
static void Em2cDamageCk2(cEm2c* em);
static void Em2cSetInit(cEm2c* em);
static void Em2c_R0_Init(cEm2c* em);
static void Em2c_R0_Move(cEm2c* em);
static void Em2c_R1_ck_none(cEm2c* em);
static void Em2c_R1_00(cEm2c* em);
static void Em2c_R1_01(cEm2c* em);
static void Em2c_R1_02(cEm2c* em);
static void Em2c_R1_03(cEm2c* em);
static void Em2c_R1_04(cEm2c* em);
static void Em2c_R1_05(cEm2c* em);
static void Em2c_R1_06(cEm2c* em);
static void Em2c_R1_07(cEm2c* em);
static void Em2c_R1_08(cEm2c* em);
static void Em2c_R1_09(cEm2c* em);
static void Em2c_R1_0A(cEm2c* em);
static void Em2c_R1_0B(cEm2c* em);
static void Em2c_R1_0C(cEm2c* em);
static void Em2cPlDie_00(cPlayer* pl);
static void Em2c_R1_0D(cEm2c* em);
static void Em2c_R1_0E(cEm2c* em);
static void Em2c_R1_0F(cEm2c* em);
static void Em2c_R1_10(cEm2c* em);
static void Em2c_R1_11(cEm2c* em);
static void Em2c_R1_12(cEm2c* em);
static void Em2c_R1_13(cEm2c* em);
static void Em2c_R1_14(cEm2c* em);
static void Em2c_R1_15(cEm2c* em);
static void Em2c_R1_16(cEm2c* em);
static void Em2c_R1_1B(cEm2c* em);
static void Em2c_R1_17(cEm2c* em);
static void Em2c_R1_18(cEm2c* em);
static void Em2c_R1_19(cEm2c* em);
static void Em2c_R1_1A(cEm2c* em);
static void Em2c_R1_1C(cEm2c* em);
static void Em2c_R1_1D(cEm2c* em);
static void Em2c_R1_1E(cEm2c* em);
static void Em2c_R1_1F(cEm2c* em);
static void Em2c_R1_20(cEm2c* em);
static void Em2c_R1_21(cEm2c* em);
static void Em2c_R1_22(cEm2c* em);
static void Em2c_R1_23(cEm2c* em);
static void Em2c_R1_24(cEm2c* em);
static void Em2c_R1_25(cEm2c* em);
static void Em2c_R0_Damage(cEm2c* em);
static void Em2c_R1_Dm_00(cEm2c* em);
static void Em2c_R1_Dm_01(cEm2c* em);
static void Em2c_R1_Dm_02(cEm2c* em);
static void Em2c_R1_Dm_03(cEm2c* em);
static void Em2c_R1_Dm_04(cEm2c* em);
static void Em2c_R1_Dm_05(cEm2c* em);
static void Em2c_R1_Dm_06(cEm2c* em);
static void Em2cActKick(cEm* em);
static void Em2cPlKick(cPlayer* pl);
static void Em2c_R1_Dm_07(cEm2c* em);
static void Em2c_R1_Dm_08(cEm2c* em);
static void Em2c_R0_Die(cEm2c* em);
static void Em2c_R1_Die_00(cEm2c* em);
static void Em2c_R1_Die_01(cEm2c* em);
static void Em2c_R1_Die_02(cEm2c* em);
static void Em2c_R1_Die_03(cEm2c* em);
static void Em2c_R1_Die_04(cEm2c* em);
static void Em2cRouteCk(cEm2c* em);
static int Em2cGetDmVal(cEm2c* em);
static int Em2cAtkHitCk(cEm2c* em, u32 type, u32 flag);
static void Em2cScaleMove(cEm2c* em);
static bool Em2cAimedCk(cEm2c* em);
static bool Em2cWallMove(cEm2c* em, float rate);
static void Em2cFloorMove(cEm2c* em);
static void Em2cPlHeadBreak();
static float Em2cGetAngle(cEm2c* em, Vec* pos);
static bool Em2cThrowLineCk(cEm2c* em);
static void Em2cDoorShockCk(cEm2c* em);
static void Em2cDoorCk(cEm2c* em);
static void Em2cClothSet(cEm2c* em);
static void Em2cClothMove(cEm2c* em);
static void Em2cFootMove(cEm2c* em);
static void Em2cFootEffSet(cEm2c* em);
static void Em2cHandSeCall(cEm2c* em);
static void Em2cBodySeCall(cEm2c* em);
static bool Em2cFallCk(cEm2c* em);
static bool Em2cSideCk(cEm2c* em);
static bool Em2cBackJumpCk(cEm2c* em);
static bool Em2cCk_00(cEm2c* em);
static bool Em2cCk_01(cEm2c* em);
static void Em2cNeckMove(cEm2c* em);
static void Em2cPlDamage_00(cPlayer* pl);
static void Em2cPlDamage_01(cPlayer* pl);
static void Em2cActAvoid(cEm* em);
static void Em2cPlAvoid(cPlayer* pl);
static void Em2cActAvoid2(cEm* em);
static void Em2cPlAvoid2(cPlayer* pl);
static void Em2cPlActCamera(cEm2c* em);
static void Em2cActAvoid3(cEm* em);
static void Em2cPlAvoid3(cPlayer* pl);
static void Em2cActAvoid4(cEm* em);
static void Em2cPlAvoid4(cPlayer* pl);
static void Em2cAimMotionSet(cEm2c* em, void* mot0, void* mot1, void* mot2, void* mot3, void* mot4, void* mot5, u32 flag);
static void Em2cAimMotionSet2(cEm2c* em, void* mot0, void* mot1, void* mot2, void* mot3, u32 flag);
static void Em2cTexInit(cEm2c* em);
static void Em2cTexBlendSet(cEm2c* em);
static bool Em2cFieldCk(cEm2c* em);
static void Em2cHideOn(cEm2c* em);
static bool Em2cHideCk(cEm2c* em);
static bool Em2cAreaCk(cEm2c* em);
static bool Em2cShutterCk(cEm2c* em);
static void Em2cLiftCk(cEm2c* em);
static void Em2cFindSet(cEm2c* em);
static void Em2cSeMove(cEm2c* em);

typedef void (*Em2cFunc)(cEm2c* em);

/* By r_no[0]. */
static Em2cFunc Em2c_R0_tbl[] = { Em2c_R0_Init, Em2c_R0_Move, Em2c_R0_Damage, Em2c_R0_Die };

/* By r_no[1]: two functions for every state, a check and an action. */
static Em2cFunc Em2c_R1_tbl[] = {
    /* 00 */ Em2c_R1_ck_none, Em2c_R1_00,
    /* 01 */ Em2c_R1_ck_none, Em2c_R1_01,
    /* 02 */ Em2c_R1_ck_none, Em2c_R1_02,
    /* 03 */ Em2c_R1_ck_none, Em2c_R1_03,
    /* 04 */ Em2c_R1_ck_none, Em2c_R1_04,
    /* 05 */ Em2c_R1_ck_none, Em2c_R1_05,
    /* 06 */ Em2c_R1_ck_none, Em2c_R1_06,
    /* 07 */ Em2c_R1_ck_none, Em2c_R1_07,
    /* 08 */ Em2c_R1_ck_none, Em2c_R1_08,
    /* 09 */ Em2c_R1_ck_none, Em2c_R1_09,
    /* 0A */ Em2c_R1_ck_none, Em2c_R1_0A,
    /* 0B */ Em2c_R1_ck_none, Em2c_R1_0B,
    /* 0C */ Em2c_R1_ck_none, Em2c_R1_0C,
    /* 0D */ Em2c_R1_ck_none, Em2c_R1_0D,
    /* 0E */ Em2c_R1_ck_none, Em2c_R1_0E,
    /* 0F */ Em2c_R1_ck_none, Em2c_R1_0F,
    /* 10 */ Em2c_R1_ck_none, Em2c_R1_10,
    /* 11 */ Em2c_R1_ck_none, Em2c_R1_11,
    /* 12 */ Em2c_R1_ck_none, Em2c_R1_12,
    /* 13 */ Em2c_R1_ck_none, Em2c_R1_13,
    /* 14 */ Em2c_R1_ck_none, Em2c_R1_14,
    /* 15 */ Em2c_R1_ck_none, Em2c_R1_15,
    /* 16 */ Em2c_R1_ck_none, Em2c_R1_16,
    /* 17 */ Em2c_R1_ck_none, Em2c_R1_17,
    /* 18 */ Em2c_R1_ck_none, Em2c_R1_18,
    /* 19 */ Em2c_R1_ck_none, Em2c_R1_19,
    /* 1A */ Em2c_R1_ck_none, Em2c_R1_1A,
    /* 1B */ Em2c_R1_ck_none, Em2c_R1_1B,
    /* 1C */ Em2c_R1_ck_none, Em2c_R1_1C,
    /* 1D */ Em2c_R1_ck_none, Em2c_R1_1D,
    /* 1E */ Em2c_R1_ck_none, Em2c_R1_1E,
    /* 1F */ Em2c_R1_ck_none, Em2c_R1_1F,
    /* 20 */ Em2c_R1_ck_none, Em2c_R1_20,
    /* 21 */ Em2c_R1_ck_none, Em2c_R1_21,
    /* 22 */ Em2c_R1_ck_none, Em2c_R1_22,
    /* 23 */ Em2c_R1_ck_none, Em2c_R1_23,
    /* 24 */ Em2c_R1_ck_none, Em2c_R1_24,
    /* 25 */ Em2c_R1_ck_none, Em2c_R1_25,
};

/* The same after a hit. */
static Em2cFunc Em2c_R1_Dm_tbl[] = {
    Em2c_R1_Dm_00, Em2c_R1_Dm_01, Em2c_R1_Dm_02, Em2c_R1_Dm_03, Em2c_R1_Dm_04, Em2c_R1_Dm_05, Em2c_R1_Dm_06, Em2c_R1_Dm_07, Em2c_R1_Dm_08,
};

/* The same for its death. */
static Em2cFunc Em2c_R1_Die_tbl[] = {
    Em2c_R1_Die_00, Em2c_R1_Die_01, Em2c_R1_Die_02, Em2c_R1_Die_03, Em2c_R1_Die_04,
};

/* Which part takes whose place when a motion is mirrored. */
static s16 Em2c_parts_tbl[] = {
      0,   1,   2,   3,   4,   5,  10,  11,  12,  13,   6,   7,   8,   9,  14,  19,
     20,  21,  22,  15,  16,  17,  18,  24,  23,  26,  25,  28,  27,  29,  30,  32,
     31,  35,  36,  33,  34,  43,  44,  45,  46,  47,  48,  37,  38,  39,  40,  41,
     42,  52,  53,  54,  49,  50,  51,  56,  55,  57,  58,  59,  60,  61,  62,  63,
     64,  65,  66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  79,  80,  77,
     78,  82,  81,  84,  83,  85,  87,  86,  88,  90,  89,  91,  92,  93,  94,  95,
     96,  97,  98,  99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111,
    112, 113, 114, 115, 116, 117, 118, 119,
};

/* The blows, by their number (Em2cAtkHitCk). */
static ATK_INFO Em2c_atk[] = {
    { 500.0f, 8, 650, 0, 10 },
    { 500.0f, 8, 650, 0, 10 },
    { 500.0f, 8, 650, 0, 10 },
    { 500.0f, 8, 650, 0, 10 },
    { 500.0f, 8, 650, 0, 10 },
    { 500.0f, 8, 650, 0, 10 },
    { 500.0f, 8, 300, 0, 10 },
    { 500.0f, 8, 650, 0, 10 },
};

/* The parts that are cloth, with the neighbours of each and how much it moves. */
static u8 Em2c_cloth_parts[] = { 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76 };
static u8 Em2c_cloth_left[] = { 255, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75 };
static u8 Em2c_cloth_right[] = { 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 255 };
static float Em2c_cloth_rate[] = {
    0.3f, 0.4f, 0.53f, 0.6f, 0.7f, 0.8f, 0.9f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
};

/* Three areas: a place, the direction and half of the width. */
static Vec Em2c_area_pos[] = { { -21390.0f, 886.0f, -8534.0f }, { -18407.0f, 886.0f, -31718.0f }, { -11984.0f, 886.0f, -74395.0f } };
static float Em2c_area_ang[] = { 1.18f, -1.47f, 2.45f };
static float Em2c_area_width[] = { 5000.0f, 5000.0f, 10000.0f };

/* The two shutters. */
static Vec Em2c_shutter_pos[] = { { -20544.0f, 886.0f, -31480.0f }, { -19194.0f, 886.0f, -7630.0f } };
static float Em2c_shutter_ang[] = { -3.04f, 2.75f };

extern "C" void _prolog()
{
    EmInitFunc = Em2cInit;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em2cInit(cEm* em)
{
    cEm2c* em2c = (cEm2c*)em;

    em = new (em) cEm2c;
    em2c->motion.state |= 0x00800000;
}

static void Em2cDamageCk(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    YARARE_INFO* yarare;
    cParts* parts;
    float ang;
    float dist;
    float y;
    int near;
    int damage;
    bool no_die;

    if (em->hp > 0 && !(wk->flag & 0x100000) && !(wk->flag & 0x800) && !(wk->flag & 0x40) && !em->dmg_info.isDamage()
        && (pG->field_0x1d0[0] & 0x80000000)) {
        Em2cTexBlendSet(em);
        if (wk->flag & 0x200000) {
            em->r_no[0] = 2;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if ((wk->flag & 0x20) && wk->field_0x6a0.y < 0.5f) {
            em->r_no[0] = 2;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if ((wk->flag & 0x10) || (wk->flag & 0x1000)) {
            em->r_no[0] = 2;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (wk->flag & 0x400) {
            em->r_no[0] = 2;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            em->r_no[0] = 2;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    if (em->hp > 0 && !em->dmg_info.isDamage()) {
        switch (DmgMgr.hitCheck(&em->pos, NULL)) {
        case 1:
        case 4:
        case 5:
        case 7:
            if (wk->field_0x674 == 0) {
                wk->field_0x674 = 120;
                wk->field_0x6d4 = 0;
                LifeDownSet2(em, 500, 0, 0);
                if (em->hp <= 0) {
                    EmSetDie(em);
                    EmReserveDropItem(em);
                    if (wk->flag & 0x20) {
                        em->r_no[0] = 3;
                        em->r_no[1] = 4;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else if ((wk->flag & 0x10) || (wk->flag & 0x1000)) {
                        em->r_no[0] = 2;
                        em->r_no[1] = 2;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else if (wk->flag & 0x800) {
                        em->r_no[0] = 3;
                        em->r_no[1] = 2;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else if (wk->flag & 0x400) {
                        em->r_no[0] = 3;
                        em->r_no[1] = 3;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else {
                        em->r_no[0] = 3;
                        em->r_no[1] = 1;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    }
                    return;
                }
                if ((wk->flag & 0x20) && wk->field_0x6a0.y < 0.5f) {
                    if (wk->field_0x690 >= 1000) {
                        wk->field_0x690 = 0;
                        em->r_no[0] = 2;
                        em->r_no[1] = 3;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    }
                    return;
                }
                if ((wk->flag & 0x10) || (wk->flag & 0x1000)) {
                    em->r_no[0] = 2;
                    em->r_no[1] = 2;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                if (wk->flag & 0x400) {
                    em->r_no[0] = 2;
                    em->r_no[1] = 1;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                if (wk->flag & 8) {
                    return;
                }
                if (wk->flag & 0x800) {
                    em->r_no[0] = 2;
                    em->r_no[1] = 7;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 2;
                    em->r_no[1] = 0;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                return;
            }
            break;
        }
    }
    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    if (em->dmg_info.kind == 25 || em->dmg_info.kind == 31 || em->dmg_info.kind == 32) {
        return;
    }
    STA_ON(STATUS_FLAG_22);
    pG->sound_pos = em->pos;
    pG->sound_kind = 0;
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == 16) {
        em->dmg_info.time = 17;
    }
    wk->field_0x6b4 = 0;
    yarare = em->dmg_info.yarare;
    near = 0;
    if (yarare->field_0x30 < 36000000.0f) {
        near = 1;
    }
    ang = ABSF(Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI));
    switch (em->dmg_info.kind) {
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 15:
    case 21:
    case 33:
    case 40:
    case 44:
        if (!(wk->flag & 0x800) && wk->field_0x3f4 < RAD(30.0f) && (wk->flag & 0x40000) && Rnd() % 100 >= 50) {
            em->dmg_info.time = 10;
            y = yarare->field_0x10.y;
            if (em->pos.y > 1700.0f ? y > 1.0f : y > 0.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xD;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 5;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            return;
        }
        break;
    }
    no_die = false;
    if (wk->flag & 0x100000) {
        no_die = true;
    }
    damage = Em2cGetDmVal(em);
    LifeDownSet2(em, damage, 0, no_die);
    wk->field_0x690 += damage;
    if (wk->field_0x6d4) {
        wk->field_0x6d4 -= damage / 6;
        if (wk->field_0x6d4 < 0) {
            wk->field_0x6d4 = 0;
        }
    }
    parts = em->getPartsPtr(0);
    dist = SQ_DIST(&cam->pos, &parts->world);
    switch (em->dmg_info.kind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 14:
    case 17:
    case 21:
    case 38:
    case 43:
        if (wk->flag & 0x800) {
            EmDmBloodSet2(em, 0x24, 8, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, 0x24, 3, 0, 0, 0);
        }
        break;
    case 16:
        if (wk->flag & 0x800) {
            EmDmBloodSet2(em, 0x24, 0x24, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, 0x24, 0x25, 0, 0, 0);
        }
        break;
    case 11:
    case 12:
    case 27:
    case 29:
    case 39:
        if (wk->flag & 0x800) {
            EmDmBloodSet2(em, 0x24, 0x23, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, 0x24, 3, 0, 0, 0);
        }
        break;
    case 7:
    case 8:
    case 33:
        if (near) {
            if (dist < 16000000.0f) {
                if (wk->flag & 0x800) {
                    EmDmBloodSet2(em, 0x24, 0xF, 0, 0, 0);
                } else {
                    EmDmBloodSet2(em, 0x24, 4, 0, 0, 0);
                }
            } else {
                if (wk->flag & 0x800) {
                    EmDmBloodSet2(em, 0x24, 0xF, 0, 0, 0);
                } else {
                    EmDmBloodSet2(em, 0x24, 4, 0, 0, 0);
                }
            }
        } else {
            if (wk->flag & 0x800) {
                EmDmBloodSet2(em, 0x24, 8, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x24, 3, 0, 0, 0);
            }
        }
        break;
    case 23:
    case 42:
        break;
    case 45:
    default:
        if (dist < 16000000.0f) {
            if (wk->flag & 0x800) {
                EmDmBloodSet2(em, 0x24, 0xF, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x24, 4, 0, 0, 0);
            }
        } else {
            if (wk->flag & 0x800) {
                EmDmBloodSet2(em, 0x24, 0xF, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x24, 4, 0, 0, 0);
            }
        }
        break;
    }
    if (wk->flag & 0x800) {
        SndCall(8, 9, &em->pos, em->id, 0, em);
    } else {
        SndCall(8, 6, &em->pos, em->id, 0, em);
    }
    if (wk->flag & 0x400000) {
        if (em->hp <= 0) {
            em->hp = 1;
        }
    }
    if (em->hp <= 0) {
        EmSetDie(em);
        EmReserveDropItem(em);
        if (wk->flag & 0x20) {
            em->r_no[0] = 3;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if ((wk->flag & 0x10) || (wk->flag & 0x1000)) {
            em->r_no[0] = 2;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            switch (em->dmg_info.kind) {
            case 0:
            default:
                if (wk->flag & 0x800) {
                    em->r_no[0] = 3;
                    em->r_no[1] = 2;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else if (wk->flag & 0x400) {
                    em->r_no[0] = 3;
                    em->r_no[1] = 3;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 3;
                    em->r_no[1] = 1;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                break;
            case 7:
            case 8:
            case 33:
                if (wk->flag & 0x800) {
                    em->r_no[0] = 3;
                    em->r_no[1] = 2;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else if (wk->flag & 0x400) {
                    em->r_no[0] = 3;
                    em->r_no[1] = 3;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 3;
                    em->r_no[1] = 1;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                break;
            case 5:
            case 6:
            case 9:
            case 10:
            case 13:
            case 15:
            case 18:
            case 19:
            case 20:
            case 21:
            case 24:
            case 40:
            case 41:
            case 44:
            case 45:
                if (wk->flag & 0x800) {
                    em->r_no[0] = 3;
                    em->r_no[1] = 2;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else if (wk->flag & 0x400) {
                    em->r_no[0] = 3;
                    em->r_no[1] = 3;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 3;
                    em->r_no[1] = 1;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                break;
            }
        }
        return;
    }
    if (wk->flag & 0x8000) {
        return;
    }
    if ((wk->flag & 0x20) && wk->field_0x6a0.y < 0.5f) {
        if (wk->field_0x690 >= 1000) {
            wk->field_0x690 = 0;
            em->r_no[0] = 2;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    if ((wk->flag & 0x10) || (wk->flag & 0x1000)) {
        em->r_no[0] = 2;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x400) {
        if ((wk->flag & 0x800) && wk->field_0x6d4 == 0) {
            return;
        }
        switch (em->dmg_info.kind) {
        default:
            if (!(Rnd() & 3)) {
                em->r_no[0] = 2;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        case 7:
        case 8:
        case 33:
            if (near) {
                em->r_no[0] = 2;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        case 13:
        case 14:
        case 15:
        case 18:
        case 19:
        case 45:
            em->r_no[0] = 2;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        return;
    }
    if (wk->flag & 8) {
        return;
    }
    switch (em->dmg_info.kind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
    case 10:
    case 11:
    case 12:
    case 16:
    case 17:
    case 21:
    case 27:
    case 29:
    case 38:
    case 39:
    case 40:
    case 43:
        if (wk->field_0x690 >= 1000) {
            wk->field_0x690 = 0;
            if (wk->flag & 0x800) {
                em->r_no[0] = 2;
                em->r_no[1] = 7;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 2;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    case 7:
    case 8:
    case 33:
        if (near && wk->field_0x690 >= 1000) {
            wk->field_0x690 = 0;
            if (wk->flag & 0x800) {
                if (Rnd() & 3) {
                    em->r_no[0] = 2;
                    em->r_no[1] = 7;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 2;
                    em->r_no[1] = 8;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            } else {
                em->r_no[0] = 2;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    case 5:
    case 6:
    case 15:
    case 44:
        if (wk->field_0x690 >= 1000) {
            wk->field_0x690 = 0;
            if (wk->flag & 0x800) {
                if (Rnd() & 3) {
                    em->r_no[0] = 2;
                    em->r_no[1] = 7;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 2;
                    em->r_no[1] = 8;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            } else {
                if (ang < RAD(90.0f)) {
                    em->r_no[0] = 2;
                    em->r_no[1] = 4;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 2;
                    em->r_no[1] = 0;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            }
        }
        break;
    case 45:
    default:
        if (wk->flag & 0x800) {
            if (Rnd() & 3) {
                em->r_no[0] = 2;
                em->r_no[1] = 7;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 2;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        } else {
            if (ang < RAD(90.0f)) {
                em->r_no[0] = 2;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 2;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    case 14:
        break;
    case 23:
    case 42:
        if (!(wk->flag & 0x800) && ang < RAD(90.0f)) {
            em->r_no[0] = 2;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case 20:
        if (wk->flag & 0x800) {
            em->r_no[0] = 2;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            em->r_no[0] = 2;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em2cDamageCk2(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    cParts* parts;
    float dist;
    int near;
    int damage;

    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    STA_ON(STATUS_FLAG_22);
    pG->sound_pos = em->pos;
    pG->sound_kind = 0;
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == 16) {
        em->dmg_info.time = 17;
    }
    wk->field_0x6b4 = 0;
    near = 0;
    if (em->dmg_info.yarare->field_0x30 < 36000000.0f) {
        near = 1;
    }
    Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
    damage = Em2cGetDmVal(em);
    LifeDownSet2(em, damage, 0, 1);
    wk->field_0x690 += damage;
    parts = em->getPartsPtr(0);
    dist = SQ_DIST(&cam->pos, &parts->world);
    switch (em->dmg_info.kind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 14:
    case 17:
    case 21:
    case 38:
    case 43:
        if (wk->flag & 0x800) {
            EmDmBloodSet2(em, 0x24, 8, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, 0x24, 3, 0, 0, 0);
        }
        break;
    case 16:
        if (wk->flag & 0x800) {
            EmDmBloodSet2(em, 0x24, 8, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, 0x24, 3, 0, 0, 0);
        }
        break;
    case 11:
    case 12:
    case 27:
    case 29:
    case 39:
        if (wk->flag & 0x800) {
            EmDmBloodSet2(em, 0x24, 8, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, 0x24, 3, 0, 0, 0);
        }
        break;
    case 7:
    case 8:
    case 33:
        if (near) {
            if (dist < 16000000.0f) {
                if (wk->flag & 0x800) {
                    EmDmBloodSet2(em, 0x24, 8, 0, 0, 0);
                } else {
                    EmDmBloodSet2(em, 0x24, 3, 0, 0, 0);
                }
            } else {
                if (wk->flag & 0x800) {
                    EmDmBloodSet2(em, 0x24, 8, 0, 0, 0);
                } else {
                    EmDmBloodSet2(em, 0x24, 3, 0, 0, 0);
                }
            }
        } else {
            if (wk->flag & 0x800) {
                EmDmBloodSet2(em, 0x24, 8, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x24, 3, 0, 0, 0);
            }
        }
        break;
    case 23:
    case 42:
        break;
    case 45:
    default:
        if (dist < 16000000.0f) {
            if (wk->flag & 0x800) {
                EmDmBloodSet2(em, 0x24, 8, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x24, 3, 0, 0, 0);
            }
        } else {
            if (wk->flag & 0x800) {
                EmDmBloodSet2(em, 0x24, 8, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x24, 3, 0, 0, 0);
            }
        }
        break;
    }
    SndCall(8, 6, &em->pos, em->id, 0, em);
}

void cEm2c::move()
{
    cEm2c* em = this;
    EM2C_WORK* wk = &em->wk;
    float dis;
    u16 flag;

    em->motion.state &= ~0x40000000;
    if (em->r_no[0] != 0) {
        switch (em->field_0x11d) {
        case 0:
        default:
            Em2cDamageCk(em);
            break;
        case 1:
            Em2cDamageCk2(em);
            break;
        }
    }
    em->clearStatus(EM_STATUS_3);
    wk->flag &= ~0x7F91FE;
    if (wk->field_0x67c) {
        wk->field_0x67c--;
    }
    if (wk->field_0x680) {
        wk->field_0x680--;
    }
    if (wk->field_0x674) {
        wk->field_0x674--;
    }
    if (wk->field_0x6d4) {
        wk->field_0x6d4--;
    }
    if (wk->field_0x67c == 0 && pPL->dmg_info.isDamage()) {
        wk->field_0x67c = 10;
    }
    if (wk->field_0x6b8) {
        wk->field_0x6b8--;
    }
    if (wk->field_0x6bc) {
        wk->field_0x6bc--;
    }
    if (wk->field_0x688 > 450) {
        wk->flag |= 0x2000;
    } else {
        wk->flag &= ~0x2000;
    }
    Em2cRouteCk(em);
    Em2c_R0_tbl[em->r_no[0]](em);
    if (em->r_no[0] == 0xFF) {
        EmMgr.destroy(em);
        return;
    }
    wk->flag &= ~0x400;
    if (em->motion.field_0xcc & 0x80) {
        wk->flag |= 0x400;
    }
    if (wk->field_0x6a0.y < 0.7f) {
        em->atari_info.set(600.0f, 250.0f, 10);
    } else {
        em->atari_info.set(600.0f, 500.0f, 10);
    }
    Em2cNeckMove(em);
    em->partsWorldCalc();
    Em2cScaleMove(em);
    dis = SQRTF(SQ_DIST_XZ(&em->old_pos, &em->pos));
    flag = em->atari_info.flag;
    if (wk->flag & 0x1000) {
        em->atari_info.offOba();
    }
    EmAtCheck(em);
    em->atari_info.move();
    if (wk->flag & 0x60) {
        em->atari_info.set(180.0f, 500.0f, 5);
        if (!(wk->flag & 0x20)) {
            SatMgr.checkAir(em, 0x980800);
        }
    } else {
        em->atari_info.set(600.0f, 500.0f, 5);
        SatMgr.check(em, 0);
    }
    em->atari_info.flag = flag;
    if (SQRTF(SQ_DIST_XZ(&em->pos, &em->old_pos)) < dis * 0.5f) {
        wk->field_0x68c++;
    } else {
        wk->field_0x68c = 0;
    }
    Em2cClothMove(em);
    Em2cFootMove(em);
    if ((wk->flag & 0x800) && em->hp > 0) {
        if (wk->field_0x678) {
            wk->field_0x678--;
        } else {
            wk->field_0x678 = 8;
            EstSet(em, -1, NULL, NULL, 0x24, 5, 0, 0, em, NULL);
        }
    }
    Em2cSeMove(em);
}

static void Em2cSetInit(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag = 0;
    wk->field_0x67c = 0;
    wk->field_0x680 = 0;
    wk->field_0x694 = 1.0f;
    wk->field_0x640.x = 0.0f;
    wk->field_0x640.y = 0.0f;
    wk->field_0x640.z = 0.0f;
    wk->field_0x6a0.x = 0.0f;
    wk->field_0x6a0.y = 1.0f;
    wk->field_0x6a0.z = 0.0f;
    wk->field_0x66c = (u8)(Rnd() % 90) + 90;
    wk->field_0x670 = 0;
    wk->field_0x690 = 0;
    wk->field_0x688 = 0;
    wk->field_0x6b4 = 0;
    wk->field_0x828 = 5;
    wk->field_0x674 = 0;
    wk->field_0x6d0 = 0.0f;
    wk->field_0x6b8 = 0;
    wk->field_0x678 = 0;
    wk->field_0x6bc = 0;
    wk->field_0x6d8 = NULL;
    wk->field_0x820 = 29;
    wk->field_0x460 = em->pos;
    em->setStatus(EM_STATUS_5);
    switch (em->field_0x11d) {
    case 0:
    default:
        switch (em->field_0x4bd) {
        case 0:
        default:
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 0, 5, 0);
            break;
        case 1:
            em->atari_info.off();
            em->r_no[0] = 1;
            em->r_no[1] = 0x21;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            MotionSetCore(em, &em->motion, EmMotion(em, 73), NULL, 0, 5, 0);
            break;
        case 2:
            em->atari_info.off();
            em->r_no[0] = 1;
            em->r_no[1] = 0x23;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            MotionSetCore(em, &em->motion, EmMotion(em, 73), NULL, 0, 5, 0);
            break;
        }
        break;
    case 1:
        em->atari_info.off();
        switch (em->field_0x4bd) {
        case 0:
        default:
            em->r_no[0] = 1;
            em->r_no[1] = 0x24;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        case 3:
            em->r_no[0] = 1;
            em->r_no[1] = 0x25;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 135), NULL, 0, 5, 0);
        break;
    }
}

static void Em2c_R0_Init(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    em->field_0x157 = 5;
    switch (em->field_0x11d) {
    case 0:
    default:
        if (em->modelInit(DataAdr(em->field_0x480, 5), DataAdr(em->field_0x480, 6)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    case 1:
        if (em->modelInit(DataAdr(em->field_0x480, 134), DataAdr(em->field_0x480, 6)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    }
    EspDataLoad(DataAdr(em->field_0x480, 4), 0x24, (ESP_DATALOAD_FLG)0);
    wk->ctrl12 = GetCtrlCtrl12();
    Em2cTexInit(em);
    em->field_0x314 = (s32)Em2c_parts_tbl;
    em->motion.field_0xe4 = (ATTACH_CAMERA*)mem_alloc(0xD0, NULL, 0, true, 13, 16);
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 2);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 600.0f, 500.0f, 500.0f, 1000.0f, 1, 0x2000, 10);
    em->state.setFlag(1);
    switch (em->field_0x11d) {
    case 0:
    default:
        YarareInit(em, 0.0f, -50.0f, 0.0f, 190.0f, 100.0f, 6, 1);
        YarareAdd(em, &wk->field_0x30, 0.0f, 0.0f, 0.0f, 240.0f, 50.0f, 2, 1);
        YarareAdd(em, &wk->field_0x70, 0.0f, 0.0f, 0.0f, 240.0f, 200.0f, 3, 1);
        YarareAdd(em, &wk->field_0xb0, 0.0f, 0.0f, 0.0f, 220.0f, 50.0f, 4, 1);
        YarareAdd(em, &wk->field_0xf0, -400.0f, 0.0f, 0.0f, 140.0f, 400.0f, 8, 3);
        YarareAdd(em, &wk->field_0x130, -400.0f, 0.0f, 0.0f, 110.0f, 500.0f, 9, 3);
        YarareAdd(em, &wk->field_0x170, 0.0f, 0.0f, 0.0f, 140.0f, 400.0f, 12, 3);
        YarareAdd(em, &wk->field_0x1b0, 0.0f, 0.0f, 0.0f, 110.0f, 500.0f, 13, 3);
        YarareAdd(em, &wk->field_0x1f0, 0.0f, -500.0f, 0.0f, 150.0f, 500.0f, 16, 1);
        YarareAdd(em, &wk->field_0x230, 0.0f, -600.0f, 0.0f, 120.0f, 600.0f, 17, 1);
        YarareAdd(em, &wk->field_0x270, 0.0f, -500.0f, 0.0f, 150.0f, 500.0f, 20, 1);
        YarareAdd(em, &wk->field_0x2b0, 0.0f, -600.0f, 0.0f, 120.0f, 600.0f, 21, 1);
        YarareAdd(em, &wk->field_0x2f0, 0.0f, 0.0f, 0.0f, 190.0f, 50.0f, 30, 1);
        YarareAdd(em, &wk->field_0x330, 0.0f, 0.0f, 0.0f, 190.0f, 50.0f, 31, 1);
        break;
    case 1:
        YarareInit(em, 0.0f, 0.0f, 0.0f, 100.0f, 100.0f, 1, 1);
        break;
    }
    em->target_kind = 0;
    em->target.x = 0.0f;
    em->target.y = 0.0f;
    em->target.z = 0.0f;
    Em2cClothSet(em);
    wk->field_0x827 = EspPullCoreKind();
    wk->field_0x826 = EspPullCoreKind();
    switch (em->field_0x11d) {
    case 0:
    default:
        EstSet(em, -1, NULL, NULL, 0x24, 1, 0, wk->field_0x827, em, NULL);
        EstSet(em, -1, NULL, NULL, 0x24, 6, 0, wk->field_0x827, em, NULL);
        break;
    case 1:
        break;
    }
    wk->field_0x470 = em->pos;
    wk->field_0x480 = em->ang;
    Em2cSetInit(em);
    MotionMove(em, NULL);
    Em2c_R0_Move(em);
}

static void Em2c_R0_Move(cEm2c* em)
{
    Em2c_R1_tbl[em->r_no[1] * 2](em);
    Em2c_R1_tbl[em->r_no[1] * 2 + 1](em);
}

static void Em2c_R1_ck_none(cEm2c* em)
{
}

static void Em2c_R1_00(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 0x40180;
    switch (em->r_no[2]) {
    case 0:
        if (em->motion.flag & 0x40) {
            MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 30, 0x45, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 30, 5, 0);
        }
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (pG->pl_life <= 0) {
            break;
        }
        if (wk->field_0x3f4 > RAD(90.0f) && pG->rank >= 4) {
            wk->field_0x67c = 0;
        }
        if (em->pl_dist > 25000000.0f && pG->rank >= 4) {
            wk->field_0x67c = 0;
        }
        if (em->dmg_info.isDamage() && pG->rank >= 2) {
            wk->field_0x67c = 0;
        }
        if (wk->field_0x67c) {
            break;
        }
        if (Em2cShutterCk(em)) {
            break;
        }
        if (wk->field_0x404 > RAD(120.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (wk->flag & 0x800) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x18;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (em->pl_dist > 25000000.0f && Rnd() % 10 >= 8 && pG->room_no == 0x221
                   && ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI)) > RAD(90.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if ((Rnd() & 1) && wk->field_0x404 < RAD(30.0f) && wk->field_0x6b8 == 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (Em2cAimedCk(em)) {
        wk->field_0x6b0++;
        if (wk->field_0x6b0 > 5) {
            if (Rnd() % 3 == 0 && Em2cBackJumpCk(em)) {
                return;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    } else {
        wk->field_0x6b0 = 0;
    }
    if (Em2cFallCk(em)) {
        return;
    }
    Em2cFindSet(em);
}

static void Em2c_R1_01(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec pos;
    float dir;
    float turn;
    float ang;
    float max;

    wk->flag |= 0x40100;
    switch (em->r_no[2]) {
    case 0:
        if (em->motion.flag & 0x40) {
            wk->field_0x70c = 11;
        } else {
            wk->field_0x70c = 32;
        }
        wk->field_0x800 = (s32)EmMotion(em, 8);
        wk->field_0x804 = (s32)EmMotion(em, 14);
        wk->field_0x808 = (s32)EmMotion(em, 13);
        wk->field_0x80c = (s32)EmMotion(em, 9);
        wk->field_0x810 = 0;
        wk->field_0x814 = 0;
        wk->field_0x818 = 5;
        wk->field_0x708 = 5;
        wk->field_0x704 = 0.0f;
        em->r_no[2]++;
    case 1:
        dir = Muku(&em->pos, &wk->field_0x440, em->ang.y, PI);
        if (dir > RAD(45.0f)) {
            dir = RAD(45.0f);
        }
        if (dir < -RAD(45.0f)) {
            dir = -RAD(45.0f);
        }
        turn = dir * (255.0f / RAD(45.0f));
        wk->field_0x704 = wk->field_0x704 * 0.8f + turn * 0.2f;
        em->ang.y += wk->field_0x704 * (1.0f / 255.0f) * RAD(2.8125f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em2cAimMotionSet(em, (void*)wk->field_0x800, (void*)wk->field_0x804, (void*)wk->field_0x808, (void*)wk->field_0x80c, NULL, NULL, wk->field_0x818);
        MotionMove(em, NULL);
        break;
    }
    Em2cDoorShockCk(em);
    if (Em2cCk_00(em)) {
        return;
    }
    if (Em2cCk_01(em)) {
        return;
    }
    if (Em2cAimedCk(em)) {
        wk->field_0x6b0++;
        if (wk->field_0x6b0 > 5) {
            switch (pG->field_0x7ee2) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 16:
            case 17:
            case 38:
            case 43:
                if (Rnd() % 10 >= 9) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 7;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                break;
            }
            if (Rnd() % 3 == 0 && Em2cBackJumpCk(em)) {
                return;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    } else {
        wk->field_0x6b0 = 0;
    }
    if (wk->field_0x67c) {
        if (em->pl_dist < 2250000.0f && wk->field_0x3f4 < RAD(45.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    if (wk->flag & 1) {
        ang = ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI));
        max = 12250000.0f;
        if (ang > RAD(90.0f)) {
            max = 1690000.0f;
        }
        if (em->pl_dist < max && wk->field_0x3f4 < RAD(30.0f)) {
            if (pPL->r_no[0] != 0 && pPL->r_no[1] != 6 && ItemMgr.bulletNumCurrent() == 0 && Rnd() % 10 >= 5
                && !(wk->flag & 0x800)) {
                em->r_no[0] = 1;
                em->r_no[1] = 7;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (ang > RAD(90.0f)) {
                GetPlPos(&pos, 20.0f, NULL);
                if (SQ_DIST_XZ(&em->pos, &pos) < 6250000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 9;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xA;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            } else if (em->pl_dist < 6250000.0f && ang < RAD(90.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (Rnd() % 10 >= 8 && ang < RAD(70.0f)) {
                if (Rnd() % 10 >= 9) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 7;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 8;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            } else {
                switch ((u8)(Rnd() % 3)) {
                default:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xB;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 1:
                    if (ang < RAD(90.0f)) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0xC;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    }
                case 2:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xA;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            return;
        }
    }
    if (em->pl_dist < 1440000.0f && ABSF(em->field_0x10[3][1] - pPL->pos.y) < 500.0f && wk->field_0x3f4 > RAD(60.0f)
        && wk->field_0x3f4 < RAD(110.0f)) {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 1.0f;
        PSMTXMultVecSR(em->field_0x10, &pos, &pos);
        em->ang.y = Vu0Atan2f(pos.x, pos.z);
        em->r_no[0] = 1;
        em->r_no[1] = 6;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (Em2cShutterCk(em)) {
        return;
    }
    if (wk->field_0x40c > 10000.0f) {
        if (wk->field_0x6b8 == 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    } else if (wk->field_0x6b8 == 0 && (wk->flag & 1) && wk->field_0x40c > 5000.0f) {
        em->r_no[0] = 1;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    wk->field_0x688++;
    if (Em2cFallCk(em)) {
        return;
    }
    if (wk->field_0x68c > 30) {
        em->r_no[0] = 1;
        em->r_no[1] = 5;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em2cFindSet(em);
}

static void Em2c_R1_02(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec pos;
    float ang;
    float max;

    wk->flag |= 0x180;
    switch (em->r_no[2]) {
    case 0:
        if (em->motion.flag & 0x40) {
            wk->field_0x70c = 8;
        } else {
            wk->field_0x70c = 0;
        }
        wk->field_0x800 = (s32)EmMotion(em, 10);
        wk->field_0x804 = (s32)EmMotion(em, 12);
        wk->field_0x80c = (s32)EmMotion(em, 11);
        wk->field_0x810 = 0;
        wk->field_0x818 = 5;
        wk->field_0x708 = 5;
        wk->field_0x704 = 0.0f;
        if (em->pl_dist > 25000000.0f) {
            wk->field_0x704 = 255.0f;
        }
        wk->field_0x4 = 15;
        wk->field_0x8 = 0;
        wk->field_0x6b8 = 150;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->field_0x420, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (wk->field_0x8 % 6 == 0) {
            EstSet(em, -1, NULL, NULL, 0x24, 0xE, 0, wk->field_0x826, em, NULL);
        }
        if (em->pl_dist > 25000000.0f && pG->rank >= 2) {
            wk->field_0x704 += 16.0f;
            if (wk->field_0x704 > 255.0f) {
                wk->field_0x704 = 255.0f;
            }
        } else {
            wk->field_0x704 -= 16.0f;
            if (wk->field_0x704 < 0.0f) {
                wk->field_0x704 = 0.0f;
            }
        }
        Em2cAimMotionSet2(em, (void*)wk->field_0x800, (void*)wk->field_0x804, (void*)wk->field_0x80c, NULL, wk->field_0x818);
        if (MotionMove(em, NULL)) {
            if (wk->field_0x4 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            wk->field_0x4--;
        }
        wk->field_0x8++;
        break;
    }
    Em2cDoorShockCk(em);
    if (Em2cCk_00(em)) {
        return;
    }
    if (Em2cCk_01(em)) {
        return;
    }
    if (Em2cAimedCk(em)) {
        wk->field_0x6b0++;
        if (wk->field_0x6b0 > 5) {
            if (Rnd() % 10 >= 6) {
                em->r_no[0] = 1;
                em->r_no[1] = 5;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
            wk->field_0x6b0 = 0;
        }
    } else {
        wk->field_0x6b0 = 0;
    }
    if (wk->flag & 1) {
        ang = ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI));
        max = 12250000.0f;
        if (ang > RAD(90.0f)) {
            max = 1690000.0f;
        }
        if (em->pl_dist < max && wk->field_0x3f4 < RAD(30.0f)) {
            if (pPL->r_no[0] != 0 && pPL->r_no[1] != 6 && ItemMgr.bulletNumCurrent() == 0 && Rnd() % 10 >= 5
                && !(wk->flag & 0x800)) {
                em->r_no[0] = 1;
                em->r_no[1] = 7;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (ang > RAD(90.0f)) {
                GetPlPos(&pos, 20.0f, NULL);
                if (SQ_DIST_XZ(&em->pos, &pos) < 6250000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 9;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xA;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            } else if (em->pl_dist < 6250000.0f && ang < RAD(90.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (Rnd() % 10 >= 8 && ang < RAD(70.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                switch ((u8)(Rnd() % 3)) {
                default:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xB;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 1:
                    if (ang < RAD(90.0f)) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0xC;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    }
                case 2:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xA;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            return;
        }
    }
    if (em->pl_dist < 1440000.0f && ABSF(em->field_0x10[3][1] - pPL->pos.y) < 500.0f && wk->field_0x3f4 > RAD(60.0f)
        && wk->field_0x3f4 < RAD(110.0f)) {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 1.0f;
        PSMTXMultVecSR(em->field_0x10, &pos, &pos);
        em->ang.y = Vu0Atan2f(pos.x, pos.z);
        em->r_no[0] = 1;
        em->r_no[1] = 6;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    wk->field_0x688++;
    if (Em2cFallCk(em)) {
        return;
    }
    if (wk->field_0x68c > 30) {
        em->r_no[0] = 1;
        em->r_no[1] = 5;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em2cFindSet(em);
}

static void Em2c_R1_03(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    float ang;

    wk->flag |= 0x100;
    switch (em->r_no[2]) {
    case 0:
        if (wk->flag & 0x800) {
            if (em->motion.flag & 0x40) {
                MotionSetCore(em, &em->motion, EmMotion(em, 52), EmMotion(em, 53), 5, 0x41, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 52), EmMotion(em, 53), 5, 1, 0);
            }
        } else {
            if (em->motion.flag & 0x40) {
                MotionSetCore(em, &em->motion, EmMotion(em, 19), EmMotion(em, 20), 5, 0x41, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 19), EmMotion(em, 20), 5, 1, 0);
            }
        }
        wk->field_0x14 = em->ang.y + PI;
        wk->field_0x4 = 60;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 0x10) {
            ang = Muku(&em->pos, &wk->field_0x440, wk->field_0x14, RAD(5.625f));
            wk->field_0x14 += ang;
            wk->field_0x14 = LIMIT_ANGLE(wk->field_0x14);
            em->ang.y += ang;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (Em2cShutterCk(em)) {
                break;
            }
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->flag & 0x800) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x18;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (em->pl_dist > 25000000.0f && Rnd() % 10 >= 8 && pG->room_no == 0x221
                       && ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI)) > RAD(90.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x12;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if ((Rnd() & 1) && wk->field_0x404 < RAD(30.0f) && wk->field_0x6b8 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    if (Em2cFallCk(em)) {
        return;
    }
    Em2cFindSet(em);
}

static void Em2c_R1_04(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 0x180;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 30, 5, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->pl_dist < 100000000.0f) {
            em->r_no[2]++;
        }
        break;
    case 2:
        if (Muku(&em->pos, &pPL->pos, em->ang.y, PI) < 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 15), EmMotion(em, 16), 5, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 15), EmMotion(em, 16), 5, 1, 0);
        }
        EstSet(em, -1, NULL, NULL, 0x24, 9, 0, wk->field_0x826, em, NULL);
        SndCall(8, 0x40, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (Rnd() & 1) {
                if (wk->field_0x404 < RAD(30.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 2;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 1;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em2c_R1_05(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec from;
    Vec to;
    float ang;
    float max;
    int side;

    wk->flag |= 0x180;
    switch (em->r_no[2]) {
    case 0:
        side = Rnd() & 1;
        from.x = 0.0f;
        from.y = 500.0f;
        from.z = 0.0f;
        to.x = 2000.0f;
        to.y = 500.0f;
        to.z = 0.0f;
        PSMTXMultVec(em->field_0x10, &from, &from);
        PSMTXMultVec(em->field_0x10, &to, &to);
        if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0x383830)) {
            side = 1;
        }
        from.x = 0.0f;
        from.y = 500.0f;
        from.z = 0.0f;
        to.x = -2000.0f;
        to.y = 500.0f;
        to.z = 0.0f;
        PSMTXMultVec(em->field_0x10, &from, &from);
        PSMTXMultVec(em->field_0x10, &to, &to);
        if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0x383830)) {
            side = 0;
        }
        if (side) {
            MotionSetCore(em, &em->motion, EmMotion(em, 15), EmMotion(em, 16), 5, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 15), EmMotion(em, 16), 5, 1, 0);
        }
        EstSet(em, -1, NULL, NULL, 0x24, 9, 0, wk->field_0x826, em, NULL);
        SndStop(wk->field_0x81c, 0);
        wk->field_0x820 = 2;
        SndCall(8, 0x40, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        if ((wk->flag & 1) && wk->field_0x3f4 < RAD(30.0f)) {
            em->ang.y += Muku(&em->pos, &wk->field_0x420, em->ang.y, RAD(5.625f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if ((Rnd() & 1) && wk->field_0x404 < RAD(30.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if ((em->motion.field_0xcc & 4) && (wk->flag & 1)) {
            ang = ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI));
            max = 12250000.0f;
            if (ang > RAD(90.0f)) {
                max = 4000000.0f;
            }
            if (em->pl_dist < max && wk->field_0x3f4 < RAD(30.0f)) {
                if (pPL->r_no[0] != 0 && pPL->r_no[1] != 6 && ItemMgr.bulletNumCurrent() == 0 && Rnd() % 10 >= 5
                    && !(wk->flag & 0x800)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 7;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else if (em->pl_dist < 6250000.0f && ang < RAD(90.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 9;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else if (Rnd() % 10 >= 8 && ang < RAD(70.0f)) {
                    if (Rnd() % 10 >= 9) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 7;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else {
                        em->r_no[0] = 1;
                        em->r_no[1] = 8;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    }
                } else {
                    switch ((u8)(Rnd() % 3)) {
                    default:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0xB;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    case 1:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0xC;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    case 2:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0xA;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    }
                }
                break;
            }
            if ((Rnd() & 1) && wk->field_0x404 < RAD(30.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em2c_R1_06(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 0x80;
    if (em->r_no[3] == 0) {
        wk->flag |= 0x100;
    }
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 39), EmMotion(em, 40), 5, 1, 0);
        EstSet(em, -1, NULL, NULL, 0x24, 0x2B, 0, 0, em, NULL);
        wk->field_0x4 = 10;
        em->r_no[2]++;
    case 1:
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &wk->field_0x420, em->ang.y, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (Em2cShutterCk(em)) {
                break;
            }
            if (em->pl_dist > 25000000.0f && Rnd() % 10 >= 6 && pG->room_no == 0x221
                       && ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI)) > RAD(90.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x12;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (pPL->r_no[0] != 0 && pPL->r_no[1] != 6 && ItemMgr.bulletNumCurrent() == 0 && Rnd() % 10 >= 5
                    && !(wk->flag & 0x800)) {
                em->r_no[0] = 1;
                em->r_no[1] = 7;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em2c_R1_07(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    float ang;
    float max;

    wk->flag |= 0x10000;
    wk->flag |= 0x40000;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 68), NULL, 5, 1, 0);
        wk->field_0x690 = 0;
        wk->field_0x4 = 20;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(9.0f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            if (wk->flag & 1) {
                ang = ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI));
                max = 12250000.0f;
                if (ang > RAD(90.0f)) {
                    max = 4000000.0f;
                }
                if (em->pl_dist < max && wk->field_0x3f4 < RAD(30.0f)) {
                    if (em->pl_dist < 6250000.0f && ang < RAD(90.0f)) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 9;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else {
                        switch ((u8)(Rnd() % 3)) {
                        default:
                            em->r_no[0] = 1;
                            em->r_no[1] = 0xB;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                            break;
                        case 1:
                            em->r_no[0] = 1;
                            em->r_no[1] = 0xC;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                            break;
                        case 2:
                            em->r_no[0] = 1;
                            em->r_no[1] = 0xA;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                            break;
                        }
                    }
                    break;
                }
            }
            if ((Rnd() & 1) && wk->field_0x404 < RAD(30.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xd4 > 24.7f && em->motion.field_0xd4 < 25.3f) {
            SndCall(8, 0x45, &em->pos, em->id, 0, em);
        }
        break;
    }
}

static void Em2c_R1_08(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 0x10000;
    wk->flag |= 0x40000;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 37), EmMotion(em, 38), 5, 1, 0);
        wk->field_0x4 = 20;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(9.0f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            if (wk->flag & 1) {
                float ang = ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI));
                float max = 12250000.0f;
                if (ang > RAD(90.0f)) {
                    max = 4000000.0f;
                }
                if (em->pl_dist < max && wk->field_0x3f4 < RAD(30.0f)) {
                    if (em->pl_dist < 6250000.0f && ang < RAD(90.0f)) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 9;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else {
                        switch ((u8)(Rnd() % 3)) {
                        default:
                            em->r_no[0] = 1;
                            em->r_no[1] = 0xB;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                            break;
                        case 1:
                            em->r_no[0] = 1;
                            em->r_no[1] = 0xC;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                            break;
                        case 2:
                            em->r_no[0] = 1;
                            em->r_no[1] = 0xA;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                            break;
                        }
                    }
                    break;
                }
            }
            if ((Rnd() & 1) && wk->field_0x404 < RAD(30.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if ((em->motion.field_0xcc & 4) && (Rnd() & 1) && pG->rank >= 4) {
            if (wk->flag & 1) {
                float ang = ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI));
                float max = 12250000.0f;
                if (ang > RAD(90.0f)) {
                    max = 4000000.0f;
                }
                if (em->pl_dist < max && wk->field_0x3f4 < RAD(30.0f)) {
                    if (em->pl_dist < 6250000.0f && ang < RAD(90.0f)) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 9;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else {
                        switch ((u8)(Rnd() % 3)) {
                        default:
                            em->r_no[0] = 1;
                            em->r_no[1] = 0xB;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                            break;
                        case 1:
                            em->r_no[0] = 1;
                            em->r_no[1] = 0xC;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                            break;
                        case 2:
                            em->r_no[0] = 1;
                            em->r_no[1] = 0xA;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                            break;
                        }
                    }
                    break;
                }
            }
            if ((Rnd() & 1) && wk->field_0x404 < RAD(30.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em2c_R1_09(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 0x10080;
    switch (em->r_no[2]) {
    case 0:
        if (wk->field_0x3f0 < 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 21), EmMotion(em, 22), 10, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 21), EmMotion(em, 22), 10, 0x41, 0);
        }
        if (Rnd() & 1) {
            wk->field_0x690 = 1000;
        } else {
            wk->field_0x690 = 0;
        }
        EstSet(em, -1, NULL, NULL, 0x24, 2, 0, 0, em, NULL);
        EstSet(em, -1, NULL, NULL, 0x24, 0x10, 0, 0, em, NULL);
        wk->field_0x688 = 0;
        wk->field_0x4 = 15;
        wk->field_0x823 = 0;
        em->field_0x4ac &= ~4;
        em->r_no[2]++;
    case 1:
        if (em->r_no[3] == 0 && wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(9.0f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x823 == 0) {
                GameAddPoint(LVADD_11);
            }
            wk->field_0x690 = 0;
            wk->field_0x67c = 5;
            if (wk->field_0x823 && em->pl_dist < 4000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0x823 && pG->room_no == 0x221) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x12;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 1) {
            Em2cDoorCk(em);
            if (em->motion.flag & 0x40) {
                Em2cAtkHitCk(em, 0, 11);
                Em2cAtkHitCk(em, 0, 12);
                Em2cAtkHitCk(em, 0, 13);
            } else {
                Em2cAtkHitCk(em, 0, 7);
                Em2cAtkHitCk(em, 0, 8);
                Em2cAtkHitCk(em, 0, 9);
            }
        }
        break;
    }
}

static void Em2c_R1_0A(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 0x10080;
    switch (em->r_no[2]) {
    case 0:
        if (wk->field_0x3f0 < 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 23), EmMotion(em, 24), 10, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 23), EmMotion(em, 24), 10, 0x41, 0);
        }
        if (Rnd() & 1) {
            wk->field_0x690 = 1000;
        } else {
            wk->field_0x690 = 0;
        }
        EstSet(em, -1, NULL, NULL, 0x24, 2, 0, 0, em, NULL);
        EstSet(em, -1, NULL, NULL, 0x24, 0x14, 0, wk->field_0x826, em, NULL);
        wk->field_0x688 = 0;
        wk->field_0x4 = 3;
        wk->field_0x8 = 25;
        wk->field_0xc = 5;
        wk->field_0x823 = 0;
        em->field_0x4ac &= ~4;
        em->r_no[2]++;
    case 1:
        if (wk->field_0xc) {
            wk->field_0xc--;
        } else if (wk->field_0x8 && wk->field_0x823 == 0) {
            wk->field_0x8--;
            if (ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI)) < RAD(60.0f)) {
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em2cActAvoid2, em, 1, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
            } else {
                ActBtn.set((ACTION_TYPE)0x13, (SCE_PRIORITY)0xB, (void*)Em2cActAvoid, em, 1, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
            }
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(9.0f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x823 == 0) {
                GameAddPoint(LVADD_11);
            }
            wk->field_0x690 = 0;
            wk->field_0x67c = 5;
            if (wk->field_0x823 && em->pl_dist < 4000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0x823 && pG->room_no == 0x221) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x12;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 1) {
            if (em->motion.flag & 0x40) {
                Em2cAtkHitCk(em, 1, 11);
                Em2cAtkHitCk(em, 1, 12);
                Em2cAtkHitCk(em, 1, 13);
            } else {
                Em2cAtkHitCk(em, 1, 7);
                Em2cAtkHitCk(em, 1, 8);
                Em2cAtkHitCk(em, 1, 9);
            }
        }
        break;
    }
}

static void Em2c_R1_0B(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 0x10080;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 25), EmMotion(em, 26), 10, 1, 0);
        EstSet(em, -1, NULL, NULL, 0x24, 0x14, 0, wk->field_0x826, em, NULL);
        if (Rnd() & 1) {
            wk->field_0x690 = 1000;
        } else {
            wk->field_0x690 = 0;
        }
        EstSet(em, -1, NULL, NULL, 0x24, 2, 0, 0, em, NULL);
        wk->field_0x688 = 0;
        wk->field_0x4 = 15;
        wk->field_0x8 = 25;
        wk->field_0xc = 5;
        wk->field_0x823 = 0;
        em->field_0x4ac &= ~4;
        em->r_no[2]++;
    case 1:
        if (wk->field_0xc) {
            wk->field_0xc--;
        } else if (wk->field_0x8 && wk->field_0x823 == 0) {
            wk->field_0x8--;
            ActBtn.set((ACTION_TYPE)0x13, (SCE_PRIORITY)0xB, (void*)Em2cActAvoid, em, 1, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x823 == 0) {
                GameAddPoint(LVADD_11);
            }
            wk->field_0x690 = 0;
            wk->field_0x67c = 5;
            if (wk->field_0x823 && em->pl_dist < 4000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0x823 && pG->room_no == 0x221) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x12;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 1) {
            if (em->motion.flag & 0x40) {
                Em2cAtkHitCk(em, 2, 11);
                Em2cAtkHitCk(em, 2, 12);
                Em2cAtkHitCk(em, 2, 13);
            } else {
                Em2cAtkHitCk(em, 2, 7);
                Em2cAtkHitCk(em, 2, 8);
                Em2cAtkHitCk(em, 2, 9);
            }
        }
        break;
    }
}

static void Em2c_R1_0C(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 0x10080;
    wk->flag |= 0x20000;
    switch (em->r_no[2]) {
    case 0:
        if (Rnd() & 1) {
            MotionSetCore(em, &em->motion, EmMotion(em, 27), EmMotion(em, 28), 10, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 27), EmMotion(em, 28), 10, 0x41, 0);
        }
        wk->field_0x688 = 0;
        EstSet(em, -1, NULL, NULL, 0x24, 2, 0, 0, em, NULL);
        EstSet(em, -1, NULL, NULL, 0x24, 0x12, 0, wk->field_0x826, em, NULL);
        wk->field_0x4 = 15;
        wk->field_0x8 = 25;
        wk->field_0xc = 5;
        wk->field_0x823 = 0;
        em->field_0x4ac &= ~4;
        wk->field_0x10 = 0;
        em->r_no[2]++;
    case 1:
        if (wk->field_0xc) {
            wk->field_0xc--;
        } else if (wk->field_0x8 && wk->field_0x10 == 0) {
            wk->field_0x8--;
            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em2cActAvoid2, em, 1, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x823 == 0) {
                GameAddPoint(LVADD_11);
            }
            wk->field_0x690 = 0;
            wk->field_0x67c = 5;
            if (wk->field_0x823 && em->pl_dist < 4000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0x823 && pG->room_no == 0x221) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x12;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (pPL->r_no[0] == 1 && (pPL->dmg_info.time & 0x80)) {
            pPL->dmg_info.time = 8;
        }
        if (em->motion.field_0xcc & 1) {
            wk->field_0x823 = 0;
            em->field_0x4ac &= ~4;
            Em2cAtkHitCk(em, 5, 60);
            Em2cAtkHitCk(em, 5, 61);
            Em2cAtkHitCk(em, 5, 62);
            Em2cAtkHitCk(em, 5, 63);
            Em2cAtkHitCk(em, 5, 64);
            Em2cAtkHitCk(em, 5, 65);
            Em2cAtkHitCk(em, 5, 66);
            Em2cAtkHitCk(em, 5, 67);
            Em2cAtkHitCk(em, 5, 68);
            Em2cAtkHitCk(em, 5, 69);
            Em2cAtkHitCk(em, 5, 70);
            Em2cAtkHitCk(em, 5, 71);
            Em2cAtkHitCk(em, 5, 72);
            Em2cAtkHitCk(em, 5, 73);
            Em2cAtkHitCk(em, 5, 74);
            Em2cAtkHitCk(em, 5, 75);
            Em2cAtkHitCk(em, 5, 76);
            if (wk->field_0x823) {
                wk->field_0x10 = 1;
            }
        }
        break;
    }
}

static void Em2cPlDie_00(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(pG->field_0x58, 76), (void*)DataAdr(pG->field_0x58, 77), 5, 1, 0);
        Em2cPlHeadBreak();
        pl->r_no[2]++;
    case 1:
        MotionMove(pl, NULL);
        break;
    }
}

static void Em2c_R1_0D(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    float ang;
    float max;

    switch (em->r_no[2]) {
    case 0:
        switch ((u8)(Rnd() % 3)) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 125), EmMotion(em, 126), 4, 1, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 127), EmMotion(em, 128), 4, 1, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 127), EmMotion(em, 128), 4, 0x41, 0);
            break;
        }
        EstSet(em, -1, NULL, NULL, 0x24, 0xB, 0, wk->field_0x826, em, NULL);
        SndStop(wk->field_0x81c, 0);
        wk->field_0x820 = 2;
        SndCall(8, 0x40, &em->pos, em->id, 0, em);
        em->dmg_info.time = 3;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 1) {
            wk->flag |= 0x80000;
        } else {
            wk->flag |= 0x40000;
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if ((Rnd() & 1) && wk->field_0x404 < RAD(30.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if ((em->motion.field_0xcc & 4) && (Rnd() & 1)) {
            if (wk->flag & 1) {
                ang = ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI));
                max = 12250000.0f;
                if (ang > RAD(90.0f)) {
                    max = 4000000.0f;
                }
                if (em->pl_dist < max && wk->field_0x3f4 < RAD(30.0f)) {
                    if (em->pl_dist < 6250000.0f && ang < RAD(90.0f)) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 9;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else {
                        switch ((u8)(Rnd() % 3)) {
                        default:
                            em->r_no[0] = 1;
                            em->r_no[1] = 0xB;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                            break;
                        case 1:
                            em->r_no[0] = 1;
                            em->r_no[1] = 0xC;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                            break;
                        case 2:
                            em->r_no[0] = 1;
                            em->r_no[1] = 0xA;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                            break;
                        }
                    }
                    break;
                }
            }
            if ((Rnd() & 1) && wk->field_0x404 < RAD(30.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em2c_R1_0E(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 0x400;
    switch (em->r_no[2]) {
    case 0:
        wk->field_0x6b4 = (u8)(Rnd() % 30) + 30;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if ((wk->flag & 0x800) && wk->field_0x6d4 == 0) {
            wk->field_0x6b4 = 0;
        }
        if (wk->field_0x6b4) {
            wk->field_0x6b4--;
            break;
        }
        if (Em2cSideCk(em)) {
            break;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0xF;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
}

static void Em2c_R1_0F(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 0x8100;
    switch (em->r_no[2]) {
    case 0:
        em->r_no[3] = 0;
        if (wk->field_0x6d4 <= 0 || !(wk->flag & 0x800)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 119), EmMotion(em, 120), 5, 1, 0);
            em->r_no[3] = 1;
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 66), EmMotion(em, 67), 5, 1, 0);
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->field_0x690 = 0;
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->flag & 0x800) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x18;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (Em2cAimedCk(em)) {
                em->r_no[0] = 1;
                em->r_no[1] = 5;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->r_no[3] && (wk->flag & 0x800)) {
            wk->flag |= 0x8000;
            if (em->motion.field_0xcc & 1) {
                wk->flag &= ~0x800;
                SndCall(8, 0x35, &em->pos, em->id, 0, em);
                SndCall(8, 0x36, &em->pos, em->id, 0, em);
                if (wk->tex_render) {
                    em->model_info->setTexBlendTbl(&wk->tex_blend);
                    em->model_info->setBlendRatio(0);
                    em->model_info->setBlendType((TEXANM_BLND_TYPE)2);
                    em->model_info->field_0x34 = 0;
                }
            }
        }
        if ((em->motion.field_0xcc & 4) && wk->field_0x6d4 == 0) {
            if (em->motion.field_0xcc & 0x80) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xF;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1A;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em2c_R1_10(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Mtx mat;
    Vec from;
    Vec to;
    Vec hit;
    Vec pos;

    wk->flag |= 0x100;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 111), EmMotion(em, 112), 5, 1, 0);
        wk->field_0x4 = 10;
        em->r_no[2]++;
    case 1:
        if (wk->field_0x4) {
            wk->field_0x4--;
        } else {
            wk->flag |= 0x40;
            em->dmg_info.time = 2;
        }
        MotionMove(em, NULL);
        from = em->old_pos;
        to = em->pos;
        from.y += 1000.0f;
        to.y += 1000.0f;
        if (!SatMgr.hitCheck(from, to, &hit, NULL, 0, 0x383830)) {
            break;
        }
        {
            Mtx rot;
            PSMTXRotRad(rot, 'x', PI);
            em->pos.y = hit.y;
            TransMatrix(em->field_0x10, em->pos);
            PSMTXConcat(em->field_0x10, rot, em->field_0x10);
        }
        em->r_no[2]++;
    case 2:
        Em2cFootEffSet(em);
        wk->field_0x6a0.x = 0.0f;
        wk->field_0x6a0.y = -1.0f;
        wk->field_0x6a0.z = 0.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 123), NULL, 0, 5, 0);
        em->r_no[2]++;
    case 3:
        PSMTXInverse(em->field_0x10, mat);
        PSMTXMultVec(mat, &pPL->pos, &pos);
        wk->flag |= 0x120;
        em->setStatus(EM_STATUS_3);
        Em2cWallMove(em, 1.0f);
        if (MotionMove(em, NULL)) {
            wk->field_0x6a0.x = 0.0f;
            wk->field_0x6a0.y = -1.0f;
            wk->field_0x6a0.z = 0.0f;
            if (pos.z < -500.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1F;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1D;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em2c_R1_11(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Mtx mat;
    Vec from;
    Vec to;
    Vec hit;
    Vec pos;

    wk->flag |= 0x100;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 121), EmMotion(em, 122), 5, 1, 0);
        EstSet(em, -1, NULL, NULL, 0x24, 0x2C, 0, 0, em, NULL);
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 1) {
            wk->flag |= 0x40;
            em->dmg_info.time = 2;
        }
        MotionMove(em, NULL);
        from = em->old_pos;
        to = em->pos;
        from.y += 1000.0f;
        to.y += 1000.0f;
        if (!SatMgr.hitCheck(from, to, &hit, NULL, 0, 0x383830)) {
            break;
        }
        {
            Mtx rot;
            PSMTXRotRad(rot, 'z', PI);
            em->pos.y = hit.y;
            TransMatrix(em->field_0x10, em->pos);
            PSMTXConcat(em->field_0x10, rot, em->field_0x10);
        }
        em->r_no[2]++;
    case 2:
        Em2cFootEffSet(em);
        wk->field_0x6a0.x = 0.0f;
        wk->field_0x6a0.y = -1.0f;
        wk->field_0x6a0.z = 0.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 100), NULL, 0, 5, 0);
        em->r_no[2]++;
    case 3:
        PSMTXInverse(em->field_0x10, mat);
        PSMTXMultVec(mat, &pPL->pos, &pos);
        wk->flag |= 0x120;
        em->setStatus(EM_STATUS_3);
        Em2cWallMove(em, 1.0f);
        if (MotionMove(em, NULL)) {
            wk->field_0x6a0.x = 0.0f;
            wk->field_0x6a0.y = -1.0f;
            wk->field_0x6a0.z = 0.0f;
            if (pos.z < -500.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1F;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1D;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em2c_R1_12(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Mtx mat;
    Vec from;
    Vec to;
    Vec hit;
    Vec pos;

    wk->flag |= 0x8100;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 121), EmMotion(em, 122), 5, 1, 0);
        EstSet(em, -1, NULL, NULL, 0x24, 0x2C, 0, 0, em, NULL);
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 1) {
            wk->flag |= 0x40;
            em->dmg_info.time = 2;
        }
        MotionMove(em, NULL);
        from = em->old_pos;
        to = em->pos;
        from.y += 1000.0f;
        to.y += 1000.0f;
        if (!SatMgr.hitCheck(from, to, &hit, NULL, 0, 0x383830)) {
            break;
        }
        {
            Mtx rot;
            PSMTXRotRad(rot, 'z', PI);
            em->pos.y = hit.y;
            TransMatrix(em->field_0x10, em->pos);
            PSMTXConcat(em->field_0x10, rot, em->field_0x10);
        }
        em->r_no[2]++;
    case 2:
        Em2cFootEffSet(em);
        wk->field_0x6a0.x = 0.0f;
        wk->field_0x6a0.y = -1.0f;
        wk->field_0x6a0.z = 0.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 100), NULL, 0, 5, 0);
        em->r_no[2]++;
    case 3:
        em->dmg_info.time = 2;
        em->field_0x188 -= 0.1f;
        if (em->field_0x188 <= 0.0f) {
            em->field_0x188 = 0.0f;
            em->be_flag &= ~2;
        }
        PSMTXInverse(em->field_0x10, mat);
        PSMTXMultVec(mat, &pPL->pos, &pos);
        wk->flag |= 0x120;
        em->setStatus(EM_STATUS_3);
        Em2cWallMove(em, 1.0f);
        if (MotionMove(em, NULL)) {
            EffectEspDelete(0, wk->field_0x827, em, NULL);
            EffectEspgenDelete(0, wk->field_0x827, em);
            EffectEfmDelete(0, wk->field_0x827, em);
            em->r_no[0] = 1;
            em->r_no[1] = 0x13;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em2c_R1_13(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 0x208000;
    wk->flag |= 0x20000;
    Em2cHideOn(em);
    switch (em->r_no[2]) {
    case 0:
        em->r_no[2]++;
        wk->field_0x824 = 0;
        wk->field_0x10 = 3;
        em->atari_info.off();
        em->field_0x188 = 1.0f;
        wk->field_0x4 = (u8)(Rnd() % 60) + 60;
        wk->field_0x8 = 0;
    case 1:
        em->be_flag &= ~2;
        GetPlPos(&em->pos, 10.0f, NULL);
        em->pos.y = pPL->pos.y + 4000.0f;
        em->ang.y += pPL->ang.y + PI;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionSetCore(em, &em->motion, EmMotion(em, 138), NULL, 0, 5, 0);
        MotionMove(em, NULL);
        if (Em2cHideCk(em)) {
            wk->field_0x4 = (u8)(Rnd() % 6) * 30 + 150;
            wk->field_0x8++;
        } else {
            wk->field_0x8 = 0;
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
        } else if (wk->field_0x6d8 && Rnd() % 10 >= 5) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x14;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 0x15;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->field_0x8 > 90) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x15;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em2c_R1_14(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 0x108000;
    wk->flag |= 0x20000;
    Em2cHideOn(em);
    switch (em->r_no[2]) {
    case 0:
        em->r_no[2]++;
        wk->field_0x824 = 0;
        wk->field_0x10 = (u8)(Rnd() % 3) + 1;
        em->atari_info.off();
        wk->field_0x6d8->field_0x4ac &= ~4;
        em->be_flag |= 2;
        EstSet(em, -1, NULL, NULL, 0x24, 1, 0, wk->field_0x827, em, NULL);
        EstSet(em, -1, NULL, NULL, 0x24, 6, 0, wk->field_0x827, em, NULL);
        wk->field_0x4 = 24;
        wk->field_0x8 = 24;
        em->r_no[3] = 0;
    case 1:
        GetPlPos(&em->pos, 10.0f, NULL);
        em->pos.y = pPL->pos.y + 4000.0f;
        em->ang.y += pPL->ang.y + PI;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionSetCore(em, &em->motion, EmMotion(em, 138), NULL, 0, 5, 0);
        MotionMove(em, NULL);
        if (wk->field_0x6d8->field_0x4ac & 4) {
            em->r_no[3] = 1;
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
        } else if (em->r_no[3]) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x15;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        } else if (wk->field_0x10) {
            wk->field_0x10--;
            wk->field_0x4 = 30;
            wk->field_0x8 = 15;
            if (wk->field_0x824) {
                GetPlPos(&wk->field_0x6d8->pos, 0.0f, NULL);
            } else {
                GetPlPos(&wk->field_0x6d8->pos, 10.0f, NULL);
            }
            wk->field_0x6d8->pos.y = pPL->pos.y + 4000.0f;
            wk->field_0x6d8->ang.y += pPL->ang.y + PI;
            wk->field_0x6d8->ang.y = LIMIT_ANGLE(em->ang.y);
            wk->field_0x6d8->field_0x4ac |= 1;
            wk->field_0x6d8->field_0x4ac &= ~4;
            wk->field_0x824 = 0;
        } else {
            em->r_no[2]++;
            break;
        }
        if (wk->field_0x4 < wk->field_0x8) {
            if (wk->field_0x824 == 0 && em->r_no[3] == 0) {
                if (wk->field_0x10) {
                    ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em2cActAvoid4, em, 2, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
                } else {
                    ActBtn.set((ACTION_TYPE)0x13, (SCE_PRIORITY)0xB, (void*)Em2cActAvoid, em, 2, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
                }
            } else if (wk->field_0x824) {
                wk->field_0x4 = 0;
            }
        }
        if (wk->field_0x4 % 3) {
            EstSet(NULL, -1, &em->pos, NULL, 0x24, 0xC, 0, 0, NULL, NULL);
        }
        break;
    case 2:
        if (wk->field_0x824 == 0) {
            GetPlPos(&em->pos, 10.0f, NULL);
            em->pos.y = pPL->pos.y + 4000.0f;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, PI) + PI;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 138), EmMotion(em, 139), 0, 5, 0);
        EstSet(em, -1, NULL, NULL, 0x24, 0x21, 0, 0, em, NULL);
        wk->field_0x4 = 10;
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x15;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
            if (wk->field_0x824 == 0 && em->r_no[3] == 0) {
                ActBtn.set((ACTION_TYPE)0x13, (SCE_PRIORITY)0xB, (void*)Em2cActAvoid, em, 2, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
            }
        }
        if (em->motion.field_0xcc & 1) {
            Em2cAtkHitCk(em, 4, 11);
            Em2cAtkHitCk(em, 4, 12);
            Em2cAtkHitCk(em, 4, 13);
        }
        break;
    }
}

static void Em2c_R1_15(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec dir;
    float floor;
    int end;

    wk->flag |= 0x108000;
    wk->flag |= 0x400000;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        Em2cLiftCk(em);
        em->field_0x188 = 0.0f;
        em->be_flag |= 2;
        EffectEspDelete(0, wk->field_0x827, em, NULL);
        EffectEspgenDelete(0, wk->field_0x827, em);
        EffectEfmDelete(0, wk->field_0x827, em);
        wk->field_0x4 = 30;
        em->r_no[2]++;
    case 1:
        em->dmg_info.time = 2;
        MotionSetCore(em, &em->motion, EmMotion(em, 137), NULL, 0, 1, 0);
        MotionMove(em, NULL);
        em->dmg_info.time = 2;
        if (wk->field_0x4) {
            wk->field_0x4--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 2:
        em->atari_info.off();
        EstSet(em, -1, NULL, NULL, 0x24, 1, 0, wk->field_0x827, em, NULL);
        EstSet(em, -1, NULL, NULL, 0x24, 6, 0, wk->field_0x827, em, NULL);
        MotionSetCore(em, &em->motion, EmMotion(em, 137), NULL, 5, 1, 0);
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x1000;
        em->dmg_info.time = 2;
        em->field_0x188 += 0.1f;
        if (em->field_0x188 > 1.0f) {
            em->field_0x188 = 1.0f;
        }
        em->dmg_info.time = 2;
        end = MotionMove(em, NULL);
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            em->field_0x188 = 1.0f;
            MotionSetCore(em, &em->motion, EmMotion(em, 123), NULL, 5, 1, 0);
            MotionMove(em, NULL);
            em->r_no[2] = 6;
            break;
        }
        if (end) {
            em->atari_info.on();
            em->r_no[2]++;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 99), NULL, 5, 5, 0);
        wk->field_0x640.x = 0.0f;
        wk->field_0x640.y = -200.0f;
        wk->field_0x640.z = 0.0f;
        em->r_no[2]++;
    case 5:
        wk->flag |= 0x1000;
        em->dmg_info.time = 2;
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        wk->field_0x640.y -= 20.0f;
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            wk->field_0x6a0.x = 0.0f;
            wk->field_0x6a0.y = 1.0f;
            wk->field_0x6a0.z = 0.0f;
            MotionSetCore(em, &em->motion, EmMotion(em, 123), NULL, 5, 1, 0);
            MotionMove(em, NULL);
            em->r_no[2] = 6;
            break;
        }
        MotionMove(em, NULL);
        break;
    case 6:
        em->atari_info.on();
        Em2cFootEffSet(em);
        wk->field_0x6a0.x = 0.0f;
        wk->field_0x6a0.y = 1.0f;
        wk->field_0x6a0.z = 0.0f;
        em->r_no[2]++;
    case 7:
        if (MotionMove(em, NULL)) {
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if ((wk->flag & 1) && (Rnd() & 1)) {
                if (wk->field_0x404 < RAD(30.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 2;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 1;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em2c_R1_16(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec speed;
    Vec ang_speed;
    float floor;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 87), EmMotion(em, 89), 5, 0, 0);
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku2(em->ang.y, wk->field_0x454, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        if (em->motion.field_0xcc & 1) {
            wk->flag |= 0x40;
            em->dmg_info.time = 2;
            speed.x *= 0.5f;
            speed.z *= 0.5f;
        }
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 87), EmMotion(em, 90), 5, 4, 0);
        wk->field_0x640.x = 0.0f;
        wk->field_0x640.y = -450.0f;
        wk->field_0x640.z = 30.0f;
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x40;
        em->dmg_info.time = 2;
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        wk->field_0x640.y -= 20.0f;
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            em->r_no[2]++;
        }
        MotionMove(em, NULL);
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 87), EmMotion(em, 91), 5, 1, 0);
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->flag & 0x800) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x18;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em2c_R1_1B(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec dir;

    wk->flag |= 0x100;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 41), EmMotion(em, 42), 10, 5, 0);
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku2(em->ang.y, wk->field_0x454, RAD(22.5f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 41), EmMotion(em, 42), 10, 5, 0);
        wk->field_0x4 = 30;
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x20;
        em->setStatus(EM_STATUS_3);
        Em2cWallMove(em, 0.4f);
        MotionMove(em, NULL);
        if (wk->field_0x4) {
            wk->field_0x4--;
        } else if (wk->field_0x6a0.y > 0.7f) {
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->flag & 0x800) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x18;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em2c_R1_17(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 0x180;
    switch (em->r_no[2]) {
    case 0:
        if (em->motion.flag & 0x40) {
            MotionSetCore(em, &em->motion, EmMotion(em, 43), NULL, 30, 0x45, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 43), NULL, 30, 5, 0);
        }
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (pG->pl_life > 0 && wk->field_0x67c == 0) {
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x18;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    if (Em2cFallCk(em)) {
        return;
    }
    Em2cFindSet(em);
}

static void Em2c_R1_18(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    float ang;
    float turn;

    wk->flag |= 0x100;
    switch (em->r_no[2]) {
    case 0:
        if (em->motion.flag & 0x40) {
            wk->field_0x70c = 11;
        } else {
            wk->field_0x70c = 34;
        }
        wk->field_0x800 = (s32)EmMotion(em, 44);
        wk->field_0x804 = (s32)EmMotion(em, 51);
        wk->field_0x808 = (s32)EmMotion(em, 50);
        wk->field_0x80c = (s32)EmMotion(em, 45);
        wk->field_0x810 = 0;
        wk->field_0x814 = 0;
        wk->field_0x818 = 5;
        wk->field_0x708 = 5;
        wk->field_0x704 = 0.0f;
        em->r_no[2]++;
    case 1:
        ang = Muku(&em->pos, &wk->field_0x440, em->ang.y, PI);
        if (ang > RAD(60.0f)) {
            ang = RAD(60.0f);
        }
        if (ang < -RAD(60.0f)) {
            ang = -RAD(60.0f);
        }
        turn = ang * (255.0f / RAD(60.0f));
        wk->field_0x704 = wk->field_0x704 * 0.8f + turn * 0.2f;
        em->ang.y += wk->field_0x704 * (1.0f / 255.0f) * RAD(2.8125f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em2cAimMotionSet(em, (void*)wk->field_0x800, (void*)wk->field_0x804, (void*)wk->field_0x808, (void*)wk->field_0x80c, NULL, NULL, wk->field_0x818);
        MotionMove(em, NULL);
        break;
    }
    Em2cDoorShockCk(em);
    if (Em2cCk_00(em)) {
        return;
    }
    if (Em2cCk_01(em)) {
        return;
    }
    if (wk->field_0x67c) {
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if ((wk->flag & 1) && em->pl_dist < 4000000.0f && wk->field_0x3f4 < RAD(30.0f)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x19;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (Em2cFallCk(em)) {
        return;
    }
    if (wk->field_0x6d4 == 0) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x1A;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em2cFindSet(em);
}

static void Em2c_R1_19(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 0x10080;
    switch (em->r_no[2]) {
    case 0:
        wk->field_0x10 = Rnd() & 1;
        if (wk->field_0x10) {
            MotionSetCore(em, &em->motion, EmMotion(em, 56), EmMotion(em, 57), 10, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 54), EmMotion(em, 55), 10, 1, 0);
        }
        if (Rnd() & 1) {
            wk->field_0x690 = 1000;
        } else {
            wk->field_0x690 = 0;
        }
        EstSet(em, -1, NULL, NULL, 0x24, 2, 0, 0, em, NULL);
        wk->field_0x688 = 0;
        wk->field_0x4 = 15;
        wk->field_0x823 = 0;
        em->field_0x4ac &= ~4;
        em->r_no[2]++;
    case 1:
        if (em->r_no[3] == 0 && wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(9.0f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            wk->field_0x690 = 0;
            wk->field_0x67c = 30;
            em->r_no[0] = 1;
            em->r_no[1] = 0x17;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.field_0xcc & 1) {
            Em2cDoorCk(em);
            if (wk->field_0x10) {
                Em2cAtkHitCk(em, 6, 7);
                Em2cAtkHitCk(em, 6, 8);
                Em2cAtkHitCk(em, 6, 9);
            } else {
                Em2cAtkHitCk(em, 6, 11);
                Em2cAtkHitCk(em, 6, 12);
                Em2cAtkHitCk(em, 6, 13);
            }
        }
        break;
    }
}

static void Em2c_R1_1A(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 0x8080;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 48), EmMotion(em, 49), 5, 1, 0);
        EstSet(em, -1, NULL, NULL, 0x24, 0x26, 0, 0, em, NULL);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->field_0x690 = 0;
            wk->field_0x67c = 30;
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (em->pl_dist > 25000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 1) {
            wk->flag &= ~0x800;
            if (wk->tex_render) {
                em->model_info->setTexBlendTbl(&wk->tex_blend);
                em->model_info->setBlendRatio(0);
                em->model_info->setBlendType((TEXANM_BLND_TYPE)2);
                em->model_info->field_0x34 = 0;
            }
        }
        break;
    }
}

static void Em2c_R1_1C(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Mtx mat;
    Vec pos;

    wk->flag |= 0x120;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 96), NULL, 30, 5, 0);
        em->r_no[2]++;
    case 1:
        PSMTXInverse(em->field_0x10, mat);
        PSMTXMultVec(mat, &pPL->pos, &pos);
        Em2cWallMove(em, 0.4f);
        MotionMove(em, NULL);
        if (wk->field_0x67c == 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1D;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (pos.z < -8000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1F;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em2cFindSet(em);
}

static void Em2c_R1_1D(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Mtx rot;
    Mtx mat;
    Vec pos;
    Vec dir;
    float ang;

    wk->flag |= 0x120;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 41), EmMotion(em, 42), 10, 5, 0);
        wk->field_0x10 = Rnd() & 3;
        if (em->r_no[3]) {
            wk->field_0x14 = Em2cGetAngle(em, &wk->field_0x6c0);
            wk->field_0x4 = (u8)(Rnd() % 60) + 60;
        } else {
            wk->field_0x14 = wk->field_0x4f8;
            wk->field_0x4 = 0;
        }
        wk->field_0x8 = (Rnd() & 3) + 8;
        em->r_no[2]++;
    case 1:
        PSMTXInverse(em->field_0x10, mat);
        pos = pPL->pos;
        pos.y += 1800.0f;
        PSMTXMultVec(mat, &pos, &pos);
        if (wk->field_0x4) {
            wk->field_0x4--;
            ang = Muku2(0.0f, wk->field_0x14, RAD(5.625f));
            PSMTXRotRad(rot, 'y', ang);
            PSMTXConcat(em->field_0x10, rot, em->field_0x10);
            wk->field_0x14 -= ang;
        } else {
            ang = Muku2(0.0f, wk->field_0x4f8, RAD(5.625f));
            PSMTXRotRad(rot, 'y', ang);
            PSMTXConcat(em->field_0x10, rot, em->field_0x10);
            wk->field_0x4f8 -= ang;
        }
        Em2cWallMove(em, 0.4f);
        if (MotionMove(em, NULL)) {
            if (wk->field_0x8) {
                wk->field_0x8--;
            } else if (wk->field_0x6a0.y > 0.9f || wk->field_0x6a0.y < -0.9f) {
                wk->field_0x67c = (u8)(Rnd() % 30) + 30;
                em->r_no[0] = 1;
                em->r_no[1] = 0x1C;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (Em2cFieldCk(em) && wk->field_0x6a0.y < 0.7f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x20;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if ((wk->flag & 1) && pos.x > -300.0f && pos.x < 300.0f && pos.y > 0.0f && pos.y < 2200.0f && pos.z > 0.0f
            && pos.z < 2000.0f) {
            if (wk->field_0x6a0.y > 0.9f) {
                dir.x = 0.0f;
                dir.y = 0.0f;
                dir.z = 1.0f;
                PSMTXMultVecSR(em->field_0x10, &dir, &dir);
                em->ang.y = Vu0Atan2f(dir.x, dir.z);
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->field_0x6a0.y < -0.9f || (wk->field_0x6a0.y > -0.1f && wk->field_0x6a0.y < 0.1f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1E;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (wk->field_0x6a0.y < -0.9f && em->pl_dist < 250000.0f) {
            if (Rnd() % 10 >= 3) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1E;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x20;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (wk->flag & 0x2000) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x20;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (pos.z < -8000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1F;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        if (Em2cThrowLineCk(em)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x20;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->field_0x6a0.y > 0.9f && em->pl_dist < 1440000.0f && ABSF(em->field_0x10[3][1] - pPL->pos.y) < 500.0f
            && wk->field_0x3f4 > RAD(60.0f) && wk->field_0x3f4 < RAD(110.0f)) {
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            em->r_no[0] = 1;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    wk->field_0x688++;
    Em2cFindSet(em);
}

static void Em2c_R1_1E(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec dir;

    wk->flag |= 0x20;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        dir.x = 0.0f;
        dir.y = 1.0f;
        dir.z = 0.0f;
        PSMTXMultVecSR(em->field_0x10, &dir, &dir);
        if (dir.y > -0.6f) {
            em->r_no[3] = 1;
            MotionSetCore(em, &em->motion, EmMotion(em, 129), EmMotion(em, 130), 10, 1, 0);
        } else {
            em->r_no[3] = 0;
            MotionSetCore(em, &em->motion, EmMotion(em, 73), EmMotion(em, 74), 10, 1, 0);
        }
        wk->field_0x688 = 0;
        wk->field_0x4 = 10;
        wk->field_0x823 = 0;
        em->field_0x4ac &= ~4;
        em->r_no[2]++;
    case 1:
        Em2cWallMove(em, 0.4f);
        if (MotionMove(em, NULL)) {
            if (Rnd() % 10 >= 5) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x20;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0x823) {
                wk->field_0x67c = 60;
                if (pG->rank >= 2) {
                    wk->field_0x67c = 45;
                }
                if (pG->rank >= 4) {
                    wk->field_0x67c = 40;
                }
                if (pG->rank >= 7) {
                    wk->field_0x67c = 35;
                }
                if (pG->rank == 10) {
                    wk->field_0x67c = 30;
                }
                em->r_no[0] = 1;
                em->r_no[1] = 0x1C;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1D;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 1) {
            if (em->r_no[3]) {
                Em2cAtkHitCk(em, 3, 11);
                Em2cAtkHitCk(em, 3, 12);
                Em2cAtkHitCk(em, 3, 13);
            } else {
                Em2cAtkHitCk(em, 3, 7);
                Em2cAtkHitCk(em, 3, 8);
                Em2cAtkHitCk(em, 3, 9);
            }
        }
        break;
    }
}

static void Em2c_R1_1F(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Mtx mat;
    Vec speed;
    Vec ang_speed;

    wk->flag |= 0x120;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 71), EmMotion(em, 72), 5, 0, 0);
        em->r_no[2]++;
    case 1:
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        RotMatrix(mat, ang_speed);
        PSMTXConcat(em->field_0x10, mat, em->field_0x10);
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        Em2cWallMove(em, 0.4f);
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1C;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em2cFindSet(em);
}

static void Em2c_R1_20(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec dir;
    float floor;

    wk->flag |= 0x140;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 97), EmMotion(em, 98), 5, 1, 0);
        if (wk->field_0x6a0.y > 0.9f) {
            wk->field_0x640.x = 0.0f;
            wk->field_0x640.y = 80.0f;
            wk->field_0x640.z = 80.0f;
            PSMTXMultVecSR(em->field_0x10, &wk->field_0x640, &wk->field_0x640);
        } else {
            PSVECScale(&wk->field_0x6a0, &wk->field_0x640, 150.0f);
        }
        wk->field_0x4 = 6;
        SndStop(wk->field_0x81c, 0);
        wk->field_0x820 = 2;
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x1000;
        em->dmg_info.time = 2;
        if (wk->field_0x4) {
            wk->field_0x4--;
            Em2cWallMove(em, 0.4f);
            MotionMove(em, NULL);
            if (wk->field_0x4 == 0) {
                em->r_no[2]++;
            }
            break;
        }
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        wk->field_0x640.y -= 20.0f;
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            MotionSetCore(em, &em->motion, EmMotion(em, 123), NULL, 5, 1, 0);
            MotionMove(em, NULL);
            em->r_no[2] = 6;
            break;
        }
        Em2cFloorMove(em);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 101), NULL, 5, 5, 0);
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x1000;
        em->dmg_info.time = 2;
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        wk->field_0x640.y -= 20.0f;
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            MotionSetCore(em, &em->motion, EmMotion(em, 123), NULL, 5, 1, 0);
            MotionMove(em, NULL);
            em->r_no[2] = 6;
            break;
        }
        Em2cFloorMove(em);
        MotionMove(em, NULL);
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 99), NULL, 5, 5, 0);
        em->r_no[2]++;
    case 5:
        wk->flag |= 0x1000;
        em->dmg_info.time = 2;
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        wk->field_0x640.y -= 20.0f;
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            MotionSetCore(em, &em->motion, EmMotion(em, 123), NULL, 5, 1, 0);
            MotionMove(em, NULL);
            em->r_no[2] = 6;
            break;
        }
        Em2cFloorMove(em);
        MotionMove(em, NULL);
        break;
    case 6:
        Em2cFootEffSet(em);
        wk->field_0x6a0.x = 0.0f;
        wk->field_0x6a0.y = 1.0f;
        wk->field_0x6a0.z = 0.0f;
        em->r_no[2]++;
    case 7:
        wk->flag &= ~0x40;
        if (MotionMove(em, NULL)) {
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em2c_R1_21(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 0x108000;
    wk->flag |= 0x20000;
    Em2cHideOn(em);
    switch (em->r_no[2]) {
    case 0:
        em->r_no[2]++;
        wk->field_0x824 = 0;
        if (em->r_no[3]) {
            wk->field_0x4 = (u8)(Rnd() % 150) + 100;
            if (pG->rank < 4) {
                wk->field_0x4 = (u8)(Rnd() % 150) + 200;
            }
            if (pG->rank < 2) {
                wk->field_0x4 = (u8)(Rnd() % 150) + 300;
            }
        } else {
            wk->field_0x4 = (u8)(Rnd() % 60) + 60;
        }
        em->r_no[3] = 1;
    case 1:
        em->be_flag &= ~2;
        GetPlPos(&em->pos, 10.0f, NULL);
        em->pos.y = pPL->pos.y + 4000.0f;
        em->ang.y += pPL->ang.y + PI;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionSetCore(em, &em->motion, EmMotion(em, 138), NULL, 0, 5, 0);
        MotionMove(em, NULL);
        if (em->field_0x4ac & 2) {
            break;
        }
        if (Em2cHideCk(em)) {
            wk->field_0x4 = (u8)(Rnd() % 60) + 60;
        }
        if (wk->field_0x4 >= 45) {
            if (pPL->r_no[0] == 0 && (pPL->r_no[1] == 1 || pPL->r_no[1] == 2 || pPL->r_no[1] == 3)) {
                if (wk->field_0x4) {
                    wk->field_0x4--;
                }
            }
        } else if (wk->field_0x4) {
            wk->field_0x4--;
        } else if (Rnd() % 10 >= 4 && wk->field_0x6d8) {
            wk->field_0x6d8->field_0x4ac |= 1;
            em->r_no[2] = 6;
        } else {
            em->r_no[2]++;
        }
        break;
    case 2:
        GetPlPos(&em->pos, 10.0f, NULL);
        em->pos.y = pPL->pos.y + 4000.0f;
        em->ang.y += pPL->ang.y + PI;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionSetCore(em, &em->motion, EmMotion(em, 138), NULL, 0, 5, 0);
        wk->field_0x4 = 70;
        wk->field_0x824 = 0;
        em->r_no[2]++;
    case 3:
        em->be_flag &= ~2;
        if (wk->field_0x824 == 0) {
            GetPlPos(&em->pos, 10.0f, NULL);
            em->pos.y += 4000.0f;
            em->ang.y += pPL->ang.y + PI;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 138), NULL, 0, 5, 0);
        MotionMove(em, NULL);
        if (wk->field_0x4 % 3) {
            EstSet(NULL, -1, &em->pos, NULL, 0x24, 0xC, 0, 0, NULL, NULL);
        }
        if (wk->field_0x4 < 18) {
            if (wk->field_0x824 == 0) {
                ActBtn.set((ACTION_TYPE)0x13, (SCE_PRIORITY)0xB, (void*)Em2cActAvoid, em, 1, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
            }
        } else if (Em2cHideCk(em)) {
            em->r_no[3] = 0;
            em->r_no[2] = 0;
            break;
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 4:
        if (wk->field_0x824 == 0) {
            GetPlPos(&em->pos, 10.0f, NULL);
            em->pos.y = pPL->pos.y + 4000.0f;
            em->ang.y += pPL->ang.y + PI;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 138), EmMotion(em, 139), 0, 5, 0);
        wk->field_0x4 = 10;
        wk->field_0x823 = 0;
        em->field_0x4ac &= ~4;
        Flg_on(pG->room_flag, 1);
        em->r_no[2]++;
    case 5:
        em->be_flag |= 2;
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
            break;
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
            if (wk->field_0x824 == 0) {
                ActBtn.set((ACTION_TYPE)0x13, (SCE_PRIORITY)0xB, (void*)Em2cActAvoid, em, 1, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
            }
        }
        if (em->motion.field_0xcc & 1) {
            Em2cAtkHitCk(em, 4, 11);
            Em2cAtkHitCk(em, 4, 12);
            Em2cAtkHitCk(em, 4, 13);
        }
        break;
    case 6:
        em->r_no[2]++;
        wk->field_0x824 = 0;
        wk->field_0x4 = 120;
    case 7:
        em->be_flag &= ~2;
        GetPlPos(&em->pos, 10.0f, NULL);
        em->pos.y = pPL->pos.y + 4000.0f;
        em->ang.y += pPL->ang.y + PI;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionSetCore(em, &em->motion, EmMotion(em, 138), NULL, 0, 5, 0);
        MotionMove(em, NULL);
        if (wk->field_0x4) {
            wk->field_0x4--;
        } else {
            em->r_no[2] = 0;
        }
        break;
    }
    if (em->field_0x4ac & 1) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x22;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em2cFindSet(em);
}

static void Em2c_R1_22(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 0x8000;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        em->pos.x = -12725.0f;
        em->pos.y = 886.0f;
        em->pos.z = -80973.0f;
        em->ang.y = -0.59f;
        wk->field_0x454 = -0.59f;
        em->be_flag |= 2;
        em->field_0x188 = 1.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 148), EmMotion(em, 149), 5, 1, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->field_0x4ac |= 8;
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.field_0xd4 > 69.7f && em->motion.field_0xd4 < 70.3f) {
            EstSet(em, -1, NULL, NULL, 0x24, 7, 0, 0, NULL, NULL);
        }
        if (em->motion.field_0xcc & 1) {
            Em2cFootEffSet(em);
            em->atari_info.on();
        }
        break;
    }
}

static void Em2c_R1_23(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec dir;
    float floor;
    int end;

    wk->flag |= 0x108000;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        em->pos.y = 4330.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 137), NULL, 5, 1, 0);
        if (!(em->field_0x4ac & 1)) {
            MotionMove(em, NULL);
            em->be_flag &= ~2;
            em->hp = 0;
            break;
        }
        em->be_flag |= 2;
        em->hp = em->max_hp;
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x1000;
        em->dmg_info.time = 2;
        end = MotionMove(em, NULL);
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            wk->field_0x6a0.x = 0.0f;
            wk->field_0x6a0.y = 1.0f;
            wk->field_0x6a0.z = 0.0f;
            MotionSetCore(em, &em->motion, EmMotion(em, 123), NULL, 5, 1, 0);
            MotionMove(em, NULL);
            em->r_no[2] = 4;
            break;
        }
        if (end) {
            em->atari_info.on();
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 99), NULL, 5, 5, 0);
        wk->field_0x640.x = 0.0f;
        wk->field_0x640.y = -200.0f;
        wk->field_0x640.z = 0.0f;
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x1000;
        em->dmg_info.time = 2;
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        wk->field_0x640.y -= 20.0f;
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            wk->field_0x6a0.x = 0.0f;
            wk->field_0x6a0.y = 1.0f;
            wk->field_0x6a0.z = 0.0f;
            MotionSetCore(em, &em->motion, EmMotion(em, 123), NULL, 5, 1, 0);
            MotionMove(em, NULL);
            em->r_no[2] = 4;
            break;
        }
        MotionMove(em, NULL);
        break;
    case 4:
        em->atari_info.on();
        Em2cFootEffSet(em);
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if ((wk->flag & 1) && (Rnd() & 1)) {
                if (wk->field_0x404 < RAD(30.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 2;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 1;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em2c_R1_24(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->r_no[2]++;
        wk->field_0x824 = 0;
    case 1:
        em->be_flag &= ~2;
        GetPlPos(&em->pos, 10.0f, NULL);
        em->pos.y = pPL->pos.y + 4000.0f;
        em->ang.y += pPL->ang.y + PI;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionSetCore(em, &em->motion, EmMotion(em, 135), NULL, 0, 5, 0);
        MotionMove(em, NULL);
        if (em->field_0x4ac & 2) {
            EM_LIST* list = &pG->em_list[em->list_no];
            list->field_0x03 = 3;
            em->r_no[0] = 1;
            em->r_no[1] = 0x25;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (em->field_0x4ac & 1) {
            em->field_0x4ac &= ~1;
            em->r_no[2]++;
        }
        break;
    case 2:
        GetPlPos(&em->pos, 10.0f, NULL);
        em->pos.y = pPL->pos.y + 4000.0f;
        em->ang.y += pPL->ang.y + PI;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionSetCore(em, &em->motion, EmMotion(em, 135), NULL, 0, 5, 0);
        if (Rnd() % 10 >= 5) {
            em->r_no[3] = 0;
        } else if (!Em2cAreaCk(em)) {
            em->r_no[3] = 0;
        } else {
            em->r_no[3] = 1;
            SndCall(8, 0x49, &em->pos, em->id, 0, em);
        }
        wk->field_0x4 = 70;
        wk->field_0x824 = 0;
        em->r_no[2]++;
    case 3:
        em->be_flag &= ~2;
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 140), NULL, 0, 5, 0);
            if (wk->field_0x824 == 0) {
                GetPlPos(&em->pos, 10.0f, NULL);
                em->pos.y = pPL->pos.y - 500.0f;
                em->ang.y += pPL->ang.y + PI;
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            }
            if (wk->field_0x4 % 3) {
                EstSet(NULL, -1, &em->pos, NULL, 0x24, 0x2D, 0, 0, NULL, NULL);
            }
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 135), NULL, 0, 5, 0);
            GetPlPos(&em->pos, 10.0f, NULL);
            em->pos.y += 4000.0f;
            em->ang.y += pPL->ang.y + PI;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
            if (wk->field_0x4 % 3) {
                EstSet(NULL, -1, &em->pos, NULL, 0x24, 0xC, 0, 0, NULL, NULL);
            }
        }
        MotionMove(em, NULL);
        if (wk->field_0x4 < 18) {
            if (wk->field_0x824 == 0) {
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em2cActAvoid3, em, 1, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
            }
        } else if ((em->field_0x4ac & 0x40000000) && Em2cHideCk(em)) {
            em->r_no[2] = 0;
            break;
        }
        if (em->r_no[3] && !Em2cAreaCk(em)) {
            em->r_no[2] = 0;
            break;
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 4:
        if (wk->field_0x824 == 0) {
            GetPlPos(&em->pos, 10.0f, NULL);
            em->pos.y = pPL->pos.y + 4000.0f;
            em->ang.y += pPL->ang.y + PI;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->r_no[3]) {
            em->pos.y = pPL->pos.y - 500.0f;
            MotionSetCore(em, &em->motion, EmMotion(em, 140), EmMotion(em, 141), 0, 5, 0);
            EstSet(em, -1, NULL, NULL, 0x24, 0x1E, 0, 0, em, NULL);
            EstSet(em, -1, NULL, NULL, 0x24, 0x20, 0, 0, em, NULL);
            SndCall(8, 0x4A, &em->pos, em->id, 0, em);
            SndCall(8, 0x3A, &em->pos, em->id, 0, em);
        } else {
            em->pos.y = pPL->pos.y + 4000.0f;
            MotionSetCore(em, &em->motion, EmMotion(em, 135), EmMotion(em, 136), 0, 5, 0);
            EstSet(em, -1, NULL, NULL, 0x24, 0x1B, 0, 0, em, NULL);
            EstSet(NULL, -1, &em->pos, &em->ang, 0x24, 0x1F, 0, 0, NULL, NULL);
            SndCall(8, 0x3F, &em->pos, em->id, 0, em);
            SndCall(8, 0x3A, &em->pos, em->id, 0, em);
        }
        wk->field_0x4 = 10;
        wk->field_0x823 = 0;
        em->field_0x4ac &= ~4;
        em->field_0x4ac |= 0x40000000;
        pG->room_flag[0] |= 0x40000000;
        em->r_no[2]++;
    case 5:
        em->be_flag |= 2;
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
            break;
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
            if (wk->field_0x824 == 0) {
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em2cActAvoid3, em, 1, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
            }
        }
        if (em->motion.field_0xcc & 1) {
            for (u32 i = 1; i < 19; i++) {
                Em2cAtkHitCk(em, 7, i);
            }
        }
        break;
    }
}

static void Em2c_R1_25(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->r_no[2]++;
        wk->field_0x824 = 0;
    case 1:
        em->be_flag &= ~2;
        GetPlPos(&em->pos, 3.0f, NULL);
        em->pos.y = pPL->pos.y + 4000.0f;
        em->ang.y += pPL->ang.y + PI;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionSetCore(em, &em->motion, EmMotion(em, 142), NULL, 0, 5, 0);
        MotionMove(em, NULL);
        if (em->field_0x4ac & 1) {
            em->field_0x4ac &= ~1;
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 142), EmMotion(em, 143), 0, 5, 0);
        EstSet(em, -1, NULL, NULL, 0x24, 0x1B, 0, 0, em, NULL);
        EstSet(NULL, -1, &em->pos, &em->ang, 0x24, 0x1F, 0, 0, NULL, NULL);
        SndCall(8, 0x3F, &em->pos, em->id, 0, em);
        SndCall(8, 0x3A, &em->pos, em->id, 0, em);
        wk->field_0x4 = 10;
        wk->field_0x823 = 0;
        em->field_0x4ac &= ~4;
        em->field_0x4ac |= 0x40000000;
        em->r_no[2]++;
    case 3:
        em->be_flag |= 2;
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
            break;
        }
        if (em->motion.field_0xcc & 1) {
            for (u32 i = 1; i < 19; i++) {
                Em2cAtkHitCk(em, 7, i);
            }
        }
        if (em->field_0x4ac & 1) {
            em->field_0x4ac &= ~1;
            em->r_no[2] = 2;
        }
        break;
    }
}

static void Em2c_R0_Damage(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em2c_R1_Dm_tbl[em->r_no[1]](em);
}

static void Em2c_R1_Dm_00(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 0x100;
    switch (em->r_no[2]) {
    case 0:
        if (ABSF(Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI)) < RAD(90.0f)) {
            switch ((u8)(Rnd() % 3)) {
            case 0:
            default:
                MotionSetCore(em, &em->motion, EmMotion(em, 29), EmMotion(em, 30), 5, 1, 0);
                break;
            case 1:
                MotionSetCore(em, &em->motion, EmMotion(em, 31), EmMotion(em, 32), 5, 1, 0);
                break;
            case 2:
                MotionSetCore(em, &em->motion, EmMotion(em, 33), EmMotion(em, 34), 5, 1, 0);
                break;
            }
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 35), EmMotion(em, 36), 5, 1, 0);
        }
        SndStop(wk->field_0x81c, 0);
        wk->field_0x820 = 2;
        SndCall(8, 0xF, &em->pos, em->id, 0, em);
        EffectEspDelete(0, wk->field_0x826, em, NULL);
        EffectEspgenDelete(0, wk->field_0x826, em);
        EffectEfmDelete(0, wk->field_0x826, em);
        wk->field_0x4 = 30;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->field_0x690 = 0;
            if (Rnd() % 3 == 0 && Em2cBackJumpCk(em)) {
                break;
            }
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if ((wk->flag & 1) && (Rnd() & 1)) {
                if (wk->field_0x404 < RAD(30.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 2;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 1;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if ((em->motion.field_0xcc & 4) && (Rnd() & 1)) {
            wk->field_0x690 = 0;
            if (Rnd() % 3 == 0 && Em2cBackJumpCk(em)) {
                break;
            }
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if ((wk->flag & 1) && (Rnd() & 1)) {
                if (wk->field_0x404 < RAD(30.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 2;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 1;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
            break;
        }
        if (Em2cAimedCk(em)) {
            if (Em2cBackJumpCk(em)) {
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em2c_R1_Dm_01(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 0x8000;
    switch (em->r_no[2]) {
    case 0:
        if (wk->flag & 0x4000) {
            MotionSetCore(em, &em->motion, EmMotion(em, 146), NULL, 5, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 107), EmMotion(em, 108), 5, 1, 0);
        }
        SndStop(wk->field_0x81c, 0);
        wk->field_0x820 = 2;
        SndCall(8, 0xF, &em->pos, em->id, 0, em);
        EffectEspDelete(0, wk->field_0x826, em, NULL);
        EffectEspgenDelete(0, wk->field_0x826, em);
        EffectEfmDelete(0, wk->field_0x826, em);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (Em2cSideCk(em)) {
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0xF;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em2c_R1_Dm_02(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec dir;
    Vec pos;
    float floor;

    wk->flag |= 0x40;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        em->ang.y = GetXZAngle(&em->pos, &em->dmg_info.pos);
        pos.x = 0.0f;
        pos.y = -1028.32f;
        pos.z = 0.0f;
        PSMTXMultVec(em->field_0x10, &pos, &em->pos);
        RotMatrix(em->field_0x10, em->ang);
        TransMatrix(em->field_0x10, em->pos);
        ScaleMatrix(em->field_0x10, em->sca);
        wk->field_0x640.x = 0.0f;
        wk->field_0x640.y = 0.0f;
        wk->field_0x640.z = -100.0f;
        PSMTXMultVecSR(em->field_0x10, &wk->field_0x640, &wk->field_0x640);
        MotionSetCore(em, &em->motion, EmMotion(em, 103), NULL, 0, 5, 0);
        SndStop(wk->field_0x81c, 0);
        wk->field_0x820 = 2;
        SndCall(8, 0xF, &em->pos, em->id, 0, em);
        wk->flag |= 0x4000;
        EffectEspDelete(0, wk->field_0x826, em, NULL);
        EffectEspgenDelete(0, wk->field_0x826, em);
        EffectEfmDelete(0, wk->field_0x826, em);
        em->r_no[2]++;
    case 1:
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        wk->field_0x640.y -= 20.0f;
        em->dmg_info.time = 2;
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            MotionSetCore(em, &em->motion, EmMotion(em, 105), EmMotion(em, 106), 5, 1, 0);
            MotionMove(em, NULL);
            Em2cFootEffSet(em);
            em->r_no[2] = 4;
            break;
        }
        Em2cFloorMove(em);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 104), NULL, 0, 5, 0);
        em->r_no[2]++;
    case 3:
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        wk->field_0x640.y -= 20.0f;
        em->dmg_info.time = 2;
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            MotionSetCore(em, &em->motion, EmMotion(em, 105), EmMotion(em, 106), 5, 1, 0);
            MotionMove(em, NULL);
            Em2cHandSeCall(em);
            em->r_no[2] = 4;
            break;
        }
        Em2cFloorMove(em);
        MotionMove(em, NULL);
        break;
    case 4:
        em->r_no[2]++;
    case 5:
        wk->flag &= ~0x40;
        if (MotionMove(em, NULL)) {
            if (em->hp > 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xE;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 3;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em2c_R1_Dm_03(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec dir;
    Mtx mat;
    float floor;

    wk->flag |= 0x40;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        PSVECScale(&wk->field_0x6a0, &wk->field_0x640, 100.0f);
        PSVECScale(&wk->field_0x6a0, &dir, 700.0f);
        PSVECAdd(&em->pos, &dir, &em->pos);
        TransMatrix(em->field_0x10, em->pos);
        PSMTXRotRad(mat, 'x', PI);
        PSMTXConcat(em->field_0x10, mat, em->field_0x10);
        MotionSetCore(em, &em->motion, EmMotion(em, 104), NULL, 0, 5, 0);
        SndStop(wk->field_0x81c, 0);
        wk->field_0x820 = 2;
        SndCall(8, 0xF, &em->pos, em->id, 0, em);
        wk->flag |= 0x4000;
        EffectEspDelete(0, wk->field_0x826, em, NULL);
        EffectEspgenDelete(0, wk->field_0x826, em);
        EffectEfmDelete(0, wk->field_0x826, em);
        em->r_no[2]++;
    case 1:
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        wk->field_0x640.y -= 20.0f;
        em->dmg_info.time = 2;
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            MotionSetCore(em, &em->motion, EmMotion(em, 105), EmMotion(em, 106), 5, 1, 0);
            MotionMove(em, NULL);
            Em2cHandSeCall(em);
            em->r_no[2] = 2;
            break;
        }
        Em2cFloorMove(em);
        MotionMove(em, NULL);
        break;
    case 2:
        em->r_no[2]++;
    case 3:
        wk->flag &= ~0x40;
        if (MotionMove(em, NULL)) {
            if (em->hp > 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xE;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 3;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em2c_R1_Dm_04(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    float ang;
    float max;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 17), EmMotion(em, 18), 5, 1, 0);
        wk->field_0x4 = 30;
        EffectEspDelete(0, wk->field_0x826, em, NULL);
        EffectEspgenDelete(0, wk->field_0x826, em);
        EffectEfmDelete(0, wk->field_0x826, em);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->field_0x690 = 0;
            if (Em2cAimedCk(em)) {
                if (Em2cBackJumpCk(em)) {
                    break;
                }
                em->r_no[0] = 1;
                em->r_no[1] = 5;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Rnd() % 3 == 0 && Em2cBackJumpCk(em)) {
                break;
            }
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if ((wk->flag & 1) && (Rnd() & 1)) {
                if (wk->field_0x404 < RAD(30.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 2;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 1;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if ((em->motion.field_0xcc & 4) && (wk->flag & 1)) {
            ang = ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI));
            max = 12250000.0f;
            if (ang > RAD(90.0f)) {
                max = 4000000.0f;
            }
            if (em->pl_dist < max && wk->field_0x3f4 < RAD(30.0f)) {
                if (pPL->r_no[0] != 0 && pPL->r_no[1] != 6 && ItemMgr.bulletNumCurrent() == 0 && Rnd() % 10 >= 5
                    && !(wk->flag & 0x800)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 7;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else if (em->pl_dist < 6250000.0f && ang < RAD(90.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 9;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    switch ((u8)(Rnd() % 3)) {
                    default:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0xB;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    case 1:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0xC;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    case 2:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0xA;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    }
                }
                break;
            }
            if ((Rnd() & 1) && wk->field_0x404 < RAD(30.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
            break;
        }
        if (Em2cAimedCk(em)) {
            if (Em2cBackJumpCk(em)) {
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em2c_R1_Dm_05(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag &= ~8;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 46), EmMotion(em, 47), 5, 1, 0);
        SndStop(wk->field_0x81c, 0);
        wk->field_0x820 = 2;
        SndCall(8, 0x33, &em->pos, em->id, 0, em);
        SndCall(8, 0x34, &em->pos, em->id, 0, em);
        EffectEspDelete(0, wk->field_0x826, em, NULL);
        EffectEspgenDelete(0, wk->field_0x826, em);
        EffectEfmDelete(0, wk->field_0x826, em);
        wk->field_0x824 = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x18;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->pl_dist < 2250000.0f && wk->field_0x824 == 0
            && ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI)) < RAD(45.0f)) {
            ActBtn.set((ACTION_TYPE)7, (SCE_PRIORITY)0xB, (void*)Em2cActKick, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
        }
        break;
    }
}

static void Em2c_R1_Dm_06(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec dir;
    float floor;

    wk->flag |= 0x40;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        PSVECScale(&wk->field_0x6a0, &wk->field_0x640, 100.0f);
        em->pos = pPL->pos;
        em->pos.y += 6000.0f;
        em->ang.y = pPL->ang.y + PI;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionSetCore(em, &em->motion, EmMotion(em, 104), NULL, 0, 5, 0);
        em->be_flag |= 2;
        em->field_0x188 = 1.0f;
        EstSet(em, -1, NULL, NULL, 0x24, 1, 0, wk->field_0x827, em, NULL);
        EstSet(em, -1, NULL, NULL, 0x24, 6, 0, wk->field_0x827, em, NULL);
        SndStop(wk->field_0x81c, 0);
        wk->field_0x820 = 2;
        SndCall(8, 0x33, &em->pos, em->id, 0, em);
        SndCall(8, 0x34, &em->pos, em->id, 0, em);
        wk->flag |= 0x4000;
        EffectEspDelete(0, wk->field_0x826, em, NULL);
        EffectEspgenDelete(0, wk->field_0x826, em);
        EffectEfmDelete(0, wk->field_0x826, em);
        em->r_no[2]++;
    case 1:
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        wk->field_0x640.y -= 20.0f;
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            MotionSetCore(em, &em->motion, EmMotion(em, 105), EmMotion(em, 106), 5, 1, 0);
            MotionMove(em, NULL);
            Em2cHandSeCall(em);
            em->atari_info.on();
            em->r_no[2] = 2;
            break;
        }
        MotionMove(em, NULL);
        break;
    case 2:
        em->r_no[2]++;
    case 3:
        wk->flag &= ~0x40;
        if (MotionMove(em, NULL)) {
            if (em->hp > 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xE;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 3;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em2cActKick(cEm* em)
{
    EM2C_WORK* wk = &((cEm2c*)em)->wk;

    SetPlDamage(em, Em2cPlKick);
    pPL->dmg_info.set(0, 30);
    if (pSUB && !pSUB->dmg_info.isDamage()) {
        pSUB->dmg_info.set(0, 30);
    }
    wk->field_0x824 = 1;
    GameAddPoint(LVADD_9);
}

static void Em2cPlKick(cPlayer* pl)
{
    Vec pos;

    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.set(0, 30);
    STA_ON(STATUS_FLAG_41);
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 124), NULL, 6, 1, 0);
        pl->field_0x4d4 = 10;
        pl->field_0x4d8 = 33;
        GameAddPoint(LVADD_9);
        pl->field_0x4d0 = 17;
        pl->r_no[3] = Rnd() & 3;
        pl->r_no[2]++;
    case 1:
        if (pl->field_0x4d4) {
            pl->field_0x4d4--;
            pl->ang.y += Muku(&pl->pos, &pl->field_0x490->pos, pl->ang.y, RAD(11.25f));
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
            if (pl->field_0x4d4 == 0) {
                SndCall(1, 0x11, &pl->pos, 0, 0, pl);
                SndCall(1, 0x10, &pl->pos, 0, 0, pl);
            }
        }
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
            if (pl->field_0x4d0 == 0) {
                pos.x = 0.0f;
                pos.y = 1500.0f;
                pos.z = 300.0f;
                PSMTXMultVec(pPL->field_0x10, &pos, &pos);
                if (PlWepHitCheck3(&pos, 0x14, 1200.0f, 10)) {
                    SndCall(1, 0xF, &pl->pos, 0, 0, pl);
                }
                pos.x = 0.0f;
                pos.y = 1000.0f;
                pos.z = 300.0f;
                PSMTXMultVec(pPL->field_0x10, &pos, &pos);
                if (PlWepHitCheck3(&pos, 0x14, 1200.0f, 10)) {
                    SndCall(1, 0xF, &pl->pos, 0, 0, pl);
                }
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
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void Em2c_R1_Dm_07(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    u32 flag;

    wk->flag |= 0x100;
    switch (em->r_no[2]) {
    case 0:
        flag = (em->motion.flag & 0x40) ? 1 : 0x41;
        if (ABSF(Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI)) < RAD(90.0f)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 58), EmMotion(em, 59), 5, flag, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 60), EmMotion(em, 61), 5, flag, 0);
        }
        SndStop(wk->field_0x81c, 0);
        wk->field_0x820 = 2;
        SndCall(8, 0xF, &em->pos, em->id, 0, em);
        wk->field_0x4 = 30;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->field_0x690 = 0;
            if (wk->field_0x6d4) {
                if (wk->field_0x404 > RAD(120.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 3;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x18;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1A;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
        } else if (wk->field_0x6d4) {
            wk->flag &= ~8;
        }
        if (wk->field_0x6d4 == 0) {
            wk->field_0x690 = 0;
            em->r_no[0] = 1;
            em->r_no[1] = 0x1A;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->pl_dist < 2250000.0f && wk->field_0x824 == 0 && wk->field_0x6d4
            && ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI)) < RAD(45.0f)) {
            ActBtn.set((ACTION_TYPE)7, (SCE_PRIORITY)0xB, (void*)Em2cActKick, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
        }
        break;
    }
}

static void Em2c_R1_Dm_08(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (ABSF(Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI)) < RAD(90.0f)) {
            em->ang.y += Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
            MotionSetCore(em, &em->motion, EmMotion(em, 62), EmMotion(em, 63), 5, 1, 0);
            EstSet(em, -1, NULL, NULL, 0x24, 0x28, 0, 0, em, NULL);
        } else {
            em->ang.y += Muku(&em->dmg_info.pos, &em->pos, em->ang.y, PI);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
            MotionSetCore(em, &em->motion, EmMotion(em, 64), EmMotion(em, 65), 5, 1, 0);
            EstSet(em, -1, NULL, NULL, 0x24, 0x29, 0, 0, em, NULL);
        }
        if (em->hp > 0) {
            SndStop(wk->field_0x81c, 0);
            wk->field_0x820 = 2;
            SndCall(8, 0xF, &em->pos, em->id, 0, em);
        }
        wk->flag |= 0x4000;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0xE;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em2c_R0_Die(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em2c_R1_Die_tbl[em->r_no[1]](em);
}

static void Em2c_R1_Die_00(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        EmSetDie(em);
        EmReserveDropItem(em);
        em->clearStatus(EM_STATUS_5);
        em->setStatus(EM_STATUS_8);
        EmSetDropItem(em);
        EffectEspDelete(0, wk->field_0x827, em, NULL);
        EffectEspgenDelete(0, wk->field_0x827, em);
        EffectEfmDelete(0, wk->field_0x827, em);
        if (em->be_flag & 2) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x24, 0x31, 0, 0, NULL, NULL);
        }
        wk->field_0x4 = 30;
        wk->field_0x8 = 150;
        wk->field_0x694 = 1.0f;
        em->r_no[2]++;
    case 1:
        break;
    }
}

static void Em2c_R1_Die_01(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 144), EmMotion(em, 145), 5, 1, 0);
        EmSetDieCnt(em);
        EffectEspDelete(0, wk->field_0x827, em, NULL);
        EffectEspgenDelete(0, wk->field_0x827, em);
        EffectEfmDelete(0, wk->field_0x827, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x24, 0x33, 0, 0, em, NULL);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em2c_R1_Die_02(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec ang;

    switch (em->r_no[2]) {
    case 0:
        EmSetDieCnt(em);
        wk->field_0x4 = 11;
        wk->field_0x8 = 8;
        em->r_no[2]++;
    case 1:
        if (wk->field_0x8) {
            wk->field_0x8--;
            if (wk->field_0x8 == 0) {
                CAMERA* cam = &pG->camera;
                EffectEspDelete(0, wk->field_0x827, em, NULL);
                EffectEspgenDelete(0, wk->field_0x827, em);
                EffectEfmDelete(0, wk->field_0x827, em);
                ang.x = 0.0f;
                ang.y = GetXZAngle(&em->pos, &cam->pos);
                ang.z = 0.0f;
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x24, 0xA, 0, 0, NULL, NULL);
                EstSet(NULL, 0xFFFFFFFF, &em->pos, &ang, 0x24, 0x32, 0, 0, NULL, NULL);
                SndCall(8, 0x41, &em->pos, em->id, 0, em);
            }
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
            break;
        }
        em->be_flag &= ~2;
        em->r_no[0] = 3;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
}

static void Em2c_R1_Die_03(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (wk->flag & 0x4000) {
            MotionSetCore(em, &em->motion, EmMotion(em, 147), NULL, 5, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 109), EmMotion(em, 110), 5, 1, 0);
        }
        EmSetDieCnt(em);
        EffectEspDelete(0, wk->field_0x827, em, NULL);
        EffectEspgenDelete(0, wk->field_0x827, em);
        EffectEfmDelete(0, wk->field_0x827, em);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em2c_R1_Die_04(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec dir;
    Mtx mat;
    float floor;

    wk->flag |= 0x40;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        PSVECScale(&wk->field_0x6a0, &wk->field_0x640, 100.0f);
        PSVECScale(&wk->field_0x6a0, &dir, 700.0f);
        PSVECAdd(&em->pos, &dir, &em->pos);
        TransMatrix(em->field_0x10, em->pos);
        PSMTXRotRad(mat, 'x', PI);
        PSMTXConcat(em->field_0x10, mat, em->field_0x10);
        MotionSetCore(em, &em->motion, EmMotion(em, 104), NULL, 0, 5, 0);
        wk->flag |= 0x4000;
        EffectEspDelete(0, wk->field_0x827, em, NULL);
        EffectEspgenDelete(0, wk->field_0x827, em);
        EffectEfmDelete(0, wk->field_0x827, em);
        EmSetDieCnt(em);
        em->r_no[2]++;
    case 1:
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        wk->field_0x640.y -= 20.0f;
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        PSVECAdd(&em->pos, &wk->field_0x640, &em->pos);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            MotionSetCore(em, &em->motion, EmMotion(em, 105), EmMotion(em, 106), 5, 1, 0);
            MotionMove(em, NULL);
            Em2cFootEffSet(em);
            em->r_no[2] = 2;
            break;
        }
        Em2cFloorMove(em);
        MotionMove(em, NULL);
        break;
    case 2:
        em->r_no[2]++;
    case 3:
        wk->flag &= ~0x40;
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 3;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em2cRouteCk(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec pos;
    Vec from;
    Vec to;
    int flag;

    if (em->hp <= 0) {
        return;
    }
    flag = 0;
    if (ABSF(pPL->pos.y - em->pos.y) > 1000.0f) {
        flag = 1;
    }
    RouteCkToPos(em, &pPL->pos, &wk->field_0x420, flag, NULL);
    wk->field_0x3f0 = Muku(&em->pos, &wk->field_0x420, em->ang.y, PI);
    wk->field_0x3f4 = ABSF(wk->field_0x3f0);
    if (em->r_no[0] == 0) {
        wk->field_0x3f0 = 0.0f;
        wk->field_0x3f4 = 0.0f;
        em->pl_dist = 1e8f;
    }
    pos = pPL->pos;
    pos.y += 1800.0f;
    wk->field_0x4f8 = Em2cGetAngle(em, &pos);
    wk->field_0x4fc = ABSF(wk->field_0x4f8);
    wk->flag &= ~1;
    if (em->r_no[0] != 0) {
        from = em->getPartsPtr(0)->world;
        to.x = pPL->pos.x;
        to.y = pPL->pos.y + 1500.0f;
        to.z = pPL->pos.z;
        if (!EatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
            wk->flag |= 1;
        }
    }
    wk->field_0x40c = RouteCkPosToPosDis(&em->pos, &pPL->pos);
    wk->field_0x410 = RouteCkPosToPosDis(&wk->field_0x460, &pPL->pos);
    wk->field_0x440 = wk->field_0x420;
    wk->field_0x400 = wk->field_0x3f0;
    wk->field_0x404 = wk->field_0x3f4;
    wk->field_0x408 = em->pl_dist;
    wk->field_0x450 = pPL;
    wk->flag &= ~4;
}

static int Em2cGetDmVal(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    u32 near = 0;
    int damage;

    if (em->dmg_info.yarare->field_0x30 < 3.6e7f) {
        near = 1;
    }
    damage = 100;
    if (em->dmg_info.kind < 0x31) {
        damage = GetWepDmVal(em, em->dmg_info.kind, near);
    }
    if (wk->flag & 0x800) {
        damage *= 3;
    }
    return damage;
}

static int Em2cAtkHitCk(cEm2c* em, u32 type, u32 no)
{
    EM2C_WORK* wk = &em->wk;
    ATK_INFO* atk;
    cParts* parts;
    int hit;

    if (wk->field_0x823) {
        return 0;
    }
    atk = &Em2c_atk[type];
    parts = em->getPartsPtr(no);
    hit = EmAtkHitCk(atk, &parts->world, &parts->field_0xa0, 0);
    if (hit) {
    if (hit & 1) {
        switch (type) {
        case 0:
            if (em->motion.flag & 0x40) {
                pPL->dmg_info.pos = em->pos;
                EmPlBloodSet2(em, &parts->world, 1, 0x24, 0x18);
            } else {
                pPL->dmg_info.pos = em->pos;
                EmPlBloodSet2(em, &parts->world, 1, 0x24, 0x17);
            }
            if (pG->pl_life <= 0) {
                Em2cPlHeadBreak();
            } else {
                PlSetFace(1);
                SetPlDamage(em, Em2cPlDamage_00);
                if (ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI)) < RAD(90.0f)) {
                    pPL->ang.y += Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
                    pPL->r_no[3] = 0;
                } else {
                    pPL->ang.y += Muku(&em->pos, &pPL->pos, pPL->ang.y, PI);
                    pPL->r_no[3] = 1;
                }
                if (em->motion.flag & 0x40) {
                    if (pPL->r_no[3]) {
                        pPL->r_no[3] = 0;
                    } else {
                        pPL->r_no[3] = 1;
                    }
                }
            }
            break;
        case 3:
            if (em->motion.flag & 0x40) {
                pPL->dmg_info.pos = em->pos;
                EmPlBloodSet2(em, &parts->world, 1, 0x24, 0x18);
            } else {
                pPL->dmg_info.pos = em->pos;
                EmPlBloodSet2(em, &parts->world, 1, 0x24, 0x17);
            }
            if (pG->pl_life <= 0) {
                Em2cPlHeadBreak();
            }
            break;
        case 4:
            pPL->dmg_info.pos = em->pos;
            EmPlBloodSet2(em, &parts->world, 1, 0x24, 0x22);
            if (pG->pl_life <= 0) {
                Em2cPlHeadBreak();
            }
            break;
        case 1:
            pPL->dmg_info.pos = em->pos;
            EmPlBloodSet2(em, &parts->world, 1, 0x24, 0x15);
            if (pG->pl_life <= 0) {
                pG->pl_life = 0;
                SetPlDamage(em, Em2cPlDie_00);
            } else {
                pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
                PlSetDamage(8, 0, 0);
            }
            break;
        case 2:
            EmPlBloodSet2(em, &parts->world, 1, 0x24, 0x19);
            pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
            PlSetDamage(8, 0, 0);
            break;
        case 7:
            EmPlBloodSet2(em, &parts->world, 1, 0x24, 0x1A);
            if (pG->pl_life <= 0) {
                pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
                PlSetDamage(8, 0, 0);
            } else {
                PlSetFace(1);
                SetPlDamage(em, Em2cPlDamage_01);
            }
            break;
        case 5:
            EmPlBloodSet2(em, &parts->world, 1, 0x24, 0x1C);
            EstSet(pPL, -1, NULL, NULL, 0x24, 0x1D, 0, 0, pPL, NULL);
            if (pG->pl_life <= 0) {
                pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
                PlSetDamage(8, 0, 0);
            } else {
                PlSetFace(1);
                SetPlDamage(em, Em2cPlDamage_01);
            }
            break;
        }
        wk->field_0x823 = 1;
        em->field_0x4ac |= 4;
    }
    if (hit & 2) {
        EmSubBloodSet(em, &parts->world, 1, 0xFF, 0xFF);
        wk->field_0x823 = 1;
    }
    QuakeExec(0, 0, 5, 22.0f, 2);
    SndCall(8, 0xD, &em->pos, em->id, 0, em);
    VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
    return 1;
    }
    return 0;
}

static void Em2cScaleMove(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    cParts* parts;
    Mtx mat;
    Vec sca;

    if (em->r_no[0] != 3) {
        return;
    }
    if (em->r_no[1] != 0) {
        return;
    }
    PSMTXIdentity(mat);
    sca.x = 1.0f;
    sca.y = wk->field_0x694;
    sca.z = 1.0f;
    ScaleMatrix(mat, sca);
    for (parts = em->parts; parts; parts = parts->next_parts) {
        PSMTXConcat(mat, parts->field_0x10, parts->field_0x10);
        parts->field_0x10[3][0] = parts->world.x;
        parts->field_0x10[3][1] = parts->world.y;
        parts->field_0x10[3][2] = parts->world.z;
    }
}

static bool Em2cAimedCk(cEm2c* em)
{
    Mtx mat;
    Vec pos;
    cParts* parts;

    if (pPL->r_no[0] != 0) {
        return false;
    }
    if (pPL->r_no[1] != 6) {
        return false;
    }
    if (em->pl_dist > 144000000.0f) {
        return false;
    }
    if (pG->field_0x7ee2 == 0x10) {
        return false;
    }
    if (pG->rank < 2) {
        return false;
    }
    if (ItemMgr.bulletNumCurrent() == 0) {
        return false;
    }
    switch (pG->field_0x7ee2) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 11:
    case 12:
    case 16:
    case 17:
    case 27:
    case 29:
    case 38:
    case 39:
    case 43:
        return false;
    }
    float ang = ABSF(Muku(&em->pos, &pPL->pos, em->ang.y, PI));
    if (ang > RAD(45.0f)) {
        return false;
    }
    cEm* target = pPL->field_0x958->field_0x34->field_0x430;
    if (target && target == em) {
        return true;
    }
    parts = pPL->getPartsPtr(10);
    PSMTXInverse(parts->field_0x10, mat);
    parts = em->getPartsPtr(0);
    PSMTXMultVec(mat, &parts->world, &pos);
    if (pos.x > 0.0f) {
        return false;
    }
    if (pos.z > 800.0f) {
        return false;
    }
    if (pos.z < -800.0f) {
        return false;
    }
    if (pos.y > 800.0f) {
        return false;
    }
    if (pos.y < -800.0f) {
        return false;
    }
    return true;
}

static bool Em2cWallMove(cEm2c* em, float rate)
{
    EM2C_WORK* wk = &em->wk;
    Mtx mat;
    Vec norm;
    Vec norm0;
    Vec norm1;
    Vec norm2;
    Vec norm3;
    Vec hit;
    Vec from;
    Vec to;
    Vec up;
    Vec axis;
    float dot;
    float rad;

    PSMTXCopy(em->field_0x10, mat);
    TransMatrix(mat, em->pos);
    from.x = 0.0f;
    from.y = 700.0f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = -500.0f;
    to.z = 1200.0f;
    PSMTXMultVec(mat, &from, &from);
    PSMTXMultVec(mat, &to, &to);
    norm0.x = 0.0f;
    norm0.y = 0.0f;
    norm0.z = 0.0f;
    if (SatMgr.hitCheck(from, to, NULL, &norm, 0, 0x383830)) {
        norm0 = norm;
    }
    from.x = 0.0f;
    from.y = 700.0f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = -500.0f;
    to.z = -1200.0f;
    PSMTXMultVec(mat, &from, &from);
    PSMTXMultVec(mat, &to, &to);
    norm1.x = 0.0f;
    norm1.y = 0.0f;
    norm1.z = 0.0f;
    if (SatMgr.hitCheck(from, to, NULL, &norm, 0, 0x383830)) {
        norm1 = norm;
    }
    from.x = 0.0f;
    from.y = 700.0f;
    from.z = 0.0f;
    to.x = -1200.0f;
    to.y = -500.0f;
    to.z = 0.0f;
    PSMTXMultVec(mat, &from, &from);
    PSMTXMultVec(mat, &to, &to);
    norm2.x = 0.0f;
    norm2.y = 0.0f;
    norm2.z = 0.0f;
    if (SatMgr.hitCheck(from, to, NULL, &norm, 0, 0x383830)) {
        norm2 = norm;
    }
    from.x = 0.0f;
    from.y = 700.0f;
    from.z = 0.0f;
    to.x = 1200.0f;
    to.y = -500.0f;
    to.z = 0.0f;
    PSMTXMultVec(mat, &from, &from);
    PSMTXMultVec(mat, &to, &to);
    norm3.x = 0.0f;
    norm3.y = 0.0f;
    norm3.z = 0.0f;
    if (SatMgr.hitCheck(from, to, NULL, &norm, 0, 0x383830)) {
        norm3 = norm;
    }
    PSVECAdd(&norm0, &norm1, &axis);
    PSVECAdd(&norm2, &axis, &axis);
    PSVECAdd(&norm3, &axis, &axis);
    if (axis.x == 0.0f && axis.y == 0.0f && axis.z == 0.0f) {
        axis.y = 1.0f;
    }
    VECNormalize(&axis, &wk->field_0x6a0);
    em->motion.state |= 0x40000000;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    PSMTXMultVecSR(em->field_0x10, &up, &up);
    VECNormalize(&up, &up);
    dot = PSVECDotProduct(&up, &wk->field_0x6a0);
    if (dot == -1.0f || dot == 1.0f) {
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
    } else {
        PSVECCrossProduct(&up, &wk->field_0x6a0, &axis);
    }
    rad = acosf(dot);
    if (rad > 0.001f) {
        PSMTXRotAxisRad(mat, &axis, rad * rate);
        PSMTXConcat(mat, em->field_0x10, em->field_0x10);
    }
    TransMatrix(em->field_0x10, em->pos);
    from.x = 0.0f;
    from.y = 600.0f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = -600.0f;
    to.z = 0.0f;
    PSMTXMultVec(em->field_0x10, &from, &from);
    PSMTXMultVec(em->field_0x10, &to, &to);
    if (SatMgr.hitCheck(from, to, &hit, &norm, 0, 0x383830)) {
    em->pos = hit;
    rad = acosf(PSVECDotProduct(&norm, &wk->field_0x6a0));
    rad = Vu0Sinf(rad);
    axis.x = 0.0f;
    axis.y = rad * 700.0f;
    axis.z = 0.0f;
    PSMTXMultVecSR(em->field_0x10, &axis, &axis);
    PSVECAdd(&em->pos, &axis, &em->pos);
    TransMatrix(em->field_0x10, em->pos);
    return true;
    }
    return false;
}

static void Em2cFloorMove(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec up;
    Vec axis;
    Mtx mat;
    float dot;
    float rad;

    wk->field_0x6a0.x = 0.0f;
    wk->field_0x6a0.y = 1.0f;
    wk->field_0x6a0.z = 0.0f;
    em->motion.state |= 0x40000000;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    PSMTXMultVecSR(em->field_0x10, &up, &up);
    VECNormalize(&up, &up);
    dot = PSVECDotProduct(&up, &wk->field_0x6a0);
    if (dot == -1.0f || dot == 1.0f) {
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
    } else {
        PSVECCrossProduct(&up, &wk->field_0x6a0, &axis);
    }
    rad = acosf(dot);
    if (rad > 0.001f) {
        PSMTXRotAxisRad(mat, &axis, rad * 0.2f);
        PSMTXConcat(mat, em->field_0x10, em->field_0x10);
    }
    TransMatrix(em->field_0x10, em->pos);
}

static void Em2cPlHeadBreak()
{
    Vec pos;
    Vec speed;
    Vec ang;
    cParts* parts;
    cObj* obj;
    u32 model;

    if (isEffJpn()) {
        PlSetDamageSe(13);
        EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x24, 0x2E, 0, 0, pPL, NULL);
        return;
    }
    SndCall(1, 0x3E, &pPL->pos, 0, 0, pPL);
    EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x24, 0x2F, 0, 0, pPL, NULL);
    pPL->setHead(0);
    parts = pPL->getPartsPtr(3);
    pos.x = 0.0f;
    pos.y = 68.0f;
    pos.z = 28.0f;
    speed.x = 0.0f;
    speed.y = 80.0f;
    speed.z = -50.0f;
    ang = pPL->ang;
    ang.y += PI;
    ang.y = LIMIT_ANGLE(ang.y);
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    PSMTXMultVecSR(pPL->field_0x10, &speed, &speed);
    if (pG->field_0x7eea == 2) {
        model = DataAdr(pG->field_0x58, 13);
    } else if (pG->field_0x7eed == 2 && pG->field_0x7eea == 0) {
        model = DataAdr(pG->field_0x58, 137);
    } else {
        model = DataAdr(pG->field_0x58, 7);
    }
    obj = SetObj01(DataAdr(pG->field_0x58, 12), model, &pos, &pPL->ang, &speed, 15.0f, 150.0f, 1000, 0x11);
    if (obj) {
        obj->light_info.flag = 1;
        Obj01SetEst(obj, 0xFFFFFFFF, 0xFFFFFFFF, 4, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
    }
    EstSet(obj, 0xFFFFFFFF, NULL, NULL, 0x24, 0x30, 0, 0, obj, NULL);
}

static float Em2cGetAngle(cEm2c* em, Vec* pos)
{
    Mtx mat;
    Vec v;

    PSMTXInverse(em->field_0x10, mat);
    PSMTXMultVec(mat, pos, &v);
    return Vu0Atan2f(v.x, v.z);
}

static bool Em2cThrowLineCk(cEm2c* em)
{
    Vec from;
    Vec to;

    from.x = 0.0f;
    from.y = 500.0f;
    from.z = 500.0f;
    to.x = 0.0f;
    to.y = -1000.0f;
    to.z = 500.0f;
    PSMTXMultVec(em->field_0x10, &from, &from);
    PSMTXMultVec(em->field_0x10, &to, &to);
    if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0x383830)) {
        return false;
    }
    from.x = 0.0f;
    from.y = -500.0f;
    from.z = 500.0f;
    to.x = 0.0f;
    to.y = -500.0f;
    to.z = -1000.0f;
    PSMTXMultVec(em->field_0x10, &from, &from);
    PSMTXMultVec(em->field_0x10, &to, &to);
    if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0x383830)) {
        return false;
    }
    return true;
}

static void Em2cDoorShockCk(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec pos;

    if (wk->field_0x6bc) {
        return;
    }
    if ((u32)wk->field_0x68c >= 4) {
        return;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEmDoor* door = (cEmDoor*)EmMgr.fastAt(i);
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
        EM_DOOR_WORK* dwk = &door->wk;
        float ang = ABSF(Muku2(dwk->base_ang, em->ang.y, PI));
        if (ang > RAD(45.0f) && ang < RAD(135.0f)) {
            continue;
        }
        PSMTXMultVec(dwk->inv_mat, &em->pos, &pos);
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
        if (pos.x > dwk->width) {
            continue;
        }
        if (pos.x < -dwk->width) {
            continue;
        }
        if (pos.y > 500.0f) {
            continue;
        }
        if (pos.y < -500.0f) {
            continue;
        }
        u32 open = door->ckOpen();
        if (open) {
            if (open < 4) {
                continue;
            }
        }
        if (door->hp > 300) {
            door->setShock(0, &em->pos, 0);
            door->hp -= 800;
            if (door->hp <= 0) {
                door->hp = 1;
            }
            wk->field_0x6bc = (u8)(Rnd() % 15) + 15;
            wk->field_0x6b8 = 150;
            if (em->r_no[0] == 1 && em->r_no[1] == 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        } else if (wk->flag & 0x800) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x19;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 9;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
        }
    }
}

static void Em2cDoorCk(cEm2c* em)
{
    Vec pos;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEmDoor* door = (cEmDoor*)EmMgr.fastAt(i);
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
        EM_DOOR_WORK* wk = &door->wk;
        float ang = ABSF(Muku2(wk->base_ang, em->ang.y, PI));
        if (ang > RAD(45.0f) && ang < RAD(135.0f)) {
            continue;
        }
        PSMTXMultVec(wk->inv_mat, &em->pos, &pos);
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
        if (pos.x > wk->width) {
            continue;
        }
        if (pos.x < -wk->width) {
            continue;
        }
        if (pos.y > 500.0f) {
            continue;
        }
        if (pos.y < -500.0f) {
            continue;
        }
        u32 open = door->ckOpen();
        if (open) {
            if (open < 4) {
                continue;
            }
        }
        door->setOpen(&em->pos, 0, 0, 1);
    }
}

static void Em2cClothSet(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    if (em->field_0x11d != 0) {
        return;
    }
    wk->cloth.num = 20;
    wk->cloth.parts_no = Em2c_cloth_parts;
    wk->cloth.left = 0;
    wk->cloth.right = 0;
    wk->cloth.left2 = 0;
    wk->cloth.right2 = 0;
    wk->cloth.parent_no = Em2c_cloth_left;
    wk->cloth.child_no = Em2c_cloth_right;
    wk->cloth.limit_ang = Em2c_cloth_rate;
    wk->cloth.wind_phase = 0;
    wk->cloth.wind_rate = 0;
    wk->cloth.gravity_tbl = 0;
    wk->cloth.resist_tbl = 0;
    wk->cloth.at = 0;
    wk->cloth.at_num = 0;
    wk->cloth.at_em = NULL;
    wk->cloth.gravity = 40.0f;
    wk->cloth.resist = 0.6f;
    wk->cloth.repeat = 0;
    wk->cloth.wind_ang = 0.0f;
    wk->cloth.spring = 0.05f;
    wk->cloth.move_rate = 0.0f;
    wk->cloth.flag = 0;
    wk->cloth.parts = 0;
    PenClothSet(em, &wk->cloth, 100.0f);
}

static void Em2cClothMove(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    if (em->field_0x11d != 0) {
        return;
    }
    if (wk->flag & 0x20000) {
        em->be_flag |= 0x200000;
        return;
    }
    PenClothMove2(em, &wk->cloth);
    for (u32 i = 75; i < 77; i++) {
        cParts* parts = em->getPartsPtr(i);
        PSMTXConcat(parts->parent->field_0x10, parts->field_0x50, parts->field_0x10);
        parts->world.x = parts->field_0x10[3][0];
        parts->world.y = parts->field_0x10[3][1];
        parts->world.z = parts->field_0x10[3][2];
    }
    em->be_flag &= ~0xC00000;
    em->be_flag &= ~0x200000;
}

static void Em2cFootMove(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    cParts* parts;
    int parts_no;

    if (em->motion.se_no == 0) {
        return;
    }
    if (em->field_0x11d != 0) {
        return;
    }
    switch (em->motion.se_no) {
    default:
        return;
    case 1:
        parts_no = 18;
        break;
    case 2:
        parts_no = 22;
        break;
    case 5:
        em->motion.se_no = 0;
        Em2cFootEffSet(em);
        return;
    case 6:
        em->motion.se_no = 0;
        Em2cHandSeCall(em);
        return;
    case 15:
        em->motion.se_no = 0;
        Em2cBodySeCall(em);
        return;
    }
    parts = em->getPartsPtr(parts_no);
    em->getPartsPtr(0);
    if (wk->field_0x6a0.y < 0.0f) {
        EstSet(NULL, -1, &parts->world, NULL, 0x24, 0xD, 0, 0, NULL, NULL);
    }
}

static void Em2cFootEffSet(cEm2c* em)
{
    em->getPartsPtr(0);
    SndCall(8, 4, &em->pos, em->id, 0, em);
    EstSet(em, -1, NULL, NULL, 0x24, 0x2A, 0, 0, NULL, NULL);
}

static void Em2cHandSeCall(cEm2c* em)
{
    cParts* parts = em->getPartsPtr(0);

    SndCall(8, 5, &parts->world, em->id, 0, em);
}

static void Em2cBodySeCall(cEm2c* em)
{
    cParts* parts = em->getPartsPtr(0);

    SndCall(8, 0xE, &parts->world, em->id, 0, em);
}

static bool Em2cFallCk(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    float floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);

    if (em->pos.y - 250.0f < floor) {
        return false;
    }
    wk->field_0x6a0.x = 0.0f;
    wk->field_0x6a0.y = 1.0f;
    wk->field_0x6a0.z = 0.0f;
    em->r_no[0] = 1;
    em->r_no[1] = 0x20;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

static bool Em2cSideCk(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec from;
    Vec to;

    if (!(wk->flag & 0x4000)) {
        return false;
    }
    if (Rnd() & 1) {
        return false;
    }
    if (Em2cFieldCk(em)) {
        return false;
    }
    return false;
}

static bool Em2cBackJumpCk(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec from;
    Vec to;

    if (pG->room_no != 0x221) {
        return false;
    }
    if (Em2cFieldCk(em)) {
        return false;
    }
    to = em->pos;
    from = to;
    from.y += 500.0f;
    to.y += 8000.0f;
    if (!SatMgr.hitCheck(from, to, NULL, NULL, 0, 0x383830)) {
        return false;
    }
    wk->field_0x690 = 0;
    em->r_no[0] = 1;
    em->r_no[1] = 0x11;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

static bool Em2cCk_00(cEm2c* em)
{
    Vec from;
    Vec to;
    Vec dir;

    return false;
}

static bool Em2cCk_01(cEm2c* em)
{
    Vec from;
    Vec to;
    Vec dir;

    return false;
}

static void Em2cNeckMove(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    cParts* parts;
    cParts* neck;
    Vec pos;

    em->getPartsPtr(4);
    parts = pPL->getPartsPtr(4);
    pos.x = 0.0f;
    pos.y = 250.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    if (wk->flag & 0x80) {
        float ang = Muku(&em->pos, &pPL->pos, em->ang.y, RAD(60.0f));
        wk->field_0x6d0 = wk->field_0x6d0 * 0.9f + ang * 0.1f;
    } else {
        wk->field_0x6d0 *= 0.9f;
    }
    neck = em->getPartsPtr(3);
    neck->field_0x114 |= 0x40000000;
    neck->field_0x1b0.x = 0.0f;
    neck->field_0x1b0.y = wk->field_0x6d0;
    neck->field_0x1b0.z = 0.0f;
}

static void Em2cPlDamage_00(cPlayer* pl)
{
    u32 flag;

    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.set(0, 2);
    switch (pl->r_no[2]) {
    case 0:
        if (pl->r_no[3] != 0) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 131), EmMotion(pl, 132), 5, flag, 0);
        PlSetDamageSe(0);
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 15);
            break;
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void Em2cPlDamage_01(cPlayer* pl)
{
    u32 flag;
    void* mot;
    void* seq;

    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        if (Rnd() % 10 >= 5) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        switch ((u8)(Rnd() % 3)) {
        default:
        case 0:
            mot = (void*)DataAdr(pG->field_0x58, 72);
            seq = NULL;
            break;
        case 1:
            mot = (void*)DataAdr(pG->field_0x58, 73);
            seq = NULL;
            break;
        case 2:
            mot = EmMotion(pl, 131);
            seq = EmMotion(pl, 132);
            break;
        }
        MotionSetCore(pl, &pl->motion, mot, seq, 5, flag, 0);
        pl->dmg_info.set(0, 5);
        PlSetDamageSe(0);
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void Em2cActAvoid(cEm* em)
{
    EM2C_WORK* wk = &((cEm2c*)em)->wk;

    SetPlDamage(em, Em2cPlAvoid);
    wk->field_0x824 = 1;
    GameAddPoint(LVADD_9);
}

static void Em2cPlAvoid(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.set(0, 30);
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 115), NULL, 5, 1, 0);
        SndCall(1, 0x48, &pl->pos, 0, 0, pl);
        GameAddPoint(LVADD_11);
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void Em2cActAvoid2(cEm* em)
{
    EM2C_WORK* wk = &((cEm2c*)em)->wk;

    SetPlDamage(em, Em2cPlAvoid2);
    wk->field_0x824 = 1;
    GameAddPoint(LVADD_9);
}

static void Em2cPlAvoid2(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.time = 30;
    switch (pl->r_no[2]) {
    case 0: {
        u32 wall;
        u32 side;
        Vec from;
        Vec to;

        Muku(&pl->field_0x490->pos, &pl->pos, pl->ang.y, PI);
        side = Rnd() & 1;
        wall = 0;
        from.x = 0.0f;
        from.y = 500.0f;
        from.z = 0.0f;
        to.x = 2000.0f;
        to.y = 500.0f;
        to.z = 1000.0f;
        PSMTXMultVec(pl->field_0x10, &from, &from);
        PSMTXMultVec(pl->field_0x10, &to, &to);
        if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
            wall |= 1;
        }
        from.x = 0.0f;
        from.y = 500.0f;
        from.z = 0.0f;
        to.x = -2000.0f;
        to.y = 500.0f;
        to.z = 1000.0f;
        PSMTXMultVec(pl->field_0x10, &from, &from);
        PSMTXMultVec(pl->field_0x10, &to, &to);
        if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
            wall |= 2;
        }
        if (wall == 3) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 133), NULL, 5, 1, 5);
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 0x14, 0, 0, pl, NULL);
            SndCall(1, 0x43, &pl->getPartsPtr(4)->world, 0, 0, pl);
            SndCall(1, 0x44, &pl->getPartsPtr(4)->world, 0, 0, pl);
            pl->field_0x4d8 = 0;
        } else {
            if (wall & 1) {
                side = 1;
            }
            if (wall & 2) {
                side = 0;
            }
            if (side) {
                MotionSetCore(pl, &pl->motion, EmMotion(pl, 116), EmMotion(pl, 117), 5, 1, 0);
            } else {
                MotionSetCore(pl, &pl->motion, EmMotion(pl, 116), EmMotion(pl, 117), 5, 0x41, 0);
            }
            SndCall(1, 0x48, &pl->pos, 0, 0, pl);
            SndCall(1, 0x11, &pl->getPartsPtr(4)->world, 0, 0, pl);
            pl->field_0x4d8 = 1;
        }
        GameAddPoint(LVADD_11);
        pl->field_0x4d0 = 50;
        pl->field_0x4d4 = 15;
        pl->r_no[2]++;
    }
    case 1:
        if (pl->field_0x4d8) {
            Em2cPlActCamera((cEm2c*)pl->field_0x490);
            if (pl->motion.field_0xd4 > 11.7f && pl->motion.field_0xd4 < 12.3f) {
                EstSet(NULL, 0xFFFFFFFF, &pl->pos, NULL, 3, 0x13, 0, 0, NULL, NULL);
                SndCall(5, 5, &pl->pos, 0, 0, pl);
            }
        } else {
            if (pl->motion.field_0xd4 > 10.7f && pl->motion.field_0xd4 < 11.3f) {
                SndCall(1, 0x4F, &pl->pos, 0, 0, pl);
            }
            if (pl->motion.field_0xd4 > 21.7f && pl->motion.field_0xd4 < 22.3f) {
                SndCall(5, 0x14, &pl->pos, 0, 0, pl);
            }
            if ((pl->motion.field_0xd4 > 36.7f && pl->motion.field_0xd4 < 37.3f)
                || (pl->motion.field_0xd4 > 49.7f && pl->motion.field_0xd4 < 50.3f)) {
                SndCall(5, 2, &pl->pos, 0, 0, pl);
            }
            if ((pl->motion.field_0xd4 > 37.7f && pl->motion.field_0xd4 < 38.3f)
                || (pl->motion.field_0xd4 > 50.7f && pl->motion.field_0xd4 < 51.3f)) {
                SndCall(5, 3, &pl->pos, 0, 0, pl);
            }
        }
        if (pl->field_0x4d4) {
            pl->ang.y += Muku(&pl->pos, &pl->field_0x490->pos, pl->ang.y, RAD(22.5f));
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        }
        if (MotionMove(pl, NULL)) {
            pl->field_0x4d0 = 0;
        }
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else {
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

/* The camera behind the player while he jumps aside. */
static void Em2cPlActCamera(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    Vec target;
    Vec pos;
    Vec hit;
    Vec dir;
    float len;

    wk->camera.fovy = cam->fovy;
    target.x = -376.0f;
    target.y = 575.0f;
    target.z = -1831.0f;
    pos.x = -244.0f;
    pos.y = 809.0f;
    pos.z = 52.6f;
    PSMTXMultVec(pPL->field_0x10, &target, &target);
    PSMTXMultVec(pPL->field_0x10, &pos, &pos);
    PosToPos(&cam->target, &pos, &wk->camera.target, 1.0f);
    PosToPos(&cam->pos, &target, &wk->camera.pos, 1.0f);
    if (EatMgr.hitCheck(wk->camera.target, wk->camera.pos, &hit, NULL, 0x8000, 0)) {
        PSVECSubtract(&hit, &wk->camera.target, &dir);
        len = SQRTF(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        len -= 250.0f;
        VECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, len);
        PSVECAdd(&wk->camera.target, &dir, &wk->camera.pos);
    }
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    CameraSetOrientationUp(&wk->camera);
    CamCtrl.SetExtraCamera(&wk->camera);
}

static void Em2cActAvoid3(cEm* em)
{
    EM2C_WORK* wk = &((cEm2c*)em)->wk;

    SetPlDamage(em, Em2cPlAvoid3);
    wk->field_0x824 = 1;
    GameAddPoint(LVADD_9);
}

static void Em2cPlAvoid3(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.time = 120;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 133), NULL, 5, 1, 5);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 0x14, 0, 0, pl, NULL);
        SndCall(1, 0x43, &pl->getPartsPtr(4)->world, 0, 0, pl);
        SndCall(1, 0x44, &pl->getPartsPtr(4)->world, 0, 0, pl);
        pl->field_0x4d8 = 0;
        GameAddPoint(LVADD_11);
        pl->field_0x4d0 = 35;
        pl->field_0x4d4 = 0;
        pl->r_no[2]++;
    case 1:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else if (Key.on & 0x1F) {
            pl->field_0x4d4 = 1;
        }
        if (pl->motion.field_0xd4 > 20.7f && pl->motion.field_0xd4 < 21.3f) {
            SndCall(5, 2, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 33.7f && pl->motion.field_0xd4 < 34.3f) {
            SndCall(5, 3, &pl->pos, 0, 0, pl);
        }
        if (MotionMove(pl, NULL) || pl->field_0x4d4) {
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void Em2cActAvoid4(cEm* em)
{
    EM2C_WORK* wk = &((cEm2c*)em)->wk;

    SetPlDamage(em, Em2cPlAvoid4);
    wk->field_0x824 = 1;
    GameAddPoint(LVADD_9);
}

static void Em2cPlAvoid4(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 133), NULL, 5, 1, 5);
        SndCall(1, 0x43, &pl->getPartsPtr(4)->world, 0, 0, pl);
        SndCall(1, 0x44, &pl->getPartsPtr(4)->world, 0, 0, pl);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 0x14, 0, 0, pl, NULL);
        pl->field_0x4d8 = 0;
        GameAddPoint(LVADD_11);
        pl->dmg_info.time = 20;
        pl->field_0x4d0 = 35;
        pl->field_0x4d4 = 0;
        pl->r_no[2]++;
    case 1:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else if (Key.on & 0x1F) {
            pl->field_0x4d4 = 1;
        }
        if (pl->motion.field_0xd4 > 20.7f && pl->motion.field_0xd4 < 21.3f) {
            SndCall(5, 2, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 33.7f && pl->motion.field_0xd4 < 34.3f) {
            SndCall(5, 3, &pl->pos, 0, 0, pl);
        }
        if (MotionMove(pl, NULL) || pl->field_0x4d4) {
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void Em2cAimMotionSet(cEm2c* em, void* mot0, void* mot1, void* mot2, void* mot3, void* mot4, void* mot5, u32 flag)
{
    EM2C_WORK* wk = &em->wk;
    MOTION_INFO* info;
    void* mot;
    void* seq;
    float rate = ABSF(wk->field_0x704);

    MotionSetCore(em, &em->motion, mot0, mot3, wk->field_0x708, flag, wk->field_0x70c);
    if (wk->field_0x704 > 0.0f) {
        mot = mot1;
        seq = mot4;
    } else {
        mot = mot2;
        seq = mot5;
    }
    info = &wk->motion2;
    MotionSetCore(em, info, mot, seq, wk->field_0x708, flag, wk->field_0x70c);
    em->field_0x310 = info;
    info->blend_ratio = rate * (1.0f / 256.0f);
    if (wk->field_0x708) {
        wk->field_0x708--;
    }
    wk->field_0x70c++;
    if (wk->field_0x70c >= (u16)em->motion.field_0xdc) {
        wk->field_0x70c = 0;
    }
}

static void Em2cAimMotionSet2(cEm2c* em, void* mot0, void* mot1, void* mot2, void* mot3, u32 flag)
{
    EM2C_WORK* wk = &em->wk;
    MOTION_INFO* info;
    float rate = ABSF(wk->field_0x704);

    MotionSetCore(em, &em->motion, mot0, mot2, wk->field_0x708, flag, wk->field_0x70c);
    info = &wk->motion2;
    MotionSetCore(em, info, mot1, mot3, wk->field_0x708, flag, wk->field_0x70c);
    em->field_0x310 = info;
    info->blend_ratio = rate * (1.0f / 256.0f);
    if (wk->field_0x708) {
        wk->field_0x708--;
    }
    wk->field_0x70c++;
    if (wk->field_0x70c >= (u16)em->motion.field_0xdc) {
        wk->field_0x70c = 0;
    }
}

static void Em2cTexInit(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    TEXBLEND_TBL* tbl = &wk->tex_blend;
    TexRenderMng* tex;

    wk->tex_render = Ctrl12GetTexRenderEm2c(wk->ctrl12);
    if (wk->tex_render) {
        tbl->field_0x00 = 1;
        tbl->field_0x01 = 0;
        tbl->field_0x04 = 0xF7;
        tbl->field_0x05 = wk->tex_render->field_0x58;
        wk->tex_render->type = (RTX_REPTYPE)1;
        tex = wk->tex_render;
        tex->width = 64;
        tex->height = 64;
    }
}

static void Em2cTexBlendSet(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    TEXBLEND_TBL* tbl = &wk->tex_blend;

    wk->flag |= 0x800;
    wk->field_0x6d4 = 900;
    RMF_ON(0);
    if (wk->tex_render) {
        em->model_info->setTexBlendTbl(tbl);
        em->model_info->setBlendRatio(0xFF);
        em->model_info->setBlendType((TEXANM_BLND_TYPE)2);
        em->model_info->field_0x34 = 3;
    }
}

static bool Em2cFieldCk(cEm2c* em)
{
    if (pG->emi == NULL) {
        return false;
    }
    for (u32 i = 0; i < pG->emi->num; i++) {
        EMI_POINT* point = &pG->emi->point[i];
        if (point->type != 0x10) {
            continue;
        }
        float dis = SQ_DIST_XZ(&em->pos, &point->pos);
        if (dis > 2250000.0f) {
            continue;
        }
        return true;
    }
    return false;
}

static void Em2cHideOn(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    if (wk->field_0x6d8) {
        return;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (e->id != 0x2C) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (e == em) {
            continue;
        }
        if (e->field_0x11d != 1) {
            continue;
        }
        wk->field_0x6d8 = e;
        return;
    }
}

static bool Em2cHideCk(cEm2c* em)
{
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (e->id != 0x51 && e->id != 0x5E) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (e == em) {
            continue;
        }
        float dis = SQ_DIST_XZ(&em->pos, &e->pos);
        if (dis > 4000000.0f) {
            continue;
        }
        return true;
    }
    return false;
}

static bool Em2cAreaCk(cEm2c* em)
{
    Mtx mat;
    Vec pos;

    for (u32 i = 0; i < 3; i++) {
        PSMTXRotRad(mat, 'y', Em2c_area_ang[i]);
        TransMatrix(mat, Em2c_area_pos[i]);
        PSMTXInverse(mat, mat);
        PSMTXMultVec(mat, &em->pos, &pos);
        if (pos.x > -Em2c_area_width[i] && pos.x < Em2c_area_width[i] && pos.z > -1000.0f) {
            return false;
        }
    }
    return true;
}

static bool Em2cShutterCk(cEm2c* em)
{
    Mtx mat;
    Vec pos;

    if (em->pl_dist < 25000000.0f) {
        return false;
    }
    float ang = ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI));
    if (ang < RAD(120.0f)) {
        return false;
    }
    for (u32 i = 1; i < 2; i++) {
        PSMTXRotRad(mat, 'y', Em2c_shutter_ang[i]);
        TransMatrix(mat, Em2c_shutter_pos[i]);
        PSMTXInverse(mat, mat);
        PSMTXMultVec(mat, &pPL->pos, &pos);
        if (pos.z > 5000.0f && pos.z < 10000.0f) {
            em->setPos(Em2c_shutter_pos[i]);
            em->old_pos = em->pos;
            em->ang.y = Em2c_shutter_ang[i];
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return true;
        }
    }
    return false;
}

static void Em2cLiftCk(cEm2c* em)
{
    em->pos = pPL->pos;
    em->pos.y = 4330.0f;
    em->ang.y = pPL->ang.y + PI;
    em->ang.y = LIMIT_ANGLE(em->ang.y);
    if (pG->emi == NULL) {
        return;
    }
    float min = 1e10f;
    for (u32 i = 0; i < pG->emi->num; i++) {
        EMI_POINT* point = &pG->emi->point[i];
        if (point->type != 0x12) {
            continue;
        }
        float dis = SQ_DIST_XZ(&pPL->pos, &point->pos);
        if (dis < 1000000.0f) {
            continue;
        }
        if (min < dis) {
            continue;
        }
        min = dis;
        em->pos = point->pos;
        em->pos.y = 4330.0f;
    }
}

static void Em2cFindSet(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    if (wk->field_0x820) {
        wk->field_0x820--;
        return;
    }
    wk->field_0x820 = 59;
    wk->field_0x81c = SndCall(8, 0x46, &em->pos, em->id, 0, em);
}

static void Em2cSeMove(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    if (em->motion.se_no == 0) {
        return;
    }
    switch (em->motion.se_no) {
    case 0x05:
    case 0x06:
    case 0x07:
    case 0x0A:
    case 0x0B:
    case 0x0C:
    case 0x0D:
    case 0x0E:
    case 0x0F:
    case 0x10:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x25:
    case 0x27:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x3A:
    case 0x3B:
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
        SndStop(wk->field_0x81c, 0);
        wk->field_0x820 = 2;
        break;
    }
}
