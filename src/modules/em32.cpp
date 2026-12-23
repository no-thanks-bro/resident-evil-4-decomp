#include "include_asm.h"
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em32.h"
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
#include "em_cloth.h"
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
#include "ps2snd.h"
#include "ps2mtx.h"
#include "quake.h"
#include "rnd.h"
#include "roomdata.h"
#include "route.h"

/* The functions of this file in their order; Em32_R1_1B = the state r_no[1] 0x1B. */
void Em32Init(cEm* em);
void Em32DamageCk(cEm32* em);
void Em32_R0_Init(cEm32* em);
void Em32_R0_Move(cEm32* em);
void Em32_R1_ck_none(cEm32* em);
void Em32_R1_00(cEm32* em);
void Em32_R1_01(cEm32* em);
void Em32_R1_02(cEm32* em);
void Em32_R1_03(cEm32* em);
void Em32_R1_04(cEm32* em);
void Em32_R1_05(cEm32* em);
void Em32_R1_06(cEm32* em);
void Em32_R1_07(cEm32* em);
void Em32_R1_08(cEm32* em);
void Em32_R1_09(cEm32* em);
void Em32_R1_0A(cEm32* em);
void Em32_R1_0B(cEm32* em);
void Em32_R1_0C(cEm32* em);
void Em32_R1_0D(cEm32* em);
void Em32_R1_0E(cEm32* em);
void Em32_R1_0F(cEm32* em);
void Em32_R1_ck_10(cEm32* em);
void Em32_R1_10(cEm32* em);
void Em32_R1_11(cEm32* em);
void Em32PlCatch_00(cPlayer* pl);
void Em32_R1_12(cEm32* em);
void Em32ActAvoid(cEm* e);
void Em32ActAvoid2(cEm* e);
void Em32PlAvoid_00(cPlayer* pl);
void Em32ActAvoid3(cEm* e);
void Em32PlAvoid_01(cPlayer* pl);
void Em32ActAvoid4(cEm* e);
void Em32PlAvoid_02(cPlayer* pl);
void Em32AvoidCamera(cEm32* em);
void Em32_R1_13(cEm32* em);
void Em32_R1_14(cEm32* em);
void Em32_R1_15(cEm32* em);
void Em32_R1_16(cEm32* em);
void Em32_R1_17(cEm32* em);
void Em32_R1_18(cEm32* em);
void Em32_R1_19(cEm32* em);
void Em32_R1_ck_1A(cEm32* em);
void Em32_R1_1A(cEm32* em);
void Em32_R1_1B(cEm32* em);
void Em32PlCatch_01(cPlayer* pl);
void Em32_R1_1C(cEm32* em);
void Em32_R1_ck_1D(cEm32* em);
void Em32_R1_1D(cEm32* em);
void Em32_R1_1E(cEm32* em);
void Em32PlCatch_02(cPlayer* pl);
void Em32_R1_1F(cEm32* em);
void Em32_R1_20(cEm32* em);
void Em32_R0_Damage(cEm32* em);
void Em32_R1_Dm_00(cEm32* em);
void Em32_R0_Die(cEm32* em);
void Em32_R1_Die_00(cEm32* em);
void Em32RouteCk(cEm32* em);
void Em32NeckMove(cEm32* em);
void Em32ClothInit(cEm32* em);
void Em32ClothMove(cEm32* em);
void Em32TurnMotionSet(cEm32* em, void* mot0, void* mot1, void* mot2, void* mot3, void* mot4, void* mot5, u32 flag);
void Em32PartsHitCk(cEm32* em, u32 no, int parts);
bool Em32AtkHitCk(cEm32* em, u32 no, Vec* pos, Vec* old);
bool Em32WallCk(cEm32* em);
bool Em32NextAct(cEm32* em);
bool Em32JumpCk(cEm32* em);
bool Em32DivePosCk(cEm32* em);
bool Em32DiveOutCk(cEm32* em);
bool Em32PointCk_00(cEm32* em);
bool Em32PointCk_01(cEm32* em);
void Em32PointSet(cEm32* em);
bool Em32JumpPosCk(cEm32* em);
void Em32PlDamageSe();
void Em32PlShoot();
void Em32PlPosCk(cEm32* em);
void Em32HoleCk(cEm32* em);
bool Em32GetDamage(cEm32* em);
bool Em32BackCk(cEm32* em);
void Em32BloodSet(cEm32* em);
void Em32ModelSet(cEm32* em);
void Em32PlDieSet(cEm32* em);
void Em32PlDieEffSet(cEm32* em);
void Em32PlDamage_00(cPlayer* pl);
void Em32RackBreak(cEm32* em);
void Em32YarareSet(cEm32* em, u32 on);
void Em32BarredBreak(cEm32* em);
void Em32SubMotionMove(cEm32* em);
void Em32StepSe(cEm32* em);
void Em32VoiceStop(cEm32* em);
void Em32ScaleMove(cEm32* em);
void Em32PointFit(cEm32* em);
bool Em32PlHideCk(cEm32* em);

typedef void (*Em32Func)(cEm32* em);

/* By r_no[0]. */
static Em32Func Em32_R0_tbl[] = {
    Em32_R0_Init, Em32_R0_Move, Em32_R0_Damage, Em32_R0_Die,
};

/* By r_no[1], two for each state: the first looks whether another state begins. */
static Em32Func Em32_R1_tbl[] = {
    Em32_R1_ck_none, Em32_R1_00,
    Em32_R1_ck_none, Em32_R1_01,
    Em32_R1_ck_none, Em32_R1_02,
    Em32_R1_ck_none, Em32_R1_03,
    Em32_R1_ck_none, Em32_R1_04,
    Em32_R1_ck_none, Em32_R1_05,
    Em32_R1_ck_none, Em32_R1_06,
    Em32_R1_ck_none, Em32_R1_07,
    Em32_R1_ck_none, Em32_R1_08,
    Em32_R1_ck_none, Em32_R1_09,
    Em32_R1_ck_none, Em32_R1_0A,
    Em32_R1_ck_none, Em32_R1_0B,
    Em32_R1_ck_none, Em32_R1_0C,
    Em32_R1_ck_none, Em32_R1_0D,
    Em32_R1_ck_none, Em32_R1_0E,
    Em32_R1_ck_none, Em32_R1_0F,
    Em32_R1_ck_10, Em32_R1_10,
    Em32_R1_ck_none, Em32_R1_11,
    Em32_R1_ck_none, Em32_R1_12,
    Em32_R1_ck_none, Em32_R1_13,
    Em32_R1_ck_none, Em32_R1_14,
    Em32_R1_ck_none, Em32_R1_15,
    Em32_R1_ck_none, Em32_R1_16,
    Em32_R1_ck_none, Em32_R1_17,
    Em32_R1_ck_none, Em32_R1_18,
    Em32_R1_ck_none, Em32_R1_19,
    Em32_R1_ck_1A, Em32_R1_1A,
    Em32_R1_ck_none, Em32_R1_1B,
    Em32_R1_ck_none, Em32_R1_1C,
    Em32_R1_ck_1D, Em32_R1_1D,
    Em32_R1_ck_none, Em32_R1_1E,
    Em32_R1_ck_none, Em32_R1_1F,
    Em32_R1_ck_none, Em32_R1_20,
};

