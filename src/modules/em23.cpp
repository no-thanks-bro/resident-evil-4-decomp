/* The crow: sits, takes off when somebody comes near, flies around. */
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em23.h"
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
#include "light.h"
#include "math.h"
#include "model.h"
#include "motion.h"
#include "new.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sub.h"

/* The functions of this file in their order; Em23_R1_01 = the state r_no[1] 1. */
void Em23Init(cEm* em);
static void Em23DamageCk(cEm23* em);
static void Em23_R0_Init(cEm23* em);
static void Em23_R0_Move(cEm23* em);
static void Em23_R1_00(cEm23* em);
static void Em23_R1_01(cEm23* em);
static void Em23_R1_02(cEm23* em);
static void Em23_R1_03(cEm23* em);
static void Em23_R1_04(cEm23* em);
static void Em23_R1_05(cEm23* em);
static void Em23_R1_06(cEm23* em);
static void Em23_R1_07(cEm23* em);
static void Em23_R0_Damage(cEm23* em);
static void Em23_R1_Dm_00(cEm23* em);
static void Em23_R0_Die(cEm23* em);
static void Em23_R1_Die_00(cEm23* em);
static bool Em23SpeedMove(cEm23* em, float ang);
static void Em23WingSet(cEm23* em, u32 type);

typedef void (*Em23Func)(cEm23* em);

/* By r_no[0]. */
static Em23Func Em23_R0_tbl[] = { Em23_R0_Init, Em23_R0_Move, Em23_R0_Damage, Em23_R0_Die };

/* By r_no[1]. */
static Em23Func Em23_R1_tbl[] = { Em23_R1_00, Em23_R1_01, Em23_R1_02, Em23_R1_03, Em23_R1_04, Em23_R1_05, Em23_R1_06, Em23_R1_07 };

/* The same after a hit. */
static Em23Func Em23_R1_Dm_tbl[] = { Em23_R1_Dm_00 };

/* The same for its death. */
static Em23Func Em23_R1_Die_tbl[] = { Em23_R1_Die_00 };

static s16 Em23_parts_tbl[] = {
      0,   1,   2,   3,   4,   5,  10,  11,  12,  13,   6,   7,   8,   9,  14,  15,
     17,  16,  21,  22,  23,  18,  19,  20,  24,  25,  26,  27,  28,  29,  30,  31,
     32,  33,  34,  35,  36,  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,
     48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,  63,
     64,  65,  66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,
};

