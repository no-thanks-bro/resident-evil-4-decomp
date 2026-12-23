#include "include_asm.h"
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em2b.h"
#include "act_btn.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "ctrl12.h"
#include "debug.h"
#include "dmg.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_rock.h"
#include "em_set.h"
#include "em_tree.h"
#include "esp_array.h"
#include "esp_call.h"
#include "esp_sub.h"
#include "espgen.h"
#include "est.h"
#include "game.h"
#include "geometry.h"
#include "math.h"
#include "motion.h"
#include "obj.h"
#include "obj16.h"
#include "obj_yagura.h"
#include "pad.h"
#include "pen_cloth.h"
#include "pl_sub.h"
#include "player.h"
#include "pl_npc.h"
#include "ps2snd.h"
#include "ps2mtx.h"
#include "quake.h"
#include "rnd.h"
#include "roomdata.h"
#include "sub.h"

/* The states: r_no[0] and r_no[1] of the enemy. */
void Em2b_R0_Init(cEm2b* em);
void Em2b_R0_Move(cEm2b* em);
void Em2b_R0_Damage(cEm2b* em);
void Em2b_R0_Die(cEm2b* em);
void Em2b_R1_00(cEm2b* em);
void Em2b_R1_01(cEm2b* em);
void Em2b_R1_02(cEm2b* em);
void Em2b_R1_03(cEm2b* em);
void Em2b_R1_04(cEm2b* em);
void Em2b_R1_05(cEm2b* em);
void Em2b_R1_06(cEm2b* em);
void Em2b_R1_07(cEm2b* em);
void Em2b_R1_08(cEm2b* em);
void Em2b_R1_09(cEm2b* em);
void Em2b_R1_0A(cEm2b* em);
void Em2b_R1_0B(cEm2b* em);
void Em2b_R1_0C(cEm2b* em);
void Em2b_R1_0D(cEm2b* em);
void Em2b_R1_0E(cEm2b* em);
void Em2b_R1_0F(cEm2b* em);
void Em2b_R1_10(cEm2b* em);
void Em2b_R1_11(cEm2b* em);
void Em2b_R1_12(cEm2b* em);
void Em2b_R1_13(cEm2b* em);
void Em2b_R1_14(cEm2b* em);
void Em2b_R1_15(cEm2b* em);
void Em2b_R1_16(cEm2b* em);
void Em2b_R1_17(cEm2b* em);
void Em2b_R1_Dm_00(cEm2b* em);
void Em2b_R1_Dm_01(cEm2b* em);
void Em2b_R1_Dm_02(cEm2b* em);
void Em2b_R1_Dm_03(cEm2b* em);
void Em2b_R1_Dm_04(cEm2b* em);
void Em2b_R1_Dm_05(cEm2b* em);
void Em2b_R1_Dm_06(cEm2b* em);
void Em2b_R1_Die_00(cEm2b* em);
void Em2b_R1_Die_01(cEm2b* em);
void Em2b_R1_Die_02(cEm2b* em);
void Em2b_R1_Die_03(cEm2b* em);

/* The functions the states share. */
void Em2bPlDamageCamera(cEm2b* em);
void Em2bBreakCk(cEm2b* em, Vec* pos, float r);
void Em2bClimbCamera(cEm2b* em);
void Em2bActClimb(cEm* em);
void Em2bDamageCk(cEm2b* em);
void Em2bRouteCk(cEm2b* em);
void Em2bNeckMove(cEm2b* em);
void Em2bWalkMotionSet(cEm2b* em, void* mot, void* mot_l, void* mot_r, void* seq, void* seq_l, void* seq_r, u32 flag);
void Em2bClothSet(cEm2b* em);
void Em2bClothMove(cEm2b* em);
int Em2bAtkHitCk(cEm2b* em, Vec* pos0, Vec* pos1, u32 type);
void Em2bPlDamage_00(cPlayer* pl);
void Em2bSubDamage();
void Em2bPlDamage_01(cPlayer* pl);
void Em2bPlDamage_02(cPlayer* pl);
void Em2bActEscape(cEm* em);
void Em2bPlEscape(cPlayer* pl);
void Em2bFootSe(cEm2b* em);
void Em2bFootCk(cEm2b* em);
void Em2bQuake(Vec* pos);
void Em2bRopeSet(cEm2b* em);
void Em2bChainSet(cEm2b* em);
int Em2bHouseCk(cEm2b* em);
void Em2bTreeCk(cEm2b* em);
int Em2bTreeGetCk(cEm2b* em);
void Em2bRockCk(cEm2b* em);
int Em2bRockGetCk(cEm2b* em);
void Em2bHouseBreak(cEm2b* em, Vec* pos, float r);
void Em2bActEscape2(cEm* em);
void Em2bPlEscape2(cPlayer* pl);
void Em2bCameraInit(cEm2b* em, float ang);
void Em2bPlMotionSet(cPlayer* pl, void* mot, void* mot2, void* seq, void* seq2);
void Em2bDummyCk(cEm2b* em, Vec* pos);
int Em2bDogCk(cEm2b* em);
int Em2bAttackCk(cEm2b* em);
void Em2bNextAct(cEm2b* em);
int Em2bScreenCk(cEm2b* em);
int Em2bFootHitCk(cEm2b* em);
int Em2bBehindCk(cEm2b* em);
int Em2bDownHitCk(cEm2b* em);
int Em2bDownHitCkSub(cEm2b* em);
void Em2bBloodSet(cEm2b* em, u32 type);
int Em2bGetDamage(cEm2b* em);
int Em2bNearCk(cEm2b* em);
void Em2bPushOther(cEm2b* em);
void Em2bScaleMove(cEm2b* em);
int Em2bOtherCk(cEm2b* em);
void Em2bYaguraCk(cEm2b* em);
void Em2bTexRenderSet(cEm2b* em);

