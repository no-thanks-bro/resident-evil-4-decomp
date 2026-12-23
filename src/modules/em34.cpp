/* An enemy with two cloths that goes to the player or his partner; what it is, is not clear. */
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em34.h"
#include "at_check.h"
#include "atari.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_cloth.h"
#include "em_set.h"
#include "foot_shadow.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "pad.h"
#include "player.h"
#include "ps2mtx.h"
#include "quake.h"
#include "rnd.h"
#include "route.h"
#include "sub.h"

/* The functions of this file in their order; Em34_R1_01 = the state r_no[1] 1. */
void Em34Init(cEm* em);
static void Em34DamageCk(cEm34* em);
static void Em34_R0_Init(cEm34* em);
static void Em34_R0_Move(cEm34* em);
static void Em34_R1_00(cEm34* em);
static void Em34_R1_01(cEm34* em);
static void Em34_R1_02(cEm34* em);
static void Em34_R0_Damage(cEm34* em);
static void Em34_R1_Dm_00(cEm34* em);
static void Em34_R0_Die(cEm34* em);
static void Em34_R1_Die_00(cEm34* em);
static void Em34RouteCk(cEm34* em);
static void Em34NeckMove(cEm34* em);
static bool Em34AtkHitCk(cEm34* em, u32 type, int parts_no);

typedef void (*Em34Func)(cEm34* em);

/* By r_no[0]. */
static Em34Func Em34_R0_tbl[] = { Em34_R0_Init, Em34_R0_Move, Em34_R0_Damage, Em34_R0_Die };

/* By r_no[1]. */
static Em34Func Em34_R1_tbl[] = { Em34_R1_00, Em34_R1_01, Em34_R1_02 };

/* The same after a hit. */
static Em34Func Em34_R1_Dm_tbl[] = { Em34_R1_Dm_00 };

/* The same for its death. */
static Em34Func Em34_R1_Die_tbl[] = { Em34_R1_Die_00 };

/* The blows, by their number (Em34AtkHitCk). */
static ATK_INFO Em34_atk[] = {
    { 300.0f, 8, 9999, 0, 10 },
};