extern "C" void _prolog()
{
    EmInitFunc = Em23Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em23Init(cEm* em)
{
    em = EmMgr.cknew<cEm23>(em);
    em->motion.state |= 0x2200000;
    em->no_sca_fix = 1;
}

static void Em23DamageCk(cEm23* em)
{
    EM23_WORK* wk = &em->wk;
    int near;
    int damage;

    if (em->hp > 0) {
        switch (DmgMgr.hitCheck(&em->pos, NULL)) {
        case DMG_TYPE_FIRE:
        case DMG_TYPE_FIRE_4:
        case DMG_TYPE_FIRE_5:
        case DMG_TYPE_FIRE_7:
            em->hp = 0;
            EmSetDie(em);
            EmReserveDropItem(em);
            wk->flag |= 4;
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (em->dmg_info.flag) {
        em->dmg_info.flag = 0;
        near = 0;
        if (em->dmg_info.yarare->dist2 < 36000000.0f) {
            near = 1;
        }
        switch (em->dmg_info.kind) {
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_RIOT_GUN:
            if (!near) {
                damage = (u8)(Rnd() % 200) + 900;
                break;
            }
        case WEP_FN57:
        case WEP_MAUSER:
        case WEP_XD9:
        case WEP_CIVILIAN:
        case WEP_GOVERNMENT:
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
        case WEP_TOMPSON:
        case WEP_LAUNCHER:
        case WEP_MAGNUM:
        case WEP_VP70:
        case WEP_BLAST:
        case WEP_HAND_GRE:
        case WEP_KICK:
        case WEP_SPEAR:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
        case WEP_ENEMY:
        case WEP_KNIFE_26:
        case WEP_KLAUSER_MACHINEGUN:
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
        case WEP_NONE:
        case WEP_RUGER:
        case WEP_MACHINEGUN:
        case WEP_KNIFE:
            damage = (u8)(Rnd() % 200) + 900;
            break;
        case WEP_MINE:
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            damage = 0;
            break;
        }
        LifeDownSet(em, damage, 0);
        switch (em->dmg_info.kind) {
        default:
            EmDmBloodSet2(em, 0x1B, 0, 0, 0, 0);
        case WEP_GRE_LIGHT:
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
        case WEP_KLAUSER_GRE_LIGHT:
            EmDmBloodSet2(em, 0x1B, 1, 0, 0, 0);
            SndCall(8, 0xF, &em->pos, em->id, 0, em);
            break;
        }
        em->r_no[0] = 2;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

void cEm23::move()
{
    cEm23* em = this;
    EM23_WORK* wk = &em->wk;
    Vec old;

    Em23DamageCk(em);
    wk->flag &= ~1;
    if (wk->wall_timer) {
        wk->wall_timer--;
    }
    if (wk->wait_timer) {
        wk->wait_timer--;
    }
    Em23_R0_tbl[em->r_no[0]](em);
    if (em->r_no[0] == 0xFF) {
        EmMgr.destroy(em);
        return;
    }
    em->partsWorldCalc();
    old = em->pos;
    EmAtCheck(em);
    em->atari_info.move();
    SatMgr.checkAir(em, 0x100000);
    PartsWorldPosCalc(em);
    partsFixAdjust();
    PartsWorldPosCalc(this);
    if (old.x != em->pos.x || old.z != em->pos.z) {
        wk->wall_timer = 10;
        wk->flag |= 2;
    } else {
        wk->flag &= ~2;
    }
    if ((em->motion.seq_flag & 0x80) && em->pos.y - pPL->pos.y < 3000.0f) {
        SndCall(8, 0xB, &em->pos, em->id, 0, em);
    }
}

static void Em23_R0_Init(cEm23* em)
{
    EM23_WORK* wk = &em->wk;
    float scale;

    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 2);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->atari_info.init(0.0f, -100.0f, 0.0f, 350.0f, 150.0f, 150.0f, 200.0f, 1, 0x2000, 10);
    em->setStatus(EM_STATUS_1);
    em->setStatus(EM_STATUS_B);
    EspDataLoad(DataAdr(em->motion_data, 4), 0x1B, ESP_DATALOAD_FLG_0);
    em->parts_tbl = (s32)Em23_parts_tbl;
    YarareInit(em, 0.0f, -100.0f, 0.0f, 250.0f, 200.0f, 1, 1);
    if (em->modelInit(DataAdr(em->motion_data, 5), DataAdr(em->motion_data, 8)) == 0) {
        em->r_no[0] = 0xFF;
        return;
    }
    em->be_flag &= ~BE_FOOT_SHADOW;
    scale = fRand1_1() * 0.1f + 1.0f;
    em->sca.x = scale;
    em->sca.y = scale;
    em->sca.z = scale;
    wk->wing = NULL;
    wk->wing_type = 0xFF;
    Em23WingSet(em, 1);
    wk->flag = 0;
    wk->speed.x = 0.0f;
    wk->speed.y = 0.0f;
    wk->speed.z = 0.0f;
    wk->wall_timer = 0;
    wk->field_0x30 = 0;
    wk->field_0x34 = 0;
    wk->field_0x4c = 100000000.0f;
    wk->target = NULL;
    wk->wait_timer = Rnd() % 300 + 150;
    wk->height = (u8)(em->list_no % 5) * 1000.0f + 8000.0f;
    if (pG->room_no == 0x30A) {
        wk->height = (u8)(em->list_no % 5) * 2000.0f + 20000.0f;
    }
    wk->ctrl11 = GetCtrlCtrl11();
    wk->ctrl12 = GetCtrlCtrl12();
    switch (em->set_no) {
    case 0:
    default:
        em->r_no[0] = 1;
        em->r_no[1] = 1;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 1:
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
    MotionSetCore(em, &em->motion, EmMotion(em, 9), NULL, 0, 5, 0);
    MotionMove(em, NULL);
    Em23_R0_Move(em);
}

static void Em23_R0_Move(cEm23* em)
{
    Em23_R1_tbl[em->r_no[1]](em);
}

/* It sits and takes off when somebody comes near. */
static void Em23_R1_00(cEm23* em)
{
    EM23_WORK* wk = &em->wk;
    void* mot;
    void* seq;
    u8 no;

    switch (em->r_no[2]) {
    case 0:
        switch (Rnd() & 3) {
        case 0:
        default:
            mot = EmMotion(em, 9);
            seq = NULL;
            break;
        case 1:
            mot = EmMotion(em, 10);
            seq = NULL;
            break;
        case 2:
            mot = EmMotion(em, 11);
            seq = EmMotion(em, 28);
            break;
        case 3:
            mot = EmMotion(em, 12);
            seq = EmMotion(em, 29);
            break;
        }
        MotionSetCore(em, &em->motion, mot, seq, 5, 5, 0);
        em->hp = 1;
        Em23WingSet(em, 1);
        em->r_no[2]++;
    case 1:
        em->partsFixMemory(20);
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
        }
        if (em->pl_dist < 25000000.0f || (STA_CK(STATUS_FLAG_08) && em->pl_dist < 100000000.0f)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        no = em->list_no % 5;
        switch (no) {
        case 0:
        default:
            seq = EmMotion(em, 36);
            break;
        case 1:
            seq = EmMotion(em, 37);
            break;
        case 2:
            seq = EmMotion(em, 38);
            break;
        case 3:
            seq = EmMotion(em, 39);
            break;
        case 4:
            seq = EmMotion(em, 40);
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 14), seq, 5, 1, 0);
        wk->speed.x = 0.0f;
        wk->speed.y = 0.0f;
        wk->speed.z = 0.0f;
        wk->wait_timer = Rnd() % 300 + 150;
        wk->goal = em->ang.y + fRand1_1() * RAD(90.0f);
        wk->goal = LIMIT_ANGLE(wk->goal);
        wk->timer = 7;
        em->r_no[2]++;
    case 3:
        if (em->motion.seq_flag & 1) {
            Em23WingSet(em, 0);
            Ctrl11SetSe(wk->ctrl11, em, 10, 10, 11);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            wk->speed.x = 0.0f;
            wk->speed.y = 20.0f;
            wk->speed.z = 30.0f;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 35), 5, 5, 0);
        em->atari_info.off();
        wk->timer = 20;
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            if (wk->timer) {
                wk->timer--;
            } else {
                em->atari_info.on();
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    if (em->r_no[2] >= 4) {
        wk->speed.z += 10.0f;
        if (wk->speed.z > 150.0f) {
            wk->speed.z = 150.0f;
        }
        if (em->pos.y < pPL->pos.y + wk->height) {
            wk->speed.y += 10.0f;
            if (wk->speed.y > 50.0f) {
                wk->speed.y = 50.0f;
            }
        } else {
            wk->speed.y -= 10.0f;
            if (wk->speed.y < 0.0f) {
                wk->speed.y = 0.0f;
            }
        }
        Em23SpeedMove(em, em->ang.y);
    }
}

/* It sits. */
static void Em23_R1_01(cEm23* em)
{
    void* mot;
    void* seq;

    switch (em->r_no[2]) {
    case 0:
        switch (Rnd() & 3) {
        case 0:
        default:
            mot = EmMotion(em, 9);
            seq = NULL;
            break;
        case 1:
            mot = EmMotion(em, 10);
            seq = NULL;
            break;
        case 2:
            mot = EmMotion(em, 11);
            seq = EmMotion(em, 28);
            break;
        case 3:
            mot = EmMotion(em, 12);
            seq = EmMotion(em, 29);
            break;
        }
        MotionSetCore(em, &em->motion, mot, seq, 5, 5, 0);
        Em23WingSet(em, 1);
        em->r_no[2]++;
    case 1:
        em->partsFixMemory(20);
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
        }
        if (em->pl_dist < 25000000.0f || (STA_CK(STATUS_FLAG_08) && em->pl_dist < 100000000.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* It takes off. */
static void Em23_R1_02(cEm23* em)
{
    EM23_WORK* wk = &em->wk;
    void* seq;
    u8 no;

    switch (em->r_no[2]) {
    case 0:
        no = em->list_no % 5;
        switch (no) {
        case 0:
        default:
            seq = EmMotion(em, 36);
            break;
        case 1:
            seq = EmMotion(em, 37);
            break;
        case 2:
            seq = EmMotion(em, 38);
            break;
        case 3:
            seq = EmMotion(em, 39);
            break;
        case 4:
            seq = EmMotion(em, 40);
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 14), seq, 5, 1, 0);
        wk->speed.x = 0.0f;
        wk->speed.y = 0.0f;
        wk->speed.z = 0.0f;
        wk->wait_timer = Rnd() % 300 + 150;
        wk->goal = em->ang.y + fRand1_1() * RAD(90.0f);
        wk->goal = LIMIT_ANGLE(wk->goal);
        wk->timer = 7;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku2(em->ang.y, wk->goal, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (em->motion.seq_flag & 1) {
            Em23WingSet(em, 0);
            Ctrl11SetSe(wk->ctrl11, em, 10, 10, 11);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            wk->speed.x = 0.0f;
            wk->speed.y = 20.0f;
            wk->speed.z = 30.0f;
        }
        break;
    }
}

/* It takes off in another way. */
static void Em23_R1_03(cEm23* em)
{
    EM23_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 15), NULL, 5, 1, 0);
        wk->speed.x = 0.0f;
        wk->speed.y = 0.0f;
        wk->speed.z = 0.0f;
        wk->wait_timer = Rnd() % 300 + 150;
        wk->timer = 7;
        wk->goal = em->ang.y + fRand1_1() * RAD(90.0f);
        wk->goal = LIMIT_ANGLE(wk->goal);
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku2(em->ang.y, wk->goal, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (em->motion.seq_flag & 1) {
            Em23WingSet(em, 0);
            Ctrl11SetSe(wk->ctrl11, em, 10, 10, 11);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            wk->speed.x = 0.0f;
            wk->speed.y = 20.0f;
            wk->speed.z = 30.0f;
        }
        break;
    }
}

/* It flies around. */
static void Em23_R1_04(cEm23* em)
{
    EM23_WORK* wk = &em->wk;
    float rate;

    switch (em->r_no[2]) {
    case 0:
        switch (em->r_no[3]) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 35), 5, 5, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 34), 5, 5, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 33), 5, 5, 0);
            break;
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 32), 5, 5, 0);
            break;
        case 4:
            MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 31), 5, 5, 0);
            break;
        case 5:
            MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 30), 5, 5, 0);
            break;
        case 6:
            if (Rnd() & 1) {
                MotionSetCore(em, &em->motion, EmMotion(em, 23), NULL, 5, 5, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 30), 5, 5, 0);
            }
            break;
        }
        wk->timer = 5;
        wk->turn_timer = Rnd() % 120 + 120;
        wk->turn_type = Rnd() & 1;
        em->r_no[2]++;
    case 1:
        if (wk->turn_timer) {
            wk->turn_timer--;
            if (wk->turn_timer == 0) {
                wk->turn_type ^= 1;
                wk->turn_timer = Rnd() % 120 + 120;
            }
        }
        if (wk->turn_type) {
            rate = RAD(0.703125f);
        } else {
            rate = RAD(1.0f);
        }
        if (wk->wall_timer) {
            rate = RAD(5.625f);
        }
        if (pG->room_no == 0x30A && em->pos.y < pPL->pos.y + wk->height) {
            if (em->list_no & 1) {
                rate = RAD(1.40625f);
            } else {
                rate = -RAD(1.40625f);
            }
            em->ang.y += rate;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        } else {
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, rate);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->timer) {
                wk->timer--;
            } else {
                em->r_no[3]++;
                if (em->r_no[3] >= 6) {
                    em->r_no[3] = 5;
                }
                em->r_no[2] = 0;
            }
        }
        break;
    }
    wk->speed.z += 10.0f;
    if (wk->speed.z > 150.0f) {
        wk->speed.z = 150.0f;
    }
    if (em->pos.y < pPL->pos.y + wk->height) {
        wk->speed.y += 10.0f;
        if (wk->speed.y > 50.0f) {
            wk->speed.y = 50.0f;
        }
    } else {
        wk->speed.y -= 10.0f;
        if (wk->speed.y < 0.0f) {
            wk->speed.y = 0.0f;
        }
    }
    Em23SpeedMove(em, em->ang.y);
}

