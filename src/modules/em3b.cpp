/* Something large that walks along its way, with a rider or without, burns, falls and explodes, and crushes who
   stands where it treads; what it is, is not clear. */
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em3b.h"
#include "at_check.h"
#include "atari.h"
#include "dmg.h"
#include "eff_sys.h"
#include "em10.h"
#include "em_atck.h"
#include "em_set.h"
#include "est.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sub.h"

/* The functions of this file in their order; Em3b_R1_01 = the state r_no[1] 1. */
void Em3bInit(cEm* em);
static void Em3bDamageCk0(cEm3b* em);
static void Em3bDamageCk1(cEm3b* em);
static void Em3bDamageCk2(cEm3b* em);
static void Em3b_R0_Init(cEm3b* em);
static void Em3b_R0_Move(cEm3b* em);
static void Em3b_R1_00(cEm3b* em);
static void Em3b_R1_01(cEm3b* em);
static void Em3b_R1_02(cEm3b* em);
static void Em3b_R1_03(cEm3b* em);
static void Em3b_R1_04(cEm3b* em);
static void Em3b_R1_05(cEm3b* em);
static void Em3b_R1_07(cEm3b* em);
static void Em3b_R1_06(cEm3b* em);
static void Em3bStepHitCk(cEm3b* em);
static void Em3bRunHitCk(cEm3b* em);
static void Em3bSubDamage();
static void Em3bSetSlope(cEm3b* em);

typedef void (*Em3bFunc)(cEm3b* em);

/* Does the motion show this frame now? */
#define FRAME_CK(em, no) ((em)->motion.seq_frame > (no) - 0.3f && (em)->motion.seq_frame < (no) + 0.3f)

/* By r_no[0]. */
static Em3bFunc Em3b_R0_tbl[] = { Em3b_R0_Init, Em3b_R0_Move, NULL, NULL, (Em3bFunc)Em_R0_Scenario };

/* By r_no[1]. */
static Em3bFunc Em3b_R1_tbl[] = { Em3b_R1_00, Em3b_R1_01, Em3b_R1_02, Em3b_R1_03, Em3b_R1_04, Em3b_R1_05, Em3b_R1_06, Em3b_R1_07 };