static Em32Func Em32_Dm_tbl[] = {
    Em32_R1_Dm_00,
};

static Em32Func Em32_Die_tbl[] = {
    Em32_R1_Die_00,
};

/* How hard its arms and tail hit. */
static ATK_INFO Em32_atk[] = {
    { 400.0f, 8, 1100, 0, 10 },
    { 400.0f, 8, 0, 4, 10 },
    { 400.0f, 8, 1100, 0, 10 },
    { 1200.0f, 8, 0, 4, 10 },
    { 600.0f, 8, 1100, 0, 10 },
    { 600.0f, 8, 1100, 0, 10 },
    { 600.0f, 8, 1100, 0, 10 },
};

/* The parts of the cloth, what each hangs on, what hangs on it, and its resistance. */
static u8 Em32_cloth_parts[] = { 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x3D, 0x3E, 0x3F, 0x40 };
static u8 Em32_cloth_parent[] = { 0xFF, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0xFF, 0x3D, 0x3E, 0x3F };
static u8 Em32_cloth_child[] = { 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0xFF, 0x3E, 0x3F, 0x40, 0xFF };
static float Em32_cloth_resist[] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

extern "C" void _prolog()
{
    EmInitFunc = Em32Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em32Init(cEm* em)
{
    em = EmMgr.cknew<cEm32>(em);
    em->motion.state |= 0x800000;
}

INCLUDE_ASM(Em32DamageCk__FP5cEm32);

INCLUDE_ASM(move__5cEm32);

INCLUDE_ASM(Em32_R0_Init__FP5cEm32);

void Em32_R0_Move(cEm32* em)
{
    Em32_R1_tbl[em->r_no[1] * 2](em);
    Em32_R1_tbl[em->r_no[1] * 2 + 1](em);
}

void Em32_R1_ck_none(cEm32* em)
{
}

void Em32_R1_00(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x4800;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 67), EmMotion(em, 68), 3, 1, 0);
        wk->yarare[25].field_0x2c |= 1;
        wk->yarare[26].field_0x2c |= 1;
        wk->yarare[27].field_0x2c |= 1;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 5, 0, wk->field_0xbab, em, NULL);
        EffectEspDelete(0, wk->field_0xbaa, em, NULL);
        EffectEspgenDelete(0, wk->field_0xbaa, em);
        EffectEfmDelete(0, wk->field_0xbaa, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 6, 0, wk->field_0xbaa, em, NULL);
        SndStop(wk->voice_id, 0);
        wk->field_0xba8 = 2;
        SndCall(8, 0x17, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->field_0xbaf = 1;
            wk->field_0xb84 = 10;
            em->r_no[0] = 1;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em32_R1_01(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 123), EmMotion(em, 124), 3, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x22, 0, 0, em, NULL);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->field_0xb94 = 450;
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0xbaf == 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 1) {
            wk->field_0xbaf = 2;
        }
        if (wk->field_0xbaf != 2) {
            wk->flag |= 0x800;
        }
        break;
    }
}

void Em32_R1_02(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x800;
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->be_flag &= ~0x2;
        EffectEspDelete(0, wk->field_0xbaa, em, NULL);
        EffectEspgenDelete(0, wk->field_0xbaa, em);
        EffectEfmDelete(0, wk->field_0xbaa, em);
        em->r_no[2]++;
    case 1:
        MotionSetCore(em, &em->motion, EmMotion(em, 83), EmMotion(em, 84), 0, 5, 0);
        MotionMove(em, NULL);
        if (!(em->field_0x4ac & 1)) {
            break;
        }
        em->field_0x4ac &= ~0x1;
        em->r_no[2]++;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 83), EmMotion(em, 84), 0, 5, 0);
        Em32YarareSet(em, 1);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 4, 1, wk->field_0xbaa, em, NULL);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0xC, 1, wk->field_0xbaa, em, NULL);
        em->be_flag |= 0x2;
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0xD;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em32_R1_03(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x800;
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->be_flag &= ~0x2;
        em->field_0x188 = 0.0f;
        bool wait = !(em->field_0x4ac & 1);
        if (wait) {
            break;
        }
        em->field_0x4ac &= ~0x1;
        Em32YarareSet(em, 1);
        Em32PointSet(em);
        em->r_no[0] = 1;
        em->r_no[1] = 0x18;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        break;
    }
}

void Em32_R1_04(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x800;
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 121), NULL, 0, 1, 0);
        em->be_flag |= 0x2;
        em->field_0x188 = 1.0f;
        Em32YarareSet(em, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->be_flag &= ~0x2;
            em->field_0x188 = 0.0f;
            em->r_no[2]++;
        }
        break;
    }
}

void Em32_R1_05(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x800;
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->be_flag &= ~0x2;
        em->r_no[2]++;
    case 1:
        MotionSetCore(em, &em->motion, EmMotion(em, 122), NULL, 0, 1, 0);
        MotionMove(em, NULL);
        if (!(em->field_0x4ac & 1)) {
            break;
        }
        em->r_no[2]++;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 122), NULL, 0, 1, 0);
        Em32YarareSet(em, 1);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 4, 1, wk->field_0xbaa, em, NULL);
        em->be_flag |= 0x2;
        em->r_no[2]++;
    case 3:
        MotionMove(em, NULL);
        break;
    }
}

