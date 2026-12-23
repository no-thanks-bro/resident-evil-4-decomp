/* Something that turns to the player, runs at him and strikes with its hands and feet; which creature it is, is not
   clear. */
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em09.h"
#include "at_check.h"
#include "atari.h"
#include "em_atck.h"
#include "math.h"
#include "motion.h"
#include "pad.h"
#include "player.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "route.h"
#include "sub.h"

/* The functions of this file in their order; Em09_R1_01 = the state r_no[1] 1. */
void Em09Init(cEm* em);
static void Em09DamageCk(cEm09* em);
static void Em09_R0_Init(cEm09* em);
static void Em09_R0_Move(cEm09* em);
static void Em09_R1_00(cEm09* em);
static void Em09_R1_01(cEm09* em);
static void Em09_R1_02(cEm09* em);
static void Em09_R1_03(cEm09* em);
static void Em09_R1_04(cEm09* em);
static void Em09_R1_05(cEm09* em);
static void Em09_R1_06(cEm09* em);
static void Em09_R1_07(cEm09* em);
static void Em09_R1_08(cEm09* em);
static void Em09_R1_09(cEm09* em);
static void Em09_R0_Damage(cEm09* em);
static void Em09_R1_Dm_00(cEm09* em);
static void Em09_R0_Die(cEm09* em);
static void Em09_R1_Die_00(cEm09* em);
static bool Em09AtkHitCk(cEm09* em, u32 type);
static void Em09RouteCk(cEm09* em);

typedef void (*Em09Func)(cEm09* em);

/* The blows, by their number (Em09AtkHitCk). */
static ATK_INFO Em09_atk[] = {
    { 400.0f, 8, 300, 4, 10 },
    { 400.0f, 8, 300, 0, 10 },
    { 400.0f, 8, 500, 0, 10 },
    { 250.0f, 8, 400, 0, 10 },
};

/* By r_no[0]. */
static Em09Func Em09_R0_tbl[] = { Em09_R0_Init, Em09_R0_Move, Em09_R0_Damage, Em09_R0_Die };

/* By r_no[1]. */
static Em09Func Em09_R1_tbl[] = {
    Em09_R1_00, Em09_R1_01, Em09_R1_02, Em09_R1_03, Em09_R1_04, Em09_R1_05, Em09_R1_06, Em09_R1_07, Em09_R1_08, Em09_R1_09,
};

/* The same after a hit. */
static Em09Func Em09_R1_Dm_tbl[] = { Em09_R1_Dm_00 };

/* The same for its death. */
static Em09Func Em09_R1_Die_tbl[] = { Em09_R1_Die_00 };

extern "C" void _prolog()
{
    EmInitFunc = Em09Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em09Init(cEm* em)
{
    em = EmMgr.cknew<cEm09>(em);
}

static void Em09DamageCk(cEm09* em)
{
    if (em->dmg_info.flag) {
        bool critical = (em->dmg_info.flag & 2) != 0;
        int damage;

        em->dmg_info.flag = 0;
        damage = em->dmg_info.kind != WEP_RUGER ? 150 : 33;
        if (critical) {
            damage *= 5;
        }
        LifeDownSet(em, damage, 0);
        EmDmBloodSet(em);
        if (em->hp <= 0) {
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (em->dmg_info.kind != WEP_RUGER) {
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
    }
}

void cEm09::move()
{
    Em09DamageCk(this);
    wk.flag &= ~7;
    Em09RouteCk(this);
    Em09_R0_tbl[r_no[0]](this);
    MotionMoveSub(this, &wk.motion_sub);
    partsWorldCalc();
    EmAtCheck(this);
    atari_info.move();
    SatMgr.check(this, 0);
}

static void Em09_R0_Init(cEm09* em)
{
    em->hp = 1000;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 2);
    em->setTarget(2, 0.0f, 0.0f, 0.0f);
    em->atari_info.init(0.0f, -1250.0f, 0.0f, 300.0f, 450.0f, 450.0f, 2500.0f, 1, 0x2000, 10);
    YarareInit(em, 0.0f, 0.0f, 0.0f, 300.0f, 400.0f, 2, 1);
    YarareAdd(em, &em->wk.yarare[0], 0.0f, -250.0f, 0.0f, 200.0f, 100.0f, 5, 1);
    YarareAdd(em, &em->wk.yarare[1], 0.0f, -100.0f, 0.0f, 100.0f, 100.0f, 11, 1);
    YarareAdd(em, &em->wk.yarare[2], 0.0f, -100.0f, 0.0f, 100.0f, 100.0f, 16, 1);
    YarareAdd(em, &em->wk.yarare[3], 0.0f, -100.0f, 0.0f, 200.0f, 300.0f, 24, 1);
    YarareAdd(em, &em->wk.yarare[4], 0.0f, -100.0f, 0.0f, 200.0f, 300.0f, 28, 1);
    em->modelInit(DataAdr(em->motion_data, 4), DataAdr(em->motion_data, 5));
    em->wk.flag = 0;
    em->r_no[0] = 1;
    em->r_no[1] = 0;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 0, 5, 0);
    MotionSetCore(em, &em->wk.motion_sub, EmMotion(em, 28), NULL, 0, 5, 0);
    MotionMove(em, NULL);
    Em09_R0_Move(em);
}

static void Em09_R0_Move(cEm09* em)
{
    Em09_R1_tbl[em->r_no[1]](em);
}

/* It stands and decides what to do. */
static void Em09_R1_00(cEm09* em)
{
    EM09_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 5, 5, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        break;
    }
    if (pG->pl_life > 0) {
        if (em->pl_dist < 2250000.0f) {
            if (wk->pl_ang_abs < RAD(45.0f)) {
                Em09SetState(em, 1, 8);
            } else {
                Em09SetState(em, 1, 9);
            }
        } else if (em->pl_dist > 2250000.0f) {
            Em09SetState(em, 1, 1);
        } else if (em->pl_dist > 25000000.0f && (wk->flag & 1)) {
            Em09SetState(em, 1, 4);
        }
    }
}