extern "C" void _prolog()
{
    EmInitFunc = Em34Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em34Init(cEm* em)
{
    em = EmMgr.cknew<cEm34>(em);
}

static void Em34DamageCk(cEm34* em)
{
    int damage;

    if (em->dmg_info.flag) {
        em->dmg_info.flag = 0;
        em->dmg_info.time = 1;
        if (em->dmg_info.kind == WEP_KNIFE) {
            em->dmg_info.time = 0x11;
        }
        switch (em->dmg_info.kind) {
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
            damage = (Rnd() & 1) + 10;
            break;
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_RIOT_GUN:
            damage = 10;
            if (em->pl_dist > 16000000.0f) {
                damage = (Rnd() & 1) + 50;
            }
            break;
        default:
            damage = 50;
            break;
        }
        LifeDownSet2(em, damage, 0, 1);
        EmDmBloodSet(em);
        if (em->hp <= 0) {
            EmSetDie(em);
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
    }
}

void cEm34::move()
{
    EM34_WORK* w = &wk;

    if (r_no[0]) {
        Em34DamageCk(this);
    }
    w->flag &= ~0x1F;
    Em34RouteCk(this);
    Em34_R0_tbl[r_no[0]](this);
    if (r_no[0] == 0xFF) {
        EmMgr.destroy(this);
        return;
    }
    Em34NeckMove(this);
    partsWorldCalc();
    EmAtCheck(this);
    atari_info.move();
    SatMgr.check(this, 0);
    switch (type) {
    case 0:
    default:
        Em34ClothMove2(this, &w->cloth1);
        Em34ClothMove1(this, &w->cloth0);
        break;
    case 1:
        Em37HairMove(this, &w->cloth0);
        Em37CoatMove(this, &w->cloth1);
        break;
    case 2:
    case 3:
        Em33ClothMove(this, &w->cloth0);
        Em33ClothMove2(this, &w->cloth1);
        break;
    }
}

static void Em34_R0_Init(cEm34* em)
{
    EM34_WORK* wk = &em->wk;
    cModelInfo* info;

    switch (em->type) {
    case 0:
    default:
        if (em->modelInit(DataAdr(em->motion_data, 4), DataAdr(em->motion_data, 8)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        info = ModInfoMgr.create(DataAdr(em->motion_data, 5), DataAdr(em->motion_data, 8));
        if (info) {
            em->addModel(info);
            wk->add_model0 = info;
        }
        info = ModInfoMgr.create(DataAdr(em->motion_data, 6), DataAdr(em->motion_data, 8));
        if (info) {
            em->addModel(info);
            wk->add_model1 = info;
        }
        info = ModInfoMgr.create(DataAdr(em->motion_data, 7), DataAdr(em->motion_data, 8));
        if (info) {
            em->addModel(info);
            wk->add_model2 = info;
        }
        break;
    case 1:
        if (em->modelInit(DataAdr(em->motion_data, 9), DataAdr(em->motion_data, 11)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        info = ModInfoMgr.create(DataAdr(em->motion_data, 10), DataAdr(em->motion_data, 11));
        if (info) {
            em->addModel(info);
        }
        break;
    case 2:
        if (em->modelInit(DataAdr(em->motion_data, 12), DataAdr(em->motion_data, 14)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        info = ModInfoMgr.create(DataAdr(em->motion_data, 13), DataAdr(em->motion_data, 14));
        if (info) {
            em->addModel(info);
        }
        em->be_flag |= 0x1000000;
        break;
    case 3:
        if (em->modelInit(DataAdr(em->motion_data, 12), DataAdr(em->motion_data, 15)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        info = ModInfoMgr.create(DataAdr(em->motion_data, 13), DataAdr(em->motion_data, 15));
        if (info) {
            em->addModel(info);
        }
        em->be_flag |= 0x1000000;
        break;
    }
    em->foot_shadow = &Em10_fs_tbl;
    switch (em->type) {
    case 0:
    default:
        Em34ClothSet2(em, &wk->cloth1);
        Em34ClothSet1(em, &wk->cloth0);
        break;
    case 1:
        Em37HairSet(em, &wk->cloth0);
        Em37CoatSet(em, &wk->cloth1);
        break;
    case 2:
    case 3:
        Em33ClothSet(em, &wk->cloth0, 0);
        Em33ClothSet2(em, &wk->cloth1, 0);
        break;
    }
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 2);
    switch (em->type) {
    case 0:
    default:
        em->atari_info.init(0.0f, 0.0f, 0.0f, 800.0f, 700.0f, 700.0f, 3000.0f, 1, 0x2000, 10);
        break;
    case 1:
        em->atari_info.init(0.0f, 0.0f, 0.0f, 300.0f, 250.0f, 250.0f, 1000.0f, 1, 0x2000, 10);
        break;
    case 2:
    case 3:
        em->atari_info.init(0.0f, 0.0f, 0.0f, 800.0f, 700.0f, 700.0f, 3000.0f, 1, 0x2000, 10);
        break;
    }
    em->state.setFlag(1);
    YarareInit(em, 0.0f, 0.0f, 0.0f, 400.0f, 200.0f, 1, 1);
    YarareAdd(em, &wk->yarare[0], 0.0f, 0.0f, 0.0f, 200.0f, 100.0f, 5, 1);
    YarareAdd(em, &wk->yarare[1], 0.0f, -100.0f, 0.0f, 200.0f, 200.0f, 20, 1);
    YarareAdd(em, &wk->yarare[2], 0.0f, -100.0f, 0.0f, 200.0f, 200.0f, 24, 1);
    em->setTarget(2, 0.0f, 0.0f, 0.0f);
    EspDataLoad(DataAdr(em->motion_data, 16), 0x2B, ESP_DATALOAD_FLG_0);
    wk->flag = 0;
    wk->neck_ang = 0.0f;
    em->r_no[0] = 1;
    em->r_no[1] = 0;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    switch (em->type) {
    case 0:
    default:
        MotionSetCore(em, &em->motion, EmMotion(em, 17), NULL, 0, 5, 0);
        break;
    case 1:
        MotionSetCore(em, &em->motion, EmMotion(em, 20), NULL, 0, 5, 0);
        break;
    case 2:
    case 3:
        MotionSetCore(em, &em->motion, EmMotion(em, 23), NULL, 0, 5, 0);
        break;
    }
    MotionMove(em, NULL);
    Em34_R0_Move(em);
}

static void Em34_R0_Move(cEm34* em)
{
    Em34_R1_tbl[em->r_no[1]](em);
}

static void Em34_R1_00(cEm34* em)
{
    EM34_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        switch (em->type) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 17), NULL, 30, 5, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 20), NULL, 30, 5, 0);
            break;
        case 2:
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 23), NULL, 30, 5, 0);
            break;
        }
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->dmg_info.isDamage()) {
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em34_R1_01(cEm34* em)
{
    EM34_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        switch (em->type) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 18), NULL, 10, 5, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 19), NULL, 10, 5, 0);
            break;
        case 2:
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 24), NULL, 10, 5, 0);
            break;
        }
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target_route, em->ang.y, RAD(2.8125f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        if (em->type == 1 && em->hp < 500) {
            if (em->pl_dist < 1000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        } else if (em->pl_dist < 4000000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em34_R1_02(cEm34* em)
{
    EM34_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        switch (em->type) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 17), NULL, 10, 5, 0);
            break;
        case 2:
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 23), NULL, 10, 5, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 21), EmMotion(em, 22), 10, 1, 0);
            break;
        }
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target_route, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (em->motion.seq_flag & 1) {
            Em34AtkHitCk(em, 0, 10);
        }
        break;
    }
}