typedef void (*Em2bFunc)(cEm2b*);

static Em2bFunc Em2b_R0_tbl[] = {
    Em2b_R0_Init, Em2b_R0_Move, Em2b_R0_Damage, Em2b_R0_Die,
};

static Em2bFunc Em2b_R1_tbl[] = {
    Em2b_R1_00, Em2b_R1_01, Em2b_R1_02, Em2b_R1_03,
    Em2b_R1_04, Em2b_R1_05, Em2b_R1_06, Em2b_R1_07,
    Em2b_R1_08, Em2b_R1_09, Em2b_R1_0A, Em2b_R1_0B,
    Em2b_R1_0C, Em2b_R1_0D, Em2b_R1_0E, Em2b_R1_0F,
    Em2b_R1_10, Em2b_R1_11, Em2b_R1_12, Em2b_R1_13,
    Em2b_R1_14, Em2b_R1_15, Em2b_R1_16, Em2b_R1_17,
};

static Em2bFunc Em2b_R1_Dm_tbl[] = {
    Em2b_R1_Dm_00, Em2b_R1_Dm_01, Em2b_R1_Dm_02, Em2b_R1_Dm_03,
    Em2b_R1_Dm_04, Em2b_R1_Dm_05, Em2b_R1_Dm_06,
};

static Em2bFunc Em2b_R1_Die_tbl[] = {
    Em2b_R1_Die_00, Em2b_R1_Die_01, Em2b_R1_Die_02, Em2b_R1_Die_03,
};

/* Lets go of the parasite on its back, and of the effects on it. */
static inline void Em2bParasiteFree(EM2B_WORK* wk)
{
    if (wk->parasite) {
        EffectEspDelete(0, wk->eff_kind, wk->parasite, NULL);
        EffectEspgenDelete(0, wk->eff_kind, wk->parasite);
        EffectEfmDelete(0, wk->eff_kind, wk->parasite);
        wk->parasite->clearLostWait();
        wk->parasite = NULL;
    }
}

/* An attack is over: when the dog is there the giant looks at it, after a hit it waits. */
static inline void Em2bAttackEnd(cEm2b* em, EM2B_WORK* wk)
{
    if (wk->dog) {
        if (wk->atk_hit) {
            wk->flag |= 0x80;
            wk->dog_time = 900;
            wk->dog_wait = 0;
            Em2bNextAct(em);
            return;
        }
        if (!(wk->flag & 0x80) && wk->dog_wait == 0) {
            wk->flag |= 0x80;
            wk->dog_time = 900;
            wk->dog_wait = 0;
            Em2bNextAct(em);
            return;
        }
    }
    if (wk->atk_hit) {
        wk->wait_time = 150;
        em->r_no[0] = 1;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em2bNextAct(em);
}

INCLUDE_ASM(_prolog);

INCLUDE_ASM(_epilog);

INCLUDE_ASM(_unresolved);

INCLUDE_ASM(Em2bInit__FP3cEm);

INCLUDE_ASM(_$_5cEm2b);

INCLUDE_ASM(setNoSuspend__5cEm2bi);

INCLUDE_ASM(Em2bDamageCk__FP5cEm2b);

INCLUDE_ASM(move__5cEm2b);

INCLUDE_ASM(Em2b_R0_Init__FP5cEm2b);

void Em2b_R0_Move(cEm2b* em)
{
    Em2b_R1_tbl[em->r_no[1]](em);
}

void Em2b_R1_00(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    void* mot;
    void* seq;
    u32 flag;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (wk->tree) {
            switch (wk->foot) {
            case 0:
            default:
                mot = EmMotion(em, 49);
                seq = EmMotion(em, 120);
                break;
            case 1:
                mot = EmMotion(em, 39);
                seq = EmMotion(em, 110);
                break;
            }
            MotionSetCore(em, &em->motion, mot, seq, 30, 5, 0);
        } else {
            switch (wk->foot) {
            case 0:
            default:
                flag = 5;
                break;
            case 1:
                flag = 0x45;
                break;
            }
            MotionSetCore(em, &em->motion, EmMotion(em, 25), EmMotion(em, 98), 30, flag, 0);
        }
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->dmg_info.isDamage() && Em2bNearCk(em)) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 10;
            break;
        }
        if (STA_CK(STATUS_FLAG_30) || pPL->dmg_info.isDamage() || pG->pl_life <= 0) {
            wk->wait_time = 30;
        }
        if (em->pl_dist > 5000.0f * 5000.0f) {
            wk->wait_time = 0;
        }
        if (wk->wait_time == 0 && Em2bNearCk(em)) {
            Em2bNextAct(em);
            break;
        }
        if (wk->goal_ang > RAD(135.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em2b_R1_01(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 83), NULL, 0, 1, 0);
        SndCall(8, 0x2B, NULL, em->id, 0, NULL);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
            break;
        }
        if (em->motion.field_0xcc & 4) {
            Em2bAttackCk(em);
        }
        break;
    }
}

void Em2b_R1_14(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 89), NULL, 0, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x1C, 1, 0, em, NULL);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        break;
    }
}

void Em2b_R1_17(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    u32 flag;

    switch (em->r_no[2]) {
    case 0:
        switch (wk->foot) {
        case 0:
        default:
            flag = 5;
            break;
        case 1:
            flag = 0x45;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 25), EmMotion(em, 98), 30, flag, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->field_0x4ac & 1) {
            Em2bNextAct(em);
        }
        break;
    }
}

INCLUDE_ASM(Em2b_R1_02__FP5cEm2b);