void Em32_R1_06(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    Em32YarareSet(em, 1);
    switch (em->r_no[2]) {
    case 0:
        switch (wk->field_0xbaf) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), NULL, 30, 5, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 62), NULL, 30, 5, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 30, 5, 0);
            break;
        }
        wk->flag |= 0x200;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (!(wk->flag & 0x200)) {
            if (em->pl_dist < 64000000.0f) {
                wk->flag |= 0x200;
            }
            if (em->pl_dist < 225000000.0f && wk->field_0x7c4 < RAD(30.0f)) {
                wk->flag |= 0x200;
            }
        } else if (wk->field_0xb84 == 0) {
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0xbaf == 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (Rnd() % 10 >= 5 || em->pl_dist < 49000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    if (em->hp < 2 && em->pos.x <= 25338.0f && Em32PointCk_00(em)) {
        return;
    }
    Em32StepSe(em);
}

void Em32_R1_07(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    Em32YarareSet(em, 1);
    switch (em->r_no[2]) {
    case 0:
        switch (wk->field_0xbaf) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), NULL, 5, 5, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 62), NULL, 30, 5, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 30, 5, 0);
            break;
        }
        wk->flag &= ~0x1;
        wk->field_0x4 = 15;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->field_0x4) {
            wk->field_0x4--;
            break;
        }
        switch (wk->field_0xbaf) {
        case 0:
        default:
            if (Em32BackCk(em)) {
                break;
            }
            if (wk->flag & 1) {
                if (wk->field_0x834 < RAD(60.0f) && wk->field_0x838 < 6250000.0f) {
                    if (Rnd() % 10 >= 5 && wk->field_0x838 < 4000000.0f) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0xF;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x10;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    }
                    break;
                }
                if (wk->field_0x834 < RAD(30.0f) && wk->field_0x838 > 9000000.0f && wk->field_0x838 < 25000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x12;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            }
            break;
        case 1:
            if (wk->field_0x7c4 < RAD(30.0f) && em->pl_dist < 9000000.0f && Rnd() % 10 >= 5) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1D;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->field_0x7c4 < RAD(45.0f) && em->pl_dist < 9000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1C;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        case 2:
            break;
        }
        if (em->dmg_info.isDamage()) {
            if ((wk->flag & 0x1000) && Em32NextAct(em)) {
                break;
            }
            if (wk->field_0xbaf == 0 && Rnd() % 10 >= 8 && Em32PointCk_00(em)) {
                break;
            }
            if ((wk->field_0xbad || Rnd() % 10 >= 5) && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                break;
            }
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0xbaf == 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (Rnd() % 10 >= 5 || em->pl_dist < 49000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    Em32StepSe(em);
}

INCLUDE_ASM(Em32_R1_08__FP5cEm32);

INCLUDE_ASM(Em32_R1_09__FP5cEm32);

void Em32_R1_0A(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        switch (wk->field_0xbaf) {
        default:
        case 0:
            MotionSetCore(em, &em->motion, EmMotion(em, 117), EmMotion(em, 118), 3, 1, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 117), EmMotion(em, 118), 3, 1, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 97), EmMotion(em, 98), 3, 1, 0);
            break;
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0xbaf == 2 && wk->field_0x7c4 < RAD(30.0f) && em->pl_dist < 25000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (Rnd() % 10 >= 5 || em->pl_dist < 49000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    Em32StepSe(em);
}

void Em32_R1_0B(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    float ang;
    float rate;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        wk->field_0xac0 = EmMotion(em, 109);
        wk->field_0xacc = EmMotion(em, 110);
        wk->field_0xac4 = EmMotion(em, 111);
        wk->field_0xac8 = EmMotion(em, 112);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x25, 0, wk->field_0xbab, em, NULL);
        wk->field_0xad8 = 1;
        wk->field_0x9bc = 10;
        wk->field_0x9c0 = 0;
        wk->field_0x9b8 = 0.0f;
        wk->field_0xbad = 0;
        em->r_no[2]++;
    case 1:
        ang = Muku(&em->pos, &wk->field_0x800, em->ang.y, PI);
        if (ang > RAD(45.0f)) {
            ang = RAD(45.0f);
        }
        if (ang < RAD(-45.0f)) {
            ang = RAD(-45.0f);
        }
        rate = ang * (255.0f / RAD(45.0f));
        wk->field_0x9b8 = wk->field_0x9b8 * 0.9f + rate * 0.1f;
        em->ang.y += wk->field_0x9b8 * (1.0f / 255.0f) * RAD(5.625f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em32TurnMotionSet(em, wk->field_0xac0, wk->field_0xac4, wk->field_0xac8, wk->field_0xacc, NULL, NULL, wk->field_0xad8);
        if (MotionMove(em, NULL)) {
            if (wk->field_0xbad) {
                wk->field_0xb84 = 60;
                em->r_no[0] = 1;
                em->r_no[1] = 0xD;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[2]++;
            }
            break;
        }
        if (em->motion.field_0xcc & 1) {
            Em32PartsHitCk(em, 6, 0x54);
            Em32PartsHitCk(em, 6, 0x55);
            Em32PartsHitCk(em, 6, 0x56);
            Em32PartsHitCk(em, 6, 0x57);
            Em32PartsHitCk(em, 6, 0x58);
            Em32PartsHitCk(em, 6, 0x59);
            Em32PartsHitCk(em, 6, 0x5A);
            Em32PartsHitCk(em, 6, 0x5B);
            Em32PartsHitCk(em, 6, 0x5C);
            Em32PartsHitCk(em, 6, 0x5D);
        }
        break;
    case 2:
        wk->field_0xac0 = EmMotion(em, 79);
        wk->field_0xacc = EmMotion(em, 80);
        wk->field_0xac4 = EmMotion(em, 81);
        wk->field_0xac8 = EmMotion(em, 82);
        wk->field_0xad8 = 5;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x26, 0, wk->field_0xbab, em, NULL);
        wk->field_0x9bc = 10;
        wk->field_0x9c0 = 0;
        wk->field_0xbad = 0;
        em->r_no[2]++;
    case 3:
        ang = Muku(&em->pos, &wk->field_0x800, em->ang.y, PI);
        if (ang > RAD(45.0f)) {
            ang = RAD(45.0f);
        }
        if (ang < RAD(-45.0f)) {
            ang = RAD(-45.0f);
        }
        rate = ang * (255.0f / RAD(45.0f));
        wk->field_0x9b8 = wk->field_0x9b8 * 0.9f + rate * 0.1f;
        em->ang.y += wk->field_0x9b8 * (1.0f / 255.0f) * RAD(5.625f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em32TurnMotionSet(em, wk->field_0xac0, wk->field_0xac4, wk->field_0xac8, wk->field_0xacc, NULL, NULL, wk->field_0xad8);
        if (MotionMove(em, NULL) || (em->motion.field_0xcc & 4)) {
            if (wk->field_0xbad == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->field_0xbad) {
                wk->field_0xb84 = 60;
                EffectEspDelete(0, wk->field_0xbab, em, NULL);
                EffectEspgenDelete(0, wk->field_0xbab, em);
                EffectEfmDelete(0, wk->field_0xbab, em);
                em->r_no[0] = 1;
                em->r_no[1] = 0xD;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                EffectEspDelete(0, wk->field_0xbab, em, NULL);
                EffectEspgenDelete(0, wk->field_0xbab, em);
                EffectEfmDelete(0, wk->field_0xbab, em);
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->field_0xb9c > 30) {
                wk->field_0xb9c = 0;
                if (Rnd() % 10 >= 5) {
                    EffectEspDelete(0, wk->field_0xbab, em, NULL);
                    EffectEspgenDelete(0, wk->field_0xbab, em);
                    EffectEfmDelete(0, wk->field_0xbab, em);
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x20;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            if (Rnd() % 10 >= 8) {
                EffectEspDelete(0, wk->field_0xbab, em, NULL);
                EffectEspgenDelete(0, wk->field_0xbab, em);
                EffectEfmDelete(0, wk->field_0xbab, em);
                em->r_no[0] = 1;
                em->r_no[1] = 0x1F;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (pG->rank < 10) {
                if (Rnd() % 10 >= 8) {
                    EffectEspDelete(0, wk->field_0xbab, em, NULL);
                    EffectEspgenDelete(0, wk->field_0xbab, em);
                    EffectEfmDelete(0, wk->field_0xbab, em);
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xD;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                if (em->pl_dist > 64000000.0f) {
                    EffectEspDelete(0, wk->field_0xbab, em, NULL);
                    EffectEspgenDelete(0, wk->field_0xbab, em);
                    EffectEfmDelete(0, wk->field_0xbab, em);
                    em->r_no[0] = 1;
                    em->r_no[1] = 8;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x26, 0, wk->field_0xbab, em, NULL);
        }
        if (em->motion.field_0xcc & 1) {
            Em32PartsHitCk(em, 6, 0x54);
            Em32PartsHitCk(em, 6, 0x55);
            Em32PartsHitCk(em, 6, 0x56);
            Em32PartsHitCk(em, 6, 0x57);
            Em32PartsHitCk(em, 6, 0x58);
            Em32PartsHitCk(em, 6, 0x59);
            Em32PartsHitCk(em, 6, 0x5A);
            Em32PartsHitCk(em, 6, 0x5B);
            Em32PartsHitCk(em, 6, 0x5C);
            Em32PartsHitCk(em, 6, 0x5D);
        }
        break;
    }
    Em32RackBreak(em);
}

void Em32_R1_0C(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        switch (wk->field_0xbaf) {
        case 0:
        default:
            if (wk->field_0x7d0.y < RAD(135.0f)) {
                if (wk->field_0x7d0.x < 0.0f) {
                    MotionSetCore(em, &em->motion, EmMotion(em, 25), EmMotion(em, 26), 10, 1, 0);
                } else {
                    MotionSetCore(em, &em->motion, EmMotion(em, 23), EmMotion(em, 24), 10, 1, 0);
                }
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 31), EmMotion(em, 32), 10, 1, 0);
            }
            break;
        case 1:
            if (wk->field_0x7d0.y < RAD(135.0f)) {
                if (wk->field_0x7d0.x < 0.0f) {
                    MotionSetCore(em, &em->motion, EmMotion(em, 103), EmMotion(em, 104), 10, 1, 0);
                } else {
                    MotionSetCore(em, &em->motion, EmMotion(em, 101), EmMotion(em, 102), 10, 1, 0);
                }
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 99), EmMotion(em, 100), 10, 1, 0);
            }
            break;
        case 2:
            if (wk->field_0x7d0.y < RAD(135.0f)) {
                if (wk->field_0x7d0.x < 0.0f) {
                    MotionSetCore(em, &em->motion, EmMotion(em, 56), EmMotion(em, 57), 10, 1, 0);
                } else {
                    MotionSetCore(em, &em->motion, EmMotion(em, 54), EmMotion(em, 55), 10, 1, 0);
                }
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 52), EmMotion(em, 53), 10, 1, 0);
            }
            break;
        }
        wk->field_0xbad = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->field_0xbad) {
                wk->field_0xb84 = 60;
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0xbaf == 2 && wk->field_0x7c4 < RAD(30.0f) && em->pl_dist < 25000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (Rnd() % 10 >= 5 || em->pl_dist < 49000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    Em32RackBreak(em);
    Em32StepSe(em);
}

void Em32_R1_0D(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    u8 frame;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.on();
        frame = 10;
        if (em->r_no[3]) {
            frame = 0;
            wk->flag |= 0x40;
        }
        switch (wk->field_0xbaf) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 77), EmMotion(em, 78), frame, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 9, 0, wk->field_0xbac, em, NULL);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 62), NULL, frame, 5, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 131), EmMotion(em, 132), frame, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x23, 0, wk->field_0xbac, em, NULL);
            break;
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            switch (wk->field_0xbaf) {
            case 0:
            default:
                if ((wk->flag & 1) && wk->field_0x834 < RAD(60.0f) && wk->field_0x838 < 6250000.0f) {
                    if (Rnd() % 10 >= 5 && wk->field_0x838 < 4000000.0f) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0xF;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x10;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    }
                    return;
                }
                break;
            case 1:
                if (wk->field_0x7c4 < RAD(30.0f) && em->pl_dist < 9000000.0f && Rnd() % 10 >= 5) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x1D;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                if (wk->field_0x7c4 < RAD(45.0f) && em->pl_dist < 9000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x1C;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                break;
            case 2:
                if (Rnd() % 10 >= 8) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x1F;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                break;
            }
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0xbaf == 2) {
                if (wk->field_0x7c4 < RAD(30.0f) && em->pl_dist < 25000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xB;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            } else if (Rnd() % 10 >= 5 || em->pl_dist < 49000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        } else if (wk->field_0x7d0.y > RAD(75.0f) && em->pl_dist > 12250000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0xC;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (em->hp < 2 && em->pos.x <= 25338.0f) {
        Em32PointCk_00(em);
    }
}

void Em32_R1_0E(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    float ang;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 75), EmMotion(em, 76), 10, 1, 0);
            wk->field_0x30 = em->ang.y - RAD(90.0f);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 73), EmMotion(em, 74), 10, 1, 0);
            wk->field_0x30 = em->ang.y + RAD(90.0f);
        }
        wk->field_0x30 = LIMIT_ANGLE(wk->field_0x30);
        wk->field_0xbad = 0;
        wk->field_0x8 = 24;
        wk->field_0xc = 0;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 8) {
            ang = Muku(&em->pos, &wk->field_0x800, wk->field_0x30, RAD(5.625f));
            wk->field_0x30 += ang;
            wk->field_0x30 = LIMIT_ANGLE(wk->field_0x30);
            em->ang.y += ang;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0xbad == 0) {
                GameAddPoint(LVADD_11);
            }
            if ((wk->flag & 0x1000) && Em32NextAct(em)) {
                break;
            }
            if (wk->field_0xbaf == 0 && Rnd() % 10 >= 5 && Em32PointCk_00(em)) {
                break;
            }
            if ((wk->field_0xbad || Rnd() % 10 >= 5) && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                break;
            }
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (em->pl_dist < 25000000.0f) {
                wk->field_0xb84 = 60;
                em->r_no[0] = 1;
                em->r_no[1] = 0xD;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 1) {
            Em32PartsHitCk(em, 0, 0x12);
            Em32PartsHitCk(em, 0, 0x13);
            Em32PartsHitCk(em, 0, 0x14);
            Em32PartsHitCk(em, 0, 0x15);
            Em32PartsHitCk(em, 0, 0x16);
            Em32PartsHitCk(em, 0, 0x17);
            Em32PartsHitCk(em, 0, 0x18);
            Em32PartsHitCk(em, 0, 0x19);
        }
        if (wk->field_0xc) {
            wk->field_0xc--;
            break;
        }
        if (wk->field_0x8 && wk->field_0xbad == 0 && em->pl_dist < 36000000.0f) {
            wk->field_0x8--;
            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em32ActAvoid, em, 1, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
        }
        break;
    }
}