extern "C" void _prolog()
{
    EmInitFunc = Em3bInit;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em3bInit(cEm* em)
{
    EmMgr.cknew<cEm3b>(em);
}

static void Em3bDamageCk0(cEm3b* em)
{
    EM3B_WORK* wk = &em->wk;
    cParts* parts;
    int damage;

    if (em->dmg_info.flag) {
        em->dmg_info.flag = 0;
        if (IS_NO_DAMAGE_TO_THINGS(em->dmg_info.kind)) {
            return;
        }
        parts = em->getPartsPtr(0);
        em->dmg_info.time = 1;
        if (em->dmg_info.kind == WEP_KNIFE) {
            em->dmg_info.time = 0x11;
        }
        switch (em->dmg_info.kind) {
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_RIOT_GUN:
            damage = 500;
            if (em->pl_dist > 16000000.0f) {
                damage = 200;
            }
            break;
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
            damage = 200;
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
            damage = 1000;
            break;
        case WEP_MINE:
            damage = 0;
            break;
        }
        LifeDownSet2(em, damage, 0, 1);
        EmDmBloodSet2(em, 1, 0x21, 0, 0, 0);
        SndCall(6, 4, &parts->world, 0, 0, em);
        if (em->hp < 2 && wk->fire_timer == 0) {
            wk->fire_timer = 150;
            EstSet(em, -1, NULL, NULL, 1, 0x23, 0, 0, em, NULL);
            SndCall(6, 6, &parts->world, 0, 0, em);
            wk->se2 = SndCall(6, 0xC, &parts->world, 0, 0, em);
        }
    }
}

static void Em3bDamageCk1(cEm3b* em)
{
    EM3B_WORK* wk = &em->wk;

    if ((em->be_flag & BE_TRANS) && !em->dmg_info.isDamage() && em->hp > 0) {
        switch (DmgMgr.hitCheck(&em->pos, NULL)) {
        case DMG_TYPE_FIRE:
        case DMG_TYPE_FIRE_4:
        case DMG_TYPE_FIRE_5:
        case DMG_TYPE_FIRE_7:
            if (wk->fire_timer == 0) {
                wk->fire_timer = 150;
                em->r_no[0] = 1;
                em->r_no[1] = 5;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                EstSet(em, -1, NULL, NULL, 0xCE, 1, 0, wk->core_kind, em, NULL);
                wk->fire_timer = 150;
                return;
            }
        }
    }
    if (em->dmg_info.flag) {
        em->dmg_info.flag = 0;
        em->dmg_info.time = 1;
        if (em->dmg_info.kind == WEP_KNIFE) {
            em->dmg_info.time = 0x11;
        }
        switch (em->dmg_info.kind) {
        case WEP_FN57:
        case WEP_RUGER:
        case WEP_MAUSER:
        case WEP_XD9:
        case WEP_CIVILIAN:
        case WEP_GOVERNMENT:
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
        case WEP_MACHINEGUN:
        case WEP_TOMPSON:
        case WEP_LAUNCHER:
        case WEP_MAGNUM:
        case WEP_VP70:
        case WEP_BLAST:
        case WEP_HAND_GRE:
        case WEP_KLAUSER_MACHINEGUN:
        case WEP_HUNK_MACHINEGUN:
        case WEP_RIOT_GUN:
        case WEP_ADA_RUGER:
        case WEP_ADA_MACHINEGUN:
        case WEP_ADA_HK_SNIPER:
        case WEP_HUNK_HAND_GRE:
        case WEP_WESKER_RUGER:
        case WEP_WESKER_GOVERNMENT:
        case WEP_KLAUSER_BLADE:
            EmDmBloodSet2(em, 0xCE, 0, 0, 0, 0);
            break;
        case WEP_NONE:
        case WEP_MINE:
        case WEP_KNIFE:
        case WEP_KICK:
        case WEP_SPEAR:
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
        default:
            EmDmBloodSet2(em, 0xCE, 4, 0, 0, 0);
            return;
        case WEP_GRE_FIRE:
            break;
        case WEP_GRE_LIGHT:
        case WEP_KLAUSER_GRE_LIGHT:
            return;
        }
        if (wk->fire_timer == 0) {
            wk->fire_timer = 150;
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            EstSet(em, -1, NULL, NULL, 0xCE, 1, 0, wk->core_kind, em, NULL);
            wk->fire_timer = 150;
        }
    }
}

static void Em3bDamageCk2(cEm3b* em)
{
    EM3B_WORK* wk = &em->wk;

    if ((em->be_flag & BE_TRANS) && !em->dmg_info.isDamage() && em->hp > 0) {
        switch (DmgMgr.hitCheck(&em->pos, NULL)) {
        case DMG_TYPE_FIRE:
        case DMG_TYPE_FIRE_4:
        case DMG_TYPE_FIRE_5:
        case DMG_TYPE_FIRE_7:
            if (wk->fire_timer == 0) {
                em->hp = 0;
                em->r_no[0] = 1;
                em->r_no[1] = 7;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
        }
    }
    if (em->dmg_info.flag) {
        em->dmg_info.flag = 0;
        em->dmg_info.time = 1;
        if (em->dmg_info.kind == WEP_KNIFE) {
            em->dmg_info.time = 0x11;
        }
        switch (em->dmg_info.kind) {
        case WEP_FN57:
        case WEP_RUGER:
        case WEP_MAUSER:
        case WEP_XD9:
        case WEP_CIVILIAN:
        case WEP_GOVERNMENT:
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
        case WEP_MACHINEGUN:
        case WEP_TOMPSON:
        case WEP_LAUNCHER:
        case WEP_MAGNUM:
        case WEP_VP70:
        case WEP_BLAST:
        case WEP_HAND_GRE:
        case WEP_KLAUSER_MACHINEGUN:
        case WEP_HUNK_MACHINEGUN:
        case WEP_RIOT_GUN:
        case WEP_ADA_RUGER:
        case WEP_ADA_MACHINEGUN:
        case WEP_ADA_HK_SNIPER:
        case WEP_HUNK_HAND_GRE:
        case WEP_WESKER_RUGER:
        case WEP_WESKER_GOVERNMENT:
        case WEP_KLAUSER_BLADE:
            EmDmBloodSet2(em, 0xCE, 0, 0, 0, 0);
            break;
        case WEP_NONE:
        case WEP_MINE:
        case WEP_KNIFE:
        case WEP_KICK:
        case WEP_SPEAR:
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
        default:
            EmDmBloodSet2(em, 0xCE, 4, 0, 0, 0);
            return;
        case WEP_GRE_FIRE:
            break;
        case WEP_GRE_LIGHT:
        case WEP_KLAUSER_GRE_LIGHT:
            return;
        }
        if (wk->fire_timer == 0) {
            em->hp = 0;
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
    }
}

void cEm3b::move()
{
    EM3B_WORK* w = &wk;

    if (r_no[0]) {
        switch (type) {
        case 0:
        default:
            Em3bDamageCk0(this);
            break;
        case 1:
            Em3bDamageCk1(this);
            break;
        case 2:
            Em3bDamageCk2(this);
            break;
        }
    }
    w->flag &= ~0x1F;
    if (w->fire_timer) {
        w->fire_timer--;
    }
    Em3b_R0_tbl[r_no[0]](this);
    if (r_no[0] == 0xFF) {
        EmMgr.destroy(this);
        return;
    }
    Em3bSetSlope(this);
    partsWorldCalc();
    atari_info.move();
    SatMgr.check(this, 0);
}

static void Em3b_R0_Init(cEm3b* em)
{
    EM3B_WORK* wk = &em->wk;

    switch (em->type) {
    case 0:
    default:
        if (em->modelInit(DataAdr(em->motion_data, 4), DataAdr(em->motion_data, 5)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    case 1:
    case 2:
        if (em->modelInit(DataAdr(em->motion_data, 11), DataAdr(em->motion_data, 12)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    }
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 2);
    switch (em->type) {
    case 0:
    default:
        em->atari_info.init(0.0f, 0.0f, 0.0f, 900.0f, 3400.0f, 3400.0f, 1500.0f, 1, 2, 0);
        break;
    case 1:
    case 2:
        em->atari_info.init(0.0f, 500.0f, 0.0f, 600.0f, 1500.0f, 1500.0f, 1500.0f, 0, 2, 0);
        break;
    }
    em->setStatus(EM_STATUS_B);
    switch (em->type) {
    case 0:
    default:
        em->atari_info.setPriority(cAtariInfo::PRIORITY_3);
        em->atari_info.offSca();
        YarareInitCube(em, 0.0f, -500.0f, 0.0f, 500.0f, 1500.0f, 3305.0f, 1, 1);
        YarareAddCube(em, &wk->yarare, 0.0f, 1000.0f, -1500.0f, 850.0f, 1500.0f, 1850.0f, 1, 1);
        em->setTarget(0, 0.0f, 0.0f, 0.0f);
        break;
    case 1:
    case 2:
        em->atari_info.setPriority(cAtariInfo::PRIORITY_3);
        em->atari_info.offSca();
        YarareInitCube(em, 0.0f, 0.0f, 0.0f, 700.0f, 1000.0f, 1300.0f, 1, 1);
        em->setTarget(0, 0.0f, 0.0f, 0.0f);
        break;
    }
    em->setStatus(EM_STATUS_5);
    EspDataLoad(DataAdr(em->motion_data, 6), 0x30, ESP_DATALOAD_FLG_0);
    wk->core_kind = EspPullCoreKind();
    wk->flag = 0;
    wk->se = 0;
    wk->se2 = 0;
    wk->fire_timer = 0;
    switch (em->type) {
    case 0:
    default:
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 1:
    case 2:
        em->r_no[0] = 1;
        em->r_no[1] = 3;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
    Em3b_R0_Move(em);
}

static void Em3b_R0_Move(cEm3b* em)
{
    Em3b_R1_tbl[em->r_no[1]](em);
}

/* It waits until it is called. */
static void Em3b_R1_00(cEm3b* em)
{
    EM3B_WORK* wk = &em->wk;

    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->pos.x = 0.0f;
        em->pos.y = 0.0f;
        em->pos.z = 0.0f;
        em->ang.x = 0.0f;
        em->ang.y = 0.0f;
        em->ang.z = 0.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 0, 1, 0);
        MotionMove(em, NULL);
        wk->timer = 10;
        em->r_no[2]++;
        break;
    case 1:
        em->pos.x = 0.0f;
        em->pos.y = 0.0f;
        em->pos.z = 0.0f;
        em->ang.x = 0.0f;
        em->ang.y = 0.0f;
        em->ang.z = 0.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 0, 1, 0);
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else if (em->em_flag & 1) {
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* It walks along its way. When it is broken or its rider is dead it falls at the next place for that. */
static void Em3b_R1_01(cEm3b* em)
{
    EM3B_WORK* wk = &em->wk;
    cParts* parts = em->getPartsPtr(0);

    switch (em->r_no[2]) {
    case 0:
        em->pos.x = 0.0f;
        em->pos.y = 0.0f;
        em->pos.z = 0.0f;
        em->ang.x = 0.0f;
        em->ang.y = 0.0f;
        em->ang.z = 0.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 3, 1, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        em->pos.x = 0.0f;
        em->pos.y = 0.0f;
        em->pos.z = 0.0f;
        em->ang.x = 0.0f;
        em->ang.y = 0.0f;
        em->ang.z = 0.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 3, 1, 0);
        wk->timer = 450;
        wk->voice_timer = 30;
        EstSet(em, -1, NULL, NULL, 1, 0, 1, 0, em, NULL);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            break;
        }
        Em3bStepHitCk(em);
        if (FRAME_CK(em, 250.0f)) {
            if ((wk->rider && wk->rider->hp <= 0) || em->hp < 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (FRAME_CK(em, 320.0f)) {
            if ((wk->rider && wk->rider->hp <= 0) || em->hp < 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
        }
        if (FRAME_CK(em, 470.0f)) {
            SndCall(6, 9, &parts->world, 0, 0, em);
        }
        if (wk->timer) {
            wk->timer--;
            if (wk->voice_timer) {
                wk->voice_timer--;
            } else {
                wk->voice_timer = Rnd() % 60 + 30;
                if (!STA_CK(STATUS_FLAG_0B)) {
                    SndCall(6, 7, &parts->world, 0, 0, em);
                }
            }
        }
        if (FRAME_CK(em, 465.0f)) {
            EstSet(em, -1, NULL, NULL, 1, 0x24, 0, 0, em, NULL);
            em->em_flag |= 2;
            em->hp = 0;
            em->clearStatus(EM_STATUS_5);
            SndStop(wk->se2, 0);
        }
        break;
    case 4:
        break;
    }
}

/* It falls. */
static void Em3b_R1_02(cEm3b* em)
{
    EM3B_WORK* wk = &em->wk;
    cParts* parts = em->getPartsPtr(0);

    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 9), NULL, 3, 1, 0);
            EstSet(em, -1, NULL, NULL, 1, 0x26, 0, 0, em, NULL);
            wk->timer = 60;
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 8), NULL, 3, 1, 0);
            EstSet(em, -1, NULL, NULL, 1, 0x25, 0, 0, em, NULL);
            wk->timer = 120;
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->clearStatus(EM_STATUS_5);
            em->r_no[2]++;
            break;
        }
        if (wk->timer) {
            wk->timer--;
            Em3bStepHitCk(em);
            if (wk->timer == 0) {
                em->atari_info.ofs.x = -150.0f;
                em->atari_info.ofs.y = 0.0f;
                em->atari_info.ofs.z = -200.0f;
                em->atari_info.r = 1500.0f;
            }
        }
        if (em->r_no[3]) {
            if (FRAME_CK(em, 20.0f)) {
                SndCall(6, 0xA, &parts->world, 0, 0, em);
            }
            if (FRAME_CK(em, 43.0f)) {
                SndCall(6, 8, &parts->world, 0, 0, em);
                em->em_flag |= 2;
                em->hp = 0;
                SndStop(wk->se2, 0);
            }
        } else {
            if (FRAME_CK(em, 13.0f)) {
                SndCall(6, 0xB, &parts->world, 0, 0, em);
            }
            if (FRAME_CK(em, 111.0f)) {
                SndCall(6, 8, &parts->world, 0, 0, em);
                em->em_flag |= 2;
                em->hp = 0;
                SndStop(wk->se2, 0);
            }
        }
        break;
    case 2:
        break;
    }
}

static void Em3b_R1_03(cEm3b* em)
{
    MotionSetCore(em, &em->motion, EmMotion(em, 13), NULL, 0, 0, 0);
    MotionMove(em, NULL);
}

/* It runs and explodes at the end. */
static void Em3b_R1_04(cEm3b* em)
{
    EM3B_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 13), NULL, 3, 5, 0);
        wk->timer = 80;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            Vec v;

            em->hp = 0;
            v = em->pos;
            v.y += 1000.0f;
            PlWepHitCheck2(NULL, &v, &v, WEP_HAND_GRE, 2, 6000.0f);
            STA_ON(STATUS_FLAG_08);
            EffectEspDelete(0, wk->core_kind, em, NULL);
            EffectEspgenDelete(0, wk->core_kind, em);
            EffectEfmDelete(0, wk->core_kind, em);
            EstSet(em, -1, NULL, NULL, 0xCE, 2, 0, 0, em, NULL);
            wk->fire_timer = 150;
            SndStop(wk->se, 0);
            SndCall(6, 0xA, &em->pos, 0, 0, em);
            em->r_no[0] = 1;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        Em3bRunHitCk(em);
        break;
    }
}

