#include "include_asm.h"
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em31.h"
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
#include "obj_pillar.h"
#include "pen_cloth.h"
#include "em_cloth.h"
#include "obj00.h"
#include "obj01.h"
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

/* The functions of this file in their order; Em31_R1_1B = the state r_no[1] 0x1B. */
void Em31Init(cEm* em);
void Em31DamageCk(cEm31* em);
void Em31DamageCk2(cEm31* em);
void Em31_R0_Init(cEm31* em);
void Em31_R0_Move(cEm31* em);
void Em31_R1_ck_none(cEm31* em);
void Em31_R1_00(cEm31* em);
void Em31_R1_01(cEm31* em);
void Em31_R1_02(cEm31* em);
void Em31_R1_03(cEm31* em);
void Em31_R1_04(cEm31* em);
void Em31_R1_07(cEm31* em);
void Em31_R1_08(cEm31* em);
void Em31_R1_05(cEm31* em);
void Em31_R1_06(cEm31* em);
void Em31_R1_09(cEm31* em);
void Em31ActAvoid(cEm* e);
void Em31PlAvoid(cPlayer* pl);
void Em31PlAvoidCamera(cEm31* em);
void Em31_R1_0A(cEm31* em);
void Em31_R1_ck_0B(cEm31* em);
void Em31_R1_0B(cEm31* em);
void Em31_R1_0C(cEm31* em);
void Em31PlCatch_00(cPlayer* pl);
void Em31_R1_ck_0D(cEm31* em);
void Em31_R1_0D(cEm31* em);
void Em31_R1_0E(cEm31* em);
void Em31PlCatch_01(cPlayer* pl);
void Em31_R1_0F(cEm31* em);
void Em31_R1_10(cEm31* em);
void Em31_R1_11(cEm31* em);
void Em31_R1_12(cEm31* em);
void Em31_R1_16(cEm31* em);
void Em31_R1_17(cEm31* em);
void Em31_R1_18(cEm31* em);
void Em31_R1_13(cEm31* em);
void Em31_R1_14(cEm31* em);
void Em31_R1_15(cEm31* em);
void Em31_R1_19(cEm31* em);
void Em31_R1_1A(cEm31* em);
void Em31_R1_1B(cEm31* em);
void Em31_R1_1C(cEm31* em);
void Em31_R1_1D(cEm31* em);
void Em31_R1_1E(cEm31* em);
void Em31_R1_1F(cEm31* em);
void Em31_R1_20(cEm31* em);
void Em31_R1_21(cEm31* em);
void Em31_R1_22(cEm31* em);
void Em31_R0_Damage(cEm31* em);
void Em31_R1_Dm_00(cEm31* em);
void Em31_R1_Dm_01(cEm31* em);
void Em31_R1_Dm_02(cEm31* em);
void Em31_R1_Dm_03(cEm31* em);
void Em31PlClimb(cPlayer* pl);
void Em31ActClimb(cEm* e);
void Em31_R0_Die(cEm31* em);
void Em31_R1_Die_00(cEm31* em);
void Em31RouteCk(cEm31* em);
bool Em31AtkHitCk(cEm31* em, Vec* pos, Vec* old, u32 no);
void Em31PlDamage(cPlayer* pl);
void Em31PlDamageCamera(cEm31* em);
void Em31BodyCk(cEm31* em);
void Em31BodyMatSet(cEm31* em);
void Em31TentacleMove(cEm31* em);
void Em31EyeInit(cEm31* em);
void Em31EyeMove(cEm31* em);
bool Em31EyeCk(cEm31* em, u8 damage);
void Em31BodyMatCopy(cEm31* em);
void Em31TentacleMotSet(cEm31* em);
int Em31GetDamage(cEm31* em);
void Em31YarareSet(cEm31* em, int no);
int Em31PillarCk(cEm31* em);
int Em31PillarCk2(cEm31* em);
void Em31PillarBreak(cEm31* em, Vec* pos);
int Em31PillarCk3(cEm31* em);
void Em31DamageEff(cEm31* em);
void Em31DamageEff2(cEm31* em);
void Em31TentacleSet(cEm31* em);
void Em31FootSe(cEm31* em);
bool Em31DashCk(cEm31* em);
bool Em31CatchCk(cEm31* em, u32 flag);
bool Em31AtkCk(cEm31* em);
void Em31PosMove(cEm31* em, u32 no);
bool Em31PlAreaCk(cEm31* em);
void Em31PlDie();
void Em31ObjSet(cEm31* em);
void Em31ObjDispCk(cEm31* em);
void Em31BreathSe(cEm31* em);
void Em31VoiceStop(cEm31* em);

typedef void (*Em31Func)(cEm31* em);

/* By r_no[0]. */
static Em31Func Em31_R0_tbl[] = {
    Em31_R0_Init, Em31_R0_Move, Em31_R0_Damage, Em31_R0_Die,
};

/* By r_no[1], two for each state: the first looks whether another state begins. */
static Em31Func Em31_R1_tbl[] = {
    Em31_R1_ck_none, Em31_R1_00,
    Em31_R1_ck_none, Em31_R1_01,
    Em31_R1_ck_none, Em31_R1_02,
    Em31_R1_ck_none, Em31_R1_03,
    Em31_R1_ck_none, Em31_R1_04,
    Em31_R1_ck_none, Em31_R1_05,
    Em31_R1_ck_none, Em31_R1_06,
    Em31_R1_ck_none, Em31_R1_07,
    Em31_R1_ck_none, Em31_R1_08,
    Em31_R1_ck_none, Em31_R1_09,
    Em31_R1_ck_none, Em31_R1_0A,
    Em31_R1_ck_0B, Em31_R1_0B,
    Em31_R1_ck_none, Em31_R1_0C,
    Em31_R1_ck_0D, Em31_R1_0D,
    Em31_R1_ck_none, Em31_R1_0E,
    Em31_R1_ck_none, Em31_R1_0F,
    Em31_R1_ck_none, Em31_R1_10,
    Em31_R1_ck_none, Em31_R1_11,
    Em31_R1_ck_none, Em31_R1_12,
    Em31_R1_ck_none, Em31_R1_13,
    Em31_R1_ck_none, Em31_R1_14,
    Em31_R1_ck_none, Em31_R1_15,
    Em31_R1_ck_none, Em31_R1_16,
    Em31_R1_ck_none, Em31_R1_17,
    Em31_R1_ck_none, Em31_R1_18,
    Em31_R1_ck_none, Em31_R1_19,
    Em31_R1_ck_none, Em31_R1_1A,
    Em31_R1_ck_none, Em31_R1_1B,
    Em31_R1_ck_none, Em31_R1_1C,
    Em31_R1_ck_none, Em31_R1_1D,
    Em31_R1_ck_none, Em31_R1_1E,
    Em31_R1_ck_none, Em31_R1_1F,
    Em31_R1_ck_none, Em31_R1_20,
    Em31_R1_ck_none, Em31_R1_21,
    Em31_R1_ck_none, Em31_R1_22,
};

static Em31Func Em31_Dm_tbl[] = {
    Em31_R1_Dm_00, Em31_R1_Dm_01, Em31_R1_Dm_02, Em31_R1_Dm_03,
};

static Em31Func Em31_Die_tbl[] = {
    Em31_R1_Die_00,
};

/* How hard its legs and claws hit. */
static ATK_INFO Em31_atk[] = {
    { 1200.0f, 8, 1100, 0, 10 },
    { 1200.0f, 8, 1100, 0, 10 },
    { 1500.0f, 8, 2000, 0, 10 },
    { 1500.0f, 8, 800, 0, 10 },
    { 1000.0f, 8, 1100, 0, 10 },
    { 1000.0f, 8, 800, 0, 10 },
    { 1000.0f, 8, 800, 0, 10 },
    { 500.0f, 8, 400, 0, 10 },
};

/* Which part takes whose place when a motion is mirrored. */
static s16 Em31_parts_tbl[] = {
      0,   1,   8,   9,  10,  11,  12,  13,   2,   3,   4,   5,   6,   7,  20,  21,
     22,  23,  24,  25,  14,  15,  16,  17,  18,  19,  26,  27,  28,  29,  30,  31,
     32,  33,  34,  46,  47,  48,  38,  39,  40,  41,  42,  43,  44,  45,  35,  36,
     37,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,  63,
     64,  65,  66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,
     80,  81,  82,  83,  84,  85,  86,  87,  88,  89,  90,  91,  92,  93,  94,  95,
     96,  97,  98,  99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111,
    112, 113, 114, 115, 116, 117, 118, 119,
};
static s16 Em31_parts_tbl2[] = {
      0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  29,  30,
     31,  32,  33,  34,  35,  36,  37,  38,  39,  40,  41,  42,  43,  14,  15,  16,
     17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28,  44,  45,  46,  47,
     48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,  63,
     64,  65,  66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,
     80,  81,  82,  83,  84,  85,  86,  87,  88,  89,  90,  91,  92,  93,  94,  95,
     96,  97,  98,  99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111,
    112, 113, 114, 115, 116, 117, 118, 119,
};

/* What the player holds while he climbs up. */
static cObj* Em31_pl_obj = NULL;

