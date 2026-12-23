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

/* The functions of this file in their order; Em2d_R1_1B = the state r_no[1] 0x1B. */
void Em2dInit(cEm* em);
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
void Em2dKickBtnSet(cEm2d* em, u32 no);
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
void Em2dDieCamera(cEm2d* em);
bool Em2dFlyNearCk(cEm2d* em);
void Em2dDmgSet(cEm2d* em, float rad);
bool Em2dDmgHitCk(cEm2d* em);
void Em2dPlHeadBreak();
void Em2dPlVoiceStop(cPlayer* pl);
void Em2dAcidSet(cEm2d* em, u32 type);
float Em2dGetAngle(cEm2d* em, Vec* pos);
bool Em2dJumpLineCk(cEm2d* em);
bool Em2dThrowLineCk(cEm2d* em);
bool Em2dPlDieCk(cEm2d* em);
void Em2dDoorCk(cEm2d* em);
void Em2dFootMove(cEm2d* em);
void Em2dFootEffSet(cEm2d* em);
void Em2dHandEffSet(cEm2d* em);
void Em2dBodyEffSet(cEm2d* em);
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
float Em2dGetCeiling(cEm* em);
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

/* The blows, by their number (Em2dAtkHitCk). */
static ATK_INFO Em2d_atk[] = {
    { 500.0f, 8, 500, 0, 10 },
    { 500.0f, 8, 500, 0, 10 },
    { 500.0f, 8, 9999, 0, 10 },
};

/* The acid that it spits. */
static ATK_INFO Em2d_acid_atk = { 500.0f, 8, 500, 0, 10 };

extern "C" void _prolog()
{
    EmInitFunc = Em2dInit;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

INCLUDE_ASM(Em2dInit__FP3cEm);

INCLUDE_ASM(Em2dDamageCk__FP5cEm2d);

INCLUDE_ASM(move__5cEm2d);

INCLUDE_ASM(Em2dSetInit__FP5cEm2d);

INCLUDE_ASM(Em2d_R0_Init__FP5cEm2d);

void Em2d_R0_Move(cEm2d* em)
{
    Em2d_R1_tbl[em->r_no[1] * 2](em);
    Em2d_R1_tbl[em->r_no[1] * 2 + 1](em);
}

void Em2d_R1_ck_none(cEm2d* em)
{
}

void Em2d_R1_00(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Mtx mat;
    Vec pos;
    Mtx rot;

    wk->flag |= 0x20;
    em->setStatus(EM_STATUS_3);
    em->atari_info.off();
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 70), NULL, 30, 5, 0);
        em->field_0x4ac |= 0x20000000;
        em->hp = 1;
        wk->field_0x4 = (Rnd() & 1) + 2;
        em->r_no[2]++;
    case 1:
        PSMTXInverse(em->field_0x10, mat);
        PSMTXMultVec(mat, &pPL->pos, &pos);
        Em2dWallMove(em, 0.4f);
        MotionMove(em, NULL);
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 72), EmMotion(em, 74), 10, 5, 0);
        wk->field_0x4 = (Rnd() & 1) + 1;
        em->r_no[2]++;
    case 3:
        PSMTXRotRad(rot, 'y', RAD(2.8125f));
        PSMTXConcat(em->field_0x10, rot, em->field_0x10);
        Em2dWallMove(em, 0.4f);
        if (MotionMove(em, NULL)) {
            if (wk->field_0x4) {
                wk->field_0x4--;
            } else {
                em->r_no[2] = 0;
            }
        }
        break;
    }
    if (em->hp <= 0) {
        em->r_no[0] = 3;
        em->r_no[1] = 3;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

void Em2d_R1_01(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    float floor;

    wk->flag |= 0x100;
    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 70), NULL, 10, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 15), EmMotion(em, 16), 10, 5, 0);
        }
        wk->field_0x5e0.x = 0.0f;
        wk->field_0x5e0.y = 0.0f;
        wk->field_0x5e0.z = 0.0f;
        em->r_no[2]++;
    case 1:
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        wk->field_0x5e0.y -= 20.0f;
        floor = SatMgr.getFloor(&em->old_pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            wk->field_0x5e0.y = 0.0f;
        }
        MotionMove(em, NULL);
        if (pG->pl_life <= 0) {
            break;
        }
        Em2dAttackCk(em);
        if (!(wk->flag & 0x200)) {
            break;
        }
        if (wk->flag & 0x8000) {
            break;
        }
        if (wk->field_0x620) {
            break;
        }
        if (Em2dBackJumpCk(em)) {
            break;
        }
        if (Em2dRndCk(em)) {
            break;
        }
        if (Em2dJumpLineCk(em)) {
            break;
        }
        if (wk->field_0x404 > RAD(120.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (wk->flag & 0x200) {
        if (Em2dAimedCk(em)) {
            wk->field_0x650++;
            if (wk->field_0x650 > 5) {
                if (!(Rnd() & 3)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 4;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                wk->field_0x650 = 0;
            }
        } else {
            wk->field_0x650 = 0;
        }
    }
    Em2dFallCk(em);
}

void Em2d_R1_02(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Vec from;
    Vec to;
    float floor;
    float dy;

    wk->flag |= 0x100;
    switch (em->r_no[2]) {
    case 0:
        if (!(Rnd() & 3) || em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 20), EmMotion(em, 21), 5, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 18), EmMotion(em, 19), 10, 5, 0);
        }
        wk->field_0xc = Rnd() & 1;
        if (wk->field_0x628) {
            wk->field_0xc = 0;
        }
        if (pG->pl_life < 700 && Rnd() % 3 == 0) {
            wk->field_0xc = 2;
        }
        wk->field_0x5e0.x = 0.0f;
        wk->field_0x5e0.y = 0.0f;
        wk->field_0x5e0.z = 0.0f;
        em->r_no[2]++;
    case 1:
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        wk->field_0x5e0.y -= 20.0f;
        floor = SatMgr.getFloor(&em->old_pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            wk->field_0x5e0.y = 0.0f;
        }
        if (wk->flag & 0x8000) {
            em->ang.y += Muku(&em->pos, &wk->field_0x440, em->ang.y, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        } else {
            em->ang.y += Muku(&em->pos, &wk->field_0x420, em->ang.y, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        MotionMove(em, NULL);
        break;
    }
    Em2dDoorCk(em);
    if (Em2dWallCkL(em)) {
        return;
    }
    if (Em2dWallCkR(em)) {
        return;
    }
    if (wk->flag & 0x8000) {
        float dis = SQ_DIST_XZ(&em->pos, &wk->field_0x460);
        if (dis < 4000000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    if (Em2dAimedCk(em)) {
        wk->field_0x650++;
        if (wk->field_0x650 > 5) {
            if (!(Rnd() & 3)) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
            wk->field_0x650 = 0;
        }
    } else {
        wk->field_0x650 = 0;
    }
    if (wk->field_0x620) {
        if (em->pl_dist < 2250000.0f && wk->field_0x3f4 < RAD(45.0f)) {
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
        return;
    }
    dy = ABSF(em->pos.y - pPL->pos.y);
    if ((wk->flag & 1) && dy < 500.0f) {
        if (em->pl_dist < 4000000.0f && wk->field_0x3f4 < RAD(45.0f)) {
            if (pG->rank < 2 && (em->r_no[0] != 1 || em->r_no[1] != 1) && Rnd() % 10 >= 5) {
                wk->field_0x620 = 30;
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
            if (!(wk->flag & 0x200000)) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
        }
        if (Em2dScreenCk(em)) {
            if (pG->rank < 2 && wk->field_0x624 == 0 && Rnd() % 10 >= 5) {
                wk->field_0x624 = 150;
            }
            if (wk->field_0x624 == 0) {
                if (em->field_0x11d == 4 && wk->field_0xc == 1) {
                    wk->field_0xc = 0;
                }
                switch (wk->field_0xc) {
                default:
                case 0:
                    if (em->pl_dist > 6250000.0f && em->pl_dist < 1.225e7f && wk->field_0x3f4 < RAD(45.0f) && !(wk->flag & 0x200000)) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0xA;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        return;
                    }
                    break;
                case 1:
                    if (em->pl_dist > 9e6f && em->pl_dist < 1.6e7f && wk->field_0x3f4 < RAD(45.0f) && !(wk->flag & 0x200000)) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 7;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        return;
                    }
                    break;
                case 2:
                    if (em->pl_dist > 9e6f && em->pl_dist < 1.6e7f && wk->field_0x3f4 < RAD(45.0f) && !(wk->flag & 0x200000)) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 9;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        return;
                    }
                    break;
                }
            }
        }
    }
    if (!(wk->flag & 0x2000) && !(em->field_0x4ac & 0x40000000) && (pG->field_0x8240[0] & 3) != (em->list_no & 3)) {
        from.x = 0.0f;
        from.y = 500.0f;
        from.z = 0.0f;
        to.x = 0.0f;
        to.y = 500.0f;
        to.z = 1000.0f;
        PSMTXMultVec(em->field_0x10, &from, &from);
        PSMTXMultVec(em->field_0x10, &to, &to);
        if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0x383830) && !Em2dFieldCk(em)) {
            wk->field_0x640.x = 0.0f;
            wk->field_0x640.y = 1.0f;
            wk->field_0x640.z = 0.0f;
            em->r_no[0] = 1;
            em->r_no[1] = 0x15;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (em->pl_dist < 1440000.0f && ABSF(em->field_0x10[3][1] - pPL->pos.y) < 500.0f && wk->field_0x3f4 > RAD(60.0f)
        && wk->field_0x3f4 < RAD(110.0f)) {
        from.x = 0.0f;
        from.y = 0.0f;
        from.z = 1.0f;
        PSMTXMultVecSR(em->field_0x10, &from, &from);
        em->ang.y = Vu0Atan2f(from.x, from.z);
        em->r_no[0] = 1;
        em->r_no[1] = 5;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    wk->field_0x62c++;
    if (Em2dFallCk(em)) {
        return;
    }
    if (wk->field_0x630 % 10 == 9) {
        Em2dRndCk(em);
    }
}

void Em2d_R1_03(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    float floor;
    float ang;

    wk->flag |= 0x100;
    switch (em->r_no[2]) {
    case 0:
        if (wk->field_0x400 < 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 26), EmMotion(em, 27), 5, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 26), EmMotion(em, 27), 5, 0x41, 0);
        }
        wk->field_0x10 = em->ang.y + PI;
        wk->field_0x10 = LIMIT_ANGLE(wk->field_0x10);
        wk->field_0x5e0.x = 0.0f;
        wk->field_0x5e0.y = 0.0f;
        wk->field_0x5e0.z = 0.0f;
        em->r_no[2]++;
    case 1:
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        wk->field_0x5e0.y -= 20.0f;
        floor = SatMgr.getFloor(&em->old_pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            wk->field_0x5e0.y = 0.0f;
        }
        if (em->motion.field_0xcc & 0x10) {
            ang = Muku(&em->pos, &wk->field_0x440, wk->field_0x10, RAD(5.625f));
            wk->field_0x10 += ang;
            wk->field_0x10 = LIMIT_ANGLE(wk->field_0x10);
            em->ang.y += ang;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    Em2dFallCk(em);
}

void Em2d_R1_04(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Mtx mat;
    Vec norm;
    Vec hit;
    Vec from;
    Vec to;
    u32 side;

    wk->flag |= 0x100;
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
            side = 0;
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
            side = 1;
        }
        if (side) {
            MotionSetCore(em, &em->motion, EmMotion(em, 22), EmMotion(em, 23), 5, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 22), EmMotion(em, 23), 5, 1, 0);
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 1) {
            if (em->field_0x4ac & 0x40000000) {
                break;
            }
            cParts* parts = em->getPartsPtr(0);
            RotMatrix(mat, em->ang);
            TransMatrix(mat, parts->world);
            if (em->motion.flag & 0x40) {
                from.x = 0.0f;
                from.y = 0.0f;
                from.z = 0.0f;
                to.x = -800.0f;
                to.y = 0.0f;
                to.z = 0.0f;
            } else {
                from.x = 0.0f;
                from.y = 0.0f;
                from.z = 0.0f;
                to.x = 800.0f;
                to.y = 0.0f;
                to.z = 0.0f;
            }
            PSMTXMultVec(mat, &from, &from);
            PSMTXMultVec(mat, &to, &to);
            if (SatMgr.hitCheck(from, to, &hit, &norm, 0, 0x383830) && !Em2dFieldCk(em)) {
                wk->field_0x640 = norm;
                em->pos = hit;
                em->r_no[2]++;
            }
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 79), NULL, 5, 1, 0);
        SndCall(8, 4, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x20;
        em->setStatus(EM_STATUS_3);
        Em2dCeilingMove(em);
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x15;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em2d_R1_05(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    float floor;

    if (em->r_no[3] == 0) {
        wk->flag |= 0x100;
    }
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 24), EmMotion(em, 25), 5, 1, 0);
        wk->field_0x5e0.x = 0.0f;
        wk->field_0x5e0.y = 0.0f;
        wk->field_0x5e0.z = 0.0f;
        em->r_no[2]++;
    case 1:
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        wk->field_0x5e0.y -= 20.0f;
        floor = SatMgr.getFloor(&em->old_pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            wk->field_0x5e0.y = 0.0f;
        }
        if (MotionMove(em, NULL)) {
            wk->field_0x620 = 100;
            if (pG->rank >= 2) {
                wk->field_0x620 = 75;
            }
            if (pG->rank >= 4) {
                wk->field_0x620 = 60;
            }
            if (pG->rank >= 7) {
                wk->field_0x620 = 30;
            }
            if (pG->rank == 10) {
                wk->field_0x620 = 0;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em2d_R1_06(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    float floor;

    wk->flag |= 0x10000;
    switch (em->r_no[2]) {
    case 0:
        if (wk->field_0x3f0 < 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 34), EmMotion(em, 35), 10, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 34), EmMotion(em, 35), 10, 0x41, 0);
        }
        if (Rnd() & 1) {
            wk->field_0x634 = 200;
        } else {
            wk->field_0x634 = 0;
        }
        wk->field_0x62c = 0;
        wk->field_0x5e0.x = 0.0f;
        wk->field_0x5e0.y = 0.0f;
        wk->field_0x5e0.z = 0.0f;
        wk->field_0x4 = 15;
        wk->field_0x681 = 0;
        em->r_no[2]++;
    case 1:
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        wk->field_0x5e0.y -= 20.0f;
        floor = SatMgr.getFloor(&em->old_pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            wk->field_0x5e0.y = 0.0f;
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(9.0f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x681 == 0) {
                GameAddPoint(LVADD_11);
            }
            wk->field_0x634 = 0;
            wk->field_0x620 = 100;
            if (pG->rank >= 2) {
                wk->field_0x620 = 75;
            }
            if (pG->rank >= 4) {
                wk->field_0x620 = 60;
            }
            if (pG->rank >= 7) {
                wk->field_0x620 = 45;
            }
            if (pG->rank == 10) {
                wk->field_0x620 = 30;
            }
            if (wk->field_0x681) {
                em->r_no[0] = 1;
                em->r_no[1] = 5;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 1) {
            if (em->motion.flag & 0x40) {
                Em2dAtkHitCk(em, 0, 11);
                Em2dAtkHitCk(em, 0, 12);
                Em2dAtkHitCk(em, 0, 13);
            } else {
                Em2dAtkHitCk(em, 0, 7);
                Em2dAtkHitCk(em, 0, 8);
                Em2dAtkHitCk(em, 0, 9);
            }
        }
        break;
    }
}

void Em2d_R1_07(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    float floor;

    wk->flag |= 0x10000;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 32), EmMotion(em, 33), 10, 1, 0);
        wk->field_0x4 = 10;
        wk->field_0x62c = 0;
        if (Rnd() & 1) {
            wk->field_0x634 = 200;
        } else {
            wk->field_0x634 = 0;
        }
        wk->field_0x628 = (u8)(Rnd() % 150) + 300;
        EstSet(em, -1, NULL, NULL, 0x25, 2, 0, 0, em, NULL);
        wk->field_0x658 = SndCall(8, 0x16, &em->pos, em->id, 0, em);
        wk->field_0x5e0.x = 0.0f;
        wk->field_0x5e0.y = 0.0f;
        wk->field_0x5e0.z = 0.0f;
        em->r_no[2]++;
    case 1:
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        wk->field_0x5e0.y -= 20.0f;
        floor = SatMgr.getFloor(&em->old_pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            wk->field_0x5e0.y = 0.0f;
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(5.625f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            wk->field_0x634 = 0;
            wk->field_0x620 = 100;
            if (pG->rank >= 2) {
                wk->field_0x620 = 75;
            }
            if (pG->rank >= 4) {
                wk->field_0x620 = 60;
            }
            if (pG->rank >= 7) {
                wk->field_0x620 = 45;
            }
            if (pG->rank == 10) {
                wk->field_0x620 = 30;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.field_0xcc & 1) {
            EstSet(em, -1, NULL, NULL, 0x25, 3, 0, 0, em, NULL);
            Em2dAcidSet(em, 0);
        }
        break;
    }
}

