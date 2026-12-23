/* The fish: swims away, jumps, can be taken when it drifts on the water. */
#include "flag.h"
#include "global.h"
#include "item_id.h"
#include "vu0math.h"
#include "em27.h"
#include "at_check.h"
#include "atari.h"
#include "ctrl11.h"
#include "ctrl12.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_set.h"
#include "espgen42.h"
#include "est.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sce_at.h"
#include "sub.h"

/* The functions of this file in their order; Em27_R1_01 = the state r_no[1] 1. */
void Em27Init(cEm* em);
static void Em27DamageCk(cEm27* em);
static void Em27_R0_Init(cEm27* em);
static void Em27_R0_Move(cEm27* em);
static void Em27_R1_00(cEm27* em);
static void Em27_R1_01(cEm27* em);
static void Em27_R1_02(cEm27* em);
static void Em27_R1_03(cEm27* em);
static void Em27_R1_04(cEm27* em);
static void Em27_R1_05(cEm27* em);
static void Em27_R0_Damage(cEm27* em);
static void Em27_R1_Dm_00(cEm27* em);
static void Em27_R1_Dm_01(cEm27* em);
static void Em27_R1_Dm_02(cEm27* em);
static void Em27_R0_Die(cEm27* em);
static void Em27_R1_Die_00(cEm27* em);
static void Em27SpeedMove(cEm27* em, float rate);
static void Em27ScaleMove(cEm27* em);
static void Em27HitMove(cEm27* em);
static int Em27MotionMove(cEm27* em);
static void Em27WaterCk(cEm27* em);
static bool Em27JumpCk(cEm27* em);

typedef void (*Em27Func)(cEm27* em);

/* By r_no[0]. */
static Em27Func Em27_R0_tbl[] = { Em27_R0_Init, Em27_R0_Move, Em27_R0_Damage, Em27_R0_Die };

/* By r_no[1]. */
static Em27Func Em27_R1_tbl[] = { Em27_R1_00, Em27_R1_01, Em27_R1_02, Em27_R1_03, Em27_R1_04, Em27_R1_05 };

/* The same after a hit. */
static Em27Func Em27_R1_Dm_tbl[] = { Em27_R1_Dm_00, Em27_R1_Dm_01, Em27_R1_Dm_02 };

/* The same for its death. */
static Em27Func Em27_R1_Die_tbl[] = { Em27_R1_Die_00 };

static s16 Em27_parts_tbl[] = {
      0,   1,   2,   3,   4,   5,   6,   8,   7,   9,  10,  11,  12,  13,  14,  15,
     16,  17,  18,  19,  20,
};