/* It flies to its target and lands on it. */
static void Em23_R1_05(cEm23* em)
{
    EM23_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 35), 5, 5, 0);
        em->r_no[2]++;
    case 1:
        if (wk->target) {
            em->ang.y += Muku(&em->pos, &wk->target->pos, em->ang.y, RAD(2.8125f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        MotionMove(em, NULL);
        if (wk->target && SQ_DIST_XZ(&em->pos, &wk->target->pos) < 9000000.0f) {
            em->r_no[2]++;
            break;
        }
        wk->speed.z += 10.0f;
        if (wk->speed.z > 150.0f) {
            wk->speed.z = 150.0f;
        }
        if (em->pos.y < pPL->pos.y + 7000.0f) {
            wk->speed.y += 10.0f;
            if (wk->speed.y > 50.0f) {
                wk->speed.y = 50.0f;
            }
        } else {
            wk->speed.y -= 10.0f;
            if (wk->speed.y < 0.0f) {
                wk->speed.y = 0.0f;
            }
        }
        Em23SpeedMove(em, em->ang.y);
        break;
    case 2:
        em->r_no[2]++;
    case 3:
        if (wk->target) {
            em->ang.y += Muku(&em->pos, &wk->target->pos, em->ang.y, RAD(2.8125f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        MotionMove(em, NULL);
        wk->speed.z -= 5.0f;
        if (wk->speed.z < 100.0f) {
            wk->speed.z = 100.0f;
        }
        wk->speed.y -= 5.0f;
        if (wk->speed.y < -50.0f) {
            wk->speed.y = -50.0f;
        }
        if (Em23SpeedMove(em, em->ang.y)) {
            if (ABSF(em->pos.y - wk->target->pos.y) > 200.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[2]++;
            }
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 16), EmMotion(em, 41), 5, 5, 0);
        wk->speed.x = 0.0f;
        wk->speed.y = 0.0f;
        wk->speed.z = 0.0f;
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            if (wk->target) {
                if (ABSF(em->pos.y - wk->target->pos.y) < 200.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 6;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 2;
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
    if (wk->target && (pG->frame_cnt[0] & 0xF) == (em->list_no & 0xF)) {
        Vec to = wk->target->pos;
        float floor = SatMgr.getFloor(&em->pos, NULL, 0.0f, 5000.0f, 0);

        if (floor == -100000.0f) {
            floor = to.y;
        }
        to.y = floor + 500.0f;
        if (SatMgr.hitCheck(em->pos, to, NULL, NULL, 0, 0)) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (wk->target && wk->target->pl_dist < 16000000.0f) {
        em->r_no[0] = 1;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em23WingSet(em, 0);
}

/* It walks to its target. */
static void Em23_R1_06(cEm23* em)
{
    EM23_WORK* wk = &em->wk;
    float ang;
    float dis;

    if (wk->target && em->r_no[2] == 0) {
        ang = Muku(&em->pos, &wk->target->pos, em->ang.y, PI);
        dis = ABSF(ang);
        if (dis > RAD(120.0f)) {
            em->r_no[2] = 2;
        }
        if (dis > RAD(60.0f)) {
            if (ang < 0.0f) {
                em->r_no[2] = 4;
            } else {
                em->r_no[2] = 6;
            }
        }
    }
    switch (em->r_no[2]) {
    case 0:
        if (Rnd() & 1) {
            MotionSetCore(em, &em->motion, EmMotion(em, 26), EmMotion(em, 43), 5, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 27), EmMotion(em, 44), 5, 5, 0);
        }
        em->r_no[2]++;
    case 1:
        if (wk->target) {
            em->ang.y += Muku(&em->pos, &wk->target->pos, em->ang.y, RAD(2.8125f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL) && wk->target && SQ_DIST_XZ(&em->pos, &wk->target->pos) < 360000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (em->pl_dist < 6250000.0f || (STA_CK(STATUS_FLAG_08) && em->pl_dist < 100000000.0f)) {
            if (Rnd() % 3) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            return;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 19), NULL, 5, 1, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 18), NULL, 5, 1, 0);
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
        }
        break;
    case 6:
        MotionSetCore(em, &em->motion, EmMotion(em, 18), NULL, 5, 0x41, 0);
        em->r_no[2]++;
    case 7:
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
        }
        break;
    }
    Em23WingSet(em, 1);
}

/* It eats. */
static void Em23_R1_07(cEm23* em)
{
    void* mot;
    void* seq;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 24), NULL, 5, 5, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL) && (Rnd() & 1)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 24), NULL, 5, 5, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            if (Rnd() & 1) {
                em->r_no[2] = 0;
            } else {
                em->r_no[2]++;
            }
        }
        break;
    case 4:
        switch (Rnd() & 3) {
        case 0:
        default:
            mot = EmMotion(em, 9);
            seq = NULL;
            break;
        case 1:
            mot = EmMotion(em, 10);
            seq = NULL;
            break;
        case 2:
            mot = EmMotion(em, 11);
            seq = EmMotion(em, 28);
            break;
        case 3:
            mot = EmMotion(em, 12);
            seq = EmMotion(em, 29);
            break;
        }
        MotionSetCore(em, &em->motion, mot, seq, 5, 5, 0);
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
        }
        break;
    }
    if (em->pl_dist < 6250000.0f || (STA_CK(STATUS_FLAG_08) && em->pl_dist < 100000000.0f)) {
        em->r_no[0] = 1;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em23WingSet(em, 1);
}