void Em32_R1_0F(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 69), EmMotion(em, 70), 15, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0xB, 0, wk->field_0xbac, em, NULL);
        wk->field_0xbad = 0;
        wk->field_0x8 = 30;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->field_0xbad == 0) {
                GameAddPoint(LVADD_11);
            }
            if ((wk->flag & 0x1000) && Em32NextAct(em)) {
                break;
            }
            if (wk->field_0xbaf == 0 && Rnd() % 10 >= 8 && Em32PointCk_00(em)) {
                break;
            }
            if ((wk->field_0xbad || Rnd() % 10 >= 5) && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                break;
            }
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if ((em->pl_dist < 25000000.0f && pG->rank < 10) || wk->field_0xbad) {
                wk->field_0xb84 = 60;
                em->r_no[0] = 1;
                em->r_no[1] = 0xD;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 1) {
            Em32PartsHitCk(em, 0, 0x12);
            Em32PartsHitCk(em, 0, 0x13);
            Em32PartsHitCk(em, 0, 0x14);
            Em32PartsHitCk(em, 0, 0x15);
            Em32PartsHitCk(em, 0, 0x16);
            Em32PartsHitCk(em, 0, 0x17);
            Em32PartsHitCk(em, 0, 0x18);
            Em32PartsHitCk(em, 0, 0x19);
        }
        break;
    }
}