/* It begins to burn. */
static void Em3b_R1_05(cEm3b* em)
{
    EM3B_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 14), NULL, 3, 1, 0);
        wk->se = SndCall(6, 9, &em->pos, 0, 0, em);
        EmSetDie(em);
        em->clearStatus(EM_STATUS_5);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* It explodes where it stands. */
static void Em3b_R1_07(cEm3b* em)
{
    EM3B_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        EstSet(em, -1, NULL, NULL, 0xCE, 3, 0, wk->core_kind, em, NULL);
        wk->fire_timer = 150;
        MotionSetCore(em, &em->motion, EmMotion(em, 14), NULL, 3, 1, 0);
        wk->timer = 1;
        EmSetDie(em);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            Vec v;

            v = em->pos;
            v.y += 1000.0f;
            PlWepHitCheck2(NULL, &v, &v, WEP_HAND_GRE, 2, 6000.0f);
            v.y += 3000.0f;
            PlWepHitCheck2(NULL, &v, &v, WEP_HAND_GRE, 2, 6000.0f);
            STA_ON(STATUS_FLAG_08);
            SndStop(wk->se, 0);
            SndCall(6, 0xA, &em->pos, 0, 0, em);
            em->r_no[0] = 1;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* It is gone. */
static void Em3b_R1_06(cEm3b* em)
{
    switch (em->r_no[2]) {
    case 0:
        em->setTrans(false);
        em->atari_info.flag &= ~0x300;
        EmSetDie(em);
        em->hp = 0;
        em->clearStatus(EM_STATUS_5);
        em->r_no[2]++;
    case 1:
        break;
    }
}

/* Who stands where it treads is crushed. */
static void Em3bStepHitCk(cEm3b* em)
{
    EM3B_WORK* wk = &em->wk;
    int parts_no[3] = { 0, 1, 4 };
    cParts* parts;
    float dist;
    u32 i;

    if (pG->pl_life > 0) {
        for (i = 0; i < 3; i++) {
            parts = em->getPartsPtr(parts_no[i]);
            dist = SQ_DIST_XZ(&parts->world, &pPL->pos);
            if (dist < 6250000.0f) {
                pG->pl_life = 0;
                pPL->ang.y += Muku(&pPL->pos, &parts->world, pPL->ang.y, PI);
                pPL->ang.y = LIMIT_ANGLE(em->ang.y);
                PlSetDamage(8, 0, 0);
                SndCall(1, 0x4B, &pPL->pos, 0, 0, NULL);
                pPL->atari_info.offOba();
                break;
            }
        }
    }
    if (pSUB && pG->sub_life > 0) {
        for (i = 0; i < 3; i++) {
            parts = em->getPartsPtr(parts_no[i]);
            dist = SQ_DIST_XZ(&parts->world, &pSUB->pos);
            if (dist < 6250000.0f) {
                if (pG->sub_costume == 2) {
                    if (pSUB && pSUB->parts && !pSUB->dmg_info.isDamage()) {
                        PlWepHitCheck2(NULL, &pSUB->parts->world, &pSUB->parts->world, WEP_HAND_GRE, 0, 1.0f);
                    }
                } else {
                    pG->sub_life = 0;
                    pSUB->ang.y += Muku(&pSUB->pos, &parts->world, pSUB->ang.y, PI);
                    pSUB->ang.y = LIMIT_ANGLE(pSUB->ang.y);
                    SetSubDamage(em, Em3bSubDamage);
                    SndCall(1, 0x4B, &pSUB->pos, 0, 0, NULL);
                    pSUB->atari_info.offOba();
                }
                break;
            }
        }
    }
    parts = em->getPartsPtr(0);
    for (i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* e = EmMgr.fastAt(i);

        if (!e->isAlive()) {
            continue;
        }
        if (!IsGanado(e->id)) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (e == em) {
            continue;
        }
        if (e == wk->rider) {
            continue;
        }
        dist = SQ_DIST_XZ(&parts->world, &e->pos);
        if (dist < 20250000.0f) {
            e->hp = 0;
            e->r_no[0] = 3;
            e->r_no[1] = 4;
            e->r_no[2] = 0;
            e->r_no[3] = 0;
            SndCall(1, 0x4B, &em->pos, 0, 0, NULL);
        }
    }
}

/* Who is in its way is knocked down. */
static void Em3bRunHitCk(cEm3b* em)
{
    cParts* parts;
    float dist;
    u32 i;

    if (pG->pl_life > 0 && !pPL->dmg_info.isDamage()) {
        parts = em->getPartsPtr(1);
        dist = SQ_DIST(&parts->world, &pPL->pos);
        if (dist < 2250000.0f) {
            LifeDownSet(pPL, 500, 0);
            pPL->ang.y = em->ang.y + PI;
            pPL->ang.y = LIMIT_ANGLE(em->ang.y);
            SndCall(1, 0x4B, &pPL->pos, 0, 0, NULL);
            PlSetDamage(8, 0, 0);
            pPL->atari_info.offOba();
        }
    }
    if (pSUB && pG->sub_life > 0 && !pSUB->dmg_info.isDamage()) {
        parts = em->getPartsPtr(1);
        dist = SQ_DIST(&parts->world, &pSUB->pos);
        if (dist < 2250000.0f) {
            if (pG->sub_costume == 2) {
                if (pSUB && pSUB->parts) {
                    PlWepHitCheck2(NULL, &pSUB->parts->world, &pSUB->parts->world, WEP_HAND_GRE, 0, 1.0f);
                }
            } else {
                pG->sub_life = 0;
                pSUB->ang.y = em->ang.y + PI;
                pSUB->ang.y = LIMIT_ANGLE(em->ang.y);
                SetSubDamage(em, Em3bSubDamage);
                SndCall(1, 0x4B, &pSUB->pos, 0, 0, NULL);
                pSUB->atari_info.offOba();
            }
        }
    }
    parts = em->getPartsPtr(1);
    for (i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* e = EmMgr.fastAt(i);

        if (!e->isAlive()) {
            continue;
        }
        if (!IsGanado(e->id)) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (e == em) {
            continue;
        }
        dist = SQ_DIST(&parts->world, &e->pos);
        if (dist < 2890000.0f) {
            e->hp = 0;
            e->r_no[0] = 3;
            e->r_no[1] = 4;
            e->r_no[2] = 0;
            e->r_no[3] = 0;
        }
    }
}

/* What the partner does when it hits her: a motion of its own file. */
static void Em3bSubDamage()
{
    cEm* em = pSUB;

    em->motion_data = em->catch_em->motion_data;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 15), NULL, 3, 1, 0);
        pG->sub_life = 0;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        break;
    }
    em->motion_data = em->org_motion_data;
}