static void Em34_R0_Damage(cEm34* em)
{
    EM34_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em34_R1_Dm_tbl[em->r_no[1]](em);
}

static void Em34_R1_Dm_00(cEm34* em)
{
    EM34_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        switch (em->type) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 17), NULL, 3, 1, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 20), NULL, 3, 1, 0);
            break;
        case 2:
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 23), NULL, 0, 1, 0);
            break;
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 10;
        }
        break;
    }
}

static void Em34_R0_Die(cEm34* em)
{
    EM34_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em34_R1_Die_tbl[em->r_no[1]](em);
}

static void Em34_R1_Die_00(cEm34* em)
{
    EM34_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        switch (em->type) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 17), NULL, 3, 1, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 20), NULL, 3, 1, 0);
            break;
        case 2:
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 23), NULL, 0, 1, 0);
            break;
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->clearStatus(EM_STATUS_0);
            em->clearStatus(EM_STATUS_5);
            em->clearStatus(EM_STATUS_6);
            em->clearStatus(EM_STATUS_7);
            em->atari_info.flag &= ~0x300;
            em->r_no[2]++;
        }
        break;
    case 2:
        wk->timer = 30;
        em->r_no[2]++;
    case 3:
        if (wk->timer) {
            wk->timer--;
        } else {
            em->alpha -= 0.02f;
            if (em->alpha < 0.0f) {
                em->alpha = 0.0f;
                em->be_flag &= ~BE_TRANS;
            }
        }
        break;
    }
}

/* The way to the player, or to who goes with him when she is nearer. */
static void Em34RouteCk(cEm34* em)
{
    EM34_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if (RouteCkToPos(em, &pPL->pos, &wk->pl_route, 0, NULL)) {
        wk->flag |= 1;
    }
    wk->pl_ang = Muku(&em->pos, &wk->pl_route, em->ang.y, PI);
    wk->pl_ang_abs = ABSF(wk->pl_ang);
    if (em->r_no[0] == 0) {
        wk->pl_ang = 0.0f;
        wk->pl_ang_abs = 0.0f;
        em->pl_dist = 100000000.0f;
    }
    wk->target_route = wk->pl_route;
    wk->target_ang = wk->pl_ang;
    wk->target_ang_abs = wk->pl_ang_abs;
    wk->target_dist = em->pl_dist;
    wk->target = pPL;
    wk->flag &= ~4;
    if ((wk->flag & 2) && (!(wk->flag & 1) || em->pl_dist > em->sub_dist)) {
        wk->target_route = wk->sub_route;
        wk->target_ang = wk->sub_ang;
        wk->target_ang_abs = wk->sub_ang_abs;
        wk->target_dist = em->sub_dist;
        wk->target = pSUB;
        wk->flag |= 4;
    }
}

static void Em34NeckMove(cEm34* em)
{
    EM34_WORK* wk = &em->wk;
    cParts* parts;
    cParts* target;
    Vec pos;
    float ang;

    parts = em->getPartsPtr(4);
    target = pPL->getPartsPtr(4);
    pos.x = 0.0f;
    pos.y = 250.0f;
    pos.z = 0.0f;
    PSMTXMultVec(target->mat, &pos, &pos);
    if (wk->flag & 0x10) {
        ang = Muku(&em->pos, &pPL->pos, em->ang.y, RAD(60.0f));
        wk->neck_ang = wk->neck_ang * 0.9f + ang * 0.1f;
    } else {
        wk->neck_ang *= 0.9f;
    }
    parts = em->getPartsPtr(3);
    parts->flag |= 0x40000000;
    parts->add_ang.x = 0.0f;
    parts->add_ang.y = wk->neck_ang;
    parts->add_ang.z = 0.0f;
}

static bool Em34AtkHitCk(cEm34* em, u32 type, int parts_no)
{
    EM34_WORK* wk = &em->wk;
    ATK_INFO* atk;
    cParts* parts;
    int hit;

    if (wk->atk_hit) {
        return false;
    }
    atk = &Em34_atk[type];
    parts = em->getPartsPtr(parts_no);
    hit = EmAtkHitCk(atk, &parts->world, &parts->old_world, 0);
    if (hit) {
        if (hit & 1) {
            EmPlBloodSet(em, &parts->world, 1, 0xFF, 0xFF);
            wk->atk_hit = 1;
        }
        if (hit & 2) {
            EmSubBloodSet(em, &parts->world, 1, 0xFF, 0xFF);
            wk->atk_hit = 1;
        }
        QuakeExec(0, 0, 5, 22.0f, 2);
        VibSetData(DataAdr(pG->core_data, 7), 7, 1);
        return true;
    }
    return false;
}