extern "C" void _prolog()
{
    EmInitFunc = Em31Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em31Init(cEm* em)
{
    new (em) cEm31;
}

INCLUDE_ASM(Em31DamageCk__FP5cEm31);

INCLUDE_ASM(Em31DamageCk2__FP5cEm31);

INCLUDE_ASM(move__5cEm31);

INCLUDE_ASM(Em31_R0_Init__FP5cEm31);

void Em31_R0_Move(cEm31* em)
{
    Em31_R1_tbl[em->r_no[1] * 2](em);
    Em31_R1_tbl[em->r_no[1] * 2 + 1](em);
}

void Em31_R1_ck_none(cEm31* em)
{
}

void Em31_R1_00(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    wk->flag |= 0x200;
    switch (em->r_no[2]) {
    case 0:
        em->r_no[2]++;
    case 1:
        MotionSetCore(em, &em->motion, EmMotion(em, 64), NULL, 0, 1, 0);
        MotionMove(em, NULL);
        if (!(em->field_0x4ac & 1)) {
            break;
        }
        em->r_no[2]++;
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 64), NULL, 0, 1, 0);
        em->setStatus(EM_STATUS_5);
        EstSet(em, -1, NULL, NULL, 0x29, 0x26, 1, wk->core_kind, em, NULL);
        em->r_no[2]++;
    case 3:
        if (em->motion.field_0xd4 > 400.0f - 0.3f && em->motion.field_0xd4 < 400.0f + 0.3f) {
            Em31TentacleSet(em);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em31_R1_01(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (wk->flag & 0x40) {
            MotionSetCore(em, &em->motion, EmMotion(em, 55), NULL, 30, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 30, 5, 0);
        }
        em->atari_info.on();
        wk->timer = (u8)(Rnd() % 60) + 90;
        if (pG->rank < 4) {
            wk->timer = (u8)(Rnd() % 60) + 120;
        }
        if (pG->rank < 2) {
            wk->timer = (u8)(Rnd() % 60) + 150;
        }
        if (pG->rank >= 7) {
            wk->timer = (u8)(Rnd() % 60) + 45;
        }
        if (pG->rank == 10) {
            wk->timer = 0;
        }
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (Em31AtkCk(em)) {
            break;
        }
        if (wk->body && wk->body->ckAtkHit()) {
            wk->atk_wait = 60;
            if (pG->rank < 4) {
                wk->atk_wait = 90;
            }
            if (pG->rank < 2) {
                wk->atk_wait = 120;
            }
            wk->timer = (u8)(Rnd() % 60) + 90;
        }
        if (wk->timer) {
            wk->timer--;
            break;
        }
        if (em->pl_dist > 8000.0f * 8000.0f) {
            float height = ABSF(em->pos.y - pPL->pos.y);
            if (wk->dash_wait == 0 && wk->target_ang_abs < RAD(30.0f) && height < 100.0f && !(wk->flag & 0x40) && pG->rank >= 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 5;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (wk->route_ang_abs > RAD(45.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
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
    if (Em31PillarCk3(em)) {
        return;
    }
    if (Em31DashCk(em)) {
        return;
    }
    if (Em31CatchCk(em, 0)) {
        wk->throw_count = 0;
        em->r_no[0] = 1;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

void Em31_R1_02(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;
    Vec old;
    cParts* parts;

    switch (em->r_no[2]) {
    case 0:
        if (wk->flag & 0x40) {
            MotionSetCore(em, &em->motion, EmMotion(em, 56), EmMotion(em, 57), 10, 5, 3);
            wk->timer = 5;
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 11), EmMotion(em, 12), 10, 5, 3);
            wk->timer = 2;
        }
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target_pos, em->ang.y, PI / 64.0f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            if (wk->timer) {
                wk->timer--;
                if (em->pl_dist > 8000.0f * 8000.0f) {
                    float height = ABSF(em->pos.y - pPL->pos.y);
                    if (wk->dash_wait == 0 && wk->target_ang_abs < RAD(30.0f) && height < 100.0f && !(wk->flag & 0x40) && pG->rank >= 2) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 5;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    }
                }
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (Em31AtkCk(em)) {
            break;
        }
        if (em->motion.field_0xcc & 1) {
            parts = em->getPartsPtr(7);
            old = em->pos;
            pos = parts->world;
            pos.y += 500.0f;
            Em31AtkHitCk(em, &pos, &old, 0);
            EstSet(NULL, -1, &parts->world, NULL, 0x29, 0x11, 0, 0, NULL, NULL);
        }
        if (em->motion.field_0xcc & 2) {
            parts = em->getPartsPtr(13);
            old = em->pos;
            pos = parts->world;
            pos.y += 500.0f;
            Em31AtkHitCk(em, &pos, &old, 0);
            EstSet(NULL, -1, &parts->world, NULL, 0x29, 0x11, 0, 0, NULL, NULL);
        }
        if (wk->target_ang_abs > RAD(45.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->pl_dist < 3500.0f * 3500.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->body && wk->body->ckAtkHit()) {
            wk->atk_wait = 60;
            if (pG->rank < 4) {
                wk->atk_wait = 90;
            }
            if (pG->rank < 2) {
                wk->atk_wait = 120;
            }
            if (pG->rank >= 7) {
                wk->atk_wait = 30;
            }
            if (pG->rank >= 10) {
                wk->atk_wait = 0;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (Em31PillarCk3(em)) {
        return;
    }
    if (Em31DashCk(em)) {
        return;
    }
    if (Em31CatchCk(em, 0)) {
        wk->throw_count = 0;
        em->r_no[0] = 1;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

void Em31_R1_03(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;
    Vec old;
    cParts* parts;

    wk->flag |= 0x8000;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 60), EmMotion(em, 61), 10, 5, 3);
        if (wk->body) {
            wk->body->setDashAtk();
        }
        wk->timer = 5;
        if (pG->rank < 4) {
            wk->timer = 3;
        }
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target_pos, em->ang.y, PI / 64.0f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            if (wk->timer == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            wk->timer--;
            if (wk->target_ang_abs > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (wk->target_ang_abs > RAD(135.0f)) {
            if (Rnd() % 10 >= 5) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                if (wk->body) {
                    wk->body->setWait();
                }
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (wk->body && wk->body->ckAtkHit() && wk->timer > 0) {
            wk->timer = 1;
        }
        if (em->motion.field_0xcc & 1) {
            parts = em->getPartsPtr(7);
            old = em->pos;
            pos = parts->world;
            pos.y += 500.0f;
            Em31AtkHitCk(em, &pos, &old, 0);
            EstSet(NULL, -1, &parts->world, NULL, 0x29, 0x11, 0, 0, NULL, NULL);
        }
        if (em->motion.field_0xcc & 2) {
            parts = em->getPartsPtr(13);
            old = em->pos;
            pos = parts->world;
            pos.y += 500.0f;
            Em31AtkHitCk(em, &pos, &old, 0);
            EstSet(NULL, -1, &parts->world, NULL, 0x29, 0x11, 0, 0, NULL, NULL);
        }
        break;
    }
    if (Em31CatchCk(em, 0)) {
        wk->throw_count = 0;
        em->r_no[0] = 1;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

void Em31_R1_04(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (wk->target_ang_abs > RAD(135.0f) || em->r_no[3]) {
            if (wk->target_ang < 0.0f) {
                MotionSetCore(em, &em->motion, EmMotion(em, 19), EmMotion(em, 20), 10, 1, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 19), EmMotion(em, 20), 10, 0x41, 0);
            }
        } else if (wk->target_ang_abs > RAD(60.0f)) {
            if (wk->target_ang < 0.0f) {
                MotionSetCore(em, &em->motion, EmMotion(em, 17), EmMotion(em, 18), 10, 1, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 17), EmMotion(em, 18), 10, 0x41, 0);
            }
        } else {
            if (wk->target_ang < 0.0f) {
                MotionSetCore(em, &em->motion, EmMotion(em, 21), EmMotion(em, 22), 10, 1, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 21), EmMotion(em, 22), 10, 0x41, 0);
            }
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (Em31CatchCk(em, 0)) {
                wk->throw_count = 0;
                em->r_no[0] = 1;
                em->r_no[1] = 7;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->target_ang_abs > RAD(45.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->flag & 0x40) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (em->pl_dist > 8000.0f * 8000.0f) {
                float height = ABSF(em->pos.y - pPL->pos.y);
                if (wk->dash_wait == 0 && wk->target_ang_abs < RAD(30.0f) && height < 100.0f && !(wk->flag & 0x40) && pG->rank >= 2) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 5;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

INCLUDE_ASM(Em31_R1_07__FP5cEm31);

void Em31_R1_08(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    cParts* parts;

    wk->flag |= 0x80;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 23), EmMotion(em, 24), 10, 0, 0);
        if (wk->body) {
            wk->body->setJump();
        }
        PSVECSubtract(&wk->jump_pos, &em->pos, &wk->jump_move);
        EstSet(em, -1, NULL, NULL, 0x29, 0x18, 0, 0, em, NULL);
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 2) {
            Vec move;
            PSVECScale(&wk->jump_move, &move, 0.1f);
            PSVECAdd(&em->pos, &move, &em->pos);
            PSVECSubtract(&wk->jump_move, &move, &wk->jump_move);
            em->atari_info.off();
        } else {
            em->atari_info.on();
        }
        if (em->motion.field_0xcc & 1) {
            Vec pos;
            Vec old;
            pos = em->pos;
            old = em->pos;
            pos.y += 250.0f;
            Em31AtkHitCk(em, &pos, &old, 4);
            parts = em->getPartsPtr(6);
            pos.x = -3000.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            PSMTXMultVec(parts->field_0x10, &pos, &pos);
            pos.y += 250.0f;
            Em31AtkHitCk(em, &pos, &old, 0);
            parts = em->getPartsPtr(12);
            pos.x = -3000.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            PSMTXMultVec(parts->field_0x10, &pos, &pos);
            pos.y += 250.0f;
            Em31AtkHitCk(em, &pos, &old, 0);
            parts = em->getPartsPtr(18);
            pos.x = -3000.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            PSMTXMultVec(parts->field_0x10, &pos, &pos);
            pos.y += 250.0f;
            Em31AtkHitCk(em, &pos, &old, 0);
            parts = em->getPartsPtr(24);
            pos.x = -3000.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            PSMTXMultVec(parts->field_0x10, &pos, &pos);
            pos.y += 250.0f;
            Em31AtkHitCk(em, &pos, &old, 0);
        }
        if (MotionMove(em, NULL)) {
            if (wk->target_ang_abs > RAD(45.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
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

void Em31_R1_05(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    wk->flag |= 0x8000;
    wk->berserk_time = 300;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 51), EmMotion(em, 52), 30, 1, 0);
        if (wk->body) {
            wk->body->setBerserkStart();
        }
        wk->flag |= 0x40;
        wk->dash_wait = 450;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->route_ang_abs > RAD(45.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

void Em31_R1_06(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    wk->dash_wait = 450;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 53), NULL, 30, 1, 0);
        wk->flag &= ~0x40;
        if (wk->body) {
            wk->body->setBerserkEnd();
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->route_ang_abs > RAD(45.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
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

void Em31_R1_09(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;
    Vec old;
    Vec pl_pos;
    Mtx mat;
    void* mot;
    void* mot2;
    u32 flag;
    cParts* parts;

    PSMTXInverse(em->field_0x10, mat);
    PSMTXMultVec(mat, &pPL->pos, &pl_pos);
    switch (em->r_no[2]) {
    case 0:
        if (pl_pos.x > -300.0f && pl_pos.x < 300.0f) {
            em->r_no[3] = Rnd() % 3;
        } else {
            em->r_no[3] = 2;
        }
        switch (em->r_no[3]) {
        case 0:
        default:
            mot = EmMotion(em, 37);
            mot2 = EmMotion(em, 38);
            flag = 1;
            break;
        case 1:
            mot = EmMotion(em, 37);
            mot2 = EmMotion(em, 38);
            flag = 0x41;
            break;
        case 2:
            mot = EmMotion(em, 39);
            mot2 = EmMotion(em, 40);
            flag = 1;
            break;
        }
        if (wk->body) {
            wk->body->setStamp(em->r_no[3]);
        }
        MotionSetCore(em, &em->motion, mot, mot2, 10, flag, 0);
        wk->hit = 0;
        wk->avoid = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->hit == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->hit && wk->flag & 0x40) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->hit) {
                wk->atk_wait = 60;
                if (pG->rank < 4) {
                    wk->atk_wait = 90;
                }
                if (pG->rank < 2) {
                    wk->atk_wait = 120;
                }
                if (pG->rank >= 7) {
                    wk->atk_wait = 30;
                }
                if (pG->rank >= 10) {
                    wk->atk_wait = 0;
                }
                em->r_no[0] = 1;
                em->r_no[1] = 1;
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
        u32 no = 1;
        if (em->r_no[3] == 2) {
            no = 2;
        }
        if (em->motion.field_0xcc & 1) {
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(12);
                pos.x = 3000.0f;
            } else {
                parts = em->getPartsPtr(6);
                pos.x = -3000.0f;
            }
            pos.y = 0.0f;
            pos.z = 0.0f;
            old = em->pos;
            PSMTXMultVec(parts->field_0x10, &pos, &pos);
            EstSet(NULL, -1, &pos, NULL, 0x29, 0x10, 0, 0, NULL, NULL);
            pos.y += 250.0f;
            Em31AtkHitCk(em, &pos, &old, no);
        }
        if (em->motion.field_0xcc & 2) {
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(6);
                pos.x = -3000.0f;
            } else {
                parts = em->getPartsPtr(12);
                pos.x = 3000.0f;
            }
            pos.y = 0.0f;
            pos.z = 0.0f;
            old = em->pos;
            PSMTXMultVec(parts->field_0x10, &pos, &pos);
            EstSet(NULL, -1, &pos, NULL, 0x29, 0x10, 0, 0, NULL, NULL);
            pos.y += 250.0f;
            Em31AtkHitCk(em, &pos, &old, no);
        }
        if (em->motion.field_0xcc & 4 && wk->hit == 0 && wk->avoid == 0 && pl_pos.x > -2500.0f && pl_pos.x < 2500.0f && pl_pos.y > -500.0f &&
            pl_pos.y < 500.0f && pl_pos.z > 0.0f && pl_pos.z < 5000.0f) {
            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em31ActAvoid, em, 1, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
        }
        break;
    }
}

INCLUDE_ASM(Em31ActAvoid__FP3cEm);

INCLUDE_ASM(Em31PlAvoid__FP7cPlayer);

INCLUDE_ASM(Em31PlAvoidCamera__FP5cEm31);

void Em31_R1_0A(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;
    Vec old;
    void* mot;
    void* mot2;
    u32 flag;
    cParts* parts;

    switch (em->r_no[2]) {
    case 0:
        em->r_no[3] = Rnd() & 1;
        switch (em->r_no[3]) {
        case 0:
        default:
            mot = EmMotion(em, 35);
            mot2 = EmMotion(em, 36);
            flag = 1;
            break;
        case 1:
            mot = EmMotion(em, 35);
            mot2 = EmMotion(em, 36);
            flag = 0x41;
            break;
        }
        if (wk->body) {
            wk->body->setWait();
        }
        MotionSetCore(em, &em->motion, mot, mot2, 10, flag, 0);
        if (wk->body) {
            wk->body->setVoice(0x19, 90);
        }
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->hit == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->hit && wk->flag & 0x40) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->hit) {
                wk->atk_wait = 60;
                if (pG->rank < 4) {
                    wk->atk_wait = 90;
                }
                if (pG->rank < 2) {
                    wk->atk_wait = 120;
                }
                if (pG->rank >= 7) {
                    wk->atk_wait = 30;
                }
                if (pG->rank >= 10) {
                    wk->atk_wait = 0;
                }
                em->r_no[0] = 1;
                em->r_no[1] = 1;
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
        if (em->motion.field_0xcc & 2) {
            old = em->pos;
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(6);
                pos.x = -3000.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos, &pos);
                pos.y += 250.0f;
                Em31AtkHitCk(em, &pos, &old, 3);
                pos.x = -2500.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos, &pos);
                pos.y += 250.0f;
                Em31AtkHitCk(em, &pos, &old, 3);
                pos.x = -2000.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos, &pos);
                pos.y += 250.0f;
                Em31AtkHitCk(em, &pos, &old, 3);
            } else {
                parts = em->getPartsPtr(12);
                pos.x = 3000.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos, &pos);
                pos.y += 250.0f;
                Em31AtkHitCk(em, &pos, &old, 3);
                pos.x = 2500.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos, &pos);
                pos.y += 250.0f;
                Em31AtkHitCk(em, &pos, &old, 3);
                pos.x = 2000.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                PSMTXMultVec(parts->field_0x10, &pos, &pos);
                pos.y += 250.0f;
                Em31AtkHitCk(em, &pos, &old, 3);
            }
        }
        break;
    }
}

void Em31_R1_ck_0B(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    if (wk->body && wk->body->motion.field_0xcc & 2 && !pPL->dmg_info.isDamage() && pG->pl_life > 0 && !(wk->flag & 0x4000) && wk->body->hp > 0 && em->hp > 0) {
        cParts* parts = wk->body->getPartsPtr(13);
        if (SQ_DIST_XZ(&pPL->pos, &parts->world) > 1500.0f * 1500.0f) {
            return;
        }
        pPL->dmg_info.time = 2;
        em->dmg_info.time = 2;
        wk->body->dmg_info.time = 2;
        em->r_no[0] = 1;
        em->r_no[1] = 0xC;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        wk->body->dmg_info.flag = 0;
        VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
    }
}

void Em31_R1_0B(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 25), NULL, 10, 1, 0);
        EstSet(em, -1, NULL, NULL, 0x29, 0x20, 0, 0, em, NULL);
        if (wk->body) {
            wk->body->setCatch();
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em31_R1_0C(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    wk->flag |= 0x80;
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        Em31PosMove(em, 0);
        MotionSetCore(em, &em->motion, EmMotion(em, 26), EmMotion(em, 27), 0, 1, 0);
        SetPlDamage(em, Em31PlCatch_00);
        if (wk->body) {
            wk->body->setCatchHit();
        }
        wk->timer = 30;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            em->atari_info.on();
        }
        if (MotionMove(em, NULL)) {
            em->atari_info.on();
            wk->flag &= ~0x40;
            wk->berserk_time = 0;
            wk->dash_wait = 450;
            wk->atk_wait = 60;
            if (pG->rank < 4) {
                wk->atk_wait = 90;
            }
            if (pG->rank < 2) {
                wk->atk_wait = 120;
            }
            if (pG->rank >= 7) {
                wk->atk_wait = 30;
            }
            if (pG->rank >= 10) {
                wk->atk_wait = 0;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

INCLUDE_ASM(Em31PlCatch_00__FP7cPlayer);

void Em31_R1_ck_0D(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    if (wk->body && wk->body->motion.field_0xcc & 2 && !pPL->dmg_info.isDamage() && pG->pl_life > 0 && !(wk->flag & 0x4000) && wk->body->hp > 0 && em->hp > 0) {
        cParts* parts = wk->body->getPartsPtr(11);
        if (SQ_DIST_XZ(&pPL->pos, &parts->world) > 2000.0f * 2000.0f) {
            return;
        }
        pPL->dmg_info.time = 2;
        em->dmg_info.time = 2;
        wk->body->dmg_info.time = 2;
        em->r_no[0] = 1;
        em->r_no[1] = 0xE;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        wk->body->dmg_info.flag = 0;
        VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
    }
}

void Em31_R1_0D(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 25), NULL, 10, 1, 0);
        EstSet(em, -1, NULL, NULL, 0x29, 0x20, 0, 0, em, NULL);
        if (wk->body) {
            wk->body->setStepCatch();
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            wk->flag &= ~0x40;
            wk->berserk_time = 0;
            wk->dash_wait = 450;
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em31_R1_0E(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    wk->flag |= 0x80;
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        Em31PosMove(em, 0);
        MotionSetCore(em, &em->motion, EmMotion(em, 26), EmMotion(em, 27), 0, 1, 0);
        SetPlDamage(em, Em31PlCatch_01);
        if (wk->body) {
            wk->body->setStepCatchHit();
        }
        wk->timer = 30;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            em->atari_info.on();
        }
        if (MotionMove(em, NULL)) {
            em->atari_info.on();
            wk->flag &= ~0x40;
            wk->berserk_time = 0;
            wk->dash_wait = 450;
            wk->atk_wait = 60;
            if (pG->rank < 4) {
                wk->atk_wait = 90;
            }
            if (pG->rank < 2) {
                wk->atk_wait = 120;
            }
            if (pG->rank >= 7) {
                wk->atk_wait = 30;
            }
            if (pG->rank >= 10) {
                wk->atk_wait = 0;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

INCLUDE_ASM(Em31PlCatch_01__FP7cPlayer);

void Em31_R1_0F(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;
    float ang;
    float ang_abs;
    u32 no;

    GetPlPos(&pos, 18.0f, NULL);
    switch (em->r_no[2]) {
    case 0:
        ang = Muku(&em->pos, &pos, em->ang.y, PI);
        ang_abs = fabsf(ang);
        no = 0;
        if (ang_abs > RAD(20.0f)) {
            no = 1;
        }
        if (ang_abs > RAD(90.0f)) {
            no = 3;
            if (ang < 0.0f) {
                no = 2;
            }
        }
        if (em->r_no[3]) {
            no = em->r_no[3];
        }
        switch (no) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 31), EmMotion(em, 32), 30, 1, 0);
            if (wk->body) {
                wk->body->setAtk(0);
            }
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 29), EmMotion(em, 30), 30, 1, 0);
            if (wk->body) {
                wk->body->setAtk(1);
            }
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 33), EmMotion(em, 34), 30, 1, 0);
            if (wk->body) {
                wk->body->setAtk(2);
            }
            break;
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 33), EmMotion(em, 34), 30, 0x41, 0);
            if (wk->body) {
                wk->body->setAtk(3);
            }
            break;
        case 4:
            MotionSetCore(em, &em->motion, EmMotion(em, 29), EmMotion(em, 30), 30, 0x41, 0);
            if (wk->body) {
                wk->body->setAtk(4);
            }
            break;
        }
        em->r_no[2]++;
    case 1:
        if (wk->body->ckAtkHit()) {
            wk->atk_wait = 60;
            if (pG->rank < 4) {
                wk->atk_wait = 90;
            }
            if (pG->rank < 2) {
                wk->atk_wait = 120;
            }
            if (pG->rank >= 7) {
                wk->atk_wait = 30;
            }
            if (pG->rank >= 10) {
                wk->atk_wait = 0;
            }
        }
        if (MotionMove(em, NULL)) {
            if (wk->target_ang_abs > RAD(45.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->atk_wait) {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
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

void Em31_R1_10(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;

    GetPlPos(&pos, 18.0f, NULL);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 14), 30, 1, 0);
        if (wk->body) {
            wk->body->setAtk(0);
        }
        em->r_no[2]++;
    case 1:
        if (wk->body->ckAtkHit()) {
            wk->atk_wait = 60;
            if (pG->rank < 4) {
                wk->atk_wait = 90;
            }
            if (pG->rank < 2) {
                wk->atk_wait = 120;
            }
            if (pG->rank >= 7) {
                wk->atk_wait = 30;
            }
            if (pG->rank >= 10) {
                wk->atk_wait = 0;
            }
        }
        if (MotionMove(em, NULL)) {
            if (wk->target_ang_abs > RAD(45.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->atk_wait) {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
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

void Em31_R1_11(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        em->r_no[2]++;
    case 1:
        MotionSetCore(em, &em->motion, EmMotion(em, 92), NULL, 0, 1, 0);
        MotionMove(em, NULL);
        if (!(em->field_0x4ac & 1)) {
            break;
        }
        em->r_no[2]++;
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 92), NULL, 0, 1, 0);
        EstSet(em, -1, NULL, NULL, 0x29, 0x24, 1, wk->core_kind, em, NULL);
        EstSet(NULL, -1, NULL, NULL, 0x29, 0x25, 1, wk->core_kind, em, NULL);
        em->setStatus(EM_STATUS_5);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em31YarareSet(em, 0);
}

void Em31_R1_12(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    void* mot;
    u32 rate;
    int berserk;

    Em31BodyCk(em);
    wk->atk_enable = 1;
    switch (em->r_no[2]) {
    case 0:
        mot = EmMotion(em, 68);
        wk->dir = 0;
        if (wk->parent) {
            if (wk->parent->ckBerserk()) {
                mot = EmMotion(em, 69);
                wk->dir = 1;
            }
            if (wk->parent->ckEyeBreak()) {
                mot = EmMotion(em, 106);
                wk->dir = 0;
            }
        }
        rate = 10;
        if (em->r_no[3]) {
            rate = 0;
        }
        MotionSetCore(em, &em->motion, mot, NULL, rate, 5, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        berserk = 0;
        if (wk->parent && (wk->parent->ckBerserk() || wk->parent->ckEyeBreak())) {
            berserk = 1;
        }
        if (wk->dir != berserk) {
            em->r_no[2] = 0;
        }
        break;
    }
    Em31YarareSet(em, 0);
    if (wk->parent && (wk->parent->ckBerserk() || wk->parent->ckEyeBreak())) {
        Em31YarareSet(em, 1);
    }
    Em31BreathSe(em);
}

void Em31_R1_16(cEm31* em)
{
    void* mot;
    void* mot2;
    u32 flag;
    u32 rate;

    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        switch (em->r_no[3]) {
        case 0:
        default:
            mot = EmMotion(em, 103);
            mot2 = NULL;
            flag = 1;
            rate = 10;
            break;
        case 1:
            mot = EmMotion(em, 103);
            mot2 = NULL;
            flag = 0x41;
            rate = 10;
            break;
        case 2:
            mot = EmMotion(em, 102);
            mot2 = NULL;
            flag = 1;
            rate = 0;
            break;
        }
        em->setVoice(0x19, 2);
        MotionSetCore(em, &em->motion, mot, mot2, rate, flag, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (em->r_no[3] == 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x12;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x12;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    Em31YarareSet(em, 0);
    Em31BreathSe(em);
}

void Em31_R1_17(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    void* mot;
    void* mot2;
    u32 flag;

    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        switch (em->r_no[3]) {
        case 0:
        default:
            mot = EmMotion(em, 71);
            mot2 = EmMotion(em, 72);
            flag = 1;
            break;
        case 1:
            mot = EmMotion(em, 73);
            mot2 = EmMotion(em, 74);
            flag = 1;
            break;
        case 2:
            mot = EmMotion(em, 75);
            mot2 = EmMotion(em, 76);
            flag = 1;
            break;
        case 3:
            mot = EmMotion(em, 75);
            mot2 = EmMotion(em, 76);
            flag = 0x41;
            break;
        case 4:
            mot = EmMotion(em, 73);
            mot2 = EmMotion(em, 74);
            flag = 0x41;
            break;
        }
        MotionSetCore(em, &em->motion, mot, mot2, 3, flag, 0);
        EstSet(em, -1, NULL, NULL, 0x29, 0x1A, 0, 0, em, NULL);
        em->setVoice(0x19, 2);
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->hit == 0) {
                GameAddPoint(LVADD_11);
            }
            if (em->r_no[3]) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x12;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x12;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
            }
            break;
        }
        if (em->motion.field_0xcc & 1) {
            cParts* parts;
            u32 no = 5;
            if (em->r_no[3]) {
                no = 6;
            }
            Em31BodyMatSet(em);
            parts = em->getPartsPtr(0);
            Em31AtkHitCk(em, &em->getPartsPtr(2)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(3)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(4)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(5)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(6)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(7)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(8)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(9)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(10)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(11)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(17)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(32)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(52)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(28)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(43)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(58)->world, &parts->world, no);
        }
        break;
    }
    Em31YarareSet(em, 0);
}

void Em31_R1_18(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    Em31BodyCk(em);
    wk->atk_enable = 1;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 100), EmMotion(em, 101), 3, 5, 0);
        EstSet(em, -1, NULL, NULL, 0x29, 0x1A, 0, 0, em, NULL);
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->hit == 0) {
                GameAddPoint(LVADD_11);
            }
            EstSet(em, -1, NULL, NULL, 0x29, 0x1A, 0, 0, em, NULL);
        }
        if (em->motion.field_0xcc & 1) {
            cParts* parts;
            Em31BodyMatSet(em);
            parts = em->getPartsPtr(0);
            Em31AtkHitCk(em, &em->getPartsPtr(2)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(3)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(4)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(5)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(6)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(7)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(8)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(9)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(10)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(11)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(17)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(32)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(52)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(28)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(43)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(58)->world, &parts->world, 5);
        }
        if (em->motion.field_0xd4 > 22.0f - 0.3f && em->motion.field_0xd4 < 22.0f + 0.3f) {
            em->setVoice(0x19, 2);
        }
        break;
    }
    Em31YarareSet(em, 1);
}

void Em31_R1_13(cEm31* em)
{
    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 98), NULL, 3, 1, 0);
        em->setVoice(0x19, 2);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em31YarareSet(em, 1);
}

