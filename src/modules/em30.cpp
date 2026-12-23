/* Something with three parasites on its back that goes to the player or his partner; what it is, is not clear. */
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em30.h"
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
#include "obj16.h"
#include "pad.h"
#include "player.h"
#include "ps2mtx.h"
#include "quake.h"
#include "rnd.h"
#include "route.h"
#include "sub.h"

/* The functions of this file in their order; Em30_R1_01 = the state r_no[1] 1. */
void Em30Init(cEm* em);
static int Em30DamageCk(cEm30* em);
static void Em30_R0_Init(cEm30* em);
static void Em30_R0_Move(cEm30* em);
static void Em30_R1_00(cEm30* em);
static void Em30_R1_01(cEm30* em);
static void Em30_R0_Damage(cEm30* em);
static void Em30_R1_Dm_00(cEm30* em);
static void Em30_R0_Die(cEm30* em);
static void Em30_R1_Die_00(cEm30* em);
static void Em30RouteCk(cEm30* em);
static void Em30NeckMove(cEm30* em);
static void Em30ParasiteSet(cEm30* em, u32 no);

typedef void (*Em30Func)(cEm30* em);

/* By r_no[0]. */
static Em30Func Em30_R0_tbl[] = { Em30_R0_Init, Em30_R0_Move, Em30_R0_Damage, Em30_R0_Die };

/* By r_no[1]. */
static Em30Func Em30_R1_tbl[] = { Em30_R1_00, Em30_R1_01 };

/* The same after a hit. */
static Em30Func Em30_R1_Dm_tbl[] = { Em30_R1_Dm_00 };

/* The same for its death. */
static Em30Func Em30_R1_Die_tbl[] = { Em30_R1_Die_00 };

extern "C" void _prolog()
{
    EmInitFunc = Em30Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em30Init(cEm* em)
{
    em = EmMgr.cknew<cEm30>(em);
}

/* Gives the weapon only when it lives on after a hit; nobody uses it. */
static int Em30DamageCk(cEm30* em)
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
        case WEP_KLAUSER_MACHINEGUN:
        case WEP_HUNK_MACHINEGUN:
        case WEP_ADA_RUGER:
        case WEP_ADA_MACHINEGUN:
        case WEP_ADA_HK_SNIPER:
        case WEP_WESKER_RUGER:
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
        case WEP_WESKER_GOVERNMENT:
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
        } else {
            return em->dmg_info.kind;
        }
    }
}

void cEm30::move()
{
    EM30_WORK* w = &wk;

    if (r_no[0]) {
        Em30DamageCk(this);
    }
    w->flag &= ~0x1F;
    Em30RouteCk(this);
    Em30_R0_tbl[r_no[0]](this);
    if (r_no[0] == 0xFF) {
        EmMgr.destroy(this);
        return;
    }
    Em30NeckMove(this);
    partsWorldCalc();
    EmAtCheck(this);
    atari_info.move();
    SatMgr.check(this, 0);
    Em30ClothMove1(this, &w->cloth0);
    Em30ClothMove2(this, &w->cloth1);
}