/* It leans as the ground does under it. */
static void Em3bSetSlope(cEm3b* em)
{
    if (em->type == 1 && !(em->motion.state & 0x40000000)) {
        Mtx mat;
        Vec front;
        Vec back;
        float front_y;
        float back_y;
        float ang;

        front_y = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        back_y = front_y - em->pos.y;
        back_y = ABSF(back_y);
        if (back_y > 500.0f) {
            return;
        }
        em->pos.y = front_y;
        TransMatrix(em->mat, em->pos);
        front.x = 0.0f;
        front.y = 1000.0f;
        front.z = 500.0f;
        back.x = 0.0f;
        back.y = 1000.0f;
        back.z = -500.0f;
        PSMTXMultVec(em->mat, &front, &front);
        PSMTXMultVec(em->mat, &back, &back);
        front_y = SatMgr.getFloor(&front, NULL, 600.0f, 100000.0f, 0);
        back_y = SatMgr.getFloor(&back, NULL, 600.0f, 100000.0f, 0);
        if (front_y == -100000.0f) {
            front_y = em->pos.y;
        }
        if (back_y == -100000.0f) {
            back_y = em->pos.y;
        }
        front_y -= back_y;
        ang = -Vu0Atan2f(front_y, SQRTF(SQ_DIST_XZ(&front, &back)));
        if (ang > RAD(30.0f)) {
            ang = RAD(30.0f);
        }
        if (ang < -RAD(30.0f)) {
            ang = -RAD(30.0f);
        }
        PSMTXRotRad(mat, 'x', ang);
        PSMTXConcat(em->mat, mat, em->mat);
        TransMatrix(em->mat, em->pos);
    }
}

int cEm3b::ckFire()
{
    return wk.fire_timer != 0;
}