void Em32_R1_ck_10(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    Vec pos;
    Vec pl_pos;
    float ang;

    if (em->hp <= 0) {
        return;
    }
    if (em->r_no[2] == 0) {
        return;
    }
    if (!(wk->flag & 1)) {
        return;
    }
    if (!(wk->flag & 0x80000)) {
        return;
    }
    if (em->motion.field_0xcc & 1) {
        ang = GetXZAngle(&pPL->pos, &em->pos);
        Muku2(pPL->ang.y, ang, PI);
        pos = em->pos;
        pl_pos = pPL->pos;
        pos.y = pPL->pos.y + 500.0f;
        pl_pos.y = pPL->pos.y + 500.0f;
        if (SatMgr.hitCheck(pos, pl_pos, NULL, NULL, 0, 0)) {
            return;
        }
        Em32PartsHitCk(em, 1, 0x12);
        Em32PartsHitCk(em, 1, 0x13);
        Em32PartsHitCk(em, 1, 0x14);
        Em32PartsHitCk(em, 1, 0x15);
        Em32PartsHitCk(em, 1, 0x16);
        Em32PartsHitCk(em, 1, 0x17);
        Em32PartsHitCk(em, 1, 0x18);
        Em32PartsHitCk(em, 1, 0x19);
        if (wk->field_0xbad) {
            Em32SetState(em, 1, 0x11);
        }
    }
}

void Em32_R1_10(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 19), EmMotion(em, 20), 15, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x15, 0, wk->field_0xbac, em, NULL);
        wk->field_0x8 = 30;
        wk->field_0xbad = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            if ((wk->flag & 0x1000) && Em32NextAct(em)) {
                break;
            }
            if (wk->field_0xbaf == 0 && Rnd() % 10 >= 8 && Em32PointCk_00(em)) {
                break;
            }
            if ((wk->field_0xbad || Rnd() % 10 >= 5) && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                break;
            }
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if ((em->pl_dist < 25000000.0f && pG->rank < 10) || wk->field_0xbad) {
                wk->field_0xb84 = 60;
                em->r_no[0] = 1;
                em->r_no[1] = 0xD;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

void Em32_R1_11(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x800;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 43), NULL, 0, 1, 0);
        PlSetDamageSe(0);
        PlSetFace(1);
        EmCatchPLSet(em, PI, 1, -244.56f, 0.0f, -1746.94f, Em32PlCatch_00);
        GameAddPoint(LVADD_2);
        PlGachaInit();
        SndStop(wk->voice_id, 0);
        wk->field_0xba8 = 2;
        SndCall(8, 0xD, &em->pos, em->id, 0, em);
        wk->field_0x14 = SndCall(8, 0x15, &em->pos, em->id, 0, em);
        wk->field_0x4 = 0;
        wk->field_0x8 = 0;
        wk->field_0x10 = 0;
        em->dmg_info.set(0, 0);
        em->r_no[2]++;
    case 1:
        if (EmCatchMotionMove(em, 1.0f, 1.0f)) {
            em->dmg_info.time = 2;
            em->r_no[2] = 4;
            break;
        }
        if (wk->field_0x8) {
            wk->field_0x8--;
        } else {
            wk->field_0x8 = 4;
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 7, 0, 0, em, NULL);
        }
        if (em->motion.field_0xd4 > 10.0f - 0.3f && em->motion.field_0xd4 < 10.0f + 0.3f) {
            wk->field_0x10 = SndCall(8, 0xE, &em->pos, em->id, 0, em);
        }
        if (em->motion.field_0xd4 > 30.0f - 0.3f && em->motion.field_0xd4 < 30.0f + 0.3f) {
            SndCall(8, 0x12, &pPL->pos, em->id, 0, pPL);
        }
        LifeDownSet2(pPL, 20, 0, 1);
        PlGachaMove();
        if ((pG->pl_life > 1 && PlGachaGet() > 30) || em->dmg_info.isDamage()) {
            em->r_no[2] = 2;
            break;
        }
        if (Em32PlHideCk(em)) {
            SndStop(wk->field_0x10, 0);
            SndStop(wk->field_0x14, 0);
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 44), EmMotion(em, 45), 0, 1, 0);
        PlSetFace(1);
        EmCatchPLSet(em, PI, 1, 244.4f, 0.0f, -1558.34f, Em32PlCatch_00);
        pPL->r_no[2] = 2;
        wk->field_0x4 = 15;
        em->r_no[2]++;
    case 3:
        if (wk->field_0x4) {
            wk->field_0x4--;
            EmCatchMotionMove(em, 1.0f, 1.0f);
        } else {
            em->atari_info.on();
            if (MotionMove(em, NULL)) {
                if ((wk->flag & 0x1000) && Em32NextAct(em)) {
                    break;
                }
                if (wk->field_0xbaf == 0 && Rnd() % 10 >= 8 && Em32PointCk_00(em)) {
                    break;
                }
                if (Rnd() % 10 >= 5 && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                    break;
                }
                if (wk->field_0x7d0.y > RAD(75.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xC;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    wk->field_0xb84 = 60;
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xD;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                break;
            }
        }
        if (em->motion.field_0xcc & 1) {
            SndStop(wk->field_0x10, 0);
            SndStop(wk->field_0x14, 0);
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 46), EmMotion(em, 47), 0, 1, 0);
        PlSetFace(1);
        EmCatchPLSet(em, PI, 1, 0.0f, 0.0f, -1456.3f, Em32PlCatch_00);
        pPL->r_no[2] = 4;
        pG->pl_life = 0;
        em->r_no[2]++;
    case 5:
        em->dmg_info.time = 2;
        EmCatchMotionMove(em, 1.0f, 1.0f);
        break;
    }
    em->field_0x460 = em->pos;
}

