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
void Em2cDamageCk(cEm2c* em);
void Em2cDamageCk2(cEm2c* em);
void Em2cSetInit(cEm2c* em);
void Em2c_R0_Init(cEm2c* em);
void Em2c_R0_Move(cEm2c* em);
void Em2c_R1_ck_none(cEm2c* em);
void Em2c_R1_00(cEm2c* em);
void Em2c_R1_01(cEm2c* em);
void Em2c_R1_02(cEm2c* em);
void Em2c_R1_03(cEm2c* em);
void Em2c_R1_04(cEm2c* em);
void Em2c_R1_05(cEm2c* em);
void Em2c_R1_06(cEm2c* em);
void Em2c_R1_07(cEm2c* em);
void Em2c_R1_08(cEm2c* em);
void Em2c_R1_09(cEm2c* em);
void Em2c_R1_0A(cEm2c* em);
void Em2c_R1_0B(cEm2c* em);
void Em2c_R1_0C(cEm2c* em);
void Em2cPlDie_00(cPlayer* pl);
void Em2c_R1_0D(cEm2c* em);
void Em2c_R1_0E(cEm2c* em);
void Em2c_R1_0F(cEm2c* em);
void Em2c_R1_10(cEm2c* em);
void Em2c_R1_11(cEm2c* em);
void Em2c_R1_12(cEm2c* em);
void Em2c_R1_13(cEm2c* em);
void Em2c_R1_14(cEm2c* em);
void Em2c_R1_15(cEm2c* em);
void Em2c_R1_16(cEm2c* em);
void Em2c_R1_1B(cEm2c* em);
void Em2c_R1_17(cEm2c* em);
void Em2c_R1_18(cEm2c* em);
void Em2c_R1_19(cEm2c* em);
void Em2c_R1_1A(cEm2c* em);
void Em2c_R1_1C(cEm2c* em);
void Em2c_R1_1D(cEm2c* em);
void Em2c_R1_1E(cEm2c* em);
void Em2c_R1_1F(cEm2c* em);
void Em2c_R1_20(cEm2c* em);
void Em2c_R1_21(cEm2c* em);
void Em2c_R1_22(cEm2c* em);
void Em2c_R1_23(cEm2c* em);
void Em2c_R1_24(cEm2c* em);
void Em2c_R1_25(cEm2c* em);
void Em2c_R0_Damage(cEm2c* em);
void Em2c_R1_Dm_00(cEm2c* em);
void Em2c_R1_Dm_01(cEm2c* em);
void Em2c_R1_Dm_02(cEm2c* em);
void Em2c_R1_Dm_03(cEm2c* em);
void Em2c_R1_Dm_04(cEm2c* em);
void Em2c_R1_Dm_05(cEm2c* em);
void Em2c_R1_Dm_06(cEm2c* em);
void Em2cActKick(cEm* em);
void Em2cPlKick(cPlayer* pl);
void Em2c_R1_Dm_07(cEm2c* em);
void Em2c_R1_Dm_08(cEm2c* em);
void Em2c_R0_Die(cEm2c* em);
void Em2c_R1_Die_00(cEm2c* em);
void Em2c_R1_Die_01(cEm2c* em);
void Em2c_R1_Die_02(cEm2c* em);
void Em2c_R1_Die_03(cEm2c* em);
void Em2c_R1_Die_04(cEm2c* em);
void Em2cRouteCk(cEm2c* em);
int Em2cGetDmVal(cEm2c* em);
int Em2cAtkHitCk(cEm2c* em, u32 type, u32 flag);
void Em2cScaleMove(cEm2c* em);
bool Em2cAimedCk(cEm2c* em);
bool Em2cWallMove(cEm2c* em, float rate);
void Em2cFloorMove(cEm2c* em);
void Em2cPlHeadBreak();
float Em2cGetAngle(cEm2c* em, Vec* pos);
bool Em2cThrowLineCk(cEm2c* em);
void Em2cDoorShockCk(cEm2c* em);
void Em2cDoorCk(cEm2c* em);
void Em2cClothSet(cEm2c* em);
void Em2cClothMove(cEm2c* em);
void Em2cFootMove(cEm2c* em);
void Em2cFootEffSet(cEm2c* em, u32 parts);
void Em2cHandSeCall(cEm2c* em);
void Em2cBodySeCall(cEm2c* em);
bool Em2cFallCk(cEm2c* em);
bool Em2cSideCk(cEm2c* em);
bool Em2cBackJumpCk(cEm2c* em);
bool Em2cCk_00();
bool Em2cCk_01();
void Em2cNeckMove(cEm2c* em);
void Em2cPlDamage_00(cPlayer* pl);
void Em2cPlDamage_01(cPlayer* pl);
void Em2cActAvoid(cEm* em);
void Em2cPlAvoid(cPlayer* pl);
void Em2cActAvoid2(cEm* em);
void Em2cPlAvoid2(cPlayer* pl);
void Em2cPlActCamera(cPlayer* pl);
void Em2cActAvoid3(cEm* em);
void Em2cPlAvoid3(cPlayer* pl);
void Em2cActAvoid4(cEm* em);
void Em2cPlAvoid4(cPlayer* pl);
void Em2cAimMotionSet(cEm2c* em, void* mot0, void* mot1, void* mot2, void* mot3, void* mot4, void* mot5, u32 flag);
void Em2cAimMotionSet2(cEm2c* em, void* mot0, void* mot1, void* mot2, void* mot3, u32 flag);
void Em2cTexInit(cEm2c* em);
void Em2cTexBlendSet(cEm2c* em);
bool Em2cFieldCk(cEm2c* em);
void Em2cHideOn(cEm2c* em);
bool Em2cHideCk(cEm2c* em);
bool Em2cAreaCk(cEm2c* em);
bool Em2cShutterCk(cEm2c* em);
void Em2cLiftCk(cEm2c* em);
void Em2cFindSet(cEm2c* em);
void Em2cSeMove(cEm2c* em);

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

