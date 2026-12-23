/* The bats: many at once, hang under the ceiling, fly around the player and bite. */
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em29.h"
#include "at_check.h"
#include "atari.h"
#include "ctrl11.h"
#include "ctrl12.h"
#include "dmg.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_dmg.h"
#include "em_set.h"
#include "espgen42.h"
#include "est.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "pad.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "route.h"
#include "sub.h"

/* The functions of this file in their order; Em29_R1_01 = the state r_no[1] 1. */
void Em29Init(cEm* em);
static void Em29DamageCk(cEm29* em);
static void Em29_R0_Init(cEm29* em);
static void Em29_R0_Move(cEm29* em);
static void Em29_R1_00(cEm29* em);
static void Em29_R1_01(cEm29* em);
static void Em29_R1_02(cEm29* em);
static void Em29_R1_03(cEm29* em);
static void Em29_R1_04(cEm29* em);
static void Em29_R1_05(cEm29* em);
static void Em29_R0_Damage(cEm29* em);
static void Em29_R1_Dm_00(cEm29* em);
static void Em29_R1_Dm_01(cEm29* em);
static void Em29_R1_Dm_02(cEm29* em);
static void Em29_R1_Dm_03(cEm29* em);
static void Em29_R0_Die(cEm29* em);
static void Em29_R1_Die_00(cEm29* em);
static void Em29_R1_Die_01(cEm29* em);
static void Em29_R1_Die_02(cEm29* em);
static void Em29RouteCk(cEm29* em);
static void Em29SpeedMove(cEm29* em, float rate);
static void Em29HitMove(cEm29* em);
static bool Em29LastCk(cEm29* em);
static bool Em29AliveCk(cEm29* em);
static void Em29SeMove(cEm29* em, int attack);
static bool Em29AtkCk(cEm29* em, u32 no);
static void Em29PlDamage(cPlayer* pl);

typedef void (*Em29Func)(cEm29* em);

/* By r_no[0]. */
static Em29Func Em29_R0_tbl[] = { Em29_R0_Init, Em29_R0_Move, Em29_R0_Damage, Em29_R0_Die };

/* By r_no[1]. */
static Em29Func Em29_R1_tbl[] = { Em29_R1_00, Em29_R1_01, Em29_R1_02, Em29_R1_03, Em29_R1_04, Em29_R1_05 };

/* The same after a hit. */
static Em29Func Em29_R1_Dm_tbl[] = { Em29_R1_Dm_00, Em29_R1_Dm_01, Em29_R1_Dm_02, Em29_R1_Dm_03 };

/* The same for its death. */
static Em29Func Em29_R1_Die_tbl[] = { Em29_R1_Die_00, Em29_R1_Die_01, Em29_R1_Die_02 };

static s16 Em29_parts_tbl[] = {
      0,   1,   2,   6,   7,   8,   3,   4,   5,   9,  10,  11,  12,  13,  14,  15,
     16,  17,  18,  19,  20,
};