void Em2b_R1_03(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    u32 flag;

    switch (em->r_no[2]) {
    case 0:
        if (wk->tree) {
            switch (wk->foot) {
            case 0:
            default:
                MotionSetCore(em, &em->motion, EmMotion(em, 81), EmMotion(em, 159), 10, 1, 0);
                break;
            case 1:
                MotionSetCore(em, &em->motion, EmMotion(em, 82), EmMotion(em, 160), 10, 1, 0);
                break;
            }
        } else {
            switch (wk->foot) {
            case 0:
            default:
                flag = 1;
                break;
            case 1:
                flag = 0x41;
                break;
            }
            MotionSetCore(em, &em->motion, EmMotion(em, 76), EmMotion(em, 154), 10, flag, 0);
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
            break;
        }
        if (em->motion.field_0xcc & 4) {
            Em2bAttackCk(em);
        }
        break;
    }
}

void Em2b_R1_04(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    u32 flag;

    switch (em->r_no[2]) {
    case 0:
        switch (wk->foot) {
        case 0:
        default:
            flag = 1;
            break;
        case 1:
            flag = 0x41;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 85), EmMotion(em, 162), 10, flag, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
            break;
        }
        if (em->motion.field_0xcc & 4) {
            Em2bAttackCk(em);
        }
        break;
    }
}

INCLUDE_ASM(Em2b_R1_05__FP5cEm2b);

void Em2b_R1_06(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts;
    Vec* pos;
    u32 flag;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 35), EmMotion(em, 106), 10, flag, 0);
        wk->atk_hit = 0;
        wk->field_0x744 = 1800;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 1) {
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0x10);
            } else {
                parts = em->getPartsPtr(0xA);
            }
            Em2bAtkHitCk(em, &parts->world, &parts->field_0xb0, 1);
            Em2bHouseBreak(em, &parts->world, 3000.0f);
        }
        if (em->motion.field_0xcc & 2) {
            if (em->motion.flag & 0x40) {
                pos = &em->getPartsPtr(0x10)->world;
                EstSet(NULL, 0xFFFFFFFF, pos, NULL, wk->eff_no, 5, 0, 0, NULL, NULL);
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            } else {
                pos = &em->getPartsPtr(0xA)->world;
                EstSet(NULL, 0xFFFFFFFF, pos, NULL, wk->eff_no, 5, 0, 0, NULL, NULL);
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            }
        }
        if (MotionMove(em, NULL)) {
            Em2bAttackEnd(em, wk);
            break;
        }
        if ((em->motion.field_0xcc & 4) && wk->atk_hit == 0) {
            Em2bNextAct(em);
        }
        break;
    }
}

void Em2b_R1_07(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts;
    void* mot;
    void* seq;
    u32 flag;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        flag = 1;
        if (wk->pl_ang_dir < 0.0f) {
            flag = 0x41;
        }
        switch (wk->foot) {
        case 0:
        default:
            mot = EmMotion(em, 69);
            seq = EmMotion(em, 147);
            break;
        case 1:
            mot = EmMotion(em, 70);
            seq = EmMotion(em, 148);
            break;
        }
        MotionSetCore(em, &em->motion, mot, seq, 10, flag, 0);
        switch (wk->foot) {
        case 0:
        default:
            if (em->motion.flag & 0x40) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x19, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x15, 0, 0, em, NULL);
            }
            break;
        case 1:
            if (em->motion.flag & 0x40) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x1A, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x16, 0, 0, em, NULL);
            }
            break;
        }
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 1) {
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0x10);
            } else {
                parts = em->getPartsPtr(0xA);
            }
            Em2bAtkHitCk(em, &parts->world, &parts->field_0xb0, 2);
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0xF);
            } else {
                parts = em->getPartsPtr(9);
            }
            Em2bAtkHitCk(em, &parts->world, &parts->field_0xb0, 2);
            Em2bHouseBreak(em, &parts->world, 3000.0f);
        }
        if (MotionMove(em, NULL)) {
            Em2bAttackEnd(em, wk);
            break;
        }
        if ((em->motion.field_0xcc & 4) && wk->atk_hit == 0) {
            Em2bNextAct(em);
        }
        break;
    }
}

void Em2b_R1_08(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts;
    void* mot;
    void* seq;
    u32 flag;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        flag = 1;
        if (wk->pl_ang_dir < 0.0f) {
            flag = 0x41;
        }
        switch (wk->foot) {
        case 0:
        default:
            mot = EmMotion(em, 67);
            seq = EmMotion(em, 145);
            break;
        case 1:
            mot = EmMotion(em, 68);
            seq = EmMotion(em, 146);
            break;
        }
        MotionSetCore(em, &em->motion, mot, seq, 10, flag, 0);
        switch (wk->foot) {
        case 0:
        default:
            if (em->motion.flag & 0x40) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x17, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x13, 0, 0, em, NULL);
            }
            break;
        case 1:
            if (em->motion.flag & 0x40) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x18, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x14, 0, 0, em, NULL);
            }
            break;
        }
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 1) {
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0x10);
            } else {
                parts = em->getPartsPtr(0xA);
            }
            Em2bAtkHitCk(em, &parts->world, &parts->field_0xb0, 2);
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0xF);
            } else {
                parts = em->getPartsPtr(9);
            }
            Em2bAtkHitCk(em, &parts->world, &parts->field_0xb0, 2);
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0xE);
            } else {
                parts = em->getPartsPtr(8);
            }
            Em2bAtkHitCk(em, &parts->world, &parts->field_0xb0, 2);
            Em2bHouseBreak(em, &parts->world, 3000.0f);
        }
        if (MotionMove(em, NULL)) {
            Em2bAttackEnd(em, wk);
            break;
        }
        if ((em->motion.field_0xcc & 4) && wk->atk_hit == 0) {
            Em2bNextAct(em);
        }
        break;
    }
}