void Em2d_R1_08(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;

    wk->flag |= 0x10000;
    switch (em->r_no[2]) {
    case 0:
        if (wk->field_0x3f0 < 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 30), EmMotion(em, 31), 10, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 30), EmMotion(em, 31), 10, 0x41, 0);
        }
        if (Rnd() & 1) {
            wk->field_0x634 = 200;
        } else {
            wk->field_0x634 = 0;
        }
        wk->field_0x62c = 0;
        wk->field_0x4 = 5;
        wk->field_0x681 = 0;
        em->r_no[2]++;
    case 1:
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
            Em2dKickBtnSet(em, wk->field_0x680);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x681 == 0) {
                GameAddPoint(LVADD_11);
            }
            wk->field_0x634 = 0;
            wk->field_0x620 = 100;
            if (pG->rank >= 2) {
                wk->field_0x620 = 75;
            }
            if (pG->rank >= 4) {
                wk->field_0x620 = 60;
            }
            if (pG->rank >= 7) {
                wk->field_0x620 = 45;
            }
            if (pG->rank == 10) {
                wk->field_0x620 = 30;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if ((em->motion.field_0xcc & 1) && wk->field_0x681 == 0) {
            if (em->motion.flag & 0x40) {
                Em2dAtkHitCk(em, 2, 11);
                Em2dAtkHitCk(em, 2, 12);
                Em2dAtkHitCk(em, 2, 13);
            } else {
                Em2dAtkHitCk(em, 2, 7);
                Em2dAtkHitCk(em, 2, 8);
                Em2dAtkHitCk(em, 2, 9);
            }
            if (wk->field_0x681) {
                pG->pl_life = 0;
                Em2dPlHeadBreak();
            }
        }
        break;
    }
}

void Em2dPlDie_00(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(pG->field_0x58, 76), (void*)DataAdr(pG->field_0x58, 77), 5, 1, 0);
        Em2dPlHeadBreak();
        pl->r_no[2]++;
    case 1:
        MotionMove(pl, NULL);
        break;
    }
}

void Em2d_R1_09(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;

    wk->flag |= 0x10000;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 52), EmMotion(em, 53), 5, 1, 0);
        wk->field_0x4 = 20;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL) || (em->motion.field_0xcc & 4)) {
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em2d_R1_ck_0A(cEm2d* em)
{
    if (em->hp <= 0) {
        return;
    }
    if (!(em->motion.field_0xcc & 2)) {
        return;
    }
    if (!Em2dCatchCk(em)) {
        return;
    }
    if (Rnd() & 1) {
        Em2dSetState(em, 1, 0xC);
    } else if (pG->pl_life > 300) {
        Em2dSetState(em, 1, 0xC);
    } else {
        Em2dSetState(em, 1, 0xB);
    }
}

void Em2d_R1_0A(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;

    wk->flag |= 0x10000;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 54), EmMotion(em, 55), 5, 1, 0);
        wk->field_0x4 = 30;
        wk->field_0x681 = 0;
        wk->field_0x62c = 0;
        if (Rnd() & 1) {
            wk->field_0x634 = 200;
        } else {
            wk->field_0x634 = 0;
        }
        wk->field_0x680 = Rnd() & 1;
        em->r_no[2]++;
    case 1:
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(15.0f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
            Em2dKickBtnSet(em, wk->field_0x680);
        }
        if (em->motion.field_0xcc & 8) {
            wk->flag |= 0x10;
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x681 == 0) {
                GameAddPoint(LVADD_11);
            }
            wk->field_0x634 = 0;
            wk->field_0x624 = (u8)(Rnd() % 150) + 150;
            wk->field_0x620 = 100;
            if (pG->rank >= 2) {
                wk->field_0x620 = 75;
            }
            if (pG->rank >= 4) {
                wk->field_0x620 = 60;
            }
            if (pG->rank >= 7) {
                wk->field_0x620 = 45;
            }
            if (pG->rank == 10) {
                wk->field_0x620 = 30;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em2d_R1_0B(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Vec speed;
    Vec ang_speed;
    int end;

    em->dmg_info.set(0, 2);
    wk->flag |= 0x10000;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 59), EmMotion(em, 60), 5, 1, 0);
        PlSetDamageSe(0);
        PlSetFace(1);
        EmCatchPLSet(em, 0.0f, 2, -48.15f, 0.0f, 921.19f, Em2dPlCatch_00);
        GameAddPoint(LVADD_2);
        PlGachaInit();
        EstSet(em, -1, NULL, NULL, 0x25, 1, 0, 0, em, NULL);
        SndCall(8, 0x1C, &em->pos, em->id, 0, em);
        wk->field_0x4 = 10;
        em->r_no[2]++;
    case 1:
        em->setStatus(EM_STATUS_3);
        PlGachaMove();
        if (em->motion.field_0xcc & 1) {
            LifeDownSet2(pPL, 500, 0, 1);
            PlSetDamageSe(9);
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
            end = EmCatchMotionMove(em, 0.3f, 0.2f);
        } else {
            end = MotionMove(em, NULL);
        }
        if (end) {
            if (PlGachaGet() > 30 && pG->pl_life > 1) {
                em->r_no[2] = 2;
            } else {
                em->r_no[2] = 6;
            }
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 63), NULL, 5, 0, 0);
        wk->field_0x4 = 127;
        wk->field_0x8 = 10;
        em->r_no[2]++;
    case 3:
        em->setStatus(EM_STATUS_3);
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        if (wk->field_0x8) {
            wk->field_0x8--;
        } else {
            PSVECScale(&speed, &speed, 2.0f);
        }
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 4;
        }
        break;
    case 4:
        Em2dFootEffSet(em);
        MotionSetCore(em, &em->motion, EmMotion(em, 79), NULL, 5, 1, 0);
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            em->atari_info.setPriority((cAtariInfo::PRIORITY)0);
            wk->field_0x624 = (u8)(Rnd() % 150) + 150;
            wk->field_0x620 = 100;
            if (pG->rank >= 2) {
                wk->field_0x620 = 75;
            }
            if (pG->rank >= 4) {
                wk->field_0x620 = 60;
            }
            if (pG->rank >= 7) {
                wk->field_0x620 = 45;
            }
            if (pG->rank == 10) {
                wk->field_0x620 = 30;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case 6:
        MotionSetCore(em, &em->motion, EmMotion(em, 61), EmMotion(em, 62), 5, 0, 0);
        wk->field_0x8 = 45;
        EstSet(em, -1, NULL, NULL, 0x25, 6, 0, 0, em, NULL);
        em->r_no[2]++;
    case 7:
        em->setStatus(EM_STATUS_3);
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        if (wk->field_0x8) {
            wk->field_0x8--;
        } else {
            PSVECScale(&speed, &speed, 2.0f);
        }
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        if (em->motion.field_0xcc & 1) {
            LifeDownSet2(pPL, 500, 0, 1);
            PlSetDamageSe(9);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 8;
            break;
        }
        if (em->motion.field_0xcc & 4) {
            if (pG->pl_life <= 1) {
                em->r_no[2] = 10;
                pG->pl_life = 0;
            } else {
                em->r_no[2] = 8;
            }
        }
        break;
    case 8:
        em->r_no[2]++;
    case 9:
        em->setStatus(EM_STATUS_3);
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        if (wk->field_0x8) {
            wk->field_0x8--;
        } else {
            PSVECScale(&speed, &speed, 2.0f);
        }
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 4;
        }
        break;
    case 10:
        em->r_no[2]++;
    case 11:
        em->setStatus(EM_STATUS_3);
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        if (wk->field_0x8) {
            wk->field_0x8--;
        } else {
            PSVECScale(&speed, &speed, 2.0f);
        }
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 4;
        }
        break;
    }
    em->field_0x460 = em->pos;
}