static void Em23_R0_Damage(cEm23* em)
{
    Em23_R1_Dm_tbl[em->r_no[1]](em);
}

/* It falls down. */
static void Em23_R1_Dm_00(cEm23* em)
{
    EM23_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->dmg_info.time = 0x80;
        MotionSetCore(em, &em->motion, EmMotion(em, 22), EmMotion(em, 42), 5, 5, 0);
        if (Rnd() & 1) {
            wk->turn = RAD(9.0f);
        } else {
            wk->turn = -RAD(9.0f);
        }
        wk->dir = em->ang.y;
        wk->goal = em->pos.y;
        em->r_no[2]++;
    case 1:
        em->ang.y += wk->turn;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        wk->speed.y -= 10.0f;
        wk->speed.z *= 0.95f;
        if (Em23SpeedMove(em, wk->dir) && em->pos.y >= wk->goal - 10.0f) {
            SndCall(8, 9, &em->pos, em->id, 0, em);
            if (em->hp > 0) {
                em->r_no[2]++;
            } else {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        wk->goal = em->pos.y;
        MotionMove(em, NULL);
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 21), NULL, 5, 5, 0);
        wk->speed.y = 0.0f;
        em->dmg_info.time = 0;
        em->r_no[2]++;
    case 3:
        wk->turn *= 0.9f;
        em->ang.y += wk->turn;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        wk->speed.z *= 0.85f;
        Em23SpeedMove(em, wk->dir);
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em23WingSet(em, 0);
}

