#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em2e.h"
#include "at_check.h"
#include "atari.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_set.h"
#include "est.h"
#include "light.h"
#include "math.h"
#include "new.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"

/* The functions of this file in their order; Em2e_R1_03 = the state r_no[1] 3. */
void Em2eInit(cEm* em);
static void Em2eDamageCk(cEm2e* em);
static void Em2e_R0_Init(cEm2e* em);
static void Em2e_R0_Move(cEm2e* em);
static void Em2e_R1_00(cEm2e* em);
static void Em2e_R1_01(cEm2e* em);
static void Em2e_R1_02(cEm2e* em);
static void Em2e_R1_03(cEm2e* em);
static void Em2e_R1_04(cEm2e* em);
static void Em2e_R1_05(cEm2e* em);
static void Em2e_R0_Damage(cEm2e* em);
static void Em2e_R0_Die(cEm2e* em);
static void Em2e_R1_Die_00(cEm2e* em);
static void Em2eWingMove(cEm2e* em);
static void Em2eWallMove(cEm2e* em);

typedef void (*Em2eFunc)(cEm2e* em);

/* By r_no[0]. */
static Em2eFunc Em2e_R0_tbl[] = {
    Em2e_R0_Init, Em2e_R0_Move, Em2e_R0_Damage, Em2e_R0_Die, (Em2eFunc)Em_R0_Scenario,
};

/* By r_no[1]: 0 to 2 on the floor, 3 to 5 on a wall. */
static Em2eFunc Em2e_R1_tbl[] = {
    Em2e_R1_00, Em2e_R1_01, Em2e_R1_02, Em2e_R1_03, Em2e_R1_04, Em2e_R1_05,
};

/* The same for its death. */
static Em2eFunc Em2e_R1_Die_tbl[] = { Em2e_R1_Die_00 };