extern "C" void _prolog()
{
    EmInitFunc = Em29Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em29Init(cEm* em)
{
    em = EmMgr.cknew<cEm29>(em);
    em->motion.state |= 0x2200000;
    em->no_sca_fix = 1;
}

static void Em29DamageCk(cEm29* em)
{
    EM29_WORK* wk = &em->wk;
    u32 state;
    int damage;
    int twice;
    int kill;
    int type;

    state = 0;
    if (wk->flag & 0x40) {
        state = 1;
    }
    if (wk->flag & 0x20) {
        state = 2;
    }
    if ((em->be_flag & BE_TRANS) && em->hp > 0) {
        switch (DmgMgr.hitCheck(&em->pos, NULL)) {
        case DMG_TYPE_2:
        case DMG_TYPE_6:
        case DMG_TYPE_8:
            em->hp = 0;
            Ctrl12CntAdd(wk->ctrl12, CTRL12_ID_CNT_2, 1);
            Ctrl11SetSe(wk->ctrl11, em, 1, 0x1C, 10);
            wk->flag |= 0x80;
            switch (state) {
            case 0:
            default:
                em->r_no[0] = 2;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 1:
                em->r_no[0] = 2;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 2:
                em->r_no[0] = 2;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            return;
        }
    }
    if (em->dmg_info.flag == 0) {
        return;
    }
    if (em->dmg_info.kind == WEP_EGG || em->dmg_info.kind == WEP_EGG_BROWN || em->dmg_info.kind == WEP_EGG_GOLD) {
        return;
    }
    kill = (em->dmg_info.flag & 8) != 0;
    twice = (em->dmg_info.flag & 2) != 0;
    em->dmg_info.flag = 0;
    switch (em->dmg_info.kind) {
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        damage = 9999;
        if (!(em->pl_dist > 16000000.0f)) {
            break;
        }
    case WEP_NONE:
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_KICK:
    case WEP_SPEAR:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_ADA_HK_SNIPER:
    case WEP_WESKER_RUGER:
        damage = (Rnd() & 1) + 999;
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_LAUNCHER:
    case WEP_MAGNUM:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_ENEMY:
    case WEP_EGG:
    case WEP_KNIFE_26:
    case WEP_KLAUSER_BOW:
    case WEP_ADA_HAND_GRE:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
    case WEP_ADA_HAND:
    case WEP_HUNK_HAND:
    case WEP_ROUND_KICK:
    case WEP_WESKER_BLOW:
    case WEP_HUNK_HAND_GRE:
    case WEP_KLAUSER_GRE_LIGHT:
    case WEP_WESKER_GOVERNMENT:
    case WEP_KLAUSER_BLADE:
    default:
        damage = 9999;
        break;
    case WEP_MINE:
        damage = 0;
        break;
    }
    if (twice) {
        damage *= 4;
    }
    if (kill) {
        damage = 9999;
    }
    LifeDownSet2(em, damage, 0, 0);
    if (em->hp > 0) {
        EmDmBloodSet2(em, 0x21, 1, 0, 0, 0);
    }
    SndCall(8, 0xE, &em->pos, em->id, 0, em);
    if (em->hp <= 0) {
        EstSet(NULL, -1, &em->pos, &em->ang, 0x21, 0, 0, 0, NULL, NULL);
        em->setTrans(false);
        Ctrl12CntAdd(wk->ctrl12, CTRL12_ID_CNT_2, 1);
        Em29LastCk(em);
        switch (state) {
        case 0:
        default:
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        case 1:
            em->r_no[0] = 2;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        case 2:
            em->r_no[0] = 2;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
    } else {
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
        switch (state) {
        case 0:
        default:
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        case 1:
            em->r_no[0] = 2;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        case 2:
            em->r_no[0] = 2;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
    }
}

void cEm29::move()
{
    EM29_WORK* w = &wk;

    if (r_no[0]) {
        Em29DamageCk(this);
    }
    if (w->escape_timer) {
        w->escape_timer--;
    }
    if (w->wait_timer) {
        w->wait_timer--;
    }
    w->flag &= ~0x6F;
    Em29RouteCk(this);
    Em29_R0_tbl[r_no[0]](this);
    if (r_no[0] == 0xFF) {
        EmMgr.destroy(this);
        return;
    }
    partsWorldCalc();
    Em29HitMove(this);
    atari_info.move();
    SatMgr.checkAir(this, 0);
    if (hp > 0 && (be_flag & BE_TRANS)) {
        Ctrl12Set(w->ctrl12, CTRL12_ID_3, 2);
    }
    if (!Em29AliveCk(this)) {
        EmSetDie(this);
    }
}

static void Em29_R0_Init(cEm29* em)
{
    em->route_ck = 1;
    EM29_WORK* wk = &em->wk;

    em->ot_kind = 1;
    if (em->modelInit(DataAdr(em->motion_data, 4), DataAdr(em->motion_data, 5)) == 0) {
        em->r_no[0] = 0xFF;
        return;
    }
    em->be_flag &= ~BE_FOOT_SHADOW;
    em->parts_tbl = (s32)Em29_parts_tbl;
    em->hp = 1000;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 300.0f, 300.0f, 300.0f }, 2);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->sca.x = 1.5f;
    em->sca.y = 1.5f;
    em->sca.z = 1.5f;
    em->atari_info.init(0.0f, 0.0f, 0.0f, 250.0f, 100.0f, 100.0f, 100.0f, 1, 0x2800, 10);
    em->atari_info.flag &= ~0x200;
    em->setStatus(EM_STATUS_B);
    YarareInit(em, 0.0f, -30.0f, 0.0f, 100.0f, 60.0f, 5, 1);
    EspDataLoad(DataAdr(em->motion_data, 6), 0x21, ESP_DATALOAD_FLG_0);
    wk->flag = 0;
    wk->escape_timer = 0;
    wk->wait_timer = 180;
    wk->field_0xbc = 0;
    wk->speed.x = 0.0f;
    wk->speed.y = 0.0f;
    wk->speed.z = 0.0f;
    wk->speed_goal.x = 0.0f;
    wk->speed_goal.y = 0.0f;
    wk->speed_goal.z = 0.0f;
    wk->home = em->pos;
    wk->home_ang = em->ang;
    wk->ctrl11 = GetCtrlCtrl11();
    wk->ctrl12 = GetCtrlCtrl12();
    switch (em->set_no) {
    case 0:
    default:
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 1:
        em->r_no[0] = 1;
        em->r_no[1] = 1;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
    em->ang.y = fRand1_1() * PI;
    MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 0, 1, 0);
    MotionMove(em, NULL);
    Em29_R0_Move(em);
}

static void Em29_R0_Move(cEm29* em)
{
    Em29_R1_tbl[em->r_no[1]](em);
}

/* It sits on the ground until the player comes near. */
static void Em29_R1_00(cEm29* em)
{
    EM29_WORK* wk = &em->wk;
    u8 se;

    wk->flag |= 0x20;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 0, 5, (u8)(Rnd() % 20u));
        wk->timer = Rnd() % 30;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->pl_dist < 25000000.0f) {
            if (wk->timer) {
                wk->timer--;
            } else {
                em->r_no[2]++;
            }
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 0, 5, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 4:
        em->pos.y += 400.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 12), NULL, 0, 5, 0);
        MotionMove(em, NULL);
        wk->wait_timer = 180;
        em->r_no[0] = 1;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        wk->speed.x = 0.0f;
        wk->speed.y = 80.0f;
        wk->speed.z = 100.0f;
        break;
    }
    se = (u8)(Rnd() % 6u) + 21;
    Ctrl11SetSe(wk->ctrl11, em, (u8)(Rnd() % 30u) + 60, se, 9);
}