static void Em30_R0_Init(cEm30* em)
{
    EM30_WORK* wk = &em->wk;
    cModelInfo* info;

    if (em->modelInit(DataAdr(em->motion_data, 4), DataAdr(em->motion_data, 5)) == 0) {
        em->r_no[0] = 0xFF;
        return;
    }
    wk->add_model0 = ModInfoMgr.create(DataAdr(em->motion_data, 6), DataAdr(em->motion_data, 7));
    if (wk->add_model0) {
        em->addModel(wk->add_model0);
    }
    wk->add_model1 = ModInfoMgr.create(DataAdr(em->motion_data, 8), DataAdr(em->motion_data, 7));
    if (wk->add_model1) {
        em->addModel(wk->add_model1);
    }
    info = ModInfoMgr.create(DataAdr(em->motion_data, 9), DataAdr(em->motion_data, 5));
    if (info) {
        em->addModel(info);
    }
    if (em->type == 0) {
        info = ModInfoMgr.create(DataAdr(em->motion_data, 10), DataAdr(em->motion_data, 5));
    } else {
        info = ModInfoMgr.create(DataAdr(em->motion_data, 11), DataAdr(em->motion_data, 5));
    }
    if (info) {
        em->addModel(info);
    }
    info = ModInfoMgr.create(DataAdr(em->motion_data, 12), DataAdr(em->motion_data, 5));
    if (info) {
        em->addModel(info);
    }
    info = ModInfoMgr.create(DataAdr(em->motion_data, 13), DataAdr(em->motion_data, 5));
    if (info) {
        em->addModel(info);
    }
    em->foot_shadow = &Em10_fs_tbl;
    Em30ClothSet1(em, &wk->cloth0);
    Em30ClothSet2(em, &wk->cloth1);
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 2);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 800.0f, 700.0f, 700.0f, 3000.0f, 1, 0x2000, 10);
    em->state.setFlag(1);
    YarareInit(em, 0.0f, 0.0f, 0.0f, 400.0f, 200.0f, 1, 1);
    YarareAdd(em, &wk->yarare[0], 0.0f, 0.0f, 0.0f, 200.0f, 100.0f, 5, 1);
    YarareAdd(em, &wk->yarare[1], 0.0f, -100.0f, 0.0f, 200.0f, 200.0f, 20, 1);
    YarareAdd(em, &wk->yarare[2], 0.0f, -100.0f, 0.0f, 200.0f, 200.0f, 24, 1);
    em->setTarget(2, 0.0f, 0.0f, 0.0f);
    EspDataLoad(DataAdr(em->motion_data, 14), 0x28, ESP_DATALOAD_FLG_0);
    wk->flag = 0;
    wk->neck_ang = 0.0f;
    if (em->em_flag & 0x80000000) {
        if (wk->add_model0) {
            wk->add_model0->be_flag &= ~INFO_BE_TRANS;
        }
        if (wk->add_model1) {
            wk->add_model1->be_flag &= ~INFO_BE_TRANS;
        }
        Em30ParasiteSet(em, 0);
        Em30ParasiteSet(em, 1);
        Em30ParasiteSet(em, 2);
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    MotionSetCore(em, &em->motion, EmMotion(em, 15), NULL, 0, 1, 0);
    MotionMove(em, NULL);
    Em30_R0_Move(em);
}

static void Em30_R0_Move(cEm30* em)
{
    Em30_R1_tbl[em->r_no[1]](em);
}

static void Em30_R1_00(cEm30* em)
{
    EM30_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 15), NULL, 30, 5, 0);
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