void Em2b_R1_09(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts;
    Vec* pos;
    u32 flag;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (wk->goal_ang_dir < 0.0f) {
            switch (wk->foot) {
            case 0:
            default:
                em->r_no[3] = 0;
                MotionSetCore(em, &em->motion, EmMotion(em, 42), EmMotion(em, 113), 10, 1, 0);
                break;
            case 1:
                em->r_no[3] = 1;
                MotionSetCore(em, &em->motion, EmMotion(em, 42), EmMotion(em, 155), 10, 0x41, 0);
                break;
            }
        } else {
            switch (wk->foot) {
            case 0:
            default:
                MotionSetCore(em, &em->motion, EmMotion(em, 42), EmMotion(em, 113), 10, 0x41, 0);
                break;
            case 1:
                MotionSetCore(em, &em->motion, EmMotion(em, 42), EmMotion(em, 155), 10, 1, 0);
                break;
            }
        }
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 1) {
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0x18);
            } else {
                parts = em->getPartsPtr(0x14);
            }
            Em2bAtkHitCk(em, &parts->world, &parts->field_0xb0, 4);
            Em2bHouseBreak(em, &parts->world, 3000.0f);
        }
        if (MotionMove(em, NULL)) {
            if (wk->atk_hit) {
                wk->wait_time = 150;
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            Em2bNextAct(em);
            break;
        }
        if ((em->motion.field_0xcc & 0x20) && wk->atk_hit && em->pl_dist > 4000.0f * 4000.0f && (Rnd() & 1)) {
            em->r_no[2]++;
            break;
        }
        if ((em->motion.field_0xcc & 4) && wk->atk_hit == 0) {
            Em2bNextAct(em);
        }
        break;
    case 2:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 43), EmMotion(em, 114), 10, flag, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 88), EmMotion(em, 165), 10, flag, 0);
        }
        wk->atk_hit = 0;
        wk->timer = 15;
        em->r_no[2]++;
    case 3:
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &wk->goal, em->ang.y, RAD(1.40625f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.field_0xcc & 1) {
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0xA);
            } else {
                parts = em->getPartsPtr(0x10);
            }
            Em2bAtkHitCk(em, &parts->world, &parts->field_0xb0, 1);
            Em2bHouseBreak(em, &parts->world, 3000.0f);
        }
        if (em->motion.field_0xcc & 2) {
            if (em->motion.flag & 0x40) {
                pos = &em->getPartsPtr(0xA)->world;
                EstSet(NULL, 0xFFFFFFFF, pos, NULL, wk->eff_no, 5, 0, 0, NULL, NULL);
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            } else {
                pos = &em->getPartsPtr(0x10)->world;
                EstSet(NULL, 0xFFFFFFFF, pos, NULL, wk->eff_no, 5, 0, 0, NULL, NULL);
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            }
        }
        if (MotionMove(em, NULL)) {
            Em2bAttackEnd(em, wk);
        }
        break;
    }
}

void Em2b_R1_0A(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    Vec pos0;
    Vec pos1;
    u32 flag;
    int end;

    switch (em->r_no[2]) {
    case 0:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 71), EmMotion(em, 149), 10, flag, 0);
        wk->atk_hit = 0;
        wk->rush_wait = 1800;
        wk->timer = 30;
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x100;
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(2.8125f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        end = MotionMove(em, NULL);
        if (em->motion.field_0xcc & 1) {
            pos0 = em->pos;
            pos1 = em->old_pos;
            pos0.y += 500.0f;
            pos1.y += 500.0f;
            Em2bAtkHitCk(em, &pos0, &pos1, 5);
            Em2bBreakCk(em, &em->pos, 3500.0f);
        }
        if (end) {
            em->r_no[2]++;
        }
        break;
    case 2:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x45;
            break;
        case 1:
            flag = 5;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 72), EmMotion(em, 150), 10, flag, 0);
        wk->stop_count = 0;
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x100;
        MotionMove(em, NULL);
        if (em->motion.field_0xcc & 1) {
            pos0 = em->pos;
            pos1 = em->old_pos;
            pos0.y += 500.0f;
            pos1.y += 500.0f;
            Em2bAtkHitCk(em, &pos0, &pos1, 5);
            Em2bBreakCk(em, &em->pos, 3500.0f);
        }
        if (wk->stop_count >= 3) {
            em->r_no[2]++;
            break;
        }
        pos0.x = 0.0f;
        pos0.y = 500.0f;
        pos0.z = 0.0f;
        pos1.x = 0.0f;
        pos1.y = 500.0f;
        pos1.z = 3000.0f;
        PSMTXMultVec(em->field_0x10, &pos0, &pos0);
        PSMTXMultVec(em->field_0x10, &pos1, &pos1);
        if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            em->r_no[2]++;
            break;
        }
        pos0.x = 1000.0f;
        pos0.y = 500.0f;
        pos0.z = 0.0f;
        pos1.x = 1000.0f;
        pos1.y = 500.0f;
        pos1.z = 3000.0f;
        PSMTXMultVec(em->field_0x10, &pos0, &pos0);
        PSMTXMultVec(em->field_0x10, &pos1, &pos1);
        if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            em->r_no[2]++;
            break;
        }
        pos0.x = -1000.0f;
        pos0.y = 500.0f;
        pos0.z = 0.0f;
        pos1.x = -1000.0f;
        pos1.y = 500.0f;
        pos1.z = 3000.0f;
        PSMTXMultVec(em->field_0x10, &pos0, &pos0);
        PSMTXMultVec(em->field_0x10, &pos1, &pos1);
        if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            em->r_no[2]++;
            break;
        }
        break;
    case 4:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 73), EmMotion(em, 151), 10, flag, 0);
        wk->atk_hit = 0;
        wk->stop_count = 0;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0xE, 0, 0, em, NULL);
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            Em2bAttackEnd(em, wk);
        }
        break;
    }
    if (Em2bFootHitCk(em)) {
        ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em2bActEscape, em, 1, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
    }
}