void Em2dPlCatch_00(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 95), NULL, 5, 1, 0);
        pl->atari_info.set(480.00003f, 400.0f, 10);
        pl->field_0x4d0 = 127;
        EstSet(pl, -1, NULL, NULL, 0x25, 0x13, 0, 0, pl, NULL);
        pl->r_no[3] = Rnd() & 1;
        pl->field_0x4d0 = 10;
        pl->r_no[2]++;
    case 1:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
            EmCatchMotionMove(pl, 0.3f, 0.2f);
        } else {
            MotionMove(pl, NULL);
        }
        if (!Em2dCatchCamera((cEm2d*)pl->field_0x490, pl->r_no[3], 0.3f)) {
            if (pl->r_no[3] == 0) {
                pl->r_no[3] = 2;
            }
            if (pl->r_no[3] == 1) {
                pl->r_no[3] = 3;
            }
            if (pl->r_no[3] == 4) {
                pl->r_no[3] = 6;
            }
            if (pl->r_no[3] == 5) {
                pl->r_no[3] = 7;
            }
        }
        if (pPL->field_0x490->r_no[0] != 1 || pPL->field_0x490->r_no[1] != 0xB) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        if (pl->motion.field_0xd4 > 64.7f && pl->motion.field_0xd4 < 65.3f) {
            VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        }
        pl->r_no[2] = pl->field_0x490->r_no[2];
        break;
    case 2:
    case 4:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 99), NULL, 5, 1, 0);
        EstSet(pl, -1, NULL, NULL, 0x25, 0x15, 0, 0, pl, NULL);
        pl->r_no[2]++;
    case 3:
    case 5:
        if (!Em2dCatchCamera((cEm2d*)pl->field_0x490, pl->r_no[3], 0.3f)) {
            if (pl->r_no[3] == 0) {
                pl->r_no[3] = 2;
            }
            if (pl->r_no[3] == 1) {
                pl->r_no[3] = 3;
            }
            if (pl->r_no[3] == 4) {
                pl->r_no[3] = 6;
            }
            if (pl->r_no[3] == 5) {
                pl->r_no[3] = 7;
            }
        }
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        if (pl->motion.field_0xd4 > 14.7f && pl->motion.field_0xd4 < 15.3f) {
            SndCall(8, 0x35, &pl->pos, pl->field_0x490->id, 0, pl);
        }
        break;
    case 6:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 97), NULL, 5, 1, 0);
        EstSet(pl, -1, NULL, NULL, 0x25, 0x14, 0, 0, pl, NULL);
        pl->r_no[2]++;
    case 7:
        if (!Em2dCatchCamera((cEm2d*)pl->field_0x490, pl->r_no[3], 0.3f)) {
            if (pl->r_no[3] == 0) {
                pl->r_no[3] = 2;
            }
            if (pl->r_no[3] == 1) {
                pl->r_no[3] = 3;
            }
            if (pl->r_no[3] == 4) {
                pl->r_no[3] = 6;
            }
            if (pl->r_no[3] == 5) {
                pl->r_no[3] = 7;
            }
        }
        if (pl->motion.field_0xd4 > 27.7f && pl->motion.field_0xd4 < 28.3f) {
            VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        }
        MotionMove(pl, NULL);
        pl->r_no[2] = pl->field_0x490->r_no[2];
        break;
    case 8:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 98), NULL, 5, 1, 0);
        EstSet(pl, -1, NULL, NULL, 0x25, 0x16, 0, 0, pl, NULL);
        pl->r_no[2]++;
    case 9:
        if (!Em2dCatchCamera((cEm2d*)pl->field_0x490, pl->r_no[3], 0.3f)) {
            if (pl->r_no[3] == 0) {
                pl->r_no[3] = 2;
            }
            if (pl->r_no[3] == 1) {
                pl->r_no[3] = 3;
            }
            if (pl->r_no[3] == 4) {
                pl->r_no[3] = 6;
            }
            if (pl->r_no[3] == 5) {
                pl->r_no[3] = 7;
            }
        }
        if (pl->motion.field_0xd4 > 14.7f && pl->motion.field_0xd4 < 15.3f) {
            SndCall(8, 0x35, &pl->pos, pl->field_0x490->id, 0, pl);
        }
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    case 10:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 100), NULL, 5, 1, 0);
        if (isEffJpn()) {
            EstSet(pl, -1, NULL, NULL, 0x25, 0x2F, 0, 0, pl, NULL);
        } else {
            EstSet(pl, -1, NULL, NULL, 0x25, 0x17, 0, 0, pl, NULL);
            Em2dPlVoiceStop(pl);
        }
        pl->r_no[2]++;
    case 11:
        Em2dDieCamera((cEm2d*)pl->field_0x490);
        MotionMove(pl, NULL);
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

void Em2d_R1_0C(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    float floor;

    em->dmg_info.set(0, 2);
    wk->flag |= 0x10000;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 101), NULL, 5, 1, 0);
        PlSetFace(1);
        EmCatchPLSet(em, 0.0f, 2, 0.0f, 0.0f, 1500.0f, Em2dPlCatch_01);
        SndCall(8, 0x1C, &em->pos, em->id, 0, em);
        LifeDownSet(pPL, 300, 0);
        em->r_no[3] = (Rnd() & 1) + 4;
        wk->field_0x4 = 7;
        em->r_no[2]++;
    case 1:
        em->setStatus(EM_STATUS_3);
        if (!Em2dCatchCamera(em, em->r_no[3], 0.3f)) {
            if (em->r_no[3] == 0) {
                em->r_no[3] = 2;
            }
            if (em->r_no[3] == 1) {
                em->r_no[3] = 3;
            }
            if (em->r_no[3] == 4) {
                em->r_no[3] = 6;
            }
            if (em->r_no[3] == 5) {
                em->r_no[3] = 7;
            }
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
            EmCatchMotionMove(em, 0.3f, 0.2f);
        } else if (MotionMove(em, NULL)) {
            em->atari_info.setPriority((cAtariInfo::PRIORITY)0);
            floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
            if (em->pos.y < floor + 500.0f) {
                em->pos.y = floor;
                em->r_no[2] = 4;
            } else {
                em->r_no[2] = 2;
            }
        }
        break;
    case 2:
        wk->field_0x5e0.x = 0.0f;
        wk->field_0x5e0.y = -500.0f;
        wk->field_0x5e0.z = 0.0f;
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x40;
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        wk->field_0x5e0.y -= 20.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 79), NULL, 5, 1, 0);
        MotionMove(em, NULL);
        floor = SatMgr.getFloor(&em->old_pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            em->r_no[2]++;
        }
        break;
    case 4:
        Em2dFootEffSet(em);
        MotionSetCore(em, &em->motion, EmMotion(em, 79), NULL, 5, 1, 0);
        em->r_no[2]++;
    case 5:
        if (!Em2dCatchCamera(em, em->r_no[3], 0.3f)) {
            if (em->r_no[3] == 0) {
                em->r_no[3] = 2;
            }
            if (em->r_no[3] == 1) {
                em->r_no[3] = 3;
            }
            if (em->r_no[3] == 4) {
                em->r_no[3] = 6;
            }
            if (em->r_no[3] == 5) {
                em->r_no[3] = 7;
            }
        }
        if (MotionMove(em, NULL)) {
            em->atari_info.setPriority((cAtariInfo::PRIORITY)0);
            wk->field_0x624 = (u8)(Rnd() % 150) + 150;
            wk->field_0x620 = 100;
            if (pG->rank >= 2) {
                wk->field_0x620 = 75;
            }
            if (pG->rank >= 4) {
                wk->field_0x620 = 60;
            }
            if (pG->rank >= 7) {
                wk->field_0x620 = 45;
            }
            if (pG->rank == 10) {
                wk->field_0x620 = 30;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    em->field_0x460 = em->pos;
}

void Em2dPlCatch_01(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 102), NULL, 5, 1, 0);
        pl->field_0x4d0 = 7;
        pl->r_no[2]++;
    case 1:
        EmCatchMotionMove(pl, 0.3f, 0.2f);
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else {
            PlSetDamage(8, 0, 0);
            EstSet(pl, -1, NULL, NULL, 0x25, 0x1A, 0, 0, pl, NULL);
        }
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

void Em2d_R1_0D(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Mtx mat;
    float floor;

    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->ang.y = GetXZAngle(&em->pos, &pPL->pos);
        PSMTXRotRad(mat, 'y', em->ang.y);
        TransMatrix(mat, pPL->pos);
        em->pos.x = 0.0f;
        em->pos.y = 0.0f;
        em->pos.z = -5000.0f;
        PSMTXMultVec(mat, &em->pos, &em->pos);
        pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
        MotionSetCore(em, &em->motion, EmMotion(em, 64), EmMotion(em, 65), 5, 1, 5);
        GameAddPoint(LVADD_9);
        wk->field_0x4 = 0;
        wk->flag &= ~0x4000;
        wk->field_0x5e0.x = 0.0f;
        wk->field_0x5e0.y = 0.0f;
        wk->field_0x5e0.z = 0.0f;
        em->r_no[2]++;
    case 1:
        if (!Em2dCatchCamera(em, em->r_no[3], 0.3f)) {
            if (em->r_no[3] == 0) {
                em->r_no[3] = 2;
            }
            if (em->r_no[3] == 1) {
                em->r_no[3] = 3;
            }
            if (em->r_no[3] == 4) {
                em->r_no[3] = 6;
            }
            if (em->r_no[3] == 5) {
                em->r_no[3] = 7;
            }
        }
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        wk->field_0x5e0.y -= 20.0f;
        floor = SatMgr.getFloor(&em->old_pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            wk->field_0x5e0.y = 0.0f;
        }
        if (MotionMove(em, NULL)) {
            LifeDownSet(em, 100, 0);
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                wk->field_0x624 = (u8)(Rnd() % 150) + 150;
                wk->field_0x620 = 100;
                if (pG->rank >= 2) {
                    wk->field_0x620 = 75;
                }
                if (pG->rank >= 4) {
                    wk->field_0x620 = 60;
                }
                if (pG->rank >= 7) {
                    wk->field_0x620 = 30;
                }
                if (pG->rank == 10) {
                    wk->field_0x620 = 0;
                }
                em->r_no[0] = 1;
                em->r_no[1] = 0xE;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xd4 > 14.7f && em->motion.field_0xd4 < 15.3f) {
            wk->field_0x4 = 5;
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
            Em2dDmgSet(em, 1500.0f);
        }
        break;
    }
}

void Em2dKickBtnSet(cEm2d* em, u32 no)
{
    if (ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI)) > RAD(90.0f)) {
        return;
    }
    if (ABSF(em->pos.y - pPL->pos.y) > 700.0f) {
        return;
    }
    ActBtn.set((ACTION_TYPE)7, (SCE_PRIORITY)0xB, (void*)Em2dActKick, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
}