void Em31_R1_14(cEm31* em)
{
    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 99), NULL, 3, 1, 0);
        em->setVoice(0x37, 2);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em31YarareSet(em, 0);
}

void Em31_R1_15(cEm31* em)
{
    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 77), NULL, 3, 1, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (em->motion.field_0xd4 > 19.0f - 0.3f && em->motion.field_0xd4 < 19.0f + 0.3f) {
            em->setVoice(0x19, 2);
        }
        break;
    }
    Em31YarareSet(em, 0);
}

void Em31_R1_19(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Mtx mat;
    Vec pos;
    int near;

    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        near = 0;
        if (wk->parent) {
            PSMTXInverse(em->field_0x10, mat);
            PSMTXMultVec(mat, &pPL->pos, &pos);
            if (pos.z < 3000.0f) {
                near = 1;
            }
        }
        if (near) {
            MotionSetCore(em, &em->motion, EmMotion(em, 104), EmMotion(em, 105), 0, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 88), EmMotion(em, 89), 0, 1, 0);
        }
        em->setVoice(0x19, 2);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em31YarareSet(em, 0);
}

void Em31_R1_1A(cEm31* em)
{
    Em31BodyCk(em);
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 90), EmMotion(em, 91), 0, 1, 0);
        EstSet(NULL, -1, NULL, NULL, 0x29, 0x21, 0, 0, NULL, NULL);
        SndCall(8, 0x28, &em->getPartsPtr(0)->world, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
        }
        break;
    }
    Em31YarareSet(em, 0);
}