INCLUDE_ASM(Em2cInit__FP3cEm);

INCLUDE_ASM(Em2cDamageCk__FP5cEm2c);

INCLUDE_ASM(Em2cDamageCk2__FP5cEm2c);

INCLUDE_ASM(move__5cEm2c);

INCLUDE_ASM(Em2cSetInit__FP5cEm2c);

INCLUDE_ASM(Em2c_R0_Init__FP5cEm2c);

void Em2c_R0_Move(cEm2c* em)
{
    Em2c_R1_tbl[em->r_no[1] * 2](em);
    Em2c_R1_tbl[em->r_no[1] * 2 + 1](em);
}

void Em2c_R1_ck_none(cEm2c* em)
{
}

INCLUDE_ASM(Em2c_R1_00__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_01__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_02__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_03__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_04__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_05__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_06__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_07__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_08__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_09__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_0A__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_0B__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_0C__FP5cEm2c);

void Em2cPlDie_00(cPlayer* pl)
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

INCLUDE_ASM(Em2c_R1_0D__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_0E__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_0F__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_10__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_11__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_12__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_13__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_14__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_15__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_16__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_1B__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_17__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_18__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_19__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_1A__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_1C__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_1D__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_1E__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_1F__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_20__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_21__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_22__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_23__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_24__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_25__FP5cEm2c);

void Em2c_R0_Damage(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em2c_R1_Dm_tbl[em->r_no[1]](em);
}

INCLUDE_ASM(Em2c_R1_Dm_00__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_Dm_01__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_Dm_02__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_Dm_03__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_Dm_04__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_Dm_05__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_Dm_06__FP5cEm2c);

INCLUDE_ASM(Em2cActKick__FP3cEm);

INCLUDE_ASM(Em2cPlKick__FP7cPlayer);

INCLUDE_ASM(Em2c_R1_Dm_07__FP5cEm2c);

INCLUDE_ASM(Em2c_R1_Dm_08__FP5cEm2c);

void Em2c_R0_Die(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em2c_R1_Die_tbl[em->r_no[1]](em);
}

INCLUDE_ASM(Em2c_R1_Die_00__FP5cEm2c);

void Em2c_R1_Die_01(cEm2c* em)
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

void Em2c_R1_Die_02(cEm2c* em)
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

void Em2c_R1_Die_03(cEm2c* em)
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

INCLUDE_ASM(Em2c_R1_Die_04__FP5cEm2c);

INCLUDE_ASM(Em2cRouteCk__FP5cEm2c);

int Em2cGetDmVal(cEm2c* em)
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

INCLUDE_ASM(Em2cAtkHitCk__FP5cEm2cUiUi);

void Em2cScaleMove(cEm2c* em)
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

bool Em2cAimedCk(cEm2c* em)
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

INCLUDE_ASM(Em2cWallMove__FP5cEm2cf);

void Em2cFloorMove(cEm2c* em)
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

void Em2cPlHeadBreak()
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

float Em2cGetAngle(cEm2c* em, Vec* pos)
{
    Mtx mat;
    Vec v;

    PSMTXInverse(em->field_0x10, mat);
    PSMTXMultVec(mat, pos, &v);
    return Vu0Atan2f(v.x, v.z);
}

bool Em2cThrowLineCk(cEm2c* em)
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

INCLUDE_ASM(Em2cDoorShockCk__FP5cEm2c);