void Em2dActKick(cEm* em)
{
    SetPlDamage(em, Em2dPlKick);
    pPL->dmg_info.set(0, 30);
    if (pSUB && pSUB->pl_dist < 9e6f && !pSUB->dmg_info.isDamage()) {
        pSUB->dmg_info.set(0, 30);
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0xD;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    GameAddPoint(LVADD_9);
}

void Em2dPlKick(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.set(0, 30);
    STA_ON(STATUS_FLAG_41);
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 96), NULL, 6, 1, 5);
        GameAddPoint(LVADD_9);
        pl->field_0x4d0 = 27;
        pl->field_0x4d4 = 7;
        pl->field_0x4d8 = 10;
        SndCall(1, 0x35, &pPL->pos, 0, 0, pPL);
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 15);
            break;
        }
        if (pl->motion.field_0xd4 > 14.7f && pl->motion.field_0xd4 < 15.3f) {
            Vec pos;
            SndCall(1, 0x3A, &pPL->pos, 0, 0, pPL);
            SndCall(1, 0x3B, &pPL->pos, 0, 0, pPL);
            pos.x = 0.0f;
            pos.y = 1500.0f;
            pos.z = 300.0f;
            PSMTXMultVec(pPL->field_0x10, &pos, &pos);
            PlWepHitCheck3(&pos, 0x14, 1200.0f, 10);
            pos.x = 0.0f;
            pos.y = 1000.0f;
            pos.z = 300.0f;
            PSMTXMultVec(pPL->field_0x10, &pos, &pos);
            PlWepHitCheck3(&pos, 0x14, 1200.0f, 10);
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

void Em2d_R1_0E(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;

    wk->flag |= 0x20000;
    switch (em->r_no[2]) {
    case 0:
        wk->field_0x654 = (u8)(Rnd() % 30) + 30;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->field_0x654) {
            wk->field_0x654--;
            break;
        }
        if (Em2dSideCk(em)) {
            break;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0xF;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
}

void Em2d_R1_0F(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;

    wk->flag |= 0x100;
    switch (em->r_no[2]) {
    case 0:
        if (wk->flag & 0x4000) {
            MotionSetCore(em, &em->motion, EmMotion(em, 44), EmMotion(em, 45), 5, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 66), EmMotion(em, 67), 5, 1, 0);
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->field_0x634 = 0;
            if (Em2dAimedCk(em)) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

void Em2d_R1_10(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Mtx mat;
    Vec from;
    Vec to;
    Vec hit;
    Vec pos;

    wk->flag |= 0x100;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 91), EmMotion(em, 92), 5, 1, 0);
        wk->field_0x4 = 10;
        em->r_no[2]++;
    case 1:
        if (wk->field_0x4) {
            wk->field_0x4--;
            wk->flag |= 0x400;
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
        Em2dFootEffSet(em);
        wk->field_0x640.x = 0.0f;
        wk->field_0x640.y = -1.0f;
        wk->field_0x640.z = 0.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 79), NULL, 0, 5, 0);
        em->r_no[2]++;
    case 3:
        PSMTXInverse(em->field_0x10, mat);
        PSMTXMultVec(mat, &pPL->pos, &pos);
        wk->flag |= 0x120;
        em->setStatus(EM_STATUS_3);
        Em2dWallMove(em, 1.0f);
        if (MotionMove(em, NULL)) {
            wk->field_0x640.x = 0.0f;
            wk->field_0x640.y = -1.0f;
            wk->field_0x640.z = 0.0f;
            if (pos.z < -500.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x18;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x15;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em2d_R1_11(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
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
            PSMTXRotRad(rot, 'z', PI);
            em->pos.y = hit.y;
            TransMatrix(em->field_0x10, em->pos);
            PSMTXConcat(em->field_0x10, rot, em->field_0x10);
        }
        em->r_no[2]++;
    case 2:
        Em2dFootEffSet(em);
        wk->field_0x640.x = 0.0f;
        wk->field_0x640.y = -1.0f;
        wk->field_0x640.z = 0.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 79), NULL, 0, 5, 0);
        em->r_no[2]++;
    case 3:
        PSMTXInverse(em->field_0x10, mat);
        PSMTXMultVec(mat, &pPL->pos, &pos);
        wk->flag |= 0x120;
        em->setStatus(EM_STATUS_3);
        Em2dWallMove(em, 1.0f);
        if (MotionMove(em, NULL)) {
            wk->field_0x640.x = 0.0f;
            wk->field_0x640.y = -1.0f;
            wk->field_0x640.z = 0.0f;
            if (pos.z < -500.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x18;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x15;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em2d_R1_12(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Vec speed;
    Vec ang_speed;
    float floor;

    wk->flag |= 0x10000;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 54), EmMotion(em, 56), 5, 0, 0);
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku2(em->ang.y, wk->field_0x454, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        if (em->motion.field_0xcc & 1) {
            wk->flag |= 0x40;
            speed.x *= 0.5f;
            speed.z *= 0.5f;
        }
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 54), EmMotion(em, 57), 5, 4, 0);
        wk->field_0x5e0.x = 0.0f;
        wk->field_0x5e0.y = -450.0f;
        wk->field_0x5e0.z = 30.0f;
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x40;
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        wk->field_0x5e0.y -= 20.0f;
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            if (floor <= -99000.0f) {
                em->be_flag |= 0x10000;
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            em->r_no[2]++;
        }
        MotionMove(em, NULL);
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 54), EmMotion(em, 58), 5, 1, 0);
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

void Em2d_R1_13(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Vec dir;

    wk->flag |= 0x100;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 72), EmMotion(em, 73), 10, 5, 0);
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku2(em->ang.y, wk->field_0x454, RAD(22.5f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 72), EmMotion(em, 73), 10, 5, 0);
        wk->field_0x4 = 30;
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x20;
        em->setStatus(EM_STATUS_3);
        Em2dWallMove(em, 0.4f);
        MotionMove(em, NULL);
        if (wk->field_0x4) {
            wk->field_0x4--;
            break;
        }
        if (wk->field_0x640.y > 0.7f) {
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
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

void Em2d_R1_14(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Mtx mat;
    Vec pos;

    wk->flag |= 0x120;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 70), NULL, 30, 5, 0);
        em->r_no[2]++;
    case 1:
        PSMTXInverse(em->field_0x10, mat);
        PSMTXMultVec(mat, &pPL->pos, &pos);
        Em2dWallMove(em, 0.4f);
        MotionMove(em, NULL);
        if (!(wk->flag & 0x200)) {
            if (em->pl_dist < 4.9e7f) {
                wk->flag |= 0x200;
            }
            break;
        }
        if (wk->field_0x620 == 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x15;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (pos.z < -8000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x18;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em2d_R1_15(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Mtx rot;
    Mtx mat;
    Vec pos;
    Vec dir;
    float ang;

    wk->flag |= 0x120;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 72), EmMotion(em, 73), 10, 5, 0);
        wk->field_0xc = Rnd() & 3;
        if (em->r_no[3]) {
            wk->field_0x10 = Em2dGetAngle(em, &wk->field_0x670);
            wk->field_0x4 = (u8)(Rnd() % 60) + 60;
        } else {
            wk->field_0x10 = wk->field_0x498;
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
            ang = Muku2(0.0f, wk->field_0x10, RAD(5.625f));
            PSMTXRotRad(rot, 'y', ang);
            PSMTXConcat(em->field_0x10, rot, em->field_0x10);
            wk->field_0x10 -= ang;
        } else {
            ang = Muku2(0.0f, wk->field_0x498, RAD(5.625f));
            PSMTXRotRad(rot, 'y', ang);
            PSMTXConcat(em->field_0x10, rot, em->field_0x10);
            wk->field_0x498 -= ang;
        }
        Em2dWallMove(em, 0.4f);
        if (MotionMove(em, NULL)) {
            if (wk->field_0x8) {
                wk->field_0x8--;
            } else if (wk->field_0x640.y > 0.9f || wk->field_0x640.y < -0.9f) {
                wk->field_0x620 = (u8)(Rnd() % 30) + 30;
                em->r_no[0] = 1;
                em->r_no[1] = 0x14;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if ((wk->flag & 1) && pos.x > -300.0f && pos.x < 300.0f && pos.y > 0.0f && pos.y < 2200.0f && pos.z > 0.0f
            && pos.z < 2000.0f) {
            if (wk->field_0x640.y > 0.9f) {
                if (!(wk->flag & 0x200000)) {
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
            } else {
                if (em->pl_dist < 250000.0f && wk->field_0x640.y < -0.9f) {
                    if (ABSF(em->pos.y - pPL->pos.y) < 4000.0f) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x17;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x19;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    }
                    break;
                }
                if (wk->field_0x640.y < -0.9f || (wk->field_0x640.y > -0.1f && wk->field_0x640.y < 0.1f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x16;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
        }
        if (wk->field_0x640.y < -0.9f && em->pl_dist < 250000.0f) {
            if (ABSF(em->pos.y - pPL->pos.y) < 4000.0f && Rnd() % 10 >= 5) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x17;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x19;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (wk->flag & 0x2000) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x19;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->flag & 0x8000) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x19;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (pos.z < -8000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x18;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        if (Em2dFieldCk(em)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x19;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (Em2dThrowLineCk(em)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x19;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->field_0x640.y > 0.9f && em->pl_dist < 1440000.0f && ABSF(em->field_0x10[3][1] - pPL->pos.y) < 500.0f
            && wk->field_0x3f4 > RAD(60.0f) && wk->field_0x3f4 < RAD(110.0f)) {
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    wk->field_0x62c++;
}

void Em2d_R1_29(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;

    wk->flag |= 0x120;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 72), EmMotion(em, 73), 10, 5, 0);
        em->r_no[2]++;
    case 1:
        Em2dWallMove(em, 0.4f);
        MotionMove(em, NULL);
        break;
    }
}

void Em2d_R1_16(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;

    wk->flag |= 0x20;
    em->setStatus(EM_STATUS_3);
    wk->flag |= 0x10000;
    switch (em->r_no[2]) {
    case 0:
        {
            Mtx mat;
            Vec pos;
            PSMTXInverse(em->field_0x10, mat);
            PSMTXMultVec(mat, &pPL->pos, &pos);
            if (pos.y > 1000.0f) {
                MotionSetCore(em, &em->motion, EmMotion(em, 28), EmMotion(em, 29), 10, 1, 0);
                em->r_no[3] = 0;
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 120), EmMotion(em, 121), 10, 1, 0);
                em->r_no[3] = 1;
            }
        }
        wk->field_0x62c = 0;
        wk->field_0x4 = 10;
        wk->field_0x681 = 0;
        em->r_no[2]++;
    case 1:
        Em2dWallMove(em, 0.4f);
        if (MotionMove(em, NULL)) {
            if (wk->field_0x681 == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->field_0x681) {
                wk->field_0x620 = 100;
                if (pG->rank >= 2) {
                    wk->field_0x620 = 75;
                }
                if (pG->rank >= 4) {
                    wk->field_0x620 = 60;
                }
                if (pG->rank >= 7) {
                    wk->field_0x620 = 45;
                }
                if (pG->rank == 10) {
                    wk->field_0x620 = 30;
                }
                em->r_no[0] = 1;
                em->r_no[1] = 0x14;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x15;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 1) {
            if (em->r_no[3]) {
                Em2dAtkHitCk(em, 1, 11);
                Em2dAtkHitCk(em, 1, 12);
                Em2dAtkHitCk(em, 1, 13);
            } else {
                Em2dAtkHitCk(em, 1, 7);
                Em2dAtkHitCk(em, 1, 8);
                Em2dAtkHitCk(em, 1, 9);
            }
        }
        break;
    }
}

void Em2d_R1_17(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;

    wk->flag |= 0x20;
    em->setStatus(EM_STATUS_3);
    wk->flag |= 0x10000;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 70), NULL, 10, 5, 0);
        EstSet(em, -1, NULL, NULL, 0x25, 7, 0, 0, em, NULL);
        wk->field_0x658 = SndCall(8, 0x16, &em->pos, em->id, 0, em);
        wk->field_0x4 = 30;
        em->r_no[2]++;
    case 1:
        Em2dWallMove(em, 0.4f);
        MotionMove(em, NULL);
        if (wk->field_0x4) {
            wk->field_0x4--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 32), EmMotion(em, 33), 10, 1, 0);
        wk->field_0x4 = 10;
        wk->field_0x62c = 0;
        if (Rnd() & 1) {
            wk->field_0x634 = 200;
        } else {
            wk->field_0x634 = 0;
        }
        wk->field_0x628 = (u8)(Rnd() % 150) + 300;
        em->r_no[2]++;
    case 3:
        Em2dWallMove(em, 0.4f);
        if (MotionMove(em, NULL)) {
            wk->field_0x634 = 0;
            wk->field_0x620 = 100;
            if (pG->rank >= 2) {
                wk->field_0x620 = 75;
            }
            if (pG->rank >= 4) {
                wk->field_0x620 = 60;
            }
            if (pG->rank >= 7) {
                wk->field_0x620 = 45;
            }
            if (pG->rank == 10) {
                wk->field_0x620 = 30;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x14;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.field_0xd4 > 22.7f && em->motion.field_0xd4 < 23.3f) {
            EstSet(em, -1, NULL, NULL, 0x25, 9, 0, 0, em, NULL);
            Em2dAcidSet(em, 1);
        }
        break;
    }
}

void Em2d_R1_18(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Mtx mat;
    Vec speed;
    Vec ang_speed;

    wk->flag |= 0x120;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 26), EmMotion(em, 27), 5, 0, 0);
        em->r_no[2]++;
    case 1:
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        RotMatrix(mat, ang_speed);
        PSMTXConcat(em->field_0x10, mat, em->field_0x10);
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        Em2dWallMove(em, 0.4f);
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x14;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em2d_R1_19(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Vec dir;
    float floor;

    wk->flag |= 0x140;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 75), EmMotion(em, 76), 5, 1, 0);
        if (wk->field_0x640.y > 0.9f) {
            wk->field_0x5e0.x = 0.0f;
            wk->field_0x5e0.y = 80.0f;
            wk->field_0x5e0.z = 80.0f;
            PSMTXMultVecSR(em->field_0x10, &wk->field_0x5e0, &wk->field_0x5e0);
        } else {
            PSVECScale(&wk->field_0x640, &wk->field_0x5e0, 150.0f);
        }
        wk->field_0x4 = 6;
        SndCall(8, 0x23, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x1000;
        if (wk->field_0x4) {
            wk->field_0x4--;
            Em2dWallMove(em, 0.4f);
            MotionMove(em, NULL);
            if (wk->field_0x4 == 0) {
                em->r_no[2]++;
            }
            break;
        }
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        wk->field_0x5e0.y -= 20.0f;
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            if (floor <= -99000.0f) {
                em->be_flag |= 0x10000;
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            Em2dFootEffSet(em);
            MotionSetCore(em, &em->motion, EmMotion(em, 79), NULL, 5, 1, 0);
            MotionMove(em, NULL);
            em->r_no[2] = 6;
            break;
        }
        Em2dFloorMove(em);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 80), NULL, 5, 5, 0);
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x1000;
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        wk->field_0x5e0.y -= 20.0f;
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            if (floor <= -99000.0f) {
                em->be_flag |= 0x10000;
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            Em2dFootEffSet(em);
            MotionSetCore(em, &em->motion, EmMotion(em, 79), NULL, 5, 1, 0);
            MotionMove(em, NULL);
            em->r_no[2] = 6;
            break;
        }
        Em2dFloorMove(em);
        MotionMove(em, NULL);
        if (Em2dLandHitCk(em)) {
            em->pos.y = pPL->pos.y;
            if (Rnd() & 1) {
                Em2dSetState(em, 1, 0xB);
            } else if (pG->pl_life < 300) {
                Em2dSetState(em, 1, 0xB);
            } else {
                Em2dSetState(em, 1, 0xC);
            }
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 78), NULL, 5, 5, 0);
        em->r_no[2]++;
    case 5:
        wk->flag |= 0x1000;
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        wk->field_0x5e0.y -= 20.0f;
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            if (floor <= -99000.0f) {
                em->be_flag |= 0x10000;
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            Em2dFootEffSet(em);
            MotionSetCore(em, &em->motion, EmMotion(em, 79), NULL, 5, 1, 0);
            MotionMove(em, NULL);
            em->r_no[2] = 6;
            break;
        }
        Em2dFloorMove(em);
        MotionMove(em, NULL);
        if (Em2dLandHitCk(em)) {
            em->pos.y = pPL->pos.y;
            if (Rnd() & 1) {
                Em2dSetState(em, 1, 0xB);
            } else if (pG->pl_life < 300) {
                Em2dSetState(em, 1, 0xB);
            } else {
                Em2dSetState(em, 1, 0xC);
            }
        }
        break;
    case 6:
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
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