void Em2b_R1_0B(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts;
    Vec* pos;
    u32 flag;

    if (em->r_no[2] == 0 && !(wk->flag & 0x20)) {
        wk->flag |= 0x20;
        em->r_no[2] = 2;
    }
    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 37), EmMotion(em, 108), 10, flag, 0);
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            if (wk->house_point) {
                em->ang.y += Muku(&em->pos, &wk->house_point->pos, em->ang.y, RAD(5.625f));
            }
        }
        if (em->motion.field_0xcc & 1) {
            parts = em->getPartsPtr(0x10);
            Em2bAtkHitCk(em, &parts->world, &parts->field_0xb0, 1);
            parts = em->getPartsPtr(0xA);
            Em2bAtkHitCk(em, &parts->world, &parts->field_0xb0, 1);
        }
        if (em->motion.field_0xcc & 2) {
            if (wk->house_point) {
                if (pG->room_no == 0x119) {
                    if (wk->house_point->field_0x16 == 0) {
                        switch (wk->house_point->kind) {
                        case 0:
                            RMF_ON(0);
                            RMF_ON(3);
                            break;
                        case 1:
                            RMF_ON(1);
                            RMF_ON(4);
                            break;
                        case 2:
                            RMF_ON(2);
                            RMF_ON(5);
                            break;
                        }
                    } else {
                        switch (wk->house_point->kind) {
                        case 0:
                            RMF_ON(0);
                            break;
                        case 1:
                            RMF_ON(1);
                            break;
                        case 2:
                            RMF_ON(2);
                            break;
                        }
                    }
                }
                wk->house_point->field_0x16 = 3;
                wk->house_point = NULL;
            }
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0x10);
                pos = &parts->world;
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            } else {
                parts = em->getPartsPtr(0xA);
                pos = &parts->world;
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            }
            if (pG->pl_life > 0 && !pPL->dmg_info.isDamage()) {
                if (SQ_DIST(&pPL->pos, &parts->world) < 6000.0f * 6000.0f) {
                    PlSetDamage(9, 0, 0);
                }
            }
        }
        if (em->motion.field_0xd4 > 72.7f && em->motion.field_0xd4 < 73.3f) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x1B, 0, 0, em, NULL);
        }
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
        }
        break;
    case 2:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 91), EmMotion(em, 168), 10, flag, 0);
        wk->atk_hit = 0;
        wk->timer = 10;
        em->r_no[2]++;
    case 3:
        if (wk->timer) {
            wk->timer--;
            if (wk->house_point) {
                em->ang.y += Muku(&em->pos, &wk->house_point->pos, em->ang.y, RAD(5.625f));
            }
        }
        if (em->motion.field_0xcc & 1) {
            parts = em->getPartsPtr(0x10);
            Em2bAtkHitCk(em, &parts->world, &parts->field_0xb0, 1);
            parts = em->getPartsPtr(0xA);
            Em2bAtkHitCk(em, &parts->world, &parts->field_0xb0, 1);
        }
        if (em->motion.field_0xcc & 2) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x1B, 0, 0, em, NULL);
            if (wk->house_point) {
                if (pG->room_no == 0x119) {
                    if (wk->house_point->field_0x16 == 0) {
                        switch (wk->house_point->kind) {
                        case 0:
                            RMF_ON(0);
                            RMF_ON(3);
                            break;
                        case 1:
                            RMF_ON(1);
                            RMF_ON(4);
                            break;
                        case 2:
                            RMF_ON(2);
                            RMF_ON(5);
                            break;
                        }
                    } else {
                        switch (wk->house_point->kind) {
                        case 0:
                            RMF_ON(0);
                            break;
                        case 1:
                            RMF_ON(1);
                            break;
                        case 2:
                            RMF_ON(2);
                            break;
                        }
                    }
                }
                wk->house_point->field_0x16 = 3;
                wk->house_point = NULL;
            }
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0x10);
                pos = &parts->world;
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            } else {
                parts = em->getPartsPtr(0xA);
                pos = &parts->world;
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            }
            if (pG->pl_life > 0 && !pPL->dmg_info.isDamage()) {
                if (SQ_DIST(&pPL->pos, &parts->world) < 6000.0f * 6000.0f) {
                    PlSetDamage(9, 0, 0);
                }
            }
        }
        if (em->motion.field_0xcc & 0x10) {
            if (wk->house_point) {
                switch (wk->house_point->kind) {
                case 0:
                    RMF_ON(3);
                    break;
                case 1:
                    RMF_ON(4);
                    break;
                case 2:
                    RMF_ON(5);
                    break;
                }
                wk->house_point->field_0x16 = 1;
            }
            if (em->motion.flag & 0x40) {
                pos = &em->getPartsPtr(0x10)->world;
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            } else {
                pos = &em->getPartsPtr(0xA)->world;
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            }
        }
        if (MotionMove(em, NULL)) {
            if (wk->house_point) {
                if (SQ_DIST_XZ(&pPL->pos, &wk->house_point->pos) < 1500.0f * 1500.0f) {
                    em->r_no[2] = 0;
                    break;
                }
                wk->house_point = NULL;
            }
            Em2bNextAct(em);
            break;
        }
        if ((em->motion.field_0xcc & 4) && wk->house_point) {
            if (SQ_DIST_XZ(&pPL->pos, &wk->house_point->pos) < 1500.0f * 1500.0f) {
                em->r_no[2] = 0;
            }
        }
        break;
    }
}