/* It hangs under the ceiling until the player comes near. */
static void Em29_R1_01(cEm29* em)
{
    EM29_WORK* wk = &em->wk;
    u8 se;

    wk->flag |= 0x40;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 8), NULL, 0, 5, (u8)(Rnd() % 20u));
        wk->timer = Rnd() % 30;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->pl_dist < 25000000.0f) {
            if (wk->timer) {
                wk->timer--;
            } else {
                em->r_no[2]++;
            }
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 9), NULL, 0, 5, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            wk->wait_timer = 180;
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            wk->speed.x = 0.0f;
            wk->speed.y = -50.0f;
            wk->speed.z = 100.0f;
        }
        break;
    }
    se = (u8)(Rnd() % 6u) + 21;
    Ctrl11SetSe(wk->ctrl11, em, (u8)(Rnd() % 30u) + 60, se, 9);
}

/* It flies. */
static void Em29_R1_02(cEm29* em)
{
    EM29_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (Rnd() & 1) {
            MotionSetCore(em, &em->motion, EmMotion(em, 11), NULL, 0, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 12), NULL, 0, 5, 0);
        }
        wk->speed_goal.x = 0.0f;
        wk->speed_goal.y = fRand1_1() * 100.0f;
        if (em->pos.y < SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0) + 500.0f) {
            wk->speed_goal.y = fRand0_1() * 50.0f + 50.0f;
        }
        wk->speed_goal.z = fRand1_1() * 30.0f + 120.0f;
        if (!(Rnd() & 1)) {
            wk->escape_timer = 15;
        }
        wk->timer = (Rnd() & 10) + 10;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->goal, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em29SpeedMove(em, 0.1f);
        MotionMove(em, NULL);
        if (Ctrl12CntCk(wk->ctrl12, CTRL12_ID_CNT_2, 10)) {
            em->hp = 0;
            em->r_no[0] = 3;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (wk->timer == 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            wk->timer--;
            if (wk->goal_ang_abs > RAD(90.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    Em29SeMove(em, 0);
}

/* It turns around. */
static void Em29_R1_03(cEm29* em)
{
    EM29_WORK* wk = &em->wk;
    void* mot;

    switch (em->r_no[2]) {
    case 0:
        if (wk->goal_ang_abs > RAD(120.0f)) {
            mot = EmMotion(em, 15);
        } else if (wk->goal_ang < 0.0f) {
            mot = EmMotion(em, 14);
        } else {
            mot = EmMotion(em, 13);
        }
        MotionSetCore(em, &em->motion, mot, NULL, 0, 1, 0);
        wk->speed_goal.x = 0.0f;
        wk->speed_goal.y = fRand1_1() * 100.0f;
        if (em->pos.y < SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0) + 500.0f) {
            wk->speed_goal.y = fRand0_1() * 50.0f + 50.0f;
        }
        wk->speed_goal.z = fRand1_1() * 40.0f + 80.0f;
        em->r_no[2]++;
    case 1:
        Em29SpeedMove(em, 0.5f);
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        if (Ctrl12CntCk(wk->ctrl12, CTRL12_ID_CNT_2, 10)) {
            em->hp = 0;
            em->r_no[0] = 3;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em29SeMove(em, 0);
}

/* It bites. */
static void Em29_R1_04(cEm29* em)
{
    EM29_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 18), EmMotion(em, 25), 5, 1, 0);
        wk->escape_timer = 0;
        wk->hit = 0;
        wk->speed_goal.x = 0.0f;
        wk->speed_goal.y = 0.0f;
        wk->speed_goal.z = 0.0f;
        wk->timer = 5;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &wk->goal, em->ang.y, RAD(5.625f));
        }
        Em29SpeedMove(em, 0.3f);
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if ((em->motion.seq_flag & 1) && wk->hit == 0 && Em29AtkCk(em, 0)) {
            Ctrl12Set(wk->ctrl12, CTRL12_ID_2, 60);
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 19), NULL, 0, 1, 0);
        wk->escape_timer = 0;
        wk->hit = 0;
        wk->speed_goal.x = 0.0f;
        wk->speed_goal.y = fRand1_1() * 100.0f;
        wk->speed_goal.z = 130.0f;
        em->r_no[2]++;
    case 3:
        Em29SpeedMove(em, 0.5f);
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em29SeMove(em, 0);
}