static void Em30_R1_01(cEm30* em)
{
    EM30_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 16), NULL, 10, 5, 0);
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target_route, em->ang.y, RAD(2.8125f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        if (em->pl_dist < 4000000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em30_R0_Damage(cEm30* em)
{
    EM30_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em30_R1_Dm_tbl[em->r_no[1]](em);
}

static void Em30_R1_Dm_00(cEm30* em)
{
    EM30_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 15), NULL, 3, 1, 0);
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

static void Em30_R0_Die(cEm30* em)
{
    EM30_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em30_R1_Die_tbl[em->r_no[1]](em);
}

static void Em30_R1_Die_00(cEm30* em)
{
    EM30_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 15), NULL, 3, 1, 0);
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
static void Em30RouteCk(cEm30* em)
{
    EM30_WORK* wk = &em->wk;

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

static void Em30NeckMove(cEm30* em)
{
    EM30_WORK* wk = &em->wk;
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

/* One of the three parasites on its back, with the four parts that hang on it. */
static void Em30ParasiteSet(cEm30* em, u32 no)
{
    EM30_WORK* wk = &em->wk;
    cObj16* obj;
    u32 mdl;
    u32 tex;
    u32 mot0;
    u32 mot1;
    u32 mot2;
    u32 mot3;
    u32 mot4;
    u32 mot5;
    u32 mot6;
    u32 mot7;
    u32 mot8;
    u32 mot9;
    u32 mot10;
    u32 frame;
    Vec pos;
    Vec ang;

    frame = (*(u16*)EmMotion(em, 20) & 0x3FFF) / 4;
    mdl = (u32)EmMotion(em, 21);
    tex = (u32)EmMotion(em, 22);
    mot0 = (u32)EmMotion(em, 23);
    mot1 = (u32)EmMotion(em, 24);
    mot2 = (u32)EmMotion(em, 28);
    mot3 = (u32)EmMotion(em, 30);
    mot4 = (u32)EmMotion(em, 31);
    mot5 = (u32)EmMotion(em, 31);
    mot6 = (u32)EmMotion(em, 31);
    mot7 = (u32)EmMotion(em, 25);
    mot8 = (u32)EmMotion(em, 29);
    mot9 = (u32)EmMotion(em, 26);
    mot10 = (u32)EmMotion(em, 27);
    switch (no) {
    case 0:
    default:
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        break;
    case 1:
        pos.x = 50.0f;
        pos.y = 0.0f;
        pos.z = -50.0f;
        ang.x = 0.0f;
        ang.y = RAD(120.0f);
        ang.z = 0.0f;
        break;
    case 2:
        pos.x = -50.0f;
        pos.y = 0.0f;
        pos.z = -50.0f;
        ang.x = 0.0f;
        ang.y = RAD(-120.0f);
        ang.z = 0.0f;
        break;
    }
    wk->parasite[no] = (cObj16*)SetObj16(mdl, tex, em, em, 3, 14, &pos, &ang);
    if (wk->parasite[no]) {
        wk->parasite[no]->setMotData(mot0, mot1, mot2, mot3, mot4, mot5, mot6, mot7, mot8, mot9, mot10);
        wk->parasite[no]->setMotData(mot0, mot1, mot2, mot3, mot4, mot5, mot6, mot7, mot8, mot9, mot10);
        wk->parasite[no]->setPlDmgMot((u32)EmMotion(em, 32), 0);
    }
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = RAD(-38.0f);
    ang.y = 0.0f;
    ang.z = 0.0f;
    obj = (cObj16*)SetObj16((u32)EmMotion(em, 18), (u32)EmMotion(em, 19), em, (cEm*)wk->parasite[no], 22, 15, &pos, &ang);
    if (obj) {
        MotSetObj16(obj, (u32)EmMotion(em, 20), 4, 0);
        wk->parasite_parts[no][0] = obj;
    }
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = RAD(35.0f);
    obj = (cObj16*)SetObj16((u32)EmMotion(em, 18), (u32)EmMotion(em, 19), em, (cEm*)wk->parasite[no], 23, 15, &pos, &ang);
    if (obj) {
        MotSetObj16(obj, (u32)EmMotion(em, 20), 4, frame);
        wk->parasite_parts[no][1] = obj;
    }
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = RAD(-30.0f);
    obj = (cObj16*)SetObj16((u32)EmMotion(em, 18), (u32)EmMotion(em, 19), em, (cEm*)wk->parasite[no], 24, 15, &pos, &ang);
    if (obj) {
        MotSetObj16(obj, (u32)EmMotion(em, 20), 4, frame * 2);
        wk->parasite_parts[no][2] = obj;
    }
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    obj = (cObj16*)SetObj16((u32)EmMotion(em, 18), (u32)EmMotion(em, 19), em, (cEm*)wk->parasite[no], 25, 15, &pos, &ang);
    if (obj) {
        MotSetObj16(obj, (u32)EmMotion(em, 20), 4, frame * 3);
        wk->parasite_parts[no][3] = obj;
    }
}