void Em31_R1_1B(cEm31* em)
{
    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 78), EmMotion(em, 79), 0, 1, 0);
        em->setVoice(0x19, 2);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em31YarareSet(em, 0);
}

void Em31_R1_1C(cEm31* em)
{
    Em31BodyCk(em);
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 80), EmMotion(em, 81), 0, 1, 0);
        EstSet(NULL, -1, NULL, NULL, 0x29, 0x21, 0, 0, NULL, NULL);
        SndCall(8, 0x28, &em->getPartsPtr(0)->world, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
        }
        break;
    }
    Em31YarareSet(em, 0);
}

void Em31_R1_1D(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;

    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 96), EmMotion(em, 97), 3, 1, 0);
        em->setVoice(0x19, 2);
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.field_0xcc & 2 && wk->parent) {
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 2500.0f;
            PSMTXMultVec(wk->parent->field_0x10, &pos, &pos);
            wk->pillar = SetPillar(DataAdr(em->field_0x480, 122), DataAdr(em->field_0x480, 123), &pos, &wk->parent->ang);
            if (wk->pillar) {
                wk->pillar->setThrow(DataAdr(em->field_0x480, 124), DataAdr(em->field_0x480, 125), DataAdr(em->field_0x480, 126), DataAdr(em->field_0x480, 117), 0);
            }
        }
        if (em->motion.field_0xcc & 1 && wk->pillar) {
            wk->pillar = NULL;
        }
        if (em->motion.field_0xcc & 4) {
            em->setVoice(0x19, 2);
        }
        break;
    }
    Em31YarareSet(em, 0);
}

void Em31_R1_1E(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 70), NULL, 3, 1, 0);
        if (wk->pillar) {
            wk->pillar->setFall(DataAdr(em->field_0x480, 125), DataAdr(em->field_0x480, 127));
            wk->pillar = NULL;
        }
        wk->total_damage = 0;
        em->setVoice(0x1C, 2);
        Em31YarareSet(em, 0);
        em->field_0x4ac &= ~1;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

INCLUDE_ASM(Em31_R1_1F__FP5cEm31);

INCLUDE_ASM(Em31_R1_20__FP5cEm31);

INCLUDE_ASM(Em31_R1_21__FP5cEm31);

INCLUDE_ASM(Em31_R1_22__FP5cEm31);

void Em31_R0_Damage(cEm31* em)
{
    em->wk.flag |= 8;
    Em31_Dm_tbl[em->r_no[1]](em);
}

INCLUDE_ASM(Em31_R1_Dm_00__FP5cEm31);