void Em2d_R1_1A(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 54), EmMotion(em, 55), 5, 1, 0);
        wk->field_0x10 = 0.0f;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 8) {
            wk->flag |= 0x10;
        }
        MotionMove(em, NULL);
        if (em->motion.field_0xcc & 1) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1D;
            em->r_no[2] = 0;
            em->r_no[3] = 10;
        }
        break;
    }
}

void Em2d_R1_1B(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    float floor;

    wk->flag |= 0x840;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 54), EmMotion(em, 57), 5, 4, 0);
        wk->field_0x5e0.x = 0.0f;
        wk->field_0x5e0.y = -100.0f;
        wk->field_0x5e0.z = 0.0f;
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x40;
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        wk->field_0x5e0.y -= 20.0f;
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            if (floor <= -99000.0f) {
                em->be_flag |= 0x10000;
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            em->r_no[2]++;
        }
        MotionMove(em, NULL);
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 54), EmMotion(em, 58), 5, 1, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

void Em2d_R1_1C(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    float floor;
    float dis;

    wk->flag |= 0x40840;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 93), NULL, 5, 5, 0);
        wk->field_0x600 = fRand1_1() * PI;
        wk->field_0x604 = fRand1_1() * PI;
        wk->field_0x608 = fRand1_1() * PI;
        wk->field_0x20.x = fRand0_1() * RAD(10.0f) + RAD(5.0f);
        wk->field_0x20.y = fRand0_1() * RAD(3.0f) + RAD(4.0f);
        wk->field_0x20.z = fRand0_1() * RAD(3.0f) + RAD(7.0f);
        wk->field_0x10 = 0.0f;
        em->r_no[2]++;
    case 1:
        if (wk->flag & 0x200) {
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(5.625f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        PSVECScale(&wk->field_0x5e0, &wk->field_0x5e0, 0.8f);
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        wk->field_0x600 += wk->field_0x20.x;
        dis = SINF(wk->field_0x600) * 50.0f * wk->field_0x10;
        em->pos.x += dis;
        wk->field_0x604 += wk->field_0x20.y;
        dis = SINF(wk->field_0x604) * 50.0f * wk->field_0x10;
        em->pos.y += dis;
        wk->field_0x608 += wk->field_0x20.z;
        dis = SINF(wk->field_0x608) * 50.0f * wk->field_0x10;
        em->pos.z += dis;
        wk->field_0x10 = wk->field_0x10 * 0.95f + 0.05f;
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
        }
        if (MotionMove(em, NULL) && !(Rnd() & 3)) {
            if (wk->flag & 0x200) {
                if (em->pos.y < pPL->pos.y && em->pl_dist > 9e6f && !(Rnd() & 3) && Em2dGetCeiling(em) > em->pos.y + 4000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x20;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                if (pPL->pos.y + 3000.0f < em->pos.y && em->pl_dist > 9e6f && !(Rnd() & 3)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x21;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x1F;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        Em2dAttackCk(em);
        if (!(wk->flag & 0x200)) {
            break;
        }
        if (wk->field_0x620) {
            break;
        }
        if (!Em2dFlyNearCk(em)) {
            break;
        }
        if (pG->rank < 2 && wk->field_0x620 == 0 && Rnd() % 10 >= 5) {
            wk->field_0x620 = 30;
        }
        if (wk->field_0x620 == 0) {
            Em2dFlyMove(em);
        }
        break;
    }
    if (Em2dAimedCk(em)) {
        wk->field_0x650++;
        if (wk->field_0x650 > 15) {
            if ((Rnd() & 1) && SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0) + 2000.0f < em->pos.y
                && pPL->pos.y + 1000.0f < em->pos.y && (Rnd() & 1) && em->pl_dist < 9e6f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x21;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if ((Rnd() & 1) && em->pos.y < pPL->pos.y + 5000.0f && em->pl_dist > 9e6f && (Rnd() & 1)
                       && Em2dGetCeiling(em) > em->pos.y + 4000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x20;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1F;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            return;
        }
    } else {
        wk->field_0x650 = 0;
    }
    if (em->pl_dist < 1.6e7f && wk->field_0x3f4 < RAD(20.0f)) {
        dis = em->pos.y - pPL->pos.y;
        if (dis < 1000.0f) {
            if ((Rnd() & 1) && em->pl_dist > 1.225e7f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x23;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x24;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
    }
}

void Em2d_R1_1D(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Mtx mat;
    Vec speed;
    Vec ang_speed;
    float floor;

    wk->flag |= 0x40840;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 103), NULL, 5, 0, em->r_no[3]);
        wk->field_0x5e0.x = 0.0f;
        wk->field_0x5e0.y = 0.0f;
        wk->field_0x5e0.z = 0.0f;
        if (em->pl_dist > 1e8f) {
            wk->field_0x10 = fRand0_1() * 1.5f + 1.5f;
        } else {
            wk->field_0x10 = fRand0_1() + 0.5f;
        }
        if (em->pl_dist > 3.6e7f) {
            wk->field_0x454 = fRand1_1() * RAD(30.0f);
        } else {
            wk->field_0x454 = 0.0f;
        }
        em->r_no[2]++;
    case 1:
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        PSVECScale(&speed, &speed, wk->field_0x10);
        PSMTXRotRad(mat, 'y', wk->field_0x454);
        PSMTXMultVecSR(mat, &speed, &speed);
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        em->ang.y += Muku(&em->pos, &wk->field_0x440, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
        }
        if (MotionMove(em, NULL)) {
            Em2dFlyMove(em);
        }
        break;
    }
    Em2dDoorCk(em);
}

void Em2d_R1_1E(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Mtx mat;
    Vec speed;
    Vec ang_speed;
    float floor;

    wk->flag |= 0x40840;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 104), NULL, 5, 0, 0);
        wk->field_0x5e0.x = 0.0f;
        wk->field_0x5e0.y = 0.0f;
        wk->field_0x5e0.z = 0.0f;
        wk->field_0x10 = fRand0_1() + 0.5f;
        wk->field_0x454 = fRand1_1() * RAD(30.0f);
        em->r_no[2]++;
    case 1:
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        PSVECScale(&speed, &speed, wk->field_0x10);
        PSMTXRotRad(mat, 'y', wk->field_0x454);
        PSMTXMultVecSR(mat, &speed, &speed);
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        em->ang.y += Muku(&em->pos, &wk->field_0x440, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
        }
        if (MotionMove(em, NULL)) {
            Em2dFlyMove(em);
        }
        break;
    }
}

void Em2d_R1_1F(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Mtx mat;
    Vec speed;
    Vec ang_speed;
    float floor;

    wk->flag |= 0x40840;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        if (Em2dAimedCk(em)) {
            if (Rnd() & 1) {
                MotionSetCore(em, &em->motion, EmMotion(em, 113), NULL, 5, 0, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 113), NULL, 5, 0x40, 0);
            }
            em->dmg_info.time = 30;
        } else if (Rnd() & 1) {
            MotionSetCore(em, &em->motion, EmMotion(em, 105), NULL, 5, 0, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 105), NULL, 5, 0x40, 0);
        }
        wk->field_0x5e0.x = 0.0f;
        wk->field_0x5e0.y = 0.0f;
        wk->field_0x5e0.z = 0.0f;
        wk->field_0x10 = fRand0_1() + 0.5f;
        wk->field_0x454 = fRand1_1() * RAD(30.0f);
        em->r_no[2]++;
    case 1:
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        PSVECScale(&speed, &speed, wk->field_0x10);
        PSMTXRotRad(mat, 'y', wk->field_0x454);
        PSMTXMultVecSR(mat, &speed, &speed);
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        em->ang.y += Muku(&em->pos, &wk->field_0x440, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
        }
        if (MotionMove(em, NULL)) {
            Em2dFlyMove(em);
        }
        break;
    }
}

void Em2d_R1_20(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Vec speed;
    Vec ang_speed;
    float floor;
    float top;

    wk->flag |= 0x40840;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 106), NULL, 5, 0, 0);
        wk->field_0x5e0.x = 0.0f;
        wk->field_0x5e0.y = 0.0f;
        wk->field_0x5e0.z = 0.0f;
        wk->field_0x10 = fRand0_1() * 0.5f + 0.5f;
        em->r_no[2]++;
    case 1:
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        PSVECScale(&speed, &speed, wk->field_0x10);
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        em->ang.y += Muku(&em->pos, &wk->field_0x440, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
        }
        top = Em2dGetCeiling(em) - 2500.0f;
        if (top < em->pos.y) {
            em->pos.y = top;
        }
        if (MotionMove(em, NULL)) {
            Em2dFlyMove(em);
        }
        break;
    }
}