static void Em09_R1_01(cEm09* em)
{
    EM09_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 31), NULL, 5, 5, em->r_no[3]);
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target_route, em->ang.y, RAD(2.8125f));
        MotionMove(em, NULL);
        break;
    }
    if (pG->pl_life <= 0) {
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

/* It fades away. */
static void Em09_R1_02(cEm09* em)
{
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 5, 5, 0);
        em->hp = 0;
        em->atari_info.off();
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        em->alpha -= 0.1f;
        if (em->alpha < 0.0f) {
            em->alpha = 0.0f;
            em->be_flag &= ~BE_TRANS;
            em->r_no[2]++;
        }
        break;
    }
}

static void Em09_R1_03(cEm09* em)
{
    EM09_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (wk->pl_ang < 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 19), NULL, 3, 5, 0);
            em->r_no[3] = 0;
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 20), NULL, 3, 5, 0);
            em->r_no[3] = 1;
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (em->r_no[3] == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 8;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 42;
            }
        }
        break;
    }
}

static void Em09_R1_04(cEm09* em)
{
    EM09_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        switch (em->r_no[3]) {
        case 0:
        default:
            if (Rnd() & 1) {
                MotionSetCore(em, &em->motion, EmMotion(em, 9), NULL, 5, 5, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 16), NULL, 5, 5, 0);
            }
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 17), NULL, 5, 5, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 18), NULL, 5, 5, 0);
            break;
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 16), NULL, 5, 5, 0);
            break;
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->flag & 1) {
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
        }
        break;
    }
}