void Em32PlCatch_00(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 137), NULL, 0, 1, 0);
        pl->r_no[2]++;
    case 1:
        EmCatchMotionMove(pl, 1.0f, 1.0f);
        if (*(u16*)pPL->field_0x490->r_no != 0x1101) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 138), NULL, 0, 1, 0);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x29, 0, 0, pl, NULL);
        pl->field_0x4d0 = 15;
        pl->r_no[2]++;
    case 3:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
            EmCatchMotionMove(pl, 1.0f, 1.0f);
        } else if (MotionMove(pl, NULL)) {
            pl->atari_info.on();
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    case 4:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 139), NULL, 0, 1, 0);
        pl->r_no[2]++;
    case 5:
        EmCatchMotionMove(pl, 1.0f, 1.0f);
        if (pl->motion.field_0xd4 > 40.0f - 0.3f && pl->motion.field_0xd4 < 40.0f + 0.3f) {
            VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
        }
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

INCLUDE_ASM(Em32_R1_12__FP5cEm32);

INCLUDE_ASM(Em32ActAvoid__FP3cEm);

INCLUDE_ASM(Em32ActAvoid2__FP3cEm);

INCLUDE_ASM(Em32PlAvoid_00__FP7cPlayer);

INCLUDE_ASM(Em32ActAvoid3__FP3cEm);

INCLUDE_ASM(Em32PlAvoid_01__FP7cPlayer);

INCLUDE_ASM(Em32ActAvoid4__FP3cEm);

INCLUDE_ASM(Em32PlAvoid_02__FP7cPlayer);

INCLUDE_ASM(Em32AvoidCamera__FP5cEm32);

INCLUDE_ASM(Em32_R1_13__FP5cEm32);

INCLUDE_ASM(Em32_R1_14__FP5cEm32);

INCLUDE_ASM(Em32_R1_15__FP5cEm32);

INCLUDE_ASM(Em32_R1_16__FP5cEm32);

INCLUDE_ASM(Em32_R1_17__FP5cEm32);

INCLUDE_ASM(Em32_R1_18__FP5cEm32);

INCLUDE_ASM(Em32_R1_19__FP5cEm32);

INCLUDE_ASM(Em32_R1_ck_1A__FP5cEm32);

INCLUDE_ASM(Em32_R1_1A__FP5cEm32);

INCLUDE_ASM(Em32_R1_1B__FP5cEm32);

INCLUDE_ASM(Em32PlCatch_01__FP7cPlayer);

INCLUDE_ASM(Em32_R1_1C__FP5cEm32);

INCLUDE_ASM(Em32_R1_ck_1D__FP5cEm32);

INCLUDE_ASM(Em32_R1_1D__FP5cEm32);

INCLUDE_ASM(Em32_R1_1E__FP5cEm32);

INCLUDE_ASM(Em32PlCatch_02__FP7cPlayer);

INCLUDE_ASM(Em32_R1_1F__FP5cEm32);

INCLUDE_ASM(Em32_R1_20__FP5cEm32);

void Em32_R0_Damage(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em32_Dm_tbl[em->r_no[1]](em);
}

INCLUDE_ASM(Em32_R1_Dm_00__FP5cEm32);

void Em32_R0_Die(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em32_Die_tbl[em->r_no[1]](em);
}

INCLUDE_ASM(Em32_R1_Die_00__FP5cEm32);

void Em32RouteCk(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    Vec pos;
    Vec from;
    Vec to;

    if (em->hp <= 0) {
        return;
    }
    pos = em->getPartsPtr(0x1C)->world;
    pos.y = em->pos.y;
    RouteCkPosToPos(&pos, &pPL->pos, &wk->field_0x7e0);
    from = pos;
    from.y += 1500.0f;
    to.x = pPL->pos.x;
    to.y = pPL->pos.y + 1500.0f;
    to.z = pPL->pos.z;
    if (EatMgr.hitCheck(from, to, NULL, NULL, 0, 0x4000) == 0) {
        wk->flag |= 1;
    }
    from = pos;
    from.y += 1500.0f;
    to.x = pPL->pos.x;
    to.y = pPL->pos.y + 1500.0f;
    to.z = pPL->pos.z;
    if (EatMgr.hitCheck(from, to, NULL, NULL, 0, 0) == 0) {
        wk->flag |= 0x80000;
    }
    wk->pl_ang = Muku(&pos, &wk->field_0x7e0, em->ang.y, PI);
    wk->field_0x7c4 = ABSF(wk->pl_ang);
    if (em->r_no[0] == 0) {
        wk->pl_ang = 0.0f;
        wk->field_0x7c4 = 0.0f;
        em->pl_dist = 1.0e16f;
    }
    wk->field_0x800 = wk->field_0x7e0;
    wk->field_0x7d0.x = wk->pl_ang;
    wk->field_0x7d0.y = wk->field_0x7c4;
    wk->field_0x7d0.z = em->pl_dist;
    wk->field_0x810 = pPL;
    wk->flag &= ~0x4;
}

INCLUDE_ASM(Em32NeckMove__FP5cEm32);

INCLUDE_ASM(Em32ClothInit__FP5cEm32);

INCLUDE_ASM(Em32ClothMove__FP5cEm32);

void Em32TurnMotionSet(cEm32* em, void* mot0, void* mot1, void* mot2, void* mot3, void* mot4, void* mot5, u32 flag)
{
    EM32_WORK* wk = &em->wk;
    float rate = fabsf(wk->field_0x9b8);
    void* mot;
    void* seq;
    MOTION_INFO* info;

    MotionSetCore(em, &em->motion, mot0, mot3, wk->field_0x9bc, flag, wk->field_0x9c0);
    if (wk->field_0x9b8 > 0.0f) {
        mot = mot1;
        seq = mot4;
    } else {
        mot = mot2;
        seq = mot5;
    }
    info = &wk->motion2;
    MotionSetCore(em, info, mot, seq, wk->field_0x9bc, flag, wk->field_0x9c0);
    em->field_0x310 = info;
    info->blend_ratio = rate * (1.0f / 256.0f);
    if (wk->field_0x9bc) {
        wk->field_0x9bc--;
    }
    wk->field_0x9c0++;
    if (wk->field_0x9c0 >= em->motion.field_0xdc) {
        wk->field_0x9c0 = 0;
    }
}

void Em32PartsHitCk(cEm32* em, u32 no, int parts)
{
    cParts* p = em->getPartsPtr(parts);

    Em32AtkHitCk(em, no, &p->world, &p->field_0xa0);
}