void Em2d_R1_21(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Vec speed;
    Vec ang_speed;
    float floor;

    wk->flag |= 0x40840;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 107), NULL, 5, 1, 0);
        wk->field_0x5e0.x = 0.0f;
        wk->field_0x5e0.y = 0.0f;
        wk->field_0x5e0.z = 0.0f;
        wk->field_0x10 = fRand0_1() * 0.5f + 0.5f;
        em->r_no[2]++;
    case 1:
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        PSVECScale(&speed, &speed, wk->field_0x10);
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        em->ang.y += Muku(&em->pos, &wk->field_0x440, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
        }
        if (MotionMove(em, NULL)) {
            Em2dFlyMove(em);
        }
        break;
    }
}

void Em2d_R1_22(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    float floor;
    float ang;
    u32 flag;

    wk->flag |= 0x40840;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        flag = (Rnd() & 1) ? 1 : 0x41;
        MotionSetCore(em, &em->motion, EmMotion(em, 108), NULL, 5, flag, 0);
        wk->field_0x5e0.x = 0.0f;
        wk->field_0x5e0.y = 0.0f;
        wk->field_0x5e0.z = 0.0f;
        wk->field_0x10 = em->ang.y + PI;
        wk->field_0x10 = LIMIT_ANGLE(wk->field_0x10);
        em->r_no[2]++;
    case 1:
        ang = Muku(&em->pos, &wk->field_0x440, wk->field_0x10, RAD(5.625f));
        wk->field_0x10 += ang;
        wk->field_0x10 = LIMIT_ANGLE(wk->field_0x10);
        em->ang.y += ang;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
        }
        if (MotionMove(em, NULL)) {
            Em2dFlyMove(em);
        }
        break;
    }
}

void Em2d_R1_23(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    float floor;
    u32 flag;

    wk->flag |= 0x40840;
    em->setStatus(EM_STATUS_3);
    wk->flag |= 0x10000;
    switch (em->r_no[2]) {
    case 0:
        flag = (Rnd() & 1) ? 0x41 : 1;
        MotionSetCore(em, &em->motion, EmMotion(em, 118), EmMotion(em, 119), 5, flag, 0);
        wk->field_0x5e0.x = 0.0f;
        wk->field_0x5e0.y = 0.0f;
        wk->field_0x5e0.z = 0.0f;
        wk->field_0x4 = 15;
        SndCall(8, 0x23, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(5.625f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
        }
        if (em->motion.field_0xcc & 1) {
            if (em->motion.flag & 0x40) {
                Em2dAtkHitCk(em, 0, 11);
                Em2dAtkHitCk(em, 0, 12);
                Em2dAtkHitCk(em, 0, 13);
            } else {
                Em2dAtkHitCk(em, 0, 7);
                Em2dAtkHitCk(em, 0, 8);
                Em2dAtkHitCk(em, 0, 9);
            }
        }
        if (MotionMove(em, NULL)) {
            wk->field_0x620 = 30;
            Em2dFlyMove(em);
        }
        break;
    }
}

void Em2d_R1_ck_24(cEm2d* em)
{
    if (em->hp <= 0) {
        return;
    }
    if (!Em2dFlyCatchCk(em)) {
        return;
    }
    if (Rnd() & 1) {
        Em2dSetState(em, 1, 0x25);
    } else {
        Em2dSetState(em, 1, 0x26);
    }
}

void Em2d_R1_24(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    float floor;

    wk->flag |= 0x840;
    em->setStatus(EM_STATUS_3);
    wk->flag |= 0x10000;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 103), NULL, 5, 1, 0);
        SndCall(8, 0x23, &em->pos, em->id, 0, em);
        wk->field_0x5e0.x = 0.0f;
        wk->field_0x5e0.y = 0.0f;
        wk->field_0x5e0.z = 0.0f;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
        }
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            wk->field_0x620 = 30;
            Em2dFlyMove(em);
        }
        break;
    }
}

void Em2d_R1_25(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;

    wk->flag |= 0x840;
    em->setStatus(EM_STATUS_3);
    wk->flag |= 0x10000;
    switch (em->r_no[2]) {
    case 0:
        em->pos.y = pPL->pos.y;
        MotionSetCore(em, &em->motion, EmMotion(em, 101), NULL, 5, 1, 0);
        PlSetFace(1);
        EmCatchPLSet(em, 0.0f, 2, 0.0f, 0.0f, 1500.0f, Em2dPlCatch_01);
        SndCall(8, 0x1C, &em->pos, em->id, 0, em);
        LifeDownSet(pPL, 300, 0);
        em->r_no[3] = (Rnd() & 1) + 4;
        wk->field_0x4 = 7;
        em->r_no[2]++;
    case 1:
        em->setStatus(EM_STATUS_3);
        if (!Em2dCatchCamera(em, em->r_no[3], 0.3f)) {
            if (em->r_no[3] == 0) {
                em->r_no[3] = 2;
            }
            if (em->r_no[3] == 1) {
                em->r_no[3] = 3;
            }
            if (em->r_no[3] == 4) {
                em->r_no[3] = 6;
            }
            if (em->r_no[3] == 5) {
                em->r_no[3] = 7;
            }
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
            EmCatchMotionMove(em, 0.3f, 0.2f);
        } else if (MotionMove(em, NULL)) {
            em->atari_info.setPriority((cAtariInfo::PRIORITY)0);
            wk->field_0x620 = 30;
            Em2dFlyMove(em);
        }
        break;
    }
}

void Em2d_R1_26(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Vec speed;
    Vec ang_speed;

    wk->flag |= 0x40;
    em->setStatus(EM_STATUS_3);
    em->dmg_info.set(0, 2);
    wk->flag |= 0x10000;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 59), EmMotion(em, 60), 5, 1, 0);
        PlSetDamageSe(0);
        PlSetFace(1);
        em->pos.y = pPL->pos.y;
        EmCatchPLSet(em, 0.0f, 2, -48.15f, 0.0f, 921.19f, Em2dPlCatch_02);
        pPL->r_no[3] = 1;
        GameAddPoint(LVADD_2);
        PlGachaInit();
        EstSet(em, -1, NULL, NULL, 0x25, 1, 0, 0, em, NULL);
        SndCall(8, 0x1C, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        em->setStatus(EM_STATUS_3);
        PlGachaMove();
        if (em->motion.field_0xcc & 1) {
            LifeDownSet2(pPL, 500, 0, 1);
            PlSetDamageSe(9);
        }
        if (EmCatchMotionMove(em, 0.3f, 0.2f)) {
            if (PlGachaGet() > 30 && pG->pl_life > 1) {
                em->r_no[2] = 2;
            } else {
                em->r_no[2] = 6;
            }
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 63), NULL, 5, 0, 0);
        wk->field_0x4 = 127;
        wk->field_0x8 = 10;
        em->r_no[2]++;
    case 3:
        em->setStatus(EM_STATUS_3);
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        if (wk->field_0x8) {
            wk->field_0x8--;
        } else {
            PSVECScale(&speed, &speed, 2.0f);
        }
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        if (MotionMove(em, NULL)) {
            em->atari_info.setPriority((cAtariInfo::PRIORITY)0);
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case 4:
        Em2dFootEffSet(em);
        MotionSetCore(em, &em->motion, EmMotion(em, 79), NULL, 5, 1, 0);
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            em->atari_info.setPriority((cAtariInfo::PRIORITY)0);
            wk->field_0x624 = (u8)(Rnd() % 150) + 150;
            wk->field_0x620 = 75;
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case 6:
        MotionSetCore(em, &em->motion, EmMotion(em, 61), EmMotion(em, 62), 5, 0, 0);
        wk->field_0x8 = 45;
        EstSet(em, -1, NULL, NULL, 0x25, 6, 0, 0, em, NULL);
        em->r_no[2]++;
    case 7:
        em->setStatus(EM_STATUS_3);
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        if (wk->field_0x8) {
            wk->field_0x8--;
        } else {
            PSVECScale(&speed, &speed, 2.0f);
        }
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        if (em->motion.field_0xcc & 1) {
            LifeDownSet2(pPL, 500, 0, 1);
            PlSetDamageSe(9);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 8;
            break;
        }
        if (em->motion.field_0xcc & 4) {
            if (pG->pl_life <= 1) {
                em->r_no[2] = 10;
                pG->pl_life = 0;
            } else {
                em->r_no[2] = 8;
            }
        }
        break;
    case 8:
        em->r_no[2]++;
    case 9:
        em->setStatus(EM_STATUS_3);
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        if (wk->field_0x8) {
            wk->field_0x8--;
        } else {
            PSVECScale(&speed, &speed, 2.0f);
        }
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        if (MotionMove(em, NULL)) {
            em->atari_info.setPriority((cAtariInfo::PRIORITY)0);
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case 10:
        em->r_no[2]++;
    case 11:
        em->setStatus(EM_STATUS_3);
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        if (wk->field_0x8) {
            wk->field_0x8--;
        } else {
            PSVECScale(&speed, &speed, 2.0f);
        }
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        if (MotionMove(em, NULL)) {
            em->atari_info.setPriority((cAtariInfo::PRIORITY)0);
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    em->field_0x460 = em->pos;
}

INCLUDE_ASM(Em2dPlCatch_02__FP7cPlayer);

void Em2d_R1_27(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    float dis;

    wk->flag |= 0x180;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 71), NULL, 30, 5, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->field_0x4ac & 1) {
            wk->flag |= 0x200;
            em->r_no[0] = 1;
            em->r_no[1] = 0x28;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        dis = 9e6f;
        if (Em2dPlDieCk(em)) {
            dis = 2.5e7f;
        }
        if (em->pl_dist < dis) {
            wk->flag |= 0x200;
            em->r_no[0] = 1;
            em->r_no[1] = 0x28;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em2d_R1_28(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Vec dir;
    float floor;

    wk->flag |= 0x40;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 77), NULL, 5, 1, 0);
        PSVECScale(&wk->field_0x640, &wk->field_0x5e0, 150.0f);
        wk->field_0x4 = 6;
        SndCall(8, 0x23, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x1000;
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 78), NULL, 5, 5, 0);
        wk->field_0x5e0.x = 0.0f;
        wk->field_0x5e0.y = -200.0f;
        wk->field_0x5e0.z = 0.0f;
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x1000;
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        wk->field_0x5e0.y -= 20.0f;
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            if (floor <= -99000.0f) {
                em->be_flag |= 0x10000;
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            Em2dFootEffSet(em);
            MotionSetCore(em, &em->motion, EmMotion(em, 79), NULL, 5, 1, 0);
            MotionMove(em, NULL);
            em->r_no[2] = 4;
            break;
        }
        Em2dFloorMove(em);
        MotionMove(em, NULL);
        if (Em2dLandHitCk(em)) {
            em->pos.y = pPL->pos.y;
            if (Rnd() & 1) {
                Em2dSetState(em, 1, 0xB);
            } else if (pG->pl_life < 300) {
                Em2dSetState(em, 1, 0xB);
            } else {
                Em2dSetState(em, 1, 0xC);
            }
        }
        break;
    case 4:
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            if (wk->field_0x404 > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

void Em2d_R0_Damage(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em2d_R1_Dm_tbl[em->r_no[1]](em);
}

INCLUDE_ASM(Em2d_R1_Dm_00__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Dm_01__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Dm_02__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Dm_03__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Dm_04__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Dm_05__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Dm_06__FP5cEm2d);

void Em2d_R0_Die(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;

    em->field_0x4c7 = 0;
    wk->flag |= 8;
    Em2d_R1_Die_tbl[em->r_no[1]](em);
}

INCLUDE_ASM(Em2d_R1_Die_00__FP5cEm2d);

void Em2d_R1_Die_01(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 50), EmMotion(em, 51), 5, 1, 0);
        SndCall(8, 9, &em->pos, em->id, 0, em);
        wk->field_0x10 = -15.0f;
        em->r_no[2]++;
    case 1:
        em->pos.y += wk->field_0x10;
        float floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            wk->field_0x10 = 0.0f;
        }
        wk->field_0x10 -= 15.0f;
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em2d_R1_Die_02(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (wk->flag & 0x4000) {
            MotionSetCore(em, &em->motion, EmMotion(em, 46), EmMotion(em, 47), 5, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 89), EmMotion(em, 90), 5, 1, 0);
        }
        SndCall(8, 9, &em->pos, em->id, 0, em);
        wk->field_0x10 = -15.0f;
        em->r_no[2]++;
    case 1:
        em->pos.y += wk->field_0x10;
        float floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            wk->field_0x10 = 0.0f;
        }
        wk->field_0x10 -= 15.0f;
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em2d_R1_Die_03(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    float floor;

    wk->flag |= 0x40;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        {
            Vec v;
            Mtx mat;
            PSVECScale(&wk->field_0x640, &wk->field_0x5e0, 100.0f);
            PSVECScale(&wk->field_0x640, &v, 700.0f);
            PSVECAdd(&em->pos, &v, &em->pos);
            TransMatrix(em->field_0x10, em->pos);
            PSMTXRotRad(mat, 'x', PI);
            PSMTXConcat(em->field_0x10, mat, em->field_0x10);
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 84), NULL, 0, 5, 0);
        wk->flag |= 0x4000;
        em->r_no[2]++;
    case 1:
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        wk->field_0x5e0.y -= 20.0f;
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        PSVECAdd(&em->pos, &wk->field_0x5e0, &em->pos);
        if (em->pos.y < floor) {
            Vec dir;
            em->pos.y = floor;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXMultVecSR(em->field_0x10, &dir, &dir);
            em->ang.y = Vu0Atan2f(dir.x, dir.z);
            MotionSetCore(em, &em->motion, EmMotion(em, 85), EmMotion(em, 86), 5, 1, 0);
            MotionMove(em, NULL);
            Em2dFootEffSet(em);
            em->r_no[2] = 2;
            break;
        }
        Em2dFloorMove(em);
        MotionMove(em, NULL);
        break;
    case 2:
        em->r_no[2]++;
    case 3:
        wk->flag &= ~0x40;
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 3;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