INCLUDE_ASM(Em31_R1_Dm_01__FP5cEm31);

INCLUDE_ASM(Em31_R1_Dm_02__FP5cEm31);

INCLUDE_ASM(Em31_R1_Dm_03__FP5cEm31);

INCLUDE_ASM(Em31PlClimb__FP7cPlayer);

INCLUDE_ASM(Em31ActClimb__FP3cEm);

void Em31_R0_Die(cEm31* em)
{
    em->wk.flag |= 8;
    Em31_Die_tbl[em->r_no[1]](em);
}

INCLUDE_ASM(Em31_R1_Die_00__FP5cEm31);

void Em31RouteCk(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;

    if (em->hp <= 0) {
        return;
    }
    pos.x = 0.0f;
    pos.y = 250.0f;
    pos.z = -500.0f;
    PSMTXMultVec(em->field_0x10, &pos, &pos);
    if (RouteCkPosToPos(&pos, &pPL->pos, &wk->route_pos)) {
        wk->flag |= 1;
    }
    wk->route_ang = Muku(&em->pos, &wk->route_pos, em->ang.y, PI);
    wk->route_ang_abs = ABSF(wk->route_ang);
    wk->target_pos = wk->route_pos;
    wk->target_ang = wk->route_ang;
    wk->target_ang_abs = wk->route_ang_abs;
    if (em->r_no[0] == 0) {
        wk->route_ang = 0.0f;
        wk->route_ang_abs = 0.0f;
        em->pl_dist = 100000000.0f;
    }
}

static u8 Em31_cloth1_parts[] = {
    34,
};

static u8 Em31_cloth1_parent[] = {
    0xFF,
};

static u8 Em31_cloth1_child[] = {
    0xFF,
};

static float Em31_cloth1_limit[] = {
    0.3f,
};

void Em31ClothSet(cEm* em, CLOTH_INFO* info)
{
    info->num = 1;
    info->parts_no = Em31_cloth1_parts;
    info->left = NULL;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = Em31_cloth1_parent;
    info->child_no = Em31_cloth1_child;
    info->limit_ang = Em31_cloth1_limit;
    info->wind_phase = NULL;
    info->wind_rate = NULL;
    info->at = NULL;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at_num = 0;
    info->at_em = em;
    info->gravity = 30.0f;
    info->resist = 0.5f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 1.0f;
    info->move_rate = 0.0f;
    info->flag = 0x40;
    info->parts = NULL;
    PenClothSet(em, info, 1000.0f);
}

void Em31ClothMove(cEm* e, CLOTH_INFO* info)
{
    cEm31* em = (cEm31*)e;
    cParts* parts;

    if (!(em->wk.flag & 0x200)) {
        PenClothMove3(em, info, false);
        for (u32 i = 35; i < 74; i++) {
            parts = em->getPartsPtr(i);
            PSMTXConcat(parts->parent->field_0x10, parts->field_0x50, parts->field_0x10);
            parts->world.x = parts->field_0x10[3][0];
            parts->world.y = parts->field_0x10[3][1];
            parts->world.z = parts->field_0x10[3][2];
        }
    }
}

static u8 Em31_cloth2_parts[] = {
    38, 39, 40, 41, 42, 43, 44, 45, 49, 50, 51, 52, 53, 54, 55,
};

static u8 Em31_cloth2_parent[] = {
    0xFF, 38, 39, 40, 41, 42, 43, 44, 0xFF, 49, 0xFF, 51, 52, 53, 54,
};

static u8 Em31_cloth2_child[] = {
    39, 40, 41, 42, 43, 44, 45, 0xFF, 50, 0xFF, 52, 53, 54, 55, 0xFF,
};

static float Em31_cloth2_limit[] = {
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
};