/* It flies around the player with the others and bites him. */
static void Em29_R1_05(cEm29* em)
{
    EM29_WORK* wk = &em->wk;
    float height;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 12), NULL, 2, 5, 0);
        wk->speed_goal.x = 0.0f;
        wk->speed_goal.z = fRand1_1() * 25.0f + 150.0f;
        wk->speed_goal.y = fRand1_1() * 100.0f;
        if (em->pos.y > 1800.0f) {
            wk->speed_goal.y = fRand0_1() * -100.0f;
        }
        if (em->pos.y < 800.0f) {
            wk->speed_goal.y = fRand0_1() * 100.0f;
        }
        wk->timer = Rnd() % 10 + 10;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->goal, em->ang.y, RAD(18.0f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em29SpeedMove(em, 0.1f);
        MotionMove(em, NULL);
        height = em->pos.y - (pPL->pos.y + 1300.0f);
        height = ABSF(height);
        if (wk->goal_ang_abs < RAD(22.5f) && wk->goal_dist < 360000.0f && height < 400.0f && wk->escape_timer == 0) {
            em->r_no[2]++;
        } else if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[2] = 0;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 20), NULL, 2, 5, 0);
        wk->speed_goal.x = 0.0f;
        wk->speed_goal.z = 0.0f;
        wk->speed_goal.y = fRand1_1() * 3.0f;
        if (em->pos.y < 1000.0f) {
            wk->speed_goal.y = fRand0_1() * 10.0f;
        }
        wk->escape_timer = 0;
        wk->timer = Rnd() % 20 + 20;
        if (pG->pl_life > 0) {
            LifeDownSet2(pPL, 20, 0, 0);
            if (!(Rnd() & 1)) {
                EmPlBloodSet(em, &GetPartsAddr(em->parts, 2)->world, 1, 0xFF, 0xFF);
                VibSetData(DataAdr(pG->core_data, 7), 10, 1);
            }
            if (pG->pl_life <= 0) {
                PlSetDamage(0, 0, 0);
            }
        }
        em->r_no[2]++;
    case 3:
        em->ang.y += Muku(&em->pos, &wk->goal, em->ang.y, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em29SpeedMove(em, 0.5f);
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
            if (wk->goal_dist > 640000.0f) {
                em->r_no[2] = 0;
                wk->escape_timer = 15;
            }
        } else {
            em->r_no[2] = 0;
            wk->escape_timer = 15;
        }
        break;
    }
    if (!Ctrl12Ck(wk->ctrl12, CTRL12_ID_2) || pG->pl_life <= 0) {
        wk->escape_timer = 30;
        wk->wait_timer = 180;
        em->r_no[0] = 1;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em29SeMove(em, 1);
}