bool Em32AtkHitCk(cEm32* em, u32 no, Vec* pos, Vec* old)
{
    EM32_WORK* wk = &em->wk;
    int hit;
    Vec dm_pos;
    Vec ang;

    if (wk->field_0xbad == 0) {
        hit = EmAtkHitCk(&Em32_atk[no], pos, old, 0);
        if (hit) {
            if (hit & 1) {
                wk->field_0xbad = 1;
                if (no == 6) {
                    if (EmGetDmPos(pPL, &dm_pos, &ang)) {
                        ang.x = ang.z = 0.0f;
                        ang.y = pPL->ang.y;
                        EstSet(NULL, 0xFFFFFFFF, &dm_pos, &ang, 0x2A, 0x31, 0, 0, NULL, NULL);
                    }
                } else {
                    EmPlBloodSet2(em, pos, 1, 0x2A, 0x2A);
                }
                switch (no) {
                case 0:
                    SndCall(8, 7, &em->pos, em->id, 0, em);
                    pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
                    PlSetDamage(8, 0, 0);
                    break;
                case 6:
                    if (em->r_no[1] == 0x1C) {
                        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x2F, 0, 0, em, NULL);
                    } else if (em->r_no[1] == 0xB) {
                        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x30, 0, 0, em, NULL);
                    }
                case 4:
                    SndCall(8, 0x1B, &em->pos, em->id, 0, em);
                    if (pG->pl_life <= 0) {
                        if (pSys->field_0x09) {
                            Em32PlDieSet(em);
                        } else {
                            EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x2E, 0, 0, pPL, NULL);
                            pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
                            PlSetDamage(8, 0, 0);
                        }
                    }
                    break;
                case 2:
                    SndCall(8, 7, &em->pos, em->id, 0, em);
                    pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
                    PlSetDamage(8, 0, 0);
                    break;
                }
            }
            if (hit & 2) {
                EmSubBloodSet(em, pos, 1, 0xFF, 0xFF);
                wk->field_0xbad = 1;
            }
            QuakeExec(0, 0, 5, 22.0f, 2);
            VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
            return true;
        }
    }
    return false;
}

bool Em32WallCk(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    Vec pos;
    Vec pl_pos;
    float ang;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->field_0xbaf == 2) {
        return false;
    }
    pos = em->pos;
    pl_pos = pPL->pos;
    pos.y += 1000.0f;
    pl_pos.y += 1000.0f;
    if (SatMgr.hitCheck(pos, pl_pos, NULL, NULL, 0, 0) == 0) {
        return false;
    }
    ang = GetXZAngle(&em->pos, &pPL->pos);
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 17) {
            continue;
        }
        if (p->kind != 0) {
            continue;
        }
        if (SQ_DIST_XZ(&em->pos, &p->pos) > 36000000.0f) {
            continue;
        }
        if (ABSF(Muku2(ang, GetXZAngle(&em->pos, &p->pos), PI)) > RAD(60.0f)) {
            continue;
        }
        wk->field_0x980 = p->pos;
        em->r_no[0] = 1;
        em->r_no[1] = 0x13;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

bool Em32NextAct(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    Vec pos;
    Vec to;
    int found;
    float min;
    float ang;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->field_0xbaf == 2) {
        return false;
    }
    found = 0;
    min = 169000000.0f;
    ang = em->ang.y;
    if (wk->flag & 0x1000) {
        ang = GetXZAngle(&em->pos, &wk->field_0x9a0);
    }
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 17) {
            continue;
        }
        if (p->kind != 0) {
            continue;
        }
        float dist = SQ_DIST_XZ(&em->pos, &p->pos);
        if (min < dist) {
            continue;
        }
        if (p->pos.x < -11550.0f && em->pos.x > -11550.0f) {
            continue;
        }
        if (p->pos.x > -11550.0f && em->pos.x < -11550.0f) {
            continue;
        }
        if (p->pos.x < 6921.0f && em->pos.x > 6921.0f) {
            continue;
        }
        if (p->pos.x > 6921.0f && em->pos.x < 6921.0f) {
            continue;
        }
        pos = em->pos;
        to = p->pos;
        to.y = pos.y = em->pos.y + 3000.0f;
        if (EatMgr.hitCheck(pos, to, NULL, NULL, 0, 0)) {
            continue;
        }
        if ((wk->flag & 0x1000) && ABSF(Muku2(ang, GetXZAngle(&em->pos, &p->pos), PI)) > RAD(60.0f)) {
            continue;
        }
        min = dist;
        wk->field_0x980 = p->pos;
        found = 1;
    }
    if (!found) {
        return false;
    }
    if (wk->flag & 0x1000) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x13;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    } else {
        em->r_no[0] = 1;
        em->r_no[1] = 0x13;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
    }
    return true;
}

bool Em32JumpCk(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    Vec pos;
    Vec to;
    float ang;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->field_0xbaf == 2) {
        return false;
    }
    if (Em32DivePosCk(em) && Em32NextAct(em)) {
        return true;
    }
    pos.x = 0.0f;
    pos.y = 500.0f;
    pos.z = 0.0f;
    to.x = 0.0f;
    to.y = 500.0f;
    to.z = 1600.0f;
    PSMTXMultVec(em->field_0x10, &pos, &pos);
    PSMTXMultVec(em->field_0x10, &to, &to);
    if (!(SatMgr.hitCheck2(pos, to, NULL, NULL, 0, 0) & 0x400000)) {
        return false;
    }
    ang = GetXZAngle(&em->pos, &pPL->pos);
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 17) {
            continue;
        }
        if (p->kind != 0) {
            continue;
        }
        if (SQ_DIST_XZ(&em->pos, &p->pos) > 36000000.0f) {
            continue;
        }
        if (p->pos.x < -11550.0f && em->pos.x > -11550.0f) {
            continue;
        }
        if (p->pos.x > -11550.0f && em->pos.x < -11550.0f) {
            continue;
        }
        if (p->pos.x < 6921.0f && em->pos.x > 6921.0f) {
            continue;
        }
        if (p->pos.x > 6921.0f && em->pos.x < 6921.0f) {
            continue;
        }
        if (ABSF(Muku2(ang, GetXZAngle(&em->pos, &p->pos), PI)) > RAD(60.0f)) {
            continue;
        }
        wk->field_0x980 = p->pos;
        em->r_no[0] = 1;
        em->r_no[1] = 0x13;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

bool Em32DivePosCk(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    Vec pos;
    Vec from;
    Vec to;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->field_0xbaf == 2) {
        return false;
    }
    GetPlPos(&pos, 20.0f, NULL);
    from = pPL->pos;
    to = pos;
    from.y += 500.0f;
    to.y += 500.0f;
    PosToPos(&from, &to, &to, 0.5f);
    if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0x400000)) {
        return false;
    }
    if (pPL->pos.x > 13125.0f && pPL->pos.x < 21684.0f && pPL->pos.z > 0.0f && pPL->pos.z < 2500.0f) {
        return true;
    }
    if (pPL->pos.x > 18336.0f && pPL->pos.x < 21566.0f && pPL->pos.z > 0.0f && pPL->pos.z < 2703.0f) {
        return true;
    }
    return false;
}