void Em2b_R1_0C(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts;
    u32 flag;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 37), EmMotion(em, 108), 10, flag, 0);
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            if (wk->house_point) {
                em->ang.y += Muku(&em->pos, &wk->house_point->pos, em->ang.y, RAD(5.625f));
            }
        }
        if (em->motion.field_0xcc & 1) {
            parts = em->getPartsPtr(0x10);
            Em2bAtkHitCk(em, &parts->world, &parts->field_0xb0, 1);
            parts = em->getPartsPtr(0xA);
            Em2bAtkHitCk(em, &parts->world, &parts->field_0xb0, 1);
        }
        if (em->motion.field_0xcc & 2) {
            Em2bBreakCk(em, &em->getPartsPtr(0xA)->world, 1000.0f);
            Em2bBreakCk(em, &em->getPartsPtr(0x10)->world, 1000.0f);
            if (em->motion.flag & 0x40) {
                Vec* pos = &em->getPartsPtr(0x10)->world;
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            } else {
                Vec* pos = &em->getPartsPtr(0xA)->world;
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            }
        }
        if (em->motion.field_0xd4 > 72.7f && em->motion.field_0xd4 < 73.3f) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x1B, 0, 0, em, NULL);
        }
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
        }
        break;
    }
}

INCLUDE_ASM(Em2b_R1_0D__FP5cEm2b);

INCLUDE_ASM(Em2b_R1_0E__FP5cEm2b);

INCLUDE_ASM(Em2b_R1_0F__FP5cEm2b);

INCLUDE_ASM(Em2b_R1_10__FP5cEm2b);

INCLUDE_ASM(Em2b_R1_11__FP5cEm2b);

INCLUDE_ASM(Em2b_R1_12__FP5cEm2b);

INCLUDE_ASM(func_00005FA8);

INCLUDE_ASM(func_000062C8);

INCLUDE_ASM(Em2b_R1_13__FP5cEm2b);

INCLUDE_ASM(func_00006CE8);

INCLUDE_ASM(func_00006F30);

INCLUDE_ASM(func_00007228);

INCLUDE_ASM(Em2b_R1_15__FP5cEm2b);

INCLUDE_ASM(Em2b_R1_16__FP5cEm2b);

INCLUDE_ASM(func_00007B70);

INCLUDE_ASM(func_00007C38);

void Em2b_R0_Damage(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em2b_R1_Dm_tbl[em->r_no[1]](em);
}

INCLUDE_ASM(Em2b_R1_Dm_00__FP5cEm2b);

INCLUDE_ASM(Em2b_R1_Dm_01__FP5cEm2b);

void Em2bActClimb(cEm* em)
{
    em->r_no[0] = 2;
    em->r_no[1] = 2;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    em->dmg_info.set(0, 30);
    pPL->dmg_info.set(0, 30);
}

INCLUDE_ASM(Em2b_R1_Dm_02__FP5cEm2b);

void Em2b_R1_Dm_03(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;

    wk->flag |= 0x4800;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 94), EmMotion(em, 170), 120, 1, 0);
        if (wk->parasite) {
            MotSetObj16(wk->parasite, DataAdr(em->field_0x480, 221), 0, 0);
        }
        wk->field_0x754 = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em2bParasiteFree(wk);
            Em2bBloodSet(em, 0);
            if (em->hp > 0) {
                Em2bNextAct(em);
                break;
            }
        } else if (!(em->motion.field_0xcc & 4) || em->hp > 0) {
            break;
        }
        em->hp = 0;
        EmSetDie(em);
        EmReserveDropItem(em);
        EmSetDieCnt(em);
        em->clearStatus(EM_STATUS_5);
        em->atari_info.flag &= ~0x100;
        em->r_no[0] = 3;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
}

INCLUDE_ASM(func_00009378);

void Em2bClimbCamera(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    CAMERA* cam;
    cParts* parts;
    Vec pos;
    Vec target;

    wk->camera.fovy = 50.0f;
    parts = pPL->getPartsPtr(0);
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 1000.0f;
    pos.x = -3000.0f;
    pos.y = 0.0f;
    pos.z = 1000.0f;
    PSMTXMultVec(pPL->field_0x10, &pos, &pos);
    PSMTXMultVec(pPL->field_0x10, &target, &target);
    pos.y += parts->world.y - pPL->pos.y;
    target.y += parts->world.y - pPL->pos.y;
    wk->camera.pos = pos;
    wk->camera.target = target;
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    cam = &wk->camera;
    CameraSetOrientationUp(cam);
    CamCtrl.SetExtraCamera(cam);
}

void Em2b_R1_Dm_04(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    u32 flag;

    switch (em->r_no[2]) {
    case 0:
        switch (wk->foot) {
        case 0:
        default:
            flag = 5;
            break;
        case 1:
            flag = 0x45;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 90), EmMotion(em, 167), 30, flag, 0);
        Em2bParasiteFree(wk);
        Em2bBloodSet(em, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
        }
        break;
    }
}

void Em2b_R1_Dm_05(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    u32 flag;

    wk->flag |= 0x400;
    wk->flag &= ~8;
    switch (em->r_no[2]) {
    case 0:
        if (wk->tree) {
            cEmTree* tree = wk->tree;
            Vec pos;

            tree->clearParent();
            pos.x = 2494.25f;
            pos.y = 0.0f;
            pos.z = 1835.71f;
            PSMTXMultVec(em->field_0x10, &pos, &tree->pos);
            tree->ang.y = em->ang.y;
            MotionSetCore(tree, &tree->motion, EmMotion(em, 176), NULL, 0, 1, 0);
            wk->lost_tree = tree;
            wk->field_0x748 = 15;
            wk->tree = NULL;
        }
        switch (wk->foot) {
        case 0:
        default:
            flag = 5;
            break;
        case 1:
            flag = 0x45;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 96), EmMotion(em, 172), 15, flag, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
        }
        break;
    }
}

void Em2b_R1_Dm_06(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    u32 flag;

    wk->flag |= 0x400;
    wk->flag &= ~8;
    switch (em->r_no[2]) {
    case 0:
        if (wk->tree) {
            cEmTree* tree = wk->tree;
            Vec pos;

            tree->clearParent();
            pos.x = 2494.25f;
            pos.y = 0.0f;
            pos.z = 1835.71f;
            PSMTXMultVec(em->field_0x10, &pos, &tree->pos);
            tree->ang.y = em->ang.y;
            MotionSetCore(tree, &tree->motion, EmMotion(em, 176), NULL, 0, 1, 0);
            wk->lost_tree = tree;
            wk->field_0x748 = 15;
            wk->tree = NULL;
        }
        switch (wk->foot) {
        case 0:
        default:
            flag = 5;
            break;
        case 1:
            flag = 0x45;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 97), EmMotion(em, 173), 15, flag, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
        }
        break;
    }
}