INCLUDE_ASM(Em2d_R1_Die_04__FP5cEm2d);

INCLUDE_ASM(Em2d_R1_Die_05__FP5cEm2d);

INCLUDE_ASM(Em2dRouteCk__FP5cEm2d);

int Em2dGetDmVal(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    YARARE_INFO* yarare = em->dmg_info.yarare;
    u32 near = 0;
    int damage;

    if (yarare->field_0x30 < 3.6e7f) {
        near = 1;
    }
    damage = 100;
    if (em->dmg_info.kind < 0x31) {
        damage = GetWepDmVal(em, em->dmg_info.kind, near);
    }
    if (yarare->field_0x2e == 6) {
        damage = (int)(damage * 1.25f);
        switch (em->dmg_info.kind) {
        case 9:
        case 10:
            damage = 9999;
            break;
        }
    }
    if (em->field_0x11d == 4 && (wk->flag & 0x800)) {
        damage *= (Rnd() & 1) ? 18 : 25;
    }
    return damage;
}

INCLUDE_ASM(Em2dAtkHitCk__FP5cEm2dUiUi);

void Em2dScaleMove(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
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
    sca.y = wk->field_0x638;
    sca.z = 1.0f;
    ScaleMatrix(mat, sca);
    for (parts = em->parts; parts; parts = parts->next_parts) {
        PSMTXConcat(mat, parts->field_0x10, parts->field_0x10);
        parts->field_0x10[3][0] = parts->world.x;
        parts->field_0x10[3][1] = parts->world.y;
        parts->field_0x10[3][2] = parts->world.z;
    }
}

bool Em2dAimedCk(cEm2d* em)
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
    if (em->pl_dist > 6.4e7f) {
        return false;
    }
    if (pG->field_0x7ee2 == 0x10) {
        return false;
    }
    if (pG->rank < 4) {
        return false;
    }
    if (ItemMgr.bulletNumCurrent() == 0) {
        return false;
    }
    float ang = ABSF(Muku(&em->pos, &pPL->pos, em->ang.y, PI));
    if (ang > RAD(45.0f)) {
        return false;
    }
    parts = pPL->getPartsPtr(10);
    PSMTXInverse(parts->field_0x10, mat);
    parts = em->getPartsPtr(0);
    PSMTXMultVec(mat, &parts->world, &pos);
    if (pos.x > 0.0f) {
        return false;
    }
    if (pos.z > 500.0f) {
        return false;
    }
    if (pos.z < -500.0f) {
        return false;
    }
    if (pos.y > 500.0f) {
        return false;
    }
    if (pos.y < -500.0f) {
        return false;
    }
    return true;
}

INCLUDE_ASM(Em2dCeilingMove__FP5cEm2d);

INCLUDE_ASM(Em2dWallMove__FP5cEm2df);

void Em2dFloorMove(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Vec up;
    Vec axis;
    Mtx mat;
    float dot;
    float rad;

    wk->field_0x640.x = 0.0f;
    wk->field_0x640.y = 1.0f;
    wk->field_0x640.z = 0.0f;
    em->motion.state |= 0x40000000;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    PSMTXMultVecSR(em->field_0x10, &up, &up);
    VECNormalize(&up, &up);
    dot = PSVECDotProduct(&up, &wk->field_0x640);
    if (dot == -1.0f || dot == 1.0f) {
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
    } else {
        PSVECCrossProduct(&up, &wk->field_0x640, &axis);
    }
    rad = acosf(dot);
    if (rad > 0.001f) {
        PSMTXRotAxisRad(mat, &axis, rad * 0.2f);
        PSMTXConcat(mat, em->field_0x10, em->field_0x10);
    }
    TransMatrix(em->field_0x10, em->pos);
}

INCLUDE_ASM(Em2dWaitMove__FP5cEm2d);

INCLUDE_ASM(Em2dCatchCk__FP5cEm2d);

INCLUDE_ASM(Em2dFlyCatchCk__FP5cEm2d);

INCLUDE_ASM(Em2dLandHitCk__FP5cEm2d);

INCLUDE_ASM(Em2dCatchCamera__FP5cEm2dUif);

void Em2dDieCamera(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    Vec pos;
    Vec target;

    pos.x = -354.6f;
    pos.y = 452.7f;
    pos.z = -670.0f;
    PSMTXMultVec(pPL->field_0x10, &pos, &pos);
    target = pPL->getPartsPtr(4)->world;
    PosToPos(&cam->target, &target, &wk->camera.target, 0.3f);
    PosToPos(&cam->pos, &pos, &wk->camera.pos, 0.3f);
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    wk->camera.fovy = 50.0f;
    CameraSetOrientationUp(&wk->camera);
    CamCtrl.SetExtraCamera(&wk->camera);
}

bool Em2dFlyNearCk(cEm2d* em)
{
    u32 num = 0;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm2d* e = (cEm2d*)EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (e->id != 0x2D) {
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
        if (!(e->wk.flag & 0x200)) {
            continue;
        }
        if (e->pl_dist < em->pl_dist) {
            num++;
        }
    }
    if (num < 3) {
        return true;
    }
    if (em->pl_dist > 6.4e7f) {
        return true;
    }
    return false;
}

void Em2dDmgSet(cEm2d* em, float rad)
{
    DmgMgr.set((DMG_TYPE)3, 2, &em->pos, 1500.0f, rad);
}

bool Em2dDmgHitCk(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Vec center;

    if (em->dmg_info.isDamage()) {
        return false;
    }
    if (em->hp <= 0) {
        return false;
    }
    if (wk->flag & 8) {
        return false;
    }
    if (wk->flag & 0x20) {
        return false;
    }
    if (wk->flag & 0x40) {
        return false;
    }
    if (wk->flag & 0x80) {
        return false;
    }
    if (DmgMgr.hitCheck(&em->pos, &center) != 3) {
        return false;
    }
    em->r_no[0] = 2;
    em->r_no[1] = 1;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

void Em2dPlHeadBreak()
{
    Vec pos;
    Vec speed;
    Vec ang;
    cParts* parts;
    cObj* obj;
    u32 model;

    if (isEffJpn()) {
        PlSetDamageSe(13);
        EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x25, 0x2C, 0, 0, pPL, NULL);
        return;
    }
    SndCall(1, 0x3E, &pPL->pos, 0, 0, pPL);
    EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x25, 0x2D, 0, 0, pPL, NULL);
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
    EstSet(obj, 0xFFFFFFFF, NULL, NULL, 0x25, 0x2E, 0, 0, obj, NULL);
}

void Em2dPlVoiceStop(cPlayer* pl)
{
    if (isEffJpn()) {
        return;
    }
    pPL->setHead((u32)EmMotion(pl, 109), (u32)EmMotion(pl, 110));
}

void Em2dAcidSet(cEm2d* em, u32 type)
{
    EM2D_WORK* wk = &em->wk;
    cObj* obj;
    Vec speed;
    ATK_INFO* atk;

    SndStop(wk->field_0x658, 0);
    SndCall(8, 0x17, &em->getPartsPtr(0)->world, em->id, 0, em);
    atk = &Em2d_acid_atk;
    obj = SetObj08(em, 0, 0, &em->getPartsPtr(5)->world, &em->ang, 0x40000000, atk);
    if (type) {
        speed.x = 0.0f;
        speed.y = 0.0f;
        speed.z = 0.0f;
        SetObj08Spd(obj, &speed, 10.0f, 100.0f, 30);
        SetObj08Est(obj, 0, 0, 0, 0, 0x25, 0xA, 0x25, 0x20, 1);
    } else {
        speed.x = 0.0f;
        speed.y = 100.0f;
        speed.z = 220.0f;
        PSMTXMultVecSR(em->field_0x10, &speed, &speed);
        SetObj08Spd(obj, &speed, 10.0f, 100.0f, 30);
        SetObj08Est(obj, 0, 0, 0x25, 0xB, 0x25, 0xA, 0x25, 0x1D, 1);
    }
    SetObj08Se(obj, 8, 0x18);
}

float Em2dGetAngle(cEm2d* em, Vec* pos)
{
    Mtx mat;
    Vec v;

    PSMTXInverse(em->field_0x10, mat);
    PSMTXMultVec(mat, pos, &v);
    return Vu0Atan2f(v.x, v.z);
}

INCLUDE_ASM(Em2dJumpLineCk__FP5cEm2d);

bool Em2dThrowLineCk(cEm2d* em)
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

bool Em2dPlDieCk(cEm2d* em)
{
    if (pPL->r_no[0] != 0) {
        return false;
    }
    return pPL->r_no[1] == 3;
}

void Em2dDoorCk(cEm2d* em)
{
    EM2D_WORK* wk0 = &em->wk;
    Vec pos;

    if (wk0->field_0x630 % 10 != 5) {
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
        door->setOpen(&em->pos, 0, 0, 0);
    }
}

INCLUDE_ASM(Em2dFootMove__FP5cEm2d);

void Em2dFootEffSet(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    cParts* parts = em->getPartsPtr(0);
    Vec pos;

    if (wk->flag & 0x80000) {
        if (pG->room_no == 0x205 || pG->room_no == 0x21D) {
            SndCall(8, 0x2E, &em->pos, em->id, 0, em);
            pos = em->getPartsPtr(18)->world;
            pos.y = wk->field_0x65c;
            EstSet(NULL, -1, &pos, NULL, 1, 0x15, 0, 0, NULL, NULL);
            pos = em->getPartsPtr(22)->world;
            pos.y = wk->field_0x65c;
            EstSet(NULL, -1, &pos, NULL, 1, 0x15, 0, 0, NULL, NULL);
            return;
        }
    }
    if (ChkWaterEffectEnable(em->pos)) {
        SndCall(8, 2, &parts->world, 0, 0, em);
        SndCall(8, 4, &em->pos, em->id, 0, em);
        EstSet(NULL, -1, &em->getPartsPtr(18)->world, NULL, 0x25, 0, 0, 0, NULL, NULL);
        EstSet(NULL, -1, &em->getPartsPtr(22)->world, NULL, 0x25, 0, 0, 0, NULL, NULL);
        return;
    }
    SndCall(8, 4, &em->pos, em->id, 0, em);
}