bool Em32DiveOutCk(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    Mtx mat;
    Vec pos;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->field_0xbaf == 2) {
        return false;
    }
    if (!Em32DivePosCk(em)) {
        return false;
    }
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 17) {
            continue;
        }
        if (p->kind != 0) {
            continue;
        }
        if (p->field_0x16 != 1) {
            continue;
        }
        PSMTXRotRad(mat, 'y', p->ang);
        TransMatrix(mat, p->pos);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        PSMTXMultVec(mat, &pos, &pos);
        if (SQ_DIST_XZ(&wk->field_0x820, &pos) > 1000000.0f) {
            continue;
        }
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = -2000.0f;
        PSMTXMultVec(mat, &pos, &em->pos);
        em->ang.y = p->ang;
        wk->point = p;
        em->r_no[0] = 1;
        em->r_no[1] = 0x16;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

bool Em32PointCk_00(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->field_0xbaf == 2) {
        return false;
    }
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 18) {
            continue;
        }
        if (SQ_DIST_XZ(&em->pos, &p->pos) > 2250000.0f) {
            continue;
        }
        wk->point = p;
        em->r_no[0] = 1;
        em->r_no[1] = 0x17;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

bool Em32PointCk_01(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->field_0xbaf == 2) {
        return false;
    }
    if (em->hp < 2) {
        return false;
    }
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 18) {
            continue;
        }
        if (p->kind == 1) {
            continue;
        }
        if (SQ_DIST_XZ(&em->pos, &p->pos) > 250000.0f) {
            continue;
        }
        wk->point = p;
        em->r_no[0] = 1;
        em->r_no[1] = 0x18;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

void Em32PointSet(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    float min;

    wk->point = NULL;
    if (pG->emi == NULL) {
        return;
    }
    min = 25000000.0f;
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 18) {
            continue;
        }
        float dist = SQ_DIST_XZ(&em->pos, &p->pos);
        if (dist > min) {
            continue;
        }
        min = dist;
        wk->point = p;
    }
}

INCLUDE_ASM(Em32JumpPosCk__FP5cEm32);

INCLUDE_ASM(Em32PlDamageSe__Fv);

INCLUDE_ASM(Em32PlShoot__Fv);

INCLUDE_ASM(setNext__5cEm32Ui);

INCLUDE_ASM(getBreakNo__5cEm32);

INCLUDE_ASM(getBreakNo2__5cEm32);

INCLUDE_ASM(Em32PlPosCk__FP5cEm32);

INCLUDE_ASM(Em32HoleCk__FP5cEm32);

INCLUDE_ASM(Em32GetDamage__FP5cEm32);

bool Em32BackCk(cEm32* em)
{
    Vec pl_pos;
    Vec pos;
    Vec p0;
    Vec p1;
    float ang;
    float dist;

    if (pG->rank < 2) {
        return false;
    }
    ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
    pos = em->pos;
    pos.y += 500.0f;
    pl_pos = pPL->pos;
    pl_pos.y += 500.0f;
    if (ang > 0.0f) {
        p0.x = 0.0f;
        p0.y = 500.0f;
        p0.z = 3217.65f;
        p1.x = 4000.0f;
        p1.y = 500.0f;
        p1.z = 3217.65f;
        PSMTXMultVec(em->field_0x10, &p0, &p0);
        PSMTXMultVec(em->field_0x10, &p1, &p1);
        dist = SQ_DIST_XZ(&pl_pos, &p1);
        if (dist > 1000000.0f) {
            return false;
        }
        if (SatMgr.hitCheck(pos, p0, NULL, NULL, 0, 0)) {
            return false;
        }
        if (SatMgr.hitCheck(p0, pl_pos, NULL, NULL, 0, 0)) {
            return false;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0xE;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    } else {
        p0.x = 0.0f;
        p0.y = 500.0f;
        p0.z = 3217.65f;
        p1.x = -4000.0f;
        p1.y = 500.0f;
        p1.z = 3217.65f;
        PSMTXMultVec(em->field_0x10, &p0, &p0);
        PSMTXMultVec(em->field_0x10, &p1, &p1);
        dist = SQ_DIST_XZ(&pl_pos, &p1);
        if (dist > 1000000.0f) {
            return false;
        }
        if (SatMgr.hitCheck(pos, p0, NULL, NULL, 0, 0)) {
            return false;
        }
        if (SatMgr.hitCheck(p0, pl_pos, NULL, NULL, 0, 0)) {
            return false;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0xE;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        return true;
    }
}

INCLUDE_ASM(Em32BloodSet__FP5cEm32);

INCLUDE_ASM(Em32ModelSet__FP5cEm32);

INCLUDE_ASM(Em32PlDieSet__FP5cEm32);

INCLUDE_ASM(Em32PlDieEffSet__FP5cEm32);

INCLUDE_ASM(Em32PlDamage_00__FP7cPlayer);

INCLUDE_ASM(Em32RackBreak__FP5cEm32);

void Em32YarareSet(cEm32* em, u32 on)
{
    EM32_WORK* wk = &em->wk;

    u32 i;

    if (on) {
        wk->yarare[27].field_0x2c |= 1;
        em->yarare.field_0x2c &= ~0x40;
        for (i = 0; i < 30; i++) {
            wk->yarare[i].field_0x2c &= ~0x40;
        }
    } else {
        wk->yarare[27].field_0x2c |= 1;
        em->yarare.field_0x2c |= 0x40;
        for (i = 0; i < 30; i++) {
            wk->yarare[i].field_0x2c |= 0x40;
        }
    }
}

INCLUDE_ASM(ckDie__5cEm32);

INCLUDE_ASM(Em32BarredBreak__FP5cEm32);

INCLUDE_ASM(Em32SubMotionMove__FP5cEm32);

void Em32StepSe(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    if (wk->field_0xba8) {
        wk->field_0xba8--;
        return;
    }
    wk->field_0xba8 = 59;
    wk->voice_id = SndCall(8, 0x33, &em->pos, em->id, 0, em);
}

INCLUDE_ASM(Em32VoiceStop__FP5cEm32);

INCLUDE_ASM(Em32ScaleMove__FP5cEm32);

INCLUDE_ASM(Em32PointFit__FP5cEm32);

INCLUDE_ASM(Em32PlHideCk__FP5cEm32);

/* inline functions */
INCLUDE_ASM(create__t8cManager1Z4cObjUi);

INCLUDE_ASM(beginEvent__5cUnitUi);

INCLUDE_ASM(endEvent__5cUnitUi);

INCLUDE_ASM(_$_5cEm32);

INCLUDE_ASM(__tf5cEm32);

INCLUDE_ASM(__tf5cUnit);

INCLUDE_ASM(_$_5cUnit);

INCLUDE_ASM(__dl__5cUnitPvUi);