void Em31ClothSet2(cEm* em, CLOTH_INFO* info)
{
    info->num = 15;
    info->parts_no = Em31_cloth2_parts;
    info->left = NULL;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = Em31_cloth2_parent;
    info->child_no = Em31_cloth2_child;
    info->limit_ang = Em31_cloth2_limit;
    info->wind_phase = NULL;
    info->wind_rate = NULL;
    info->at = NULL;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at_num = 0;
    info->at_em = em;
    info->gravity = 30.0f;
    info->resist = 0.5f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 1.0f;
    info->move_rate = 0.0f;
    info->flag = 0x40;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

void Em31ClothMove2(cEm* e, CLOTH_INFO* info)
{
    cEm31* em = (cEm31*)e;
    cParts* parts;

    if (!(em->wk.flag & 0x200)) {
        PenClothMove3(em, info, false);
        for (u32 i = 56; i < 74; i++) {
            parts = em->getPartsPtr(i);
            PSMTXConcat(parts->parent->field_0x10, parts->field_0x50, parts->field_0x10);
            parts->world.x = parts->field_0x10[3][0];
            parts->world.y = parts->field_0x10[3][1];
            parts->world.z = parts->field_0x10[3][2];
        }
    }
}

static u8 Em31_cloth3_parts[] = {
    56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71,
    72, 73,
};

static u8 Em31_cloth3_parent[] = {
    0xFF, 56, 57, 58, 0xFF, 60, 61, 62, 63, 64, 65, 0xFF, 67, 0xFF, 69, 70,
    71, 72,
};

static u8 Em31_cloth3_child[] = {
    57, 58, 59, 0xFF, 61, 62, 63, 64, 65, 66, 0xFF, 68, 0xFF, 70, 71, 72,
    73, 0xFF,
};

static float Em31_cloth3_limit[] = {
    0.3f, 0.6f, 0.9f, 1.0f, 0.3f, 0.6f, 0.9f, 1.0f, 1.0f, 1.0f,
    1.0f, 0.5f, 1.0f, 0.3f, 0.6f, 0.9f, 1.0f, 1.0f,
};

void Em31ClothSet3(cEm* em, CLOTH_INFO* info)
{
    info->num = 18;
    info->parts_no = Em31_cloth3_parts;
    info->left = NULL;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = Em31_cloth3_parent;
    info->child_no = Em31_cloth3_child;
    info->limit_ang = Em31_cloth3_limit;
    info->wind_phase = NULL;
    info->wind_rate = NULL;
    info->at = NULL;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at_num = 0;
    info->at_em = em;
    info->gravity = 30.0f;
    info->resist = 0.5f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 1.0f;
    info->move_rate = 0.0f;
    info->flag = 0x40;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

void Em31ClothMove3(cEm* e, CLOTH_INFO* info)
{
    cEm31* em = (cEm31*)e;

    if (!(em->wk.flag & 0x200)) {
        PenClothMove3(em, info, false);
    }
}

INCLUDE_ASM(Em31AtkHitCk__FP5cEm31P6tagVecT1Ui);

INCLUDE_ASM(Em31PlDamage__FP7cPlayer);

INCLUDE_ASM(Em31PlDamageCamera__FP5cEm31);

/* Looks for the other half and tells it who its body is. */
void Em31BodyCk(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    if (wk->parent) {
        return;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm31* e = (cEm31*)EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (e->id == 0x31 && e != em && e->field_0x11d == 0) {
            wk->parent = e;
            e->wk.body = em;
            return;
        }
    }
}

void Em31BodyMatSet(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    cParts* parts;

    if (em->field_0x11d == 1) {
        if (wk->parent == NULL) {
            em->partsWorldCalc();
        } else {
            parts = wk->parent->getPartsPtr(1);
            em->pos.x = 0.0f;
            em->pos.y = 0.0f;
            em->pos.z = 0.0f;
            em->ang.x = 0.0f;
            em->ang.y = 0.0f;
            em->ang.z = 0.0f;
            RotMatrix(em->field_0x10, em->ang);
            TransMatrix(em->field_0x10, em->pos);
            ScaleMatrix(em->field_0x10, em->sca);
            PSMTXConcat(parts->field_0x10, em->field_0x10, em->field_0x10);
            em->partsWorldCalc();
            Em31BodyMatCopy(em);
        }
    }
}

void cEm31::setDamage()
{
    if (field_0x11d == 1) {
        r_no[0] = 1;
        r_no[1] = 0x12;
        r_no[2] = 0;
        r_no[3] = (r_no[3] + 1) & 1;
    }
}

void cEm31::setDamageCrane(u8 no)
{
    if (field_0x11d == 1) {
        r_no[0] = 1;
        r_no[1] = 0x20;
        r_no[2] = 0;
        r_no[3] = no;
    }
}

void cEm31::setCranePos(u8 no)
{
    EM31_WORK* w = &wk;
    Vec p;
    float y;

    if (field_0x11d == 0) {
        switch (no) {
        case 0:
        default:
            p.x = -52979.0f;
            p.y = 17361.0f;
            p.z = 59571.0f;
            y = PI;
            break;
        case 1:
            p.x = -35250.0f;
            p.y = 15811.0f;
            p.z = 81442.0f;
            y = 0.0f;
            break;
        }
        ang.y = y;
        setPos(p);
        old_pos = p;
        w->atk_wait = 60;
        if (pG->rank < 4) {
            w->atk_wait = 90;
        }
        if (pG->rank < 2) {
            w->atk_wait = 120;
        }
        r_no[0] = 1;
        r_no[1] = 1;
        r_no[2] = 0;
        r_no[3] = 0;
        if (w->body) {
            w->body->setWait();
        }
    }
}

bool cEm31::ckAtkEnable()
{
    EM31_WORK* w = &wk;

    if (field_0x11d != 1) {
        return false;
    }
    if (w->atk_enable) {
        return true;
    }
    return false;
}

void cEm31::setAtk(u8 no)
{
    if (field_0x11d == 1) {
        r_no[0] = 1;
        r_no[1] = 0x17;
        r_no[2] = 0;
        r_no[3] = no;
    }
}

void cEm31::setDashAtk()
{
    if (field_0x11d == 1) {
        r_no[0] = 1;
        r_no[1] = 0x18;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setWait()
{
    if (field_0x11d == 1) {
        r_no[0] = 1;
        r_no[1] = 0x12;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setClimb()
{
    if (field_0x11d == 1) {
        r_no[0] = 1;
        r_no[1] = 0x21;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setPillarThrow()
{
    if (field_0x11d == 1) {
        r_no[0] = 1;
        r_no[1] = 0x1D;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setBerserkStart()
{
    if (field_0x11d == 1) {
        r_no[0] = 1;
        r_no[1] = 0x13;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setBerserkEnd()
{
    if (field_0x11d == 1) {
        r_no[0] = 1;
        r_no[1] = 0x14;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setJump()
{
    if (field_0x11d == 1) {
        r_no[0] = 1;
        r_no[1] = 0x15;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setStamp(u8 no)
{
    if (field_0x11d == 1) {
        r_no[0] = 1;
        r_no[1] = 0x16;
        r_no[2] = 0;
        r_no[3] = no;
    }
}

void cEm31::setCatch()
{
    if (field_0x11d == 1) {
        r_no[0] = 1;
        r_no[1] = 0x19;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setCatchHit()
{
    if (field_0x11d == 1) {
        r_no[0] = 1;
        r_no[1] = 0x1A;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setStepCatch()
{
    if (field_0x11d == 1) {
        r_no[0] = 1;
        r_no[1] = 0x1B;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setStepCatchHit()
{
    if (field_0x11d == 1) {
        r_no[0] = 1;
        r_no[1] = 0x1C;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setDmNormal()
{
    if (field_0x11d == 1) {
        r_no[0] = 1;
        r_no[1] = 0x1E;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setDown(u8 no)
{
    if (field_0x11d == 1) {
        r_no[0] = 1;
        r_no[1] = 0x1F;
        r_no[2] = 0;
        r_no[3] = no;
    }
}

void cEm31::setDownDamage()
{
    if (field_0x11d == 1) {
        r_no[0] = 1;
        r_no[1] = 0x1F;
        r_no[2] = 6;
    }
}

bool cEm31::ckWeakDamage()
{
    if (field_0x11d != 1) {
        return false;
    }
    if (wk.flag & 0x100) {
        return true;
    }
    return false;
}

bool cEm31::ckDownEnable()
{
    if (field_0x11d != 0) {
        return false;
    }
    if (wk.flag & 0x4000) {
        return true;
    }
    return false;
}

void cEm31::setDownBody()
{
    if (field_0x11d == 0) {
        r_no[0] = 2;
        r_no[1] = 1;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setDownCancel()
{
    EM31_WORK* w = &wk;

    if (field_0x11d == 0) {
        r_no[0] = 2;
        r_no[1] = 1;
        r_no[2] = 2;
        if (w->body) {
            w->body->setDown(r_no[3]);
            w->body->r_no[2] = 2;
        }
    }
}

int cEm31::getTotalDamage()
{
    return wk.total_damage;
}

void Em31TentacleMove(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    u32 i;
    u8 hit;

    if (em->field_0x11d) {
        return;
    }
    if (em->hp <= 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        if (wk->tentacle[i]) {
            if (wk->tentacle_se_wait) {
                wk->tentacle_se_wait--;
            } else {
                wk->tentacle_se_wait = 29;
                SndCall(8, 9, &em->getPartsPtr(0)->world, em->id, 0, em);
            }
            break;
        }
    }
    Em31TentacleMotSet(em);
    hit = wk->hit;
    wk->hit = 0;
    for (i = 0; i < 4; i++) {
        if (wk->tentacle[i]) {
            Em31AtkHitCk(em, &wk->tentacle[i]->getPartsPtr(7)->world, &em->pos, 7);
        }
    }
    wk->hit = hit;
}

void Em31EyeInit(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    cParts* parts;

    if (em->field_0x11d) {
        return;
    }
    wk->eye[0].state = 1;
    wk->eye[0].shut = 0;
    wk->eye[0].lid_no = 0x1B;
    wk->eye[0].lid_ang = RAD(179.0f);
    wk->eye[0].timer = (u8)(Rnd() % 90) + 90;
    parts = em->getPartsPtr(0x1B);
    wk->eye[0].parts_no = 0x1A;
    wk->eye[0].open_y = parts->pos.y;
    wk->eye[0].shut_y = parts->pos.y - 50.0f;
    wk->eye[0].hp = 2;
    wk->eye[1].state = 1;
    wk->eye[1].shut = 0;
    wk->eye[1].lid_no = 0x1D;
    wk->eye[1].lid_ang = RAD(-179.0f);
    wk->eye[1].timer = (u8)(Rnd() % 90) + 90;
    parts = em->getPartsPtr(0x1C);
    wk->eye[1].parts_no = 0x1C;
    wk->eye[1].open_y = parts->pos.y;
    wk->eye[1].shut_y = parts->pos.y - 50.0f;
    wk->eye[1].hp = 2;
    wk->eye[2].state = 1;
    wk->eye[2].shut = 0;
    wk->eye[2].lid_no = 0x1F;
    wk->eye[2].lid_ang = RAD(179.0f);
    wk->eye[2].timer = (u8)(Rnd() % 90) + 90;
    parts = em->getPartsPtr(0x1E);
    wk->eye[2].parts_no = 0x1E;
    wk->eye[2].open_y = parts->pos.y;
    wk->eye[2].shut_y = parts->pos.y - 50.0f;
    wk->eye[2].hp = 1;
    wk->eye[3].state = 1;
    wk->eye[3].shut = 0;
    wk->eye[3].lid_no = 0x21;
    wk->eye[3].lid_ang = RAD(-179.0f);
    wk->eye[3].timer = (u8)(Rnd() % 90) + 90;
    parts = em->getPartsPtr(0x20);
    wk->eye[3].parts_no = 0x20;
    wk->eye[3].open_y = parts->pos.y;
    wk->eye[3].shut_y = parts->pos.y - 50.0f;
    wk->eye[3].hp = 1;
}

INCLUDE_ASM(Em31EyeMove__FP5cEm31);

/* Was one of the open eyes hit? It loses one of its few points when damage is set. */
bool Em31EyeCk(cEm31* em, u8 damage)
{
    EM31_WORK* wk = &em->wk;
    YARARE_INFO* yarare;

    if (em->field_0x11d) {
        return false;
    }
    yarare = em->dmg_info.yarare;
    for (u32 i = 0; i < 4; i++) {
        EM31_EYE* eye = &wk->eye[i];
        if (eye->parts_no == yarare->field_0x2e - 1) {
            if (eye->shut) {
                return false;
            }
            if (eye->hp <= 0) {
                return false;
            }
            if (damage) {
                eye->hp--;
                if (eye->hp <= 0) {
                    eye->hp = 0;
                    yarare->field_0x2c &= ~1;
                    eye->state = 4;
                } else {
                    eye->state = 2;
                    eye->timer = 900;
                }
            }
            return true;
        }
    }
    return false;
}

void Em31BodyMatCopy(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    cParts* parts;
    cParts* parts2;

    if (em->field_0x11d == 1 && wk->parent) {
        parts = em->getPartsPtr(1);
        parts2 = wk->parent->getPartsPtr(0x52);
        PSMTXCopy(parts->field_0x10, parts2->field_0x10);
        parts2->world = parts->world;
    }
}

void cEm31::setHitCrane(tagVec* p)
{
    int back;

    if (field_0x11d == 0) {
        back = 0;
        if (p && Muku(&pos, p, ang.y, PI) < 0.0f) {
            back = 1;
        }
        r_no[0] = 2;
        r_no[1] = 2;
        r_no[2] = 0;
        r_no[3] = back;
    }
}

/* They reach out when the player is near. */
void Em31TentacleMotSet(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    u32 num;

    if (wk->flag & 0x20) {
        if (em->pl_dist < 7000.0f * 7000.0f) {
            return;
        }
        wk->flag &= ~0x20;
        num = (*(u16*)EmMotion(em, 120) & 0x3FFF) / 4;
        for (u32 i = 0; i < 4; i++) {
            if (wk->tentacle[i]) {
                MotSetObj16(wk->tentacle[i], DataAdr(em->field_0x480, 120), 4, i * num);
            }
        }
    } else {
        if (em->pl_dist > 5000.0f * 5000.0f) {
            return;
        }
        wk->flag |= 0x20;
        num = (*(u16*)EmMotion(em, 121) & 0x3FFF) / 4;
        for (u32 i = 0; i < 4; i++) {
            if (wk->tentacle[i]) {
                MotSetObj16(wk->tentacle[i], DataAdr(em->field_0x480, 121), 4, i * num);
            }
        }
    }
}

bool cEm31::ckBerserk()
{
    if (field_0x11d != 0) {
        return false;
    }
    if (wk.flag & 0x40) {
        return true;
    }
    return false;
}

int Em31GetDamage(cEm31* em)
{
    YARARE_INFO* yarare = em->dmg_info.yarare;
    u32 near;
    int damage;

    near = 0;
    if (yarare->field_0x30 < 6000.0f * 6000.0f) {
        near = 1;
    }
    damage = 100;
    if (em->dmg_info.kind < 0x31) {
        damage = GetWepDmVal(em, em->dmg_info.kind, near);
    }
    switch (em->field_0x11d) {
    case 0:
    default:
        damage /= 5;
        break;
    case 1:
        if (yarare->field_0x2e != 12) {
            damage /= 5;
        }
        break;
    }
    if (em->dmg_info.kind == 0x2E) {
        damage = 29999;
    }
    return damage;
}

/* Chooses which of the first two parts of its body can be hit. */
void Em31YarareSet(cEm31* em, int body)
{
    EM31_WORK* wk = &em->wk;

    if (body) {
        em->yarare.field_0x2c |= 1;
        wk->yarare0.field_0x2c &= ~1;
    } else {
        em->yarare.field_0x2c &= ~1;
        wk->yarare0.field_0x2c |= 1;
    }
}

void cEm31::setDie()
{
    if (field_0x11d == 0) {
        wk.flag |= 0x800;
        r_no[0] = 3;
        r_no[1] = 0;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setDieNormal()
{
    if (field_0x11d == 0) {
        r_no[0] = 3;
        r_no[1] = 0;
        r_no[2] = 2;
        r_no[3] = 0;
    }
}

void cEm31::setDieCancel()
{
    if (field_0x11d == 0) {
        r_no[0] = 3;
        r_no[1] = 0;
        r_no[2] = 4;
        r_no[3] = 0;
    }
}

INCLUDE_ASM(Em31PillarCk__FP5cEm31);

INCLUDE_ASM(Em31PillarCk2__FP5cEm31);

INCLUDE_ASM(Em31PillarBreak__FP5cEm31P6tagVec);

INCLUDE_ASM(Em31PillarCk3__FP5cEm31);

void Em31DamageEff(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;
    YARARE_INFO* yarare = em->dmg_info.yarare;
    int near;
    u32 kind;

    near = 0;
    if (yarare->field_0x30 < 6000.0f * 6000.0f) {
        near = 1;
    }
    kind = 0;
    if (yarare == &wk->field_0x130 || yarare == &wk->field_0x170 || yarare == &wk->field_0x1b0 || yarare == &wk->field_0x1f0 || yarare == &wk->field_0x230) {
        kind = 1;
    }
    if (Em31EyeCk(em, 0)) {
        kind = 2;
        if (yarare == &wk->yarare0) {
            EstSet(em, -1, NULL, NULL, 0x29, 0x12, 0, 0, em, NULL);
        }
        if (yarare == &wk->yarare1) {
            EstSet(em, -1, NULL, NULL, 0x29, 0x13, 0, 0, em, NULL);
        }
        if (yarare == &wk->field_0xb0) {
            EstSet(em, -1, NULL, NULL, 0x29, 0x14, 0, 0, em, NULL);
        }
        if (yarare == &wk->field_0xf0) {
            EstSet(em, -1, NULL, NULL, 0x29, 0x15, 0, 0, em, NULL);
        }
    }
    switch (kind) {
    case 0:
    default:
        SndCall(8, 3, &em->getPartsPtr(0)->world, em->id, 0, em);
        switch (em->dmg_info.kind) {
        case 0:
        default:
            EmDmBloodSet2(em, 0x29, 4, 0, 0, 0);
            break;
        case 0x0B:
        case 0x0C:
        case 0x1B:
        case 0x1D:
        case 0x27:
            EmDmBloodSet2(em, 0x29, 6, 0, 0, 0);
            break;
        case 0x07:
        case 0x08:
        case 0x21:
            if (near) {
                EmDmBloodSet2(em, 0x29, 5, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x29, 4, 0, 0, 0);
            }
            break;
        case 0x05:
        case 0x06:
        case 0x09:
        case 0x0A:
        case 0x0D:
        case 0x0F:
        case 0x12:
        case 0x13:
        case 0x15:
        case 0x18:
        case 0x1C:
        case 0x28:
        case 0x29:
        case 0x2C:
        case 0x2D:
            EmDmBloodSet2(em, 0x29, 5, 0, 0, 0);
            break;
        case 0x10:
        case 0x1A:
            EmDmBloodSet2(em, 0x29, 7, 0, 0, 0);
            break;
        case 0x14:
        case 0x16:
        case 0x17:
        case 0x19:
        case 0x1F:
        case 0x20:
        case 0x2A:
            break;
        }
        break;
    case 1:
        SndCall(8, 6, &em->getPartsPtr(0)->world, em->id, 0, em);
        switch (em->dmg_info.kind) {
        case 0:
        default:
            EmDmBloodSet2(em, 0x29, 0, 0, 0, 0);
            break;
        case 0x0B:
        case 0x0C:
        case 0x1B:
        case 0x1D:
        case 0x27:
            EmDmBloodSet2(em, 0x29, 2, 0, 0, 0);
            if (!(Rnd() & 3) && EmGetDmPos(em, &pos, &ang)) {
                EstSet(NULL, -1, &pos, NULL, 0x29, 0xD, 0, 0, NULL, NULL);
            }
            break;
        case 0x07:
        case 0x08:
        case 0x21:
            if (near) {
                EmDmBloodSet2(em, 0x29, 1, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x29, 0, 0, 0, 0);
            }
            break;
        case 0x05:
        case 0x06:
        case 0x09:
        case 0x0A:
        case 0x0D:
        case 0x0F:
        case 0x12:
        case 0x13:
        case 0x15:
        case 0x18:
        case 0x1C:
        case 0x28:
        case 0x29:
        case 0x2C:
        case 0x2D:
            EmDmBloodSet2(em, 0x29, 1, 0, 0, 0);
            break;
        case 0x10:
        case 0x1A:
            EmDmBloodSet2(em, 0x29, 3, 0, 0, 0);
            break;
        case 0x14:
        case 0x16:
        case 0x17:
        case 0x19:
        case 0x1F:
        case 0x20:
        case 0x2A:
            break;
        }
        break;
    case 2:
        SndCall(8, 6, &em->getPartsPtr(0)->world, em->id, 0, em);
        switch (em->dmg_info.kind) {
        case 0:
        default:
            EmDmBloodSet2(em, 0x29, 8, 0, 0, 0);
            break;
        case 0x0B:
        case 0x0C:
        case 0x1B:
        case 0x1D:
        case 0x27:
            EmDmBloodSet2(em, 0x29, 10, 0, 0, 0);
            if (!(Rnd() & 3) && EmGetDmPos(em, &pos, &ang)) {
                EstSet(NULL, -1, &pos, NULL, 0x29, 0xB, 0, 0, NULL, NULL);
            }
            break;
        case 0x07:
        case 0x08:
        case 0x21:
            if (near) {
                EmDmBloodSet2(em, 0x29, 9, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x29, 8, 0, 0, 0);
            }
            break;
        case 0x05:
        case 0x06:
        case 0x09:
        case 0x0A:
        case 0x0D:
        case 0x0F:
        case 0x12:
        case 0x13:
        case 0x15:
        case 0x18:
        case 0x1C:
        case 0x28:
        case 0x29:
        case 0x2C:
        case 0x2D:
            EmDmBloodSet2(em, 0x29, 9, 0, 0, 0);
            break;
        case 0x10:
        case 0x1A:
            EmDmBloodSet2(em, 0x29, 12, 0, 0, 0);
            break;
        case 0x14:
        case 0x16:
        case 0x17:
        case 0x19:
        case 0x1F:
        case 0x20:
        case 0x2A:
            break;
        }
        break;
    }
}

void Em31DamageEff2(cEm31* em)
{
    Vec pos;
    Vec ang;
    YARARE_INFO* yarare = em->dmg_info.yarare;
    int near;
    u32 kind;

    near = 0;
    if (yarare->field_0x30 < 6000.0f * 6000.0f) {
        near = 1;
    }
    kind = 0;
    if (yarare == &em->yarare) {
        kind = 1;
    }
    switch (kind) {
    case 0:
    default:
        SndCall(8, 3, &em->getPartsPtr(0)->world, em->id, 0, em);
        switch (em->dmg_info.kind) {
        case 0:
        default:
            EmDmBloodSet2(em, 0x29, 4, 0, 0, 0);
            break;
        case 0x0B:
        case 0x0C:
        case 0x1B:
        case 0x1D:
        case 0x27:
            EmDmBloodSet2(em, 0x29, 6, 0, 0, 0);
            break;
        case 0x07:
        case 0x08:
        case 0x21:
            if (near) {
                EmDmBloodSet2(em, 0x29, 5, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x29, 4, 0, 0, 0);
            }
            break;
        case 0x05:
        case 0x06:
        case 0x09:
        case 0x0A:
        case 0x0D:
        case 0x0F:
        case 0x12:
        case 0x13:
        case 0x15:
        case 0x18:
        case 0x1C:
        case 0x28:
        case 0x29:
        case 0x2C:
        case 0x2D:
            EmDmBloodSet2(em, 0x29, 5, 0, 0, 0);
            break;
        case 0x10:
        case 0x1A:
            EmDmBloodSet2(em, 0x29, 7, 0, 0, 0);
            break;
        case 0x14:
        case 0x16:
        case 0x17:
        case 0x19:
        case 0x1F:
        case 0x20:
        case 0x2A:
            break;
        }
        break;
    case 1:
        SndCall(8, 6, &em->getPartsPtr(0)->world, em->id, 0, em);
        switch (em->dmg_info.kind) {
        case 0:
        default:
            EmDmBloodSet2(em, 0x29, 8, 0, 0, 0);
            break;
        case 0x0B:
        case 0x0C:
        case 0x1B:
        case 0x1D:
        case 0x27:
            EmDmBloodSet2(em, 0x29, 10, 0, 0, 0);
            if (!(Rnd() & 3) && EmGetDmPos(em, &pos, &ang)) {
                EstSet(NULL, -1, &pos, NULL, 0x29, 0xB, 0, 0, NULL, NULL);
            }
            break;
        case 0x07:
        case 0x08:
        case 0x21:
            if (near) {
                EmDmBloodSet2(em, 0x29, 9, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x29, 8, 0, 0, 0);
            }
            break;
        case 0x05:
        case 0x06:
        case 0x09:
        case 0x0A:
        case 0x0D:
        case 0x0F:
        case 0x12:
        case 0x13:
        case 0x15:
        case 0x18:
        case 0x1C:
        case 0x28:
        case 0x29:
        case 0x2C:
        case 0x2D:
            EmDmBloodSet2(em, 0x29, 9, 0, 0, 0);
            break;
        case 0x10:
        case 0x1A:
            EmDmBloodSet2(em, 0x29, 12, 0, 0, 0);
            break;
        case 0x14:
        case 0x16:
        case 0x17:
        case 0x19:
        case 0x1F:
        case 0x20:
        case 0x2A:
            break;
        }
        break;
    }
}

void Em31TentacleSet(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    cParts* parts;
    Vec pos;
    Vec ang;
    u32 num;

    parts = em->getPartsPtr(0x4A);
    parts->ang.x = RAD(-70.0f);
    parts->ang.y = RAD(20.0f);
    parts->ang.z = 0.0f;
    parts = em->getPartsPtr(0x4B);
    parts->ang.x = RAD(-70.0f);
    parts->ang.y = RAD(-20.0f);
    parts->ang.z = 0.0f;
    parts = em->getPartsPtr(0x4C);
    parts->ang.x = RAD(-120.0f);
    parts->ang.y = RAD(-20.0f);
    parts->ang.z = 0.0f;
    parts = em->getPartsPtr(0x4D);
    parts->ang.x = RAD(-120.0f);
    parts->ang.y = RAD(20.0f);
    parts->ang.z = 0.0f;
    num = (*(u16*)EmMotion(em, 120) & 0x3FFF) / 4;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    if (wk->tentacle[0] == NULL) {
        wk->tentacle[0] = (cObj16*)SetObj16(DataAdr(em->field_0x480, 118), DataAdr(em->field_0x480, 119), em, em, 0x4A, 0x10, &pos, &ang);
        if (wk->tentacle[0]) {
            MotSetObj16(wk->tentacle[0], DataAdr(em->field_0x480, 120), 4, 0);
        }
    }
    if (wk->tentacle[1] == NULL) {
        wk->tentacle[1] = (cObj16*)SetObj16(DataAdr(em->field_0x480, 118), DataAdr(em->field_0x480, 119), em, em, 0x4B, 0x10, &pos, &ang);
        if (wk->tentacle[1]) {
            MotSetObj16(wk->tentacle[1], DataAdr(em->field_0x480, 120), 4, num);
        }
    }
    if (wk->tentacle[2] == NULL) {
        wk->tentacle[2] = (cObj16*)SetObj16(DataAdr(em->field_0x480, 118), DataAdr(em->field_0x480, 119), em, em, 0x4C, 0x10, &pos, &ang);
        if (wk->tentacle[2]) {
            MotSetObj16(wk->tentacle[2], DataAdr(em->field_0x480, 120), 4, num * 2);
        }
    }
    if (wk->tentacle[3] == NULL) {
        wk->tentacle[3] = (cObj16*)SetObj16(DataAdr(em->field_0x480, 118), DataAdr(em->field_0x480, 119), em, em, 0x4D, 0x10, &pos, &ang);
        if (wk->tentacle[3]) {
            MotSetObj16(wk->tentacle[3], DataAdr(em->field_0x480, 120), 4, num * 3);
        }
    }
}

void cEm31::setAppearCancel()
{
    EM31_WORK* w = &wk;
    cParts* p;

    switch (field_0x11d) {
    case 0:
    default:
        Em31TentacleSet(this);
        for (p = parts; p; p = p->next_parts) {
            p->sca.x = 1.0f;
            p->sca.y = 1.0f;
            p->sca.z = 1.0f;
        }
        MotionSetCore(this, &motion, EmMotion(this, 10), NULL, 0, 5, 0);
        MotionMove(this, NULL);
        setStatus(EM_STATUS_5);
        EffectEspDelete(1, w->core_kind, this, NULL);
        EffectEspgenDelete(1, w->core_kind, this);
        EffectEfmDelete(1, w->core_kind, this);
        r_no[0] = 1;
        r_no[1] = 2;
        r_no[2] = 0;
        r_no[3] = 0;
        break;
    case 1:
        for (p = parts; p; p = p->next_parts) {
            p->sca.x = 1.0f;
            p->sca.y = 1.0f;
            p->sca.z = 1.0f;
        }
        MotionSetCore(this, &motion, EmMotion(this, 68), NULL, 0, 5, 0);
        MotionMove(this, NULL);
        setStatus(EM_STATUS_5);
        EffectEspDelete(1, w->core_kind, this, NULL);
        EffectEspgenDelete(1, w->core_kind, this);
        EffectEfmDelete(1, w->core_kind, this);
        r_no[0] = 1;
        r_no[1] = 0x12;
        r_no[2] = 0;
        r_no[3] = 0;
        break;
    }
}

void Em31FootSe(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;
    cParts* parts;

    if (!(em->motion.field_0xcc & 0xF0)) {
        return;
    }
    if (em->motion.field_0xcc & 0x10) {
        if (em->motion.flag & 0x40) {
            parts = em->getPartsPtr(13);
        } else {
            parts = em->getPartsPtr(7);
        }
        EstSet(NULL, -1, &parts->world, NULL, 0x29, 0xE, 0, 0, NULL, NULL);
        pos = parts->world;
        pos.y += 500.0f;
        if (wk->flag & 0x8000) {
            SndCall(8, 0x27, &pos, em->id, 0, em);
            EstSet(NULL, -1, NULL, NULL, 0x29, 0x3C, 0, 0, NULL, NULL);
        } else {
            SndCall(8, 0, &pos, em->id, 0, em);
        }
    }
    if (em->motion.field_0xcc & 0x20) {
        if (em->motion.flag & 0x40) {
            parts = em->getPartsPtr(7);
        } else {
            parts = em->getPartsPtr(13);
        }
        EstSet(NULL, -1, &parts->world, NULL, 0x29, 0xE, 0, 0, NULL, NULL);
        pos = parts->world;
        pos.y += 500.0f;
        if (wk->flag & 0x8000) {
            SndCall(8, 0x27, &pos, em->id, 0, em);
            EstSet(NULL, -1, NULL, NULL, 0x29, 0x3C, 0, 0, NULL, NULL);
        } else {
            SndCall(8, 0, &pos, em->id, 0, em);
        }
    }
    if (em->motion.field_0xcc & 0x40) {
        if (em->motion.flag & 0x40) {
            parts = em->getPartsPtr(25);
        } else {
            parts = em->getPartsPtr(19);
        }
        EstSet(NULL, -1, &parts->world, NULL, 0x29, 0xE, 0, 0, NULL, NULL);
        pos = parts->world;
        pos.y += 500.0f;
        if (wk->flag & 0x8000) {
            SndCall(8, 0x27, &pos, em->id, 0, em);
            EstSet(NULL, -1, NULL, NULL, 0x29, 0x3C, 0, 0, NULL, NULL);
        } else {
            SndCall(8, 0, &pos, em->id, 0, em);
        }
    }
    if (em->motion.field_0xcc & 0x80) {
        if (em->motion.flag & 0x40) {
            parts = em->getPartsPtr(19);
        } else {
            parts = em->getPartsPtr(25);
        }
        EstSet(NULL, -1, &parts->world, NULL, 0x29, 0xE, 0, 0, NULL, NULL);
        pos = parts->world;
        pos.y += 500.0f;
        if (wk->flag & 0x8000) {
            SndCall(8, 0x27, &pos, em->id, 0, em);
            EstSet(NULL, -1, NULL, NULL, 0x29, 0x3C, 0, 0, NULL, NULL);
        } else {
            SndCall(8, 0, &pos, em->id, 0, em);
        }
    }
}

bool cEm31::ckAtkHit()
{
    if (field_0x11d != 1) {
        return false;
    }
    if (wk.flag & 0x400) {
        return true;
    }
    return false;
}

int cEm31::ckRocketEnable()
{
    EM31_WORK* w = &wk;

    switch (field_0x11d) {
    case 0:
        if (w->body == NULL) {
            return 0;
        }
        if (w->body->hp > w->body->max_hp / 2) {
            return 0;
        }
        return w->body->hp > 0;
    case 1:
        if (hp > max_hp / 2) {
            return 0;
        }
        return hp > 0;
    }
    return 0;
}

int cEm31::ckEyeBreak()
{
    EM31_WORK* w = &wk;

    if (field_0x11d) {
        return 0;
    }
    for (u32 i = 0; i < 4; i++) {
        EM31_EYE* eye = &w->eye[i];
        if (eye->hp > 0) {
            return 0;
        }
    }
    return 1;
}

INCLUDE_ASM(Em31DashCk__FP5cEm31);

INCLUDE_ASM(Em31CatchCk__FP5cEm31Ui);

INCLUDE_ASM(Em31AtkCk__FP5cEm31);

INCLUDE_ASM(Em31PosMove__FP5cEm31Ui);

bool Em31PlAreaCk(cEm31* em)
{
    Vec pos[2] = {
        { -51085.0f, 19361.0f, 52299.0f },
        { -37130.0f, 17861.0f, 87721.0f },
    };

    for (u32 i = 0; i < 2; i++) {
        if (SQ_DIST_XZ(&pPL->pos, &pos[i]) > 3000.0f * 3000.0f) {
            continue;
        }
        if (ABSF(pPL->pos.y - pos[i].y) > 500.0f) {
            continue;
        }
        return true;
    }
    return false;
}

INCLUDE_ASM(Em31PlDie__Fv);

/* What the infrared scope shows of the weak places. */
void Em31ObjSet(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;

    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    switch (em->field_0x11d) {
    case 0:
    default:
        for (u32 i = 0; i < 4; i++) {
            EM31_EYE* eye = &wk->eye[i];
            eye->obj = SetObj00(DataAdr(em->field_0x480, 6), DataAdr(em->field_0x480, 7), &pos, &ang);
            if (eye->obj) {
                eye->obj->sca.x = 1.1f;
                eye->obj->sca.y = 1.1f;
                eye->obj->sca.z = 1.1f;
                eye->obj->light_info.flag = 0x80;
                OyaSetObj00(eye->obj, em, eye->parts_no);
                eye->obj->atari_info.off();
            }
        }
        break;
    case 1:
        wk->obj = SetObj00(DataAdr(em->field_0x480, 6), DataAdr(em->field_0x480, 7), &pos, &ang);
        if (wk->obj) {
            wk->obj->sca.x = 1.3f;
            wk->obj->sca.y = 1.3f;
            wk->obj->sca.z = 1.3f;
            wk->obj->light_info.flag = 0x80;
            OyaSetObj00(wk->obj, em, 11);
            wk->obj->atari_info.off();
        }
        break;
    }
}

void Em31ObjDispCk(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    switch (em->field_0x11d) {
    case 0:
    default:
        for (u32 i = 0; i < 4; i++) {
            EM31_EYE* eye = &wk->eye[i];
            if (eye->obj) {
                if (STA_CK(STATUS_FLAG_25) && eye->hp > 0 && em->hp > 0 && eye->shut == 0) {
                    eye->obj->be_flag |= 2;
                    eye->obj->field_0x156 = 0;
                } else {
                    eye->obj->be_flag &= ~2;
                    eye->obj->field_0x156 = 1;
                }
            }
        }
        break;
    case 1:
        if (wk->obj) {
            if (STA_CK(STATUS_FLAG_25) && em->hp > 0 && em->yarare.field_0x2c & 1) {
                wk->obj->be_flag |= 2;
                wk->obj->field_0x156 = 0;
            } else {
                wk->obj->be_flag &= ~2;
                wk->obj->field_0x156 = 1;
            }
        }
        break;
    }
}

void cEm31::setVoice(u32 no, int wait)
{
    EM31_WORK* w = &wk;

    if (field_0x11d == 1) {
        SndStop(w->voice_id, 0);
        cParts* p = getPartsPtr(11);
        w->voice_id = SndCall(8, no, &p->world, id, 0, this);
        SndStop(w->breath_id, 0);
        w->breath_wait = wait;
    }
}

void Em31BreathSe(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    if (em->field_0x11d == 1) {
        if (wk->breath_wait) {
            wk->breath_wait--;
        } else {
            wk->breath_wait = 59;
            wk->breath_id = SndCall(8, 0x21, &em->getPartsPtr(11)->world, em->id, 0, em);
        }
    }
}

/* Some motions have a voice of their own. */
void Em31VoiceStop(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    if (em->field_0x11d != 1) {
        return;
    }
    if (em->motion.se_no == 0) {
        return;
    }
    switch (em->motion.se_no) {
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1D:
    case 0x20:
    case 0x38:
        SndStop(wk->breath_id, 0);
        wk->breath_wait = 2;
        break;
    }
}

/* inline functions */
INCLUDE_ASM(create__t8cManager1Z6cLightUi);

INCLUDE_ASM(create__t8cManager1Z6cLight);

INCLUDE_ASM(create__t8cManager1Z6cLightUiUi);

INCLUDE_ASM(create__t8cManager1Z4cObjUi);

INCLUDE_ASM(beginEvent__5cUnitUi);

INCLUDE_ASM(endEvent__5cUnitUi);

INCLUDE_ASM(_$_5cEm31);

INCLUDE_ASM(__tf5cEm31);

INCLUDE_ASM(__tf5cUnit);

INCLUDE_ASM(_$_5cUnit);

INCLUDE_ASM(__dl__5cUnitPvUi);