extern "C" void _prolog()
{
    EmInitFunc = Em2eInit;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em2eInit(cEm* em)
{
    em = EmMgr.cknew<cEm2e>(em);
}

static void Em2eDamageCk(cEm2e* em)
{
    EM2E_WORK* wk = &em->wk;

    if (em->hp > 0 && STA_CK(STATUS_FLAG_20) && !(em->wk.flag & 2)) {
        if (SQ_DIST(&pPL->pos, &em->pos) < 160000.0f) {
            em->hp = 0;
            EstSet(em, -1, NULL, NULL, 0x26, 0, 0, 0, em, NULL);
            SndCall(8, 4, &em->pos, em->id, 0, em);
            EmSetDie(em);
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
    }
    if (em->dmg_info.flag) {
        em->dmg_info.flag = 0;
        em->hp = 0;
        if (wk->flag & 2) {
            Vec ang;

            ang.x = 0.0f;
            ang.y = Vu0Atan2f(wk->normal.x, wk->normal.z);
            ang.z = 0.0f;
            EstSet(NULL, -1, &em->pos, &ang, 0x26, 1, 0, 0, NULL, NULL);
        } else {
            EstSet(em, -1, NULL, NULL, 0x26, 0, 0, 0, em, NULL);
        }
        SndCall(8, 4, &em->pos, em->id, 0, em);
        EmSetDie(em);
        em->r_no[0] = 3;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

void cEm2e::move()
{
    EM2E_WORK* w = &wk;

    Em2eDamageCk(this);
    Em2e_R0_tbl[r_no[0]](this);
    if (r_no[0] == 0xFF) {
        EmMgr.destroy(this);
        return;
    }
    if (hp > 0) {
        EmAtCheck(this);
        atari_info.move();
        if (!(w->flag & 2)) {
            SatMgr.check(this, 0);
        }
    }
}

static void Em2e_R0_Init(cEm2e* em)
{
    EM2E_WORK* wk = &em->wk;

    switch (em->field_0x11d) {
    case 0:
    default:
        if (em->modelInit(DataAdr(em->field_0x480, 4), DataAdr(em->field_0x480, 5)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    case 1:
        if (em->modelInit(DataAdr(em->field_0x480, 4), DataAdr(em->field_0x480, 6)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    }
    em->setStatus(EM_STATUS_1);
    em->be_flag &= ~0x1000000;
    em->setStatus(EM_STATUS_B);
    EspDataLoad(DataAdr(em->field_0x480, 7), 0x26, ESP_DATALOAD_FLG_0);
    em->hp = 1;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 500.0f, 500.0f }, 2);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 150.0f, 150.0f, 150.0f, 300.0f, 1, 0x2000, 10);
    em->atari_info.offOba();
    em->be_flag &= ~0x10;
    YarareInit(em, 0.0f, 0.0f, 0.0f, 100.0f, 50.0f, 1, 1);
    wk->flag = 0;
    wk->wing_ang = 0.0f;
    wk->normal.x = 0.0f;
    wk->normal.y = 1.0f;
    wk->normal.z = 0.0f;
    switch (em->field_0x4bd) {
    case 0:
    default:
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 1: {
        Mtx mat;
        Vec from;
        Vec to;
        Vec hit;
        Vec normal;

        PSMTXRotRad(mat, 'y', em->ang.y);
        TransMatrix(mat, em->pos);
        from.x = 0.0f;
        from.y = 0.0f;
        from.z = 0.0f;
        to.x = 0.0f;
        to.y = 0.0f;
        to.z = 2000.0f;
        PSMTXMultVec(mat, &from, &from);
        PSMTXMultVec(mat, &to, &to);
        if (SatMgr.hitCheck(from, to, &hit, &normal, 0, 0)) {
            em->pos = hit;
            wk->normal = normal;
        }
        em->atari_info.offSca();
        em->r_no[0] = 1;
        em->r_no[1] = 3;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
    }
    Em2e_R0_Move(em);
}

static void Em2e_R0_Move(cEm2e* em)
{
    Em2e_R1_tbl[em->r_no[1]](em);
}

static void Em2e_R1_00(cEm2e* em)
{
    EM2E_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = Rnd() % 90 + 60;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            if (Rnd() & 1) {
                em->r_no[0] = 1;
                em->r_no[1] = 0;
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
    RotMatrix(em->field_0x10, em->ang);
    TransMatrix(em->field_0x10, em->pos);
    ScaleMatrix(em->field_0x10, em->sca);
    em->partsMatCalc();
    em->partsWorldCalc();
}

static void Em2e_R1_01(cEm2e* em)
{
    EM2E_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = Rnd() % 60 + 30;
        em->r_no[2]++;
    case 1: {
        Vec speed;

        speed.x = 0.0f;
        speed.y = 0.0f;
        speed.z = 10.0f;
        PSMTXMultVecSR(em->field_0x10, &speed, &speed);
        PSVECAdd(&em->pos, &speed, &em->pos);
        Em2eWingMove(em);
        if (wk->timer) {
            wk->timer--;
        } else {
            if (Rnd() & 3) {
                em->r_no[0] = 1;
                em->r_no[1] = 0;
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
    RotMatrix(em->field_0x10, em->ang);
    TransMatrix(em->field_0x10, em->pos);
    ScaleMatrix(em->field_0x10, em->sca);
    em->partsMatCalc();
    em->partsWorldCalc();
}

static void Em2e_R1_02(cEm2e* em)
{
    EM2E_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = Rnd() % 45 + 15;
        wk->turn = Rnd() & 1;
        em->r_no[2]++;
    case 1:
        if (wk->turn) {
            em->ang.y += RAD(2.8125f);
        } else {
            em->ang.y -= RAD(2.8125f);
        }
        Em2eWingMove(em);
        if (wk->timer) {
            wk->timer--;
        } else {
            if (Rnd() & 3) {
                em->r_no[0] = 1;
                em->r_no[1] = 0;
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
    RotMatrix(em->field_0x10, em->ang);
    TransMatrix(em->field_0x10, em->pos);
    ScaleMatrix(em->field_0x10, em->sca);
    em->partsMatCalc();
    em->partsWorldCalc();
}

static void Em2e_R1_03(cEm2e* em)
{
    EM2E_WORK* wk = &em->wk;

    wk->flag |= 2;
    switch (em->r_no[2]) {
    case 0:
        wk->timer = Rnd() % 90 + 60;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em2eWallMove(em);
    em->partsMatCalc();
    em->partsWorldCalc();
}

static void Em2e_R1_04(cEm2e* em)
{
    EM2E_WORK* wk = &em->wk;

    wk->flag |= 2;
    switch (em->r_no[2]) {
    case 0:
        wk->timer = 15;
        em->r_no[2]++;
    case 1: {
        Vec speed;

        speed.x = 0.0f;
        speed.y = 0.0f;
        speed.z = 10.0f;
        PSMTXMultVecSR(em->field_0x10, &speed, &speed);
        PSVECAdd(&em->pos, &speed, &em->pos);
        Em2eWingMove(em);
        if (wk->timer) {
            wk->timer--;
        } else {
            if (Rnd() & 3) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 5;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    }
    Em2eWallMove(em);
    em->partsMatCalc();
    em->partsWorldCalc();
}

static void Em2e_R1_05(cEm2e* em)
{
    EM2E_WORK* wk = &em->wk;

    wk->flag |= 2;
    switch (em->r_no[2]) {
    case 0:
        wk->timer = 15;
        wk->turn = em->list_no & 1;
        em->r_no[2]++;
    case 1: {
        Mtx rot;

        PSMTXRotRad(rot, 'y', wk->turn ? RAD(2.8125f) : -RAD(2.8125f));
        PSMTXConcat(em->field_0x10, rot, em->field_0x10);
        TransMatrix(em->field_0x10, em->pos);
        Em2eWingMove(em);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    }
    Em2eWallMove(em);
    em->partsMatCalc();
    em->partsWorldCalc();
}

static void Em2e_R0_Damage(cEm2e* em)
{
    Em2e_R1_Die_tbl[em->r_no[1]](em);
}

static void Em2e_R0_Die(cEm2e* em)
{
    Em2e_R1_Die_tbl[em->r_no[1]](em);
}

static void Em2e_R1_Die_00(cEm2e* em)
{
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        em->be_flag &= ~2;
        em->r_no[2]++;
        break;
    }
}

/* The two wings go up and down. */
static void Em2eWingMove(cEm2e* em)
{
    EM2E_WORK* wk = &em->wk;
    cParts* right = em->getPartsPtr(2);
    cParts* left = em->getPartsPtr(3);

    right->ang.y = wk->wing_ang;
    left->ang.y = -wk->wing_ang;
    if (wk->flag & 1) {
        wk->wing_ang += RAD(2.8125f);
        if (wk->wing_ang >= RAD(11.25f)) {
            wk->wing_ang = RAD(11.25f);
            wk->flag &= ~1;
        }
    } else {
        wk->wing_ang -= RAD(2.8125f);
        if (wk->wing_ang <= -RAD(11.25f)) {
            wk->wing_ang = -RAD(11.25f);
            wk->flag |= 1;
        }
    }
}

/* Keeps it on the wall, with its back away from it. */
static void Em2eWallMove(cEm2e* em)
{
    EM2E_WORK* wk = &em->wk;
    Vec normal;
    Vec hit;
    Vec from;
    Vec to;
    Vec up;
    Vec axis;
    Mtx rot;
    float ang;

    PSVECScale(&wk->normal, &from, 500.0f);
    PSVECScale(&wk->normal, &to, -2000.0f);
    PSVECAdd(&em->pos, &from, &from);
    PSVECAdd(&em->pos, &to, &to);
    if (SatMgr.hitCheck(from, to, &hit, &normal, 0, 0)) {
        em->pos = hit;
        wk->normal = normal;
    }
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    PSMTXMultVecSR(em->field_0x10, &up, &up);
    VECNormalize(&up, &up);
    PSVECCrossProduct(&up, &wk->normal, &axis);
    ang = acosf(PSVECDotProduct(&up, &wk->normal));
    if (ang > 0.001f) {
        PSMTXRotAxisRad(rot, &axis, ang);
        PSMTXConcat(rot, em->field_0x10, em->field_0x10);
    }
    TransMatrix(em->field_0x10, em->pos);
}