/* It turns to where it wants to go. */
static void Em09_R1_05(cEm09* em)
{
    EM09_WORK* wk = &em->wk;
    void* mot;
    float ang;

    switch (em->r_no[2]) {
    case 0:
        if (wk->pl_ang_abs < RAD(45.0f)) {
            mot = EmMotion(em, 11);
            ang = em->ang.y;
            em->r_no[3] = 0;
        } else if (wk->pl_ang_abs > RAD(135.0f)) {
            mot = EmMotion(em, 12);
            ang = em->ang.y + PI;
            ang = LIMIT_ANGLE(ang);
            em->r_no[3] = 1;
        } else if (wk->pl_ang > 0.0f) {
            mot = EmMotion(em, 13);
            ang = em->ang.y + RAD(90.0f);
            ang = LIMIT_ANGLE(ang);
            em->r_no[3] = 2;
        } else {
            mot = EmMotion(em, 10);
            ang = em->ang.y - RAD(90.0f);
            ang = LIMIT_ANGLE(ang);
            em->r_no[3] = 3;
        }
        MotionSetCore(em, &em->motion, mot, NULL, 5, 5, 0);
        wk->turn_ang = Muku(&em->pos, &wk->target_route, ang, PI);
        em->r_no[2]++;
    case 1:
        ang = Muku2(wk->turn_ang, 0.0f, RAD(5.625f));
        em->ang.y -= ang;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        wk->turn_ang += ang;
        wk->turn_ang = LIMIT_ANGLE(wk->turn_ang);
        if (MotionMove(em, NULL)) {
            switch (em->r_no[3]) {
            case 0:
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 1:
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 7;
                break;
            case 2:
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            case 3:
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 4;
                break;
            }
        } else if (wk->pl_ang_abs < RAD(45.0f) && em->pl_dist < 2250000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* It runs; when nothing is in the way it aims beside the player. */
static void Em09_R1_06(cEm09* em)
{
    EM09_WORK* wk = &em->wk;
    float dist = 0.0f;
    float ang = 0.0f;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 14), NULL, 5, 5, em->r_no[3]);
        wk->timer = 5;
        em->r_no[2]++;
    case 1:
        if (wk->flag & 1) {
            Mtx mat;
            Vec pos;

            pos.x = -600.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            RotMatrix(mat, em->ang);
            PSMTXMultVec(mat, &pos, &pos);
            PSVECAdd(&pPL->pos, &pos, &pos);
            dist = SQ_DIST_XZ(&em->pos, &pPL->pos);
            ang = fabsf(Muku(&em->pos, &pPL->pos, em->ang.y, PI));
            if (dist > 30250000.0f || ang > RAD(5.625f)) {
                em->ang.y += Muku(&em->pos, &pos, em->ang.y, RAD(4.0f));
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            }
        } else {
            em->ang.y += Muku(&em->pos, &wk->target_route, em->ang.y, RAD(5.625f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->timer == 0 || --wk->timer == 0 || ang > RAD(90.0f)) {
                em->r_no[2]++;
                break;
            }
        }
        if (ang < RAD(90.0f) && dist < 9000000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 15), NULL, 3, 5, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            if (wk->pl_ang_abs > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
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

static void Em09_R1_07(cEm09* em)
{
    EM09_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 22), EmMotion(em, 33), 3, 5, 0);
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_flag & 1) {
            Em09AtkHitCk(em, 2);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Three blows one after the other. */
static void Em09_R1_08(cEm09* em)
{
    EM09_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 21), EmMotion(em, 32), 3, 5, 0);
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_flag & 4) {
            em->ang.y += Muku(&em->pos, &wk->target_route, em->ang.y, RAD(11.25f));
        }
        if (em->motion.seq_flag & 1) {
            Em09AtkHitCk(em, 0);
        }
        if (MotionMove(em, NULL) || (em->motion.seq_flag & 2)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 25), EmMotion(em, 36), 3, 5, 0);
        if (wk->atk_hit) {
            pPL->dmg_info.time = 0;
        }
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 3:
        if (em->motion.seq_flag & 4) {
            em->ang.y += Muku(&em->pos, &wk->target_route, em->ang.y, RAD(11.25f));
        }
        if (em->motion.seq_flag & 1) {
            Em09AtkHitCk(em, 0);
        }
        if (MotionMove(em, NULL) || (em->motion.seq_flag & 2)) {
            em->r_no[2]++;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 26), EmMotion(em, 37), 3, 5, 0);
        if (wk->atk_hit) {
            pPL->dmg_info.time = 0;
        }
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 5:
        if (em->motion.seq_flag & 4) {
            em->ang.y += Muku(&em->pos, &wk->target_route, em->ang.y, RAD(11.25f));
        }
        if (em->motion.seq_flag & 1) {
            Em09AtkHitCk(em, 1);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em09_R1_09(cEm09* em)
{
    EM09_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (wk->pl_ang < 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 24), EmMotion(em, 35), 3, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 23), EmMotion(em, 34), 3, 5, 0);
        }
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_flag & 1) {
            Em09AtkHitCk(em, 3);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em09_R0_Damage(cEm09* em)
{
    Em09_R1_Dm_tbl[em->r_no[1]](em);
}

static void Em09_R1_Dm_00(cEm09* em)
{
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 30), NULL, 3, 1, 0);
        em->r_no[2]++;
        break;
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

static void Em09_R0_Die(cEm09* em)
{
    Em09_R1_Die_tbl[em->r_no[1]](em);
}

static void Em09_R1_Die_00(cEm09* em)
{
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 29), NULL, 3, 1, 0);
        em->r_no[2]++;
        break;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            em->atari_info.off();
        }
        break;
    case 2:
        MotionMove(em, NULL);
        break;
    }
}

/* Its hands and feet against the player. */
static bool Em09AtkHitCk(cEm09* em, u32 type)
{
    EM09_WORK* wk = &em->wk;
    ATK_INFO* atk;
    cParts* parts;

    if (wk->atk_hit) {
        return false;
    }
    atk = &Em09_atk[type];
    parts = em->getPartsPtr(14);
    if (EmAtkHitCk(atk, &parts->world, &parts->older_world, 0)) {
        EmPlBloodSet2(em, &parts->world, 1, 0xFF, 0xFF);
        VibSetData(DataAdr(pG->core_data, 7), 7, 1);
        wk->atk_hit = 1;
        return true;
    }
    parts = em->getPartsPtr(15);
    if (EmAtkHitCk(atk, &parts->world, &parts->older_world, 0)) {
        EmPlBloodSet2(em, &parts->world, 1, 0xFF, 0xFF);
        VibSetData(DataAdr(pG->core_data, 7), 7, 1);
        wk->atk_hit = 1;
        return true;
    }
    parts = em->getPartsPtr(18);
    if (EmAtkHitCk(atk, &parts->world, &parts->older_world, 0)) {
        EmPlBloodSet2(em, &parts->world, 1, 0xFF, 0xFF);
        VibSetData(DataAdr(pG->core_data, 7), 7, 1);
        wk->atk_hit = 1;
        return true;
    }
    parts = em->getPartsPtr(19);
    if (EmAtkHitCk(atk, &parts->world, &parts->older_world, 0)) {
        EmPlBloodSet2(em, &parts->world, 1, 0xFF, 0xFF);
        VibSetData(DataAdr(pG->core_data, 7), 7, 1);
        wk->atk_hit = 1;
        return true;
    }
    return false;
}

static void Em09RouteCk(cEm09* em)
{
    EM09_WORK* wk = &em->wk;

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
}