void Em2dHandEffSet(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    cParts* parts = em->getPartsPtr(0);

    if (ChkWaterEffectEnable(em->pos)) {
        SndCall(8, 2, &parts->world, 0, 0, em);
        if ((wk->flag & 0x80000) && (pG->room_no == 0x205 || pG->room_no == 0x21D)) {
            SndCall(8, 0x2F, &parts->world, em->id, 0, em);
        } else {
            SndCall(8, 5, &parts->world, em->id, 0, em);
        }
        EstSet(NULL, -1, &em->pos, NULL, 0x25, 0xC, 0, 0, NULL, NULL);
        return;
    }
    SndCall(8, 5, &parts->world, em->id, 0, em);
}

void Em2dBodyEffSet(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    cParts* parts = em->getPartsPtr(0);

    if (ChkWaterEffectEnable(em->pos)) {
        SndCall(8, 2, &parts->world, 0, 0, em);
        if ((wk->flag & 0x80000) && (pG->room_no == 0x205 || pG->room_no == 0x21D)) {
            SndCall(8, 0x2D, &parts->world, em->id, 0, em);
        } else {
            SndCall(8, 7, &parts->world, em->id, 0, em);
        }
        EstSet(NULL, -1, &em->pos, NULL, 0x25, 0xC, 0, 0, NULL, NULL);
        return;
    }
    SndCall(8, 7, &parts->world, em->id, 0, em);
}

bool Em2dFallCk(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    float floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);

    if (em->pos.y - 250.0f < floor) {
        return false;
    }
    wk->field_0x640.x = 0.0f;
    wk->field_0x640.y = 1.0f;
    wk->field_0x640.z = 0.0f;
    em->r_no[0] = 1;
    em->r_no[1] = 0x19;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

bool Em2dSideCk(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Vec from;
    Vec to;

    if (!(wk->flag & 0x4000)) {
        return false;
    }
    if (em->field_0x4ac & 0x40000000) {
        return false;
    }
    if (Rnd() & 1) {
        return false;
    }
    to = em->pos;
    from = to;
    from.y += 500.0f;
    to.y += 8000.0f;
    if (!SatMgr.hitCheck(from, to, NULL, NULL, 0, 0x383830)) {
        return false;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x10;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

bool Em2dBackJumpCk(cEm2d* em)
{
    Vec from;
    Vec to;

    if (em->field_0x4ac & 0x40000000) {
        return false;
    }
    if (Rnd() & 1) {
        return false;
    }
    if (Em2dFieldCk(em)) {
        return false;
    }
    to = em->pos;
    from = to;
    from.y += 500.0f;
    to.y += 8000.0f;
    if (!SatMgr.hitCheck(from, to, NULL, NULL, 0, 0x383830)) {
        return false;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x11;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

bool Em2dRndCk(cEm2d* em)
{
    if (Rnd() & 3) {
        return false;
    }
    if (em->field_0x4bd != 1) {
        return false;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x1A;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

bool Em2dFlyCk(cEm2d* em)
{
    if (Rnd() & 3) {
        return false;
    }
    if (em->field_0x4bd != 1) {
        return false;
    }
    if (em->pl_dist < 6.4e7f) {
        return false;
    }
    float floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
    if (floor + 2000.0f < em->pos.y) {
        return false;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x1B;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

int cEm2d::ckFindPL()
{
    EM2D_WORK* wk = &this->wk;

    if (hp <= 0) {
        return false;
    }
    if (!checkStatus(EM_STATUS_5)) {
        return false;
    }
    if (wk->flag & 0x200) {
        return true;
    }
    return false;
}

void Em2dEffMove(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    u8 type;

    if (em->field_0x11d == 4) {
        return;
    }
    type = 0;
    if (em->hp > 0) {
        type = 1;
    }
    if (wk->flag & 0x10000) {
        type = 2;
    }
    if (em->field_0x160 == 0) {
        type = 0;
    }
    if (wk->flag & 0x20000) {
        type = 0;
    }
    if (type == wk->field_0x689) {
        return;
    }
    EffectEspDelete(0, wk->field_0x684, em, NULL);
    EffectEspgenDelete(0, wk->field_0x684, em);
    EffectEfmDelete(0, wk->field_0x684, em);
    switch (wk->field_0x689) {
    case 1:
        EstSet(em, -1, NULL, NULL, 0x25, 0x12, 0, 0, em, NULL);
        break;
    case 2:
        EstSet(em, -1, NULL, NULL, 0x25, 0x11, 0, 0, em, NULL);
        break;
    }
    wk->field_0x689 = type;
    switch (type) {
    case 1:
        EstSet(em, -1, NULL, NULL, 0x25, 0x10, 0, wk->field_0x684, em, NULL);
        break;
    case 2:
        EstSet(em, -1, NULL, NULL, 0x25, 0xF, 0, wk->field_0x684, em, NULL);
        break;
    }
}

bool Em2dScreenCk(cEm2d* em)
{
    Vec scr;

    if (GetScreenPos(em->pos, &scr)) {
        if (scr.x > 0.0f && scr.x < 512.0f && scr.y > 0.0f && scr.y < 448.0f) {
            return true;
        }
    }
    if (GetScreenPos(em->getPartsPtr(4)->world, &scr)) {
        if (scr.x > 0.0f && scr.x < 512.0f && scr.y > 0.0f && scr.y < 448.0f) {
            return true;
        }
    }
    return false;
}

bool Em2dWallCkL(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Vec norm;
    Vec from;
    Vec to;

    if (wk->field_0x630 % 10 != 4) {
        return false;
    }
    from.x = 0.0f;
    from.y = 500.0f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = 500.0f;
    to.z = 1000.0f;
    PSMTXMultVec(em->field_0x10, &from, &from);
    PSMTXMultVec(em->field_0x10, &to, &to);
    if (!(SatMgr.hitCheck(from, to, NULL, &norm, 0, 0) & 0x102010)) {
        return false;
    }
    float ang = Vu0Atan2f(-norm.x, -norm.z);
    if (ABSF(Muku2(em->ang.y, ang, PI)) > RAD(30.0f)) {
        return false;
    }
    wk->field_0x454 = ang;
    em->r_no[0] = 1;
    em->r_no[1] = 0x12;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

bool Em2dWallCkR(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;
    Vec norm;
    Vec from;
    Vec to;

    if (wk->field_0x630 % 20 != 18) {
        return false;
    }
    if (em->field_0x4ac & 0x40000000) {
        return false;
    }
    from.x = 0.0f;
    from.y = 500.0f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = 500.0f;
    to.z = 1000.0f;
    PSMTXMultVec(em->field_0x10, &from, &from);
    PSMTXMultVec(em->field_0x10, &to, &to);
    if (!SatMgr.hitCheck(from, to, NULL, &norm, 0, 0x383830)) {
        return false;
    }
    float ang = Vu0Atan2f(-norm.x, -norm.z);
    if (ABSF(Muku2(em->ang.y, ang, PI)) > RAD(30.0f)) {
        return false;
    }
    wk->field_0x454 = ang;
    em->r_no[0] = 1;
    em->r_no[1] = 0x13;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

INCLUDE_ASM(Em2dFlyMove__FP5cEm2d);

bool Em2dAttackCk(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;

    if (wk->flag & 0x200) {
        return false;
    }
    if (wk->field_0x3f4 < RAD(60.0f) && em->pl_dist < 1e8f) {
        wk->flag |= 0x200;
        return true;
    }
    if (em->pl_dist < 9e6f) {
        wk->flag |= 0x200;
        return true;
    }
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
        if (dis < r * r && (wk->flag & 1) && wk->field_0x40c < 25000.0f) {
            wk->flag |= 0x200;
            return true;
        }
    }
    if (STA_CK(STATUS_FLAG_08) && wk->field_0x40c < 25000.0f) {
        wk->flag |= 0x200;
        return true;
    }
    if (em->dmg_info.isDamage()) {
        wk->flag |= 0x200;
        return true;
    }
    if (Em2dAttackNumCk(em)) {
        wk->flag |= 0x200;
        return true;
    }
    return false;
}

bool Em2dAttackNumCk(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm2d* e = (cEm2d*)EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (e->id != 0x2D) {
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
        if (!(e->wk.flag & 0x200)) {
            continue;
        }
        float dis = SQ_DIST(&em->pos, &e->pos);
        float max = (wk->flag & 0x800) ? 9e8f : 1e8f;
        if (max < dis) {
            continue;
        }
        return true;
    }
    return false;
}

int cEm2d::ckReset()
{
    EM2D_WORK* wk = &this->wk;

    return wk->field_0x68a != 0;
}

void cEm2d::setReset(tagVec* p, tagVec* a)
{
    cEm2d* em = this;
    EM2D_WORK* wk = &em->wk;
    Vec v;

    em->field_0x188 = 1.0f;
    em->be_flag |= 2;
    em->be_flag &= ~0x10000;
    em->atari_info.flag |= 0x300;
    em->atari_info.flag &= ~8;
    em->be_flag &= ~0x4000;
    if (p) {
        v = *(Vec*)p;
    } else {
        v = wk->field_0x470;
    }
    if (a) {
        em->ang = *(Vec*)a;
    } else {
        em->ang = wk->field_0x480;
    }
    setPos(v);
    em->old_pos = v;
    em->field_0x4bd = wk->field_0x490;
    em->field_0x4ac = wk->field_0x494;
    em->hp = em->max_hp;
    wk->field_0x460 = em->pos;
    Em2dSetInit(em);
    wk->flag |= 0x200;
    if (pG->room_no == 0x213) {
        Vec pos = { 0.0f, 6000.0f, -52632.0f };
        em->pos = pos;
        em->ang.y = fRand1_1() * PI;
        MotionSetCore(em, &em->motion, EmMotion(em, 103), NULL, 0, 5, 0);
        em->r_no[0] = 1;
        em->r_no[1] = 0x1D;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        wk->field_0x61c = 30;
    }
    wk->field_0x61c = 30;
    if (em->field_0x4bd == 1) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x1D;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
    MotionMove(em, NULL);
    Em2d_R0_Move(em);
    em->partsWorldCalc();
    for (cParts* parts = em->parts; parts; parts = parts->next_parts) {
        parts->field_0xa0 = parts->world;
        parts->field_0xb0 = parts->field_0xa0;
    }
}

float Em2dGetCeiling(cEm* em)
{
    Vec from;
    Vec to;
    Vec hit;

    from = em->pos;
    to = em->pos;
    to.y += 20000.0f;
    if (SatMgr.hitCheck(from, to, &hit, NULL, 0, 0x383830)) {
        to.y = hit.y;
    }
    return to.y;
}

bool Em2dAreaCk(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->flag & 0x8000) {
        return false;
    }
    for (u32 i = 0; i < pG->emi->num; i++) {
        EMI_POINT* point = &pG->emi->point[i];
        if (point->type != 0xC) {
            continue;
        }
        float dis = SQ_DIST(&em->pos, &point->pos);
        if (dis > 9e6f) {
            continue;
        }
        wk->flag |= 0x8000;
        wk->flag &= ~0x200;
        return true;
    }
    return false;
}

void Em2dWingSeMove(cEm2d* em)
{
    EM2D_WORK* wk = &em->wk;

    if (!(wk->flag & 0x40000)) {
        if (wk->flag & 0x100000) {
            wk->flag &= ~0x100000;
        }
        return;
    }
    if (!(wk->flag & 0x100000)) {
        wk->flag |= 0x100000;
    }
    if (wk->field_0x688) {
        wk->field_0x688--;
        return;
    }
    CAMERA* cam = &pG->camera;
    float dis = SQ_DIST(&cam->pos, &em->pos);
    u32 num = 0;
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm2d* e = (cEm2d*)EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (e->id != 0x2D) {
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
        if (!(e->wk.flag & 0x40000)) {
            continue;
        }
        if (SQ_DIST(&cam->pos, &e->pos) < dis) {
            num++;
        }
    }
    if (num < 3) {
        wk->field_0x688 = 29;
        SndCall(8, 0x32, &em->pos, em->id, 0, em);
    }
}

bool Em2dFieldCk(cEm2d* em)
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

/* inline functions */
INCLUDE_ASM(beginEvent__5cUnitUi);

INCLUDE_ASM(endEvent__5cUnitUi);

INCLUDE_ASM(_$_5cEm2d);

INCLUDE_ASM(__tf5cEm2d);

INCLUDE_ASM(__tf5cUnit);

INCLUDE_ASM(_$_5cUnit);

INCLUDE_ASM(__dl__5cUnitPvUi);