void Em2cDoorCk(cEm2c* em)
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
        float ang = ABSF(Muku2(wk->field_0x460, em->ang.y, PI));
        if (ang > RAD(45.0f) && ang < RAD(135.0f)) {
            continue;
        }
        PSMTXMultVec(wk->field_0x4b0, &em->pos, &pos);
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

void Em2cClothSet(cEm2c* em)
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

void Em2cClothMove(cEm2c* em)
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

INCLUDE_ASM(Em2cFootMove__FP5cEm2c);

void Em2cFootEffSet(cEm2c* em, u32 no)
{
    em->getPartsPtr(0);
    SndCall(8, 4, &em->pos, em->id, 0, em);
    EstSet(em, -1, NULL, NULL, 0x24, 0x2A, 0, 0, NULL, NULL);
}

void Em2cHandSeCall(cEm2c* em)
{
    cParts* parts = em->getPartsPtr(0);

    SndCall(8, 5, &parts->world, em->id, 0, em);
}

void Em2cBodySeCall(cEm2c* em)
{
    cParts* parts = em->getPartsPtr(0);

    SndCall(8, 0xE, &parts->world, em->id, 0, em);
}

bool Em2cFallCk(cEm2c* em)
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

bool Em2cSideCk(cEm2c* em)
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

bool Em2cBackJumpCk(cEm2c* em)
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

bool Em2cCk_00()
{
    Vec from;
    Vec to;
    Vec dir;

    return false;
}

bool Em2cCk_01()
{
    Vec from;
    Vec to;
    Vec dir;

    return false;
}

void Em2cNeckMove(cEm2c* em)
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

void Em2cPlDamage_00(cPlayer* pl)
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

void Em2cPlDamage_01(cPlayer* pl)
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

void Em2cActAvoid(cEm* em)
{
    EM2C_WORK* wk = &((cEm2c*)em)->wk;

    SetPlDamage(em, Em2cPlAvoid);
    wk->field_0x824 = 1;
    GameAddPoint(LVADD_9);
}

void Em2cPlAvoid(cPlayer* pl)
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

void Em2cActAvoid2(cEm* em)
{
    EM2C_WORK* wk = &((cEm2c*)em)->wk;

    SetPlDamage(em, Em2cPlAvoid2);
    wk->field_0x824 = 1;
    GameAddPoint(LVADD_9);
}

INCLUDE_ASM(Em2cPlAvoid2__FP7cPlayer);

INCLUDE_ASM(Em2cPlActCamera__FP7cPlayer);

void Em2cActAvoid3(cEm* em)
{
    EM2C_WORK* wk = &((cEm2c*)em)->wk;

    SetPlDamage(em, Em2cPlAvoid3);
    wk->field_0x824 = 1;
    GameAddPoint(LVADD_9);
}

INCLUDE_ASM(Em2cPlAvoid3__FP7cPlayer);

void Em2cActAvoid4(cEm* em)
{
    EM2C_WORK* wk = &((cEm2c*)em)->wk;

    SetPlDamage(em, Em2cPlAvoid4);
    wk->field_0x824 = 1;
    GameAddPoint(LVADD_9);
}

INCLUDE_ASM(Em2cPlAvoid4__FP7cPlayer);

INCLUDE_ASM(Em2cAimMotionSet__FP5cEm2cPvN51Ui);

INCLUDE_ASM(Em2cAimMotionSet2__FP5cEm2cPvN31Ui);

void Em2cTexInit(cEm2c* em)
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

INCLUDE_ASM(Em2cTexBlendSet__FP5cEm2c);

bool Em2cFieldCk(cEm2c* em)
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

void Em2cHideOn(cEm2c* em)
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

bool Em2cHideCk(cEm2c* em)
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

bool Em2cAreaCk(cEm2c* em)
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

bool Em2cShutterCk(cEm2c* em)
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

void Em2cLiftCk(cEm2c* em)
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

void Em2cFindSet(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    if (wk->field_0x820) {
        wk->field_0x820--;
        return;
    }
    wk->field_0x820 = 59;
    wk->field_0x81c = SndCall(8, 0x46, &em->pos, em->id, 0, em);
}

void Em2cSeMove(cEm2c* em)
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

/* inline functions */
INCLUDE_ASM(beginEvent__5cUnitUi);

INCLUDE_ASM(endEvent__5cUnitUi);

INCLUDE_ASM(_$_5cEm2c);

INCLUDE_ASM(__tf5cEm2c);

INCLUDE_ASM(__tf5cUnit);

INCLUDE_ASM(_$_5cUnit);

INCLUDE_ASM(__dl__5cUnitPvUi);