static void Em23_R0_Die(cEm23* em)
{
    em->motion.state &= ~0x2000000;
    Em23_R1_Die_tbl[em->r_no[1]](em);
}

static void Em23_R1_Die_00(cEm23* em)
{
    EM23_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 20), NULL, 5, 1, 0);
        em->atari_info.off();
        SndCall(8, 8, &em->pos, em->id, 0, em);
        em->setStatus(EM_STATUS_8);
        EmSetDropItem(em);
        EmSetDie(em);
        EmReserveDropItem(em);
        em->r_no[2]++;
    case 1:
        if (wk->flag & 4) {
            for (cModelInfo* info = em->model_info; info; info = info->next_info) {
                if (info->color.r > 0x20) {
                    info->color.r -= 0x20;
                }
                info->color.g = info->color.r;
                info->color.b = info->color.r;
            }
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    }
    Em23WingSet(em, 0);
}

/* Moves it by its speed. Says if it is on the floor. */
static bool Em23SpeedMove(cEm23* em, float ang)
{
    EM23_WORK* wk = &em->wk;
    Mtx mat;
    Vec v;

    PSMTXRotRad(mat, 'y', ang);
    PSMTXMultVecSR(mat, &wk->speed, &v);
    PSVECAdd(&em->pos, &v, &em->pos);
    if (v.y >= 0.0f) {
        return false;
    }
    Vec pos0 = em->pos;
    Vec pos1 = em->pos;
    Vec hit;

    pos0.y = em->old_pos.y + 500.0f;
    if (SatMgr.hitCheck(pos0, pos1, &hit, NULL, 0, 0) && em->pos.y < hit.y) {
        em->pos.y = hit.y;
        wk->speed.y *= 0.5f;
        return true;
    }
    if (em->pos.y < -100000.0f) {
        em->pos.y = -100000.0f;
        return true;
    }
    return false;
}

/* Gives it the open or the closed wings. */
static void Em23WingSet(cEm23* em, u32 type)
{
    EM23_WORK* wk = &em->wk;
    u32 model;
    u32 tex;

    if (wk->wing_type != type) {
        wk->wing_type = type;
        if (wk->wing) {
            em->deleteModelData(wk->wing->model_data);
            wk->wing = NULL;
        }
        if (type) {
            model = DataAdr(em->motion_data, 7);
            tex = DataAdr(em->motion_data, 8);
        } else {
            model = DataAdr(em->motion_data, 6);
            tex = DataAdr(em->motion_data, 8);
        }
        wk->wing = ModInfoMgr.create(model, tex);
        if (wk->wing) {
            em->addModel(wk->wing);
        }
    }
}