void Em2b_R0_Die(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em2b_R1_Die_tbl[em->r_no[1]](em);
}

INCLUDE_ASM(Em2b_R1_Die_00__FP5cEm2b);

INCLUDE_ASM(Em2b_R1_Die_01__FP5cEm2b);

INCLUDE_ASM(Em2b_R1_Die_02__FP5cEm2b);

void Em2b_R1_Die_03(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts = em->getPartsPtr(0);

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 227), EmMotion(em, 228), 3, 1, 0);
        Em2bParasiteFree(wk);
        Em2bBloodSet(em, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 1, 0x1C, 1, 0, em, NULL);
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 2) {
            SndCall(6, 0xD, &parts->world, 0, 0, em);
        }
        if (em->motion.field_0xcc & 1) {
            SndCall(6, 0xE, &parts->world, 0, 0, em);
        }
        if (MotionMove(em, NULL)) {
            em->clearStatus(EM_STATUS_5);
            em->setStatus(EM_STATUS_8);
            em->r_no[0] = 1;
            em->r_no[1] = 0x16;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

INCLUDE_ASM(Em2bRouteCk__FP5cEm2b);

void Em2bNeckMove(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* target;
    cParts* parts;
    Vec pos;
    float ang;

    if ((wk->flag & 0x80) && wk->dog) {
        target = wk->dog->getPartsPtr(0);
    } else if ((wk->flag & 4) && pSUB) {
        target = pSUB->getPartsPtr(4);
    } else {
        target = pPL->getPartsPtr(4);
    }
    parts = em->getPartsPtr(4);
    pos.x = 0.0f;
    pos.y = 250.0f;
    pos.z = 0.0f;
    PSMTXMultVec(target->field_0x10, &pos, &pos);
    if (wk->flag & 0x10) {
        ang = Muku(&em->pos, &target->world, em->ang.y, RAD(60.0f));
        wk->neck_ang = wk->neck_ang * 0.9f + ang * 0.1f;
    } else {
        wk->neck_ang *= 0.9f;
    }
    parts = em->getPartsPtr(3);
    parts->field_0x114 |= 0x40000000;
    parts->field_0x1b0.x = 0.0f;
    parts->field_0x1b0.y = wk->neck_ang;
    parts->field_0x1b0.z = 0.0f;
}

INCLUDE_ASM(Em2bWalkMotionSet__FP5cEm2bPvN51Ui);

INCLUDE_ASM(Em2bClothSet__FP5cEm2b);

void Em2bClothMove(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;

    if (em->field_0x11d == 1) {
        PenClothMove3(em, &wk->cloth, false);
    }
}

INCLUDE_ASM(Em2bAtkHitCk__FP5cEm2bP6tagVecT1Ui);

void Em2bPlDamage_00(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 184), NULL, 3, 1, 0);
        pl->atari_info.flag &= ~0x200;
        PlSetDamageSe(0);
        pl->r_no[2]++;
    case 1:
        Em2bPlDamageCamera((cEm2b*)pl->field_0x490);
        if (MotionMove(pl, NULL) || (pl->motion.field_0xd4 > 49.7f && pl->motion.field_0xd4 < 50.3f)) {
            if (pG->pl_life > 0) {
                pl->atari_info.on();
                pPL->setRno(1, 0, 10, 0);
            }
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

void Em2bSubDamage()
{
    cPlayer* sub = pSUB;

    sub->field_0x480 = sub->field_0x490->field_0x480;
    STA_ON(STATUS_FLAG_42);
    switch (sub->r_no[2]) {
    case 0:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 213), NULL, 0, 1, 0);
        sub->r_no[2]++;
    case 1:
        MotionMove(sub, NULL);
        break;
    }
    sub->field_0x480 = sub->field_0x484;
}

void Em2bPlDamage_01(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 192), NULL, 3, 1, 0);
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

void Em2bPlDamage_02(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, (void*)PlData(81), NULL, 3, 1, 0);
        PlSetDamageSe(0);
        pl->dmg_info.time = 10;
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, ChkWaterEffectEnable(pl->pos) ? 6 : 5, 0, 0, pl, NULL);
        pl->r_no[2]++;
    case 1:
        if (pl->motion.field_0xd4 > 16.7f && pl->motion.field_0xd4 < 17.3f) {
            SndCall(5, 5, &pPL->pos, pPL->id, 0, pPL);
        }
        if (MotionMove(pl, NULL)) {
            if (pG->pl_life > 0) {
                pl->atari_info.on();
                pPL->setRno(1, 0, 10, 0);
            }
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

void Em2bActEscape(cEm* em)
{
    SetPlDamage(em, Em2bPlEscape);
    GameAddPoint(LVADD_9);
}

INCLUDE_ASM(Em2bPlEscape__FP7cPlayer);

INCLUDE_ASM(func_0000C638);

void Em2bFootSe(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts = NULL;
    Vec* pos;
    u32 no;

    if (em->motion.se_no == 0) {
        return;
    }
    no = em->motion.se_no - 1;
    if (no >= 2) {
        return;
    }
    em->motion.se_no = 0;
    if (em->motion.flag & 0x40) {
        switch (no) {
        case 0:
            no = 1;
            break;
        case 1:
            no = 0;
            break;
        }
    }
    switch (no) {
    case 0:
        parts = em->getPartsPtr(0x15);
        break;
    case 1:
        parts = em->getPartsPtr(0x19);
        break;
    }
    pos = &parts->world;
    Em2bQuake(pos);
    SndCall(8, no, pos, em->id, 0, em);
    EstSet(NULL, 0xFFFFFFFF, pos, NULL, wk->eff_no, 4, 0, 0, NULL, NULL);
    if (wk->flag & 0x100) {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0xF, 0, 0, em, NULL);
    }
    if (em->field_0x11d == 3 && wk->chain) {
        SndCall(6, 0x11, &em->getPartsPtr(0)->world, em->id, 0, em);
    }
}