extern "C" void _prolog()
{
    EmInitFunc = Em27Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em27Init(cEm* em)
{
    em = EmMgr.cknew<cEm27>(em);
    em->motion.state |= 0x2200000;
    em->no_sca_fix = 1;
}

static void Em27DamageCk(cEm27* em)
{
    EM27_WORK* wk = &em->wk;
    int damage;

    if (em->dmg_info.flag) {
        em->dmg_info.flag = 0;
        if (em->dmg_info.kind == WEP_KICK || em->dmg_info.kind == WEP_GRE_FIRE || em->dmg_info.kind == WEP_GRE_LIGHT || em->dmg_info.kind == WEP_KLAUSER_GRE_LIGHT
            || em->dmg_info.kind == WEP_EGG || em->dmg_info.kind == WEP_EGG_BROWN || em->dmg_info.kind == WEP_EGG_GOLD) {
            return;
        }
        switch (em->dmg_info.kind) {
        case WEP_NONE:
        case WEP_FN57:
        case WEP_RUGER:
        case WEP_MAUSER:
        case WEP_XD9:
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_MACHINEGUN:
        case WEP_TOMPSON:
        case WEP_KNIFE:
        case WEP_VP70:
        case WEP_KNIFE_26:
        case WEP_KLAUSER_MACHINEGUN:
        case WEP_RIOT_GUN:
            damage = (Rnd() & 1) + 999;
            break;
        case WEP_CIVILIAN:
        case WEP_GOVERNMENT:
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
        case WEP_LAUNCHER:
        case WEP_MINE:
        case WEP_MAGNUM:
        case WEP_BLAST:
        case WEP_HAND_GRE:
        case WEP_KICK:
        case WEP_SPEAR:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
        case WEP_ENEMY:
        case WEP_KLAUSER_BOW:
        case WEP_HUNK_MACHINEGUN:
        case WEP_ADA_HAND_GRE:
        case WEP_ADA_HAND:
        case WEP_HUNK_HAND:
        case WEP_ROUND_KICK:
        case WEP_WESKER_BLOW:
        case WEP_ADA_RUGER:
        case WEP_ADA_MACHINEGUN:
        case WEP_ADA_HK_SNIPER:
        case WEP_HUNK_HAND_GRE:
        case WEP_KLAUSER_GRE_LIGHT:
        case WEP_WESKER_RUGER:
        case WEP_WESKER_GOVERNMENT:
        case WEP_KLAUSER_BLADE:
        default:
            damage = 9999;
            break;
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            return;
        }
        LifeDownSet2(em, damage, 0, 0);
        if (em->hp > 0) {
            if (em->pos.y > wk->water_y + 300.0f) {
                EmDmBloodSet2(em, 0x1F, 6, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x1F, 7, 0, 0, 0);
                EstSet(em, -1, NULL, NULL, 0x1F, 8, 0, 0, em, NULL);
            }
        }
        em->alpha = 1.0f;
        if (em->hp <= 0) {
            EmSetDie(em);
            if (em->pos.y > wk->water_y) {
                em->r_no[0] = 2;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (Rnd() & 1) {
                em->r_no[0] = 2;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 2;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        } else {
            int type;

            /* FAKE: the kind of the hit is read here, but what it was for is not known: nothing uses the result */
            switch (em->dmg_info.kind) {
            case WEP_NONE:
            case WEP_FN57:
                type = 1;
                break;
            case WEP_RUGER:
            case WEP_MAUSER:
                type = 2;
                break;
            }
            if (em->pos.y > wk->water_y) {
                em->r_no[0] = 2;
                em->r_no[1] = 2;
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
}

void cEm27::move()
{
    EM27_WORK* w = &wk;
    Vec v;
    float water;

    if (pG->room_no == 0x10B && STA_CK(STATUS_FLAG_2A) && hp > 0) {
        setTrans(false);
        setMove(false);
        return;
    }
    if (r_no[0]) {
        Em27DamageCk(this);
    }
    if (w->turn_timer) {
        w->turn_timer--;
    }
    if (w->escape_timer) {
        w->escape_timer--;
    }
    w->flag &= ~0xD8;
    if (!(w->flag & 0x100) && GetWaterHeight(pos, &water)) {
        w->water_y = water - 300.0f;
    }
    if (pl_dist < 250000.0f) {
        w->escape_timer = Rnd() % 60 + 60;
    }
    if (STA_CK(STATUS_FLAG_08)) {
        w->escape_timer = Rnd() % 60 + 60;
    }
    if (pG->frame_cnt[0] % 256 == list_no % 256 && (Rnd() & 1)) {
        w->escape_timer = Rnd() % 60 + 60;
    }
    if (w->escape_timer) {
        PSVECSubtract(&pos, &pPL->pos, &v);
        NORMALIZE(v);
        PSVECScale(&v, &v, 10000.0f);
        PSVECAdd(&pPL->pos, &v, &w->target);
    } else if (w->target_timer) {
        w->target_timer = 0;
    } else {
        w->target_timer = Rnd() % 120 + 120;
        if (Rnd() & 1) {
            w->target = w->home;
        } else {
            v.x = fRand1_1() * 10000.0f;
            v.y = 0.0f;
            v.z = fRand1_1() * 10000.0f;
            PSMTXMultVec(mat, &v, &w->target);
        }
    }
    Em27_R0_tbl[r_no[0]](this);
    if (r_no[0] == 0xFF) {
        EmMgr.destroy(this);
        return;
    }
    Em27ScaleMove(this);
    partsWorldCalc();
    EmAtCheck(this);
    Em27HitMove(this);
    atari_info.move();
    SatMgr.checkAir(this, 0);
    Em27WaterCk(this);
}

static void Em27_R0_Init(cEm27* em)
{
    EM27_WORK* wk = &em->wk;
    float scale;
    float water;

    em->ot_kind = 0;
    if (em->modelInit(DataAdr(em->motion_data, 4), DataAdr(em->motion_data, 5)) == 0) {
        em->r_no[0] = 0xFF;
        return;
    }
    em->be_flag &= ~BE_FOOT_SHADOW;
    em->parts_tbl = (s32)Em27_parts_tbl;
    em->hp = 1000;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 300.0f, 300.0f, 300.0f }, 2);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    scale = fRand0_1() * 0.5f + 1.0f;
    if (em->type == 1) {
        scale = 3.0f;
    }
    em->sca.x = scale;
    em->sca.y = scale;
    em->sca.z = scale;
    em->atari_info.init(0.0f, 0.0f, 0.0f, 250.0f, 100.0f, 100.0f, 100.0f, 1, 0x2800, 10);
    em->atari_info.flag &= ~0x200;
    em->setStatus(EM_STATUS_B);
    YarareInit(em, 0.0f, 0.0f, -100.0f, 100.0f, 250.0f, 5, 5);
    EspDataLoad(DataAdr(em->motion_data, 6), 0x1F, ESP_DATALOAD_FLG_0);
    wk->flag = 0;
    wk->turn_timer = Rnd() % 150 + 210;
    wk->escape_timer = 0;
    wk->speed.x = 0.0f;
    wk->speed.y = 0.0f;
    wk->speed.z = 0.0f;
    wk->to_speed.x = 0.0f;
    wk->to_speed.y = 0.0f;
    wk->to_speed.z = 0.0f;
    wk->target_timer = 0;
    wk->home = em->pos;
    wk->water_y = 400.0f;
    if (GetWaterHeight(em->pos, &water)) {
        wk->water_y = water;
    }
    if (em->pos.y > wk->water_y) {
        em->pos.y = wk->water_y;
    }
    wk->start_pos = em->pos;
    wk->start_ang = em->ang;
    wk->ctrl11 = GetCtrlCtrl11();
    wk->ctrl12 = GetCtrlCtrl12();
    em->setStatus(EM_STATUS_1);
    em->atari_info.offOba();
    em->r_no[0] = 1;
    em->r_no[1] = 0;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    em->ang.y = fRand1_1() * PI;
    MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 0, 1, 0);
    MotionMove(em, NULL);
    Em27_R0_Move(em);
}

static void Em27_R0_Move(cEm27* em)
{
    Em27_R1_tbl[em->r_no[1]](em);
}

/* It stands in the water. */
static void Em27_R1_00(cEm27* em)
{
    EM27_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (Rnd() & 1) {
            MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 0, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 14), NULL, 0, 5, 0);
        }
        wk->timer = (Rnd() & 0x3C) + 60;
        wk->to_speed.x = 0.0f;
        wk->to_speed.y = 0.0f;
        wk->to_speed.z = 0.0f;
        wk->to_speed.z = fRand1_1() * 10.0f + 10.0f;
        em->r_no[2]++;
    case 1:
        Em27SpeedMove(em, 0.1f);
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else if (!(Rnd() & 7) && Em27JumpCk(em)) {
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (wk->turn_timer == 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (Rnd() & 3) {
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* It swims. */
static void Em27_R1_01(cEm27* em)
{
    EM27_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (Rnd() & 1) {
            MotionSetCore(em, &em->motion, EmMotion(em, 8), NULL, 5, 5, 0);
            wk->to_speed.z = fRand1_1() * 25.0f + 30.0f;
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 9), NULL, 5, 5, 0);
            wk->to_speed.z = fRand1_1() * 25.0f + 60.0f;
        }
        wk->to_speed.x = 0.0f;
        wk->to_speed.y = fRand1_1() * 10.0f;
        wk->timer = (Rnd() & 0x3C) + 60;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em27SpeedMove(em, 0.1f);
        if (MotionMove(em, NULL) && !(Rnd() & 3)) {
            if (wk->field_0x24 > 9000000.0f && !(Rnd() & 3) && Em27JumpCk(em)) {
                em->r_no[0] = 1;
                em->r_no[1] = 5;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        } else if (wk->turn_timer == 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* It swims away fast. */
static void Em27_R1_02(cEm27* em)
{
    EM27_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 5, 5, 0);
        wk->timer = Rnd() % 6 + 7;
        wk->turn_timer = Rnd() % 60 + 210;
        wk->to_speed.x = 0.0f;
        wk->to_speed.y = fRand1_1() * 15.0f;
        wk->to_speed.z = 130.0f;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target, em->ang.y, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em27SpeedMove(em, 0.5f);
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            wk->turn_timer = Rnd() % 150 + 210;
        }
        break;
    }
}

/* It beats the water with its tail. */
static void Em27_R1_03(cEm27* em)
{
    EM27_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 13), NULL, 5, 5, 0);
        wk->to_speed.z = fRand1_1() * 25.0f + 100.0f;
        wk->to_speed.x = 0.0f;
        wk->to_speed.y = fRand1_1() * 10.0f;
        if (em->be_flag & BE_TRANS) {
            Vec pos;

            pos = em->pos;
            pos.y = wk->water_y + 300.0f;
            EstSet(NULL, -1, &pos, &em->ang, 0x1F, 0xF, 0, 0, NULL, NULL);
        }
        SndCall(8, 0, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em27SpeedMove(em, 0.1f);
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* It turns. */
static void Em27_R1_04(cEm27* em)
{
    EM27_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0: {
        void* mot;
        u32 attr;

        if (Rnd() & 1) {
            mot = EmMotion(em, 11);
        } else {
            mot = EmMotion(em, 12);
        }
        attr = Rnd() & 1 ? 1 : 0x41;
        MotionSetCore(em, &em->motion, mot, NULL, 5, attr, 0);
        em->r_no[2]++;
    }
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->turn_timer == 0) {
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
}

/* It jumps out of the water. */
static void Em27_R1_05(cEm27* em)
{
    EM27_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0: {
        void* mot;
        void* seq;
        u32 attr;

        switch (Rnd() & 1) {
        case 0:
        default:
            mot = EmMotion(em, 15);
            seq = EmMotion(em, 29);
            break;
        case 1:
            mot = EmMotion(em, 16);
            seq = EmMotion(em, 30);
            break;
        }
        if (Rnd() & 1) {
            attr = 0;
        } else {
            attr = 0x40;
        }
        MotionSetCore(em, &em->motion, mot, seq, 5, attr, 0);
        em->r_no[2]++;
    }
    case 1:
        if (Em27MotionMove(em)) {
            if (wk->turn_timer == 0) {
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
}

static void Em27_R0_Damage(cEm27* em)
{
    EM27_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em27_R1_Dm_tbl[em->r_no[1]](em);
}

static void Em27_R1_Dm_00(cEm27* em)
{
    switch (em->r_no[2]) {
    case 0: {
        u32 attr;

        em->ang.y += Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
        if (Rnd() & 1) {
            attr = 0;
            em->r_no[3] = 0;
        } else {
            attr = 0x40;
            em->r_no[3] = 1;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 17), EmMotion(em, 31), 3, attr, 0);
        em->r_no[2]++;
    }
    case 1:
        if (Em27MotionMove(em)) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        if ((em->motion.seq_flag & 4) && em->hp <= 0) {
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
        }
        break;
    }
}

static void Em27_R1_Dm_01(cEm27* em)
{
    u32 attr;

    switch (em->r_no[2]) {
    case 0:
        em->ang.y += Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
        em->r_no[3] = Rnd() & 1;
        attr = em->r_no[3] ? 0x40 : 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 18), NULL, 3, attr, 0);
        em->r_no[2]++;
    case 1:
        if (Em27MotionMove(em)) {
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
        }
        break;
    }
}

/* It was hit above the water and falls back. */
static void Em27_R1_Dm_02(cEm27* em)
{
    EM27_WORK* wk = &em->wk;
    Mtx mat;
    Vec v;
    u32 attr;

    switch (em->r_no[2]) {
    case 0:
        em->ang.y += Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
        em->r_no[3] = Rnd() & 1;
        attr = em->r_no[3] ? 0x41 : 1;
        MotionSetCore(em, &em->motion, EmMotion(em, 19), NULL, 3, attr, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        attr = em->r_no[3] ? 0x41 : 1;
        MotionSetCore(em, &em->motion, EmMotion(em, 22), NULL, 3, attr, 0);
        wk->speed.x = 0.0f;
        wk->speed.y = -100.0f;
        wk->speed.z = 0.0f;
        em->r_no[2]++;
    case 3:
        wk->speed.y -= 5.0f;
        PSMTXRotRad(mat, 'y', em->ang.y);
        PSMTXMultVecSR(mat, &wk->speed, &v);
        PSVECAdd(&em->pos, &v, &em->pos);
        MotionMove(em, NULL);
        if (em->pos.y < wk->water_y) {
            em->r_no[2]++;
        }
        break;
    case 4:
        em->r_no[2]++;
    case 5: {
        float y;

        wk->speed.y += 20.0f;
        PSMTXRotRad(mat, 'y', em->ang.y);
        PSMTXMultVecSR(mat, &wk->speed, &v);
        PSVECAdd(&em->pos, &v, &em->pos);
        y = wk->water_y - 300.0f;
        if (em->pos.y < y) {
            em->pos.y = y;
            wk->speed.y = 0.0f;
        }
        MotionMove(em, NULL);
        if (wk->speed.y > 0.0f) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
            } else {
                em->r_no[2]++;
            }
        }
        break;
    }
    case 6:
        attr = em->r_no[3] ? 0x41 : 1;
        MotionSetCore(em, &em->motion, EmMotion(em, 20), NULL, 3, attr, 0);
        em->r_no[2]++;
    case 7:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em27_R0_Die(cEm27* em)
{
    EM27_WORK* wk = &em->wk;

    em->motion.state &= ~0x2000000;
    wk->flag |= 8;
    Em27_R1_Die_tbl[em->r_no[1]](em);
}

/* It comes up and drifts on the water, where it can be taken. */
static void Em27_R1_Die_00(cEm27* em)
{
    EM27_WORK* wk = &em->wk;
    u32 attr;
    int at;

    wk->flag |= 0x80;
    switch (em->r_no[2]) {
    case 0:
        attr = em->r_no[3] ? 0x41 : 1;
        wk->die_type = Rnd() & 1;
        if (wk->die_type) {
            MotionSetCore(em, &em->motion, EmMotion(em, 21), NULL, 10, attr, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 28), NULL, 15, attr, 0);
        }
        Ctrl12CntAdd(wk->ctrl12, CTRL12_ID_CNT_1, 1);
        em->atari_info.flag &= ~0x300;
        wk->timer = 120;
        wk->speed.y = fRand1_1() * PI;
        wk->timer2 = 0;
        switch (em->type) {
        case 0:
        default:
            at = SceAtCreateItemAt(em->pos, ITEM_BLACK_BASS, 0, -1, -1, NULL, -1);
            break;
        case 1:
            at = SceAtCreateItemAt(em->pos, ITEM_BLACK_BASS_L, 0, -1, -1, NULL, -1);
            break;
        }
        SceAtSetItemModel(at, (cObj*)em);
        em->r_no[2]++;
    case 1:
        wk->speed.y += RAD(5.625f);
        wk->speed.y = LIMIT_ANGLE(wk->speed.y);
        if (wk->timer2) {
            em->pos.y += Vu0Sinf(wk->speed.y) * 3.0f;
        } else {
            float y;

            em->pos.y += 5.0f;
            y = wk->water_y + 150.0f;
            if (em->pos.y > y) {
                em->pos.y = y;
                wk->timer2 = 1;
            }
        }
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 2:
        wk->timer = Rnd() % 60 + 60;
        wk->timer2 = 0;
        wk->speed.y = fRand1_1() * PI;
        em->r_no[2]++;
    case 3: {
        float y;

        wk->speed.y += RAD(5.625f);
        wk->speed.y = LIMIT_ANGLE(wk->speed.y);
        em->pos.y += SINF(wk->speed.y) * 3.0f;
        y = wk->water_y + 150.0f;
        if (em->pos.y > y) {
            em->pos.y = em->pos.y * 0.9f + y * 0.1f;
        }
        if (wk->timer2) {
            wk->timer2--;
        } else {
            cParts* parts = em->getPartsPtr(4);
            Vec pos;

            pos.x = parts->world.x;
            pos.y = wk->water_y + 300.0f;
            pos.z = parts->world.z;
            EstSet(NULL, -1, &pos, &em->ang, 0x1F, 5, 0, 0, NULL, NULL);
            wk->timer2 = Rnd() % 60 + 5;
            attr = em->r_no[3] ? 0x41 : 1;
            if (wk->die_type) {
                MotionSetCore(em, &em->motion, EmMotion(em, 27), NULL, 10, attr, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 28), NULL, 10, attr, 0);
            }
        }
        MotionMove(em, NULL);
        break;
    }
    }
}

/* Goes on with a speed that changes by rate each frame. */
static void Em27SpeedMove(cEm27* em, float rate)
{
    EM27_WORK* wk = &em->wk;
    Mtx mat;
    Vec v;
    float y;

    wk->speed.x = (1.0f - rate) * wk->speed.x + rate * wk->to_speed.x;
    wk->speed.y = (1.0f - rate) * wk->speed.y + rate * wk->to_speed.y;
    wk->speed.z = (1.0f - rate) * wk->speed.z + rate * wk->to_speed.z;
    PSMTXRotRad(mat, 'y', em->ang.y);
    PSMTXMultVecSR(mat, &em->wk.speed, &v);
    PSVECAdd(&em->pos, &v, &em->pos);
    y = wk->water_y - 300.0f;
    if (em->pos.y < y) {
        em->pos.y = y;
    }
    if (em->pos.y > wk->water_y) {
        em->pos.y = wk->water_y;
    }
}

/* Its fins go back to their size. */
static void Em27ScaleMove(cEm27* em)
{
    EM27_WORK* wk = &em->wk;
    cParts* parts;

    if (wk->flag & 0x10) {
        return;
    }
    parts = em->getPartsPtr(1);
    parts->sca.x = parts->sca.x * 0.9f + 0.1f;
    parts->sca.y = parts->sca.y * 0.9f + 0.1f;
    parts->sca.z = parts->sca.z * 0.9f + 0.1f;
    parts = em->getPartsPtr(3);
    parts->sca.x = parts->sca.x * 0.9f + 0.1f;
    parts->sca.y = parts->sca.y * 0.9f + 0.1f;
    parts->sca.z = parts->sca.z * 0.9f + 0.1f;
}

/* Others push it away. */
static void Em27HitMove(cEm27* em)
{
    EM27_WORK* wk = &em->wk;
    Vec v;
    float dist;
    float r;

    if (wk->flag & 0x40) {
        return;
    }
    if (!(em->be_flag & BE_TRANS)) {
        return;
    }
    if (em->hp <= 0) {
        return;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* e = EmMgr.at(i);
        float len;

        if (!(e->be_flag & BE_ALIVE)) {
            continue;
        }
        if (!(e->be_flag & BE_MOVE)) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (e->parts == NULL) {
            continue;
        }
        PSVECSubtract(&em->pos, &e->pos, &v);
        dist = v.x * v.x + v.y * v.y + v.z * v.z;
        if (dist > 40000.0f) {
            continue;
        }
        if (dist <= 0.0f) {
            continue;
        }
        len = SQRTF(dist);
        len = len * 0.9f;
        dist = len + 20.0f;
        NORMALIZE(v);
        PSVECScale(&v, &v, dist);
        PSVECAdd(&e->pos, &v, &em->pos);
    }
    PSVECSubtract(&em->pos, &pPL->pos, &v);
    v.y = 0.0f;
    dist = v.x * v.x + v.z * v.z;
    r = pPL->atari_info.d + 100.0f;
    if (dist > r * r) {
        return;
    }
    if (dist <= 0.0f) {
        return;
    }
    dist = r;
    NORMALIZE(v);
    PSVECScale(&v, &v, dist);
    em->pos.x = pPL->pos.x + v.x;
    em->pos.z = pPL->pos.z + v.z;
    PartsWorldPosCalc(em);
}

/* A step of its motion, whose way does not depend on its size. */
static int Em27MotionMove(cEm27* em)
{
    Vec speed;
    Vec ang;
    Vec rate;
    int ret;
    cParts* parts;

    rate.x = 1.0f / em->sca.x;
    rate.y = 1.0f / em->sca.y;
    rate.z = 1.0f / em->sca.z;
    MotionGetSpeed(em, &em->motion, 0, &speed, &ang);
    speed.x *= rate.x;
    speed.y *= rate.y;
    speed.z *= rate.z;
    MotionAddSpeed(em, &em->motion, &speed, &ang);
    ret = MotionMove(em, NULL);
    parts = em->getPartsPtr(0);
    parts->pos.y *= rate.y;
    parts->local_mat[3][1] *= rate.y;
    return ret;
}

/* The water splashes where it comes out and where it falls in. */
static void Em27WaterCk(cEm27* em)
{
    EM27_WORK* wk = &em->wk;
    cParts* parts;
    Vec pos;
    float y;
    u8 se;

    if (wk->flag & 0x80) {
        return;
    }
    if (!(em->be_flag & BE_TRANS)) {
        return;
    }
    y = wk->water_y + 300.0f;
    pos = em->pos;
    pos.y = y;
    parts = em->getPartsPtr(0);
    if (parts->world.y > y && parts->old_world.y < y) {
        AddWaterPower(em->pos, -0.5f);
        EstSet(NULL, -1, &pos, &em->ang, 0x1F, 0, 0, 0, NULL, NULL);
        EstSet(em, -1, NULL, NULL, 0x1F, 4, 0, 0, em, NULL);
        se = (Rnd() & 3) + 4;
        if (pG->r_no == 3) {
            SndCall(8, se, &em->pos, em->id, 0, em);
        }
    }
    if (parts->world.y < y && parts->old_world.y > y) {
        AddWaterPower(em->pos, 0.5f);
        EstSet(NULL, -1, &pos, &em->ang, 0x1F, 1, 0, 0, NULL, NULL);
        se = (Rnd() & 1) + 7;
        if (pG->r_no == 3) {
            SndCall(8, se, &em->pos, em->id, 0, em);
        }
    }
}

/* It jumps only when none of em0f is close to it. */
static bool Em27JumpCk(cEm27* em)
{
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* e = EmMgr.fastAt(i);

        if (!e->isAlive()) {
            continue;
        }
        if (e->id != 0xF) {
            continue;
        }
        if (SQ_DIST_XZ(&em->pos, &e->pos) < 4000000.0f) {
            return false;
        }
    }
    return true;
}

void cEm27::setWaterHeight(float y)
{
    wk.flag |= 0x100;
    wk.water_y = y;
}
