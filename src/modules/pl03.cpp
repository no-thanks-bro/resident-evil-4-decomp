/* Somebody who runs after the player; who it is, is not clear. No other part of the game asks for it by name. */
#include "at_check.h"
#include "atari.h"
#include "em.h"
#include "global.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "player.h"
#include "route.h"
#include "sub.h"

struct PL03_WORK {
    u32 flag;                        /* 0x0: 0x1 = there is a way to the player, 0x2 = pSUB is there too, 0x4 = pSUB is the target */
    u8 field_0x04[0x8];              /* 0x4 */
    float pl_ang;                    /* 0xC: how far it must turn to the player */
    float pl_ang_abs;                /* 0x10 */
    float sub_ang;                   /* 0x14: the same for pSUB */
    float sub_ang_abs;               /* 0x18 */
    float target_ang;                /* 0x1C: the same for the nearer one */
    float target_ang_abs;            /* 0x20 */
    float target_dist;               /* 0x24 */
    Vec pl_route;                    /* 0x30: where it must go to come to the player */
    Vec sub_route;                   /* 0x40 */
    Vec target_route;                /* 0x50 */
    cPlayer* target;                 /* 0x60 */
};

/* Somebody who runs after the player */
class cPl03 : public cEm {
public:
    PL03_WORK wk;                    /* 0x4D0 */

    virtual void move();
};

/* The functions of this file in their order; Pl03_R1_01 = the state r_no[1] 1. */
void Pl03Init(cEm* em);
static void Pl03_R0_Init(cPl03* em);
static void Pl03_R0_Move(cPl03* em);
static void Pl03_R1_00(cPl03* em);
static void Pl03_R1_01(cPl03* em);
static void Pl03RouteCk(cPl03* em);

typedef void (*Pl03Func)(cPl03* em);

/* By r_no[0]. */
static Pl03Func Pl03_R0_tbl[] = { Pl03_R0_Init, Pl03_R0_Move, NULL, NULL };

/* By r_no[1]. */
static Pl03Func Pl03_R1_tbl[] = { Pl03_R1_00, Pl03_R1_01 };

extern "C" void _prolog()
{
    EmInitFunc = Pl03Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Pl03Init(cEm* em)
{
    em = EmMgr.cknew<cPl03>(em);
}

void cPl03::move()
{
    wk.flag &= ~0xF;
    Pl03RouteCk(this);
    Pl03_R0_tbl[r_no[0]](this);
    partsWorldCalc();
    EmAtCheck(this);
    atari_info.move();
    SatMgr.check(this, 0);
}

static void Pl03_R0_Init(cPl03* em)
{
    PL03_WORK* wk = &em->wk;

    if (em->modelInit(DataAdr(em->motion_data, 4), DataAdr(em->motion_data, 5)) == 0) {
        return;
    }
    em->hp = 1000;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 2);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 300.0f, 250.0f, 250.0f, 2000.0f, 1, 0x2000, 10);
    YarareInit(em, 0.0f, 0.0f, 0.0f, 150.0f, 300.0f, 1, 1);
    wk->flag = 0;
    em->r_no[0] = 1;
    em->r_no[1] = 0;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 0, 1, 0);
    MotionMove(em, NULL);
    Pl03_R0_Move(em);
}

static void Pl03_R0_Move(cPl03* em)
{
    Pl03_R1_tbl[em->r_no[1]](em);
}

/* Stands until the player is far away. */
static void Pl03_R1_00(cPl03* em)
{
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 10, 5, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->pl_dist > 4000000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Goes to the player. */
static void Pl03_R1_01(cPl03* em)
{
    PL03_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 10, 5, 0);
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target_route, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        if (em->pl_dist < 1000000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* The way to the player, or to who goes with him when she is nearer. */
static void Pl03RouteCk(cPl03* em)
{
    PL03_WORK* wk = &em->wk;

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