void Em2bFootCk(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;

    if (em->motion.field_0xcc & 0x80) {
        switch (wk->foot) {
        case 0:
            wk->foot = 1;
            break;
        case 1:
            wk->foot = 0;
            break;
        }
    }
}

void Em2bQuake(Vec* pos)
{
    CAMERA* cam = &pG->camera;
    float dist = SQ_DIST(pos, &cam->pos);
    float power;

    if (dist < 20000.0f * 20000.0f) {
        power = 10.0f;
        if (dist > 5000.0f * 5000.0f) {
            power = 8.0f;
        }
        if (dist > 10000.0f * 10000.0f) {
            power = 6.0f;
        }
        if (dist > 15000.0f * 15000.0f) {
            power = 4.0f;
        }
        QuakeExec(0, 0, 5, power, 2);
    }
}

INCLUDE_ASM(Em2bRopeSet__FP5cEm2b);

INCLUDE_ASM(Em2bChainSet__FP5cEm2b);

INCLUDE_ASM(Em2bHouseCk__FP5cEm2b);

INCLUDE_ASM(Em2bTreeCk__FP5cEm2b);

INCLUDE_ASM(Em2bTreeGetCk__FP5cEm2b);

INCLUDE_ASM(Em2bRockCk__FP5cEm2b);

INCLUDE_ASM(Em2bRockGetCk__FP5cEm2b);

INCLUDE_ASM(func_0000D878);

INCLUDE_ASM(func_0000DB88);

INCLUDE_ASM(Em2bBreakCk__FP5cEm2bP6tagVecf);

INCLUDE_ASM(func_0000E2B0);

INCLUDE_ASM(Em2bHouseBreak__FP5cEm2bP6tagVecf);

INCLUDE_ASM(func_0000E658);

void Em2bActEscape2(cEm* em)
{
    SetPlDamage(em, Em2bPlEscape2);
    GameAddPoint(LVADD_9);
}

void Em2bPlEscape2(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.set(0, 30);
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, (void*)pl->field_0x528[0], (void*)pl->field_0x528[1], 5, 5, 0);
        pl->field_0x4d0 = 15;
        pl->r_no[2]++;
        break;
    case 1:
        if (MotionMove(pl, NULL)) {
            pl->r_no[2]++;
            break;
        }
        if (pl->field_0x490->field_0x4ac & 4) {
            pl->r_no[2]++;
            break;
        }
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
            break;
        }
        pl->r_no[2]++;
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 191), NULL, 3, 1, 0);
        SndCall(1, 0x48, &pl->pos, 0, 0, pl);
        GameAddPoint(LVADD_11);
        pl->r_no[2]++;
    case 3:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

INCLUDE_ASM(func_0000EA88);

INCLUDE_ASM(Em2bCameraInit__FP5cEm2bf);

INCLUDE_ASM(Em2bPlDamageCamera__FP5cEm2b);

INCLUDE_ASM(setPos__5cEm2bP6tagVecf);

INCLUDE_ASM(Em2bPlMotionSet__FP7cPlayerPvT1T1T1);

INCLUDE_ASM(setEventDie__5cEm2b);

INCLUDE_ASM(Em2bDummyCk__FP5cEm2bP6tagVec);

INCLUDE_ASM(Em2bDogCk__FP5cEm2b);

INCLUDE_ASM(Em2bAttackCk__FP5cEm2b);

INCLUDE_ASM(Em2bNextAct__FP5cEm2b);

INCLUDE_ASM(Em2bScreenCk__FP5cEm2b);

INCLUDE_ASM(Em2bFootHitCk__FP5cEm2b);

INCLUDE_ASM(Em2bBehindCk__FP5cEm2b);

INCLUDE_ASM(Em2bDownHitCk__FP5cEm2b);

INCLUDE_ASM(Em2bDownHitCkSub__FP5cEm2b);

INCLUDE_ASM(func_00010468);

INCLUDE_ASM(Em2bBloodSet__FP5cEm2bUi);

INCLUDE_ASM(Em2bGetDamage__FP5cEm2b);

INCLUDE_ASM(Em2bNearCk__FP5cEm2b);

INCLUDE_ASM(Em2bPushOther__FP5cEm2b);

INCLUDE_ASM(ckParasite__5cEm2b);

INCLUDE_ASM(Em2bScaleMove__FP5cEm2b);

INCLUDE_ASM(Em2bOtherCk__FP5cEm2b);

INCLUDE_ASM(ckR224Drop__5cEm2b);

INCLUDE_ASM(Em2bYaguraCk__FP5cEm2b);

INCLUDE_ASM(Em2bTexRenderSet__FP5cEm2b);

INCLUDE_ASM(ckSit__5cEm2b);

/* inline functions */
INCLUDE_ASM(create__t8cManager1Z6cLightUi);

INCLUDE_ASM(create__t8cManager1Z6cLight);

INCLUDE_ASM(create__t8cManager1Z6cLightUiUi);

INCLUDE_ASM(create__t8cManager1Z4cObjUi);

INCLUDE_ASM(__tf5cUnit);

INCLUDE_ASM(_$_5cUnit);

INCLUDE_ASM(beginEvent__5cUnitUi);

INCLUDE_ASM(endEvent__5cUnitUi);

INCLUDE_ASM(__tf5cEm2b);

INCLUDE_ASM(__dl__5cUnitPvUi);