static void Em29_R0_Damage(cEm29* em)
{
    em->wk.flag |= 8;
    Em29_R1_Dm_tbl[em->r_no[1]](em);
}

/* It falls down out of the air. */
static void Em29_R1_Dm_00(cEm29* em)
{
    EM29_WORK* wk = &em->wk;
    Vec from;
    Vec hit;
    u32 attr;

    switch (em->r_no[2]) {
    case 0:
        em->r_no[3] = Rnd() & 1;
        attr = em->r_no[3] ? 0x41 : 1;
        MotionSetCore(em, &em->motion, EmMotion(em, 21), NULL, 3, attr, 0);
        wk->gravity = fRand0_1() * 10.0f + 3.0f;
        wk->speed.x = 0.0f;
        wk->speed.y = 0.0f;
        wk->speed.z = 0.0f;
        em->r_no[2]++;
    case 1:
        wk->speed.y -= wk->gravity;
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        from.x = em->pos.x;
        from.y = em->old_pos.y;
        from.z = em->pos.z;
        if (SatMgr.hitCheck(from, em->pos, &hit, NULL, 0, 0)) {
            em->pos.y = hit.y;
            MotionMove(em, NULL);
            em->r_no[2] = 4;
        } else if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        attr = em->r_no[3] ? 0x41 : 1;
        MotionSetCore(em, &em->motion, EmMotion(em, 22), NULL, 3, attr, 0);
        wk->turn = fRand0_1() * RAD(18.0f) + RAD(18.0f);
        if (Rnd() & 1) {
            wk->turn = -wk->turn;
        }
        em->r_no[2]++;
    case 3:
        em->ang.y += wk->turn;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        wk->speed.y -= wk->gravity;
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        from.x = em->pos.x;
        from.y = em->old_pos.y;
        from.z = em->pos.z;
        if (SatMgr.hitCheck(from, em->pos, &hit, NULL, 0, 0)) {
            em->pos.y = hit.y;
            MotionMove(em, NULL);
            em->r_no[2] = 4;
        } else {
            MotionMove(em, NULL);
        }
        break;
    case 4:
        attr = em->r_no[3] ? 0x41 : 1;
        MotionSetCore(em, &em->motion, EmMotion(em, 23), NULL, 3, attr, 0);
        if (em->be_flag & BE_TRANS) {
            SndCall(8, 0xF, &em->pos, em->id, 0, em);
        }
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 2;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

/* It falls down from the ceiling. */
static void Em29_R1_Dm_01(cEm29* em)
{
    EM29_WORK* wk = &em->wk;
    Vec from;
    Vec hit;
    u32 attr;

    switch (em->r_no[2]) {
    case 0:
        em->r_no[3] = Rnd() & 1;
        wk->speed.x = 0.0f;
        wk->speed.y = 0.0f;
        wk->speed.z = 0.0f;
        attr = em->r_no[3] ? 0x41 : 1;
        MotionSetCore(em, &em->motion, EmMotion(em, 22), NULL, 3, attr, 0);
        wk->gravity = fRand0_1() * 10.0f + 3.0f;
        wk->turn = fRand0_1() * RAD(18.0f) + RAD(18.0f);
        if (Rnd() & 1) {
            wk->turn = -wk->turn;
        }
        em->r_no[2]++;
    case 1:
        em->ang.y += wk->turn;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        wk->speed.y -= wk->gravity;
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        from.x = em->pos.x;
        from.y = em->old_pos.y;
        from.z = em->pos.z;
        if (SatMgr.hitCheck(from, em->pos, &hit, NULL, 0, 0)) {
            em->pos.y = hit.y;
            MotionMove(em, NULL);
            em->r_no[2]++;
        } else {
            MotionMove(em, NULL);
        }
        break;
    case 2:
        attr = em->r_no[3] ? 0x41 : 1;
        MotionSetCore(em, &em->motion, EmMotion(em, 23), NULL, 3, attr, 0);
        if (em->be_flag & BE_TRANS) {
            SndCall(8, 0xF, &em->pos, em->id, 0, em);
        }
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 2;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

/* It is hit on the ground. */
static void Em29_R1_Dm_02(cEm29* em)
{
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 17), NULL, 3, 1, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 2;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

/* It gets up. */
static void Em29_R1_Dm_03(cEm29* em)
{
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 16), NULL, 3, 1, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em29_R0_Die(cEm29* em)
{
    em->route_ck = 0;
    em->motion.state &= ~0x2000000;
    em->wk.flag |= 8;
    Em29_R1_Die_tbl[em->r_no[1]](em);
}

/* It fades away on the ground. */
static void Em29_R1_Die_00(cEm29* em)
{
    EM29_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->atari_info.flag &= ~0x100;
        wk->timer = Rnd() % 30 + 30;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            em->alpha -= 0.02f;
            if (em->alpha < 0.0f) {
                em->alpha = 0.0f;
                em->setTrans(false);
                if (Em29AliveCk(em) && !(wk->flag & 0x80)) {
                    em->r_no[0] = 3;
                    em->r_no[1] = 1;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[2]++;
                }
            }
        }
        break;
    }
}

/* It comes again where it began. */
static void Em29_R1_Die_01(cEm29* em)
{
    EM29_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->pos = wk->home;
        em->ang = wk->home_ang;
        em->old_pos = em->pos;
        em->motion.state &= ~0x40000000;
        MotionSetCore(em, &em->motion, EmMotion(em, 12), NULL, 0, 1, 0);
        MotionMove(em, NULL);
        PartsWorldPosCalc(em);
        for (cParts* parts = em->parts; parts; parts = parts->next_parts) {
            parts->old_world = parts->world;
            parts->older_world = parts->old_world;
        }
        em->hp = 1000;
        em->atari_info.flag |= 0x100;
        em->alpha = 0.0f;
        em->be_flag |= BE_TRANS;
        em->r_no[2]++;
    case 1:
        em->alpha += 0.1f;
        if (em->alpha > 1.0f) {
            em->alpha = 1.0f;
            wk->speed.x = 0.0f;
            wk->speed.y = 0.0f;
            wk->speed.z = 0.0f;
            wk->speed_goal.x = 0.0f;
            wk->speed_goal.y = 0.0f;
            wk->speed_goal.z = 0.0f;
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* It flies away when enough of them are dead. */
static void Em29_R1_Die_02(cEm29* em)
{
    EM29_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 12), NULL, 0, 5, 0);
        wk->speed_goal.z = fRand1_1() * 25.0f + 75.0f;
        wk->speed_goal.x = 0.0f;
        wk->speed_goal.y = fRand1_1() * 100.0f;
        if (em->pos.y < 1600.0f) {
            wk->speed_goal.y = fRand0_1() * 50.0f + 50.0f;
        }
        wk->escape_timer = 100;
        wk->timer = (Rnd() & 10) + 10;
        em->hp = 0;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->goal, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em29SpeedMove(em, 0.1f);
        MotionMove(em, NULL);
        em->alpha -= 0.1f;
        if (em->alpha < 0.0f) {
            em->alpha = 0.0f;
            em->setTrans(false);
            em->r_no[2]++;
        }
        break;
    }
}

/* Looks for the way to the player, or home when it is too far from there. */
static void Em29RouteCk(cEm29* em)
{
    EM29_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if (wk->flag & 0x20) {
        return;
    }
    if (wk->flag & 0x40) {
        return;
    }
    if (RouteCkTiming(em)) {
        return;
    }
    if (RouteCkToPos(em, &pPL->pos, &wk->route_pos, 0, NULL)) {
        wk->flag |= 1;
    }
    wk->route_ang = Muku(&em->pos, &wk->route_pos, em->ang.y, PI);
    wk->route_ang_abs = ABSF(wk->route_ang);
    if (em->r_no[0] == 0) {
        wk->route_ang = 0.0f;
        wk->route_ang_abs = 0.0f;
        em->pl_dist = 100000000.0f;
    }
    wk->goal = wk->route_pos;
    wk->goal_ang = wk->route_ang;
    wk->goal_ang_abs = wk->route_ang_abs;
    wk->goal_dist = em->pl_dist;
    wk->target = pPL;
    if (SQ_DIST_XZ(&em->pos, &wk->home) > em->guard_r * em->guard_r) {
        RouteCkToPos(em, &wk->home, &wk->goal, 0, NULL);
        wk->goal_ang = Muku(&em->pos, &wk->goal, em->ang.y, PI);
        wk->goal_ang_abs = ABSF(wk->goal_ang);
        wk->goal_dist = SQ_DIST_XZ(&em->pos, &wk->home);
    }
    if ((wk->flag & 0x10) == 0 && em->pl_dist < 360000.0f) {
        wk->escape_timer = 45;
    }
    wk->flag &= ~0x10;
    if (wk->escape_timer) {
        RouteCkEscEm(em, wk->target, &wk->goal);
    }
}

static void Em29SpeedMove(cEm29* em, float rate)
{
    EM29_WORK* wk = &em->wk;
    float old = 1.0f - rate;
    float floor;
    Mtx mat;
    Vec v;

    wk->speed.x = old * wk->speed.x + rate * wk->speed_goal.x;
    wk->speed.y = old * wk->speed.y + rate * wk->speed_goal.y;
    wk->speed.z = old * wk->speed.z + rate * wk->speed_goal.z;
    PSMTXRotRad(mat, 'y', em->ang.y);
    PSMTXMultVecSR(mat, &wk->speed, &v);
    PSVECAdd(&em->pos, &v, &em->pos);
    floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
    if (em->pos.y > floor + 2500.0f) {
        em->pos.y = floor + 2500.0f;
    }
    if (em->pos.y < floor + 100.0f) {
        em->pos.y = floor + 100.0f;
    }
}

/* Keeps it out of the others and out of the player. */
static void Em29HitMove(cEm29* em)
{
    Vec v;
    float dist;

    if (em->hp <= 0) {
        return;
    }
    if (!(em->be_flag & BE_TRANS)) {
        return;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* e = EmMgr.at(i);

        if (!(e->be_flag & BE_ALIVE)) {
            continue;
        }
        if (!(e->be_flag & BE_MOVE)) {
            continue;
        }
        if (e->id != 0x29) {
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
        dist = SQRTF(dist) * 0.9f;
        dist += 20.0f;
        NORMALIZE(v);
        PSVECScale(&v, &v, dist);
        PSVECAdd(&e->pos, &v, &em->pos);
        if (em->pos.y < 0.0f) {
            em->pos.y = 0.0f;
        }
    }
    if (em->pos.y > pPL->pos.y + 1600.0f) {
        return;
    }
    if (em->pos.y < pPL->pos.y - 200.0f) {
        return;
    }
    PSVECSubtract(&em->pos, &pPL->pos, &v);
    v.y = 0.0f;
    dist = v.x * v.x + v.z * v.z;
    float len = pPL->atari_info.d + 100.0f;
    if (dist > len * len) {
        return;
    }
    if (dist <= 0.0f) {
        return;
    }
    dist = len;
    NORMALIZE(v);
    PSVECScale(&v, &v, dist);
    em->pos.x = pPL->pos.x + v.x;
    em->pos.z = pPL->pos.z + v.z;
}

/* Is it the last one? */
static bool Em29LastCk(cEm29* em)
{
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* e = EmMgr.at(i);

        if (!(e->be_flag & BE_ALIVE)) {
            continue;
        }
        if (!(e->be_flag & BE_MOVE)) {
            continue;
        }
        if (e->id != 0x29) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (!(e->be_flag & BE_TRANS)) {
            continue;
        }
        if (e->parts == NULL) {
            continue;
        }
        if (e == em) {
            continue;
        }
        return false;
    }
    return true;
}

/* Is one of them still alive? */
static bool Em29AliveCk(cEm29* em)
{
    if (Ctrl12CntCk(em->wk.ctrl12, CTRL12_ID_CNT_2, 10)) {
        return false;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* e = EmMgr.at(i);

        if (!(e->be_flag & BE_ALIVE)) {
            continue;
        }
        if (!(e->be_flag & BE_MOVE)) {
            continue;
        }
        if (e->id != 0x29) {
            continue;
        }
        if (e->parts == NULL) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        return true;
    }
    return false;
}

/* The sounds of its wings and its voice. */
static void Em29SeMove(cEm29* em, int attack)
{
    EM29_WORK* wk = &em->wk;
    u8 se;

    if (attack) {
        se = (Rnd() & 1) + 4;
        Ctrl11SetSe(wk->ctrl11, em, (u8)(Rnd() % 3u) + 4, se, 8);
        se = Rnd() % 5 + 16;
        Ctrl11SetSe(wk->ctrl11, em, (u8)(Rnd() % 10u) + 20, se, 9);
    } else {
        se = (Rnd() & 7) + 6;
        Ctrl11SetSe(wk->ctrl11, em, (Rnd() & 7) | 4, se, 8);
        se = Rnd() % 6 + 21;
        Ctrl11SetSe(wk->ctrl11, em, (u8)(Rnd() % 10u) + 20, se, 9);
    }
}

static ATK_INFO Em29_atk[] = {
    { 350.0f, 8, 10, 1, 10 },
};

static bool Em29AtkCk(cEm29* em, u32 no)
{
    EM29_WORK* wk = &em->wk;
    ATK_INFO* atk = &Em29_atk[no];
    cParts* parts = GetPartsAddr(em->parts, 2);
    int hit = EmAtkHitCk(atk, &parts->world, &parts->older_world, 0);

    if (hit) {
        if (hit & 1) {
            EmPlBloodSet(em, &parts->world, 1, 0xFF, 0xFF);
            wk->hit = 1;
            pPL->motion_data = em->motion_data;
            SetPlDamage(em, Em29PlDamage);
        }
        if (hit & 2) {
            EmSubBloodSet(em, &parts->world, 1, 0xFF, 0xFF);
            wk->hit = 1;
        }
        VibSetData(DataAdr(pG->core_data, 7), 7, 1);
        return true;
    }
    return false;
}

/* The player is bitten. */
static void Em29PlDamage(cPlayer* pl)
{
    pl->dmg_info.set(0, 10);
    pl->motion_data = pPL->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 24), NULL, 3, 5, 0);
        PlSetDamageSe(0);
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}
