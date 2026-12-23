/* The helicopter that helps the player; its pilot speaks. */
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em3d.h"
#include "at_check.h"
#include "atari.h"
#include "eff_sys.h"
#include "em_dmg.h"
#include "em_set.h"
#include "espgen42.h"
#include "est.h"
#include "light.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "new.h"
#include "obj_missile.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sub.h"

/* The functions of this file in their order; Em3d_R1_01 = the state r_no[1] 1. */
void Em3dInit(cEm* em);
static void Em3dDamageCk(cEm3d* em);
static void Em3d_R0_Init(cEm3d* em);
static void Em3d_R0_Move(cEm3d* em);
static void Em3d_R1_00(cEm3d* em);
static void Em3d_R1_01(cEm3d* em);
static void Em3d_R1_02(cEm3d* em);
static void Em3d_R1_03(cEm3d* em);
static void Em3dRotorMove(cEm3d* em);
static void Em3dGunMove(cEm3d* em);
static void Em3dBodyMove(cEm3d* em);
static void Em3dSwayMove(cEm3d* em);
static bool Em3dTargetSearch(cEm3d* em);
static void Em3dTargetCk(cEm3d* em);
static void Em3dMissileFire(cEm3d* em);

typedef void (*Em3dFunc)(cEm3d* em);

/* A line of the pilot at the bottom of the screen. */
#define Em3dMesSet(no) \
    cMes.MesSet(no, 100, 336 - cMes.getMes(0)->getLineSpace() - cMes.getMes(0)->getHeight() - 1, 0x2000052, 0, 0, 4)

/* By r_no[0]. */
static Em3dFunc Em3d_R0_tbl[] = { Em3d_R0_Init, Em3d_R0_Move, NULL, NULL };

/* By r_no[1]. */
static Em3dFunc Em3d_R1_tbl[] = { Em3d_R1_00, Em3d_R1_01, Em3d_R1_02, Em3d_R1_03 };

/* The parts on which the missiles hang. */
static u8 Em3d_missile_tbl[] = { 12, 13, 14, 15 };

/* Where it stands in the air while it shoots at a target. */
Vec em3d_move_pos[8] = {
    { 64477.0f, 16694.0f, 39279.0f },
    { 71742.0f, 18189.0f, 6156.0f },
    { 76500.0f, 21158.0f, 11073.0f },
    { 78400.0f, 22195.0f, 18985.0f },
    { 30104.0f, 18091.0f, -7604.0f },
    { 38118.0f, 17783.0f, -12089.0f },
    { 39018.0f, 17783.0f, -11119.0f },
    { 38763.0f, 22559.0f, -319.0f },
};

/* The targets. */
Vec em3d_target_pos[8] = {
    { 60169.0f, 12923.0f, 27734.0f },
    { 69984.0f, 11609.0f, 25335.0f },
    { 61087.0f, 12269.0f, 14072.0f },
    { 76253.0f, 15319.0f, 6588.0f },
    { 41774.0f, 10000.0f, -12444.0f },
    { 35073.0f, 10920.0f, 730.0f },
    { 27033.0f, 6732.0f, -13125.0f },
    { 25807.0f, 13198.0f, -13498.0f },
};

extern "C" void _prolog()
{
    EmInitFunc = Em3dInit;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void cEm3d::setNoSuspend(int on)
{
    EM3D_WORK* w = &wk;

    cModel::setNoSuspend(on);
    for (u32 i = 0; i < 4; i++) {
        if (w->missile[i]) {
            w->missile[i]->setNoSuspend(on);
        }
    }
}

void Em3dInit(cEm* em)
{
    EmMgr.cknew<cEm3d>(em);
}

static void Em3dDamageCk(cEm3d* em)
{
    EM3D_WORK* wk = &em->wk;
    int near;

    if (em->dmg_info.flag) {
        em->dmg_info.flag = 0;
        if (wk->voice_timer == 0) {
            near = 0;
            if (SQ_DIST(&em->dmg_info.pos, &pPL->pos) < 9000000.0f) {
                near = 1;
            }
            if (em->dmg_info.kind == WEP_LAUNCHER) {
                near = 1;
            }
            if (em->dmg_info.kind == WEP_BLAST) {
                near = 1;
            }
            if (em->dmg_info.kind == WEP_HAND_GRE) {
                near = 1;
            }
            if (near) {
                SndStop(wk->voice, 0);
                wk->voice = SndCall(6, 0x6D, &em->pos, 0, 0, em);
                Em3dMesSet(3);
                wk->voice_timer = 90;
            } else {
                SndStop(wk->voice, 0);
                wk->voice = SndCall(6, 0x6C, &em->pos, 0, 0, em);
                Em3dMesSet(2);
                wk->voice_timer = 90;
            }
        }
    }
}

void cEm3d::move()
{
    EM3D_WORK* w = &wk;

    if (r_no[0]) {
        Em3dDamageCk(this);
    }
    w->flag &= ~0x47;
    if (w->voice_timer) {
        w->voice_timer--;
    }
    Em3d_R0_tbl[r_no[0]](this);
    if (r_no[0] == 0xFF) {
        EmMgr.destroy(this);
        return;
    }
    Em3dTargetCk(this);
    Em3dBodyMove(this);
    Em3dRotorMove(this);
    partsWorldCalc();
    hp = 0;
    Em3dGunMove(this);
    hp = 1;
    atari_info.move();
    SatMgr.check(this, 0);
    if (w->flag & 8) {
        SndStop(w->voice, 0);
        w->voice = SndCall(6, 0x6C, &pos, 0, 0, this);
        Em3dMesSet(2);
        w->voice_timer = 90;
    }
    w->flag &= ~8;
}

static void Em3d_R0_Init(cEm3d* em)
{
    EM3D_WORK* wk = &em->wk;

    if (em->modelInit(DataAdr(em->motion_data, 5), DataAdr(em->motion_data, 6)) == 0) {
        em->r_no[0] = 0xFF;
        return;
    }
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 2);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 800.0f, 700.0f, 700.0f, 3000.0f, 1, 0x2000, 10);
    em->atari_info.off();
    em->setStatus(EM_STATUS_1);
    em->be_flag &= ~0x1000000;
    em->be_flag &= ~BE_FOOT_SHADOW;
    em->setStatus(EM_STATUS_B);
    YarareInit(em, 0.0f, 750.0f, -3000.0f, 1500.0f, 6000.0f, 1, 0x45);
    em->cEm::setTarget(2, 0.0f, 0.0f, 0.0f);
    EspDataLoad(DataAdr(em->motion_data, 4), 0x32, ESP_DATALOAD_FLG_0);
    wk->flag = 0;
    wk->gun_timer = 0;
    wk->sway[0] = fRand1_1() * PI;
    wk->sway[1] = fRand1_1() * PI;
    wk->sway[2] = fRand1_1() * PI;
    wk->sway_speed[0] = fRand0_1() * RAD(10.0f) + RAD(10.0f);
    wk->sway_speed[1] = fRand0_1() * RAD(3.0f) + RAD(8.0f);
    wk->sway_speed[2] = fRand0_1() * RAD(3.0f) + RAD(14.0f);
    wk->speed.x = 0.0f;
    wk->speed.y = 0.0f;
    wk->speed.z = 0.0f;
    wk->range = 12000.0f;
    wk->pos_no = 0;
    wk->target = NULL;
    wk->field_0x368 = 150;
    for (u32 i = 0; i < 4; i++) {
        Vec pos;
        Vec ang;
        cObjMissile* missile;

        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        missile = SetHeliMissile(DataAdr(em->motion_data, 7), DataAdr(em->motion_data, 8), &pos, &ang, 0);
        wk->missile[i] = missile;
        if (missile) {
            missile->setParent(em, Em3d_missile_tbl[i], 0);
        }
    }
    wk->patrol_pos = em3d_move_pos[0];
    EstSet(em, -1, NULL, NULL, 0x32, 0, 1, 0, em, NULL);
    EstSet(em, -1, NULL, NULL, 0x32, 3, 1, 0, em, NULL);
    em->r_no[0] = 1;
    em->r_no[1] = 0;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    SndCall(6, 0, &em->pos, 0, 0, em);
    Em3d_R0_Move(em);
}

static void Em3d_R0_Move(cEm3d* em)
{
    Em3d_R1_tbl[em->r_no[1]](em);
}

/* It waits over a place until it is given a target. */
static void Em3d_R1_00(cEm3d* em)
{
    EM3D_WORK* wk = &em->wk;
    float ang;

    wk->flag |= 0x40;
    Vec target = wk->patrol_pos;
    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3]) {
            wk->timer = 30;
        } else {
            wk->timer = 0;
        }
        em->r_no[3] = 0;
        wk->flag &= ~0x10;
        wk->timer2 = Rnd() % 90 + 90;
        wk->target = NULL;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->flag |= 2;
        }
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.95f);
        Em3dSwayMove(em);
        ang = Muku(&em->pos, &target, em->ang.y, PI) * 0.05f;
        if (ang > RAD(2.0f)) {
            ang = RAD(2.0f);
        }
        if (ang < -RAD(2.0f)) {
            ang = -RAD(2.0f);
        }
        em->ang.y += ang;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (wk->timer2) {
            wk->timer2--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 2:
        wk->timer = Rnd() % 30 + 120;
        em->r_no[2]++;
    case 3: {
        Vec v;

        wk->flag |= 2;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 30.0f;
        if (em->pos.y < 25000.0f) {
            v.y = 15.0f;
        }
        PSMTXMultVecSR(em->mat, &v, &v);
        PSVECAdd(&wk->speed, &v, &wk->speed);
        em->ang.y += RAD(0.703125f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.95f);
        Em3dSwayMove(em);
        if ((wk->flag & 0x20) && SQ_DIST(&wk->patrol_pos, &pPL->pos) > 25000000.0f) {
            wk->flag |= 1;
        }
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[2] = 0;
        }
        break;
    }
    }
    RotMatrix(em->mat, em->ang);
    TransMatrix(em->mat, em->pos);
    ScaleMatrix(em->mat, em->sca);
    em->partsMatCalc();
    if (wk->target_on) {
        wk->target_on = 0;
        em->r_no[0] = 1;
        em->r_no[1] = 1;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

/* It flies to the target. */
static void Em3d_R1_01(cEm3d* em)
{
    EM3D_WORK* wk = &em->wk;
    float ang;
    Vec v;
    Vec target = em3d_target_pos[wk->pos_no];
    Vec move_pos = em3d_move_pos[wk->pos_no];

    switch (em->r_no[2]) {
    case 0:
        SndStop(wk->voice, 0);
        wk->voice = SndCall(6, 0x69, &em->pos, 0, 0, em);
        em->r_no[2]++;
    case 1:
        ang = Muku(&em->pos, &move_pos, em->ang.y, PI) * 0.1f;
        if (ang > RAD(2.0f)) {
            ang = RAD(2.0f);
        }
        if (ang < -RAD(2.0f)) {
            ang = -RAD(2.0f);
        }
        em->ang.y += ang;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.95f);
        Em3dSwayMove(em);
        ang = Muku(&em->pos, &move_pos, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang < RAD(2.0f)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        wk->speed.x = 0.0f;
        wk->speed.y = 0.0f;
        wk->speed.z = 0.0f;
        em->r_no[2]++;
    case 3:
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 30.0f;
        if (em->pos.y > move_pos.y + 500.0f) {
            v.y = -15.0f;
        }
        if (em->pos.y < move_pos.y - 500.0f) {
            v.y = 15.0f;
        }
        PSMTXMultVecSR(em->mat, &v, &v);
        PSVECAdd(&wk->speed, &v, &wk->speed);
        ang = Muku(&em->pos, &move_pos, em->ang.y, PI) * 0.05f;
        if (ang > RAD(2.0f)) {
            ang = RAD(2.0f);
        }
        if (ang < -RAD(2.0f)) {
            ang = -RAD(2.0f);
        }
        em->ang.y += ang;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.95f);
        Em3dSwayMove(em);
        if (SQ_DIST_XZ(&em->pos, &move_pos) < 9000000.0f) {
            wk->target = NULL;
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    RotMatrix(em->mat, em->ang);
    TransMatrix(em->mat, em->pos);
    ScaleMatrix(em->mat, em->sca);
    em->partsMatCalc();
}

/* It shoots at the enemies near the target. */
static void Em3d_R1_02(cEm3d* em)
{
    EM3D_WORK* wk = &em->wk;
    float ang;
    Vec target = em3d_target_pos[wk->pos_no];
    Vec move_pos = em3d_move_pos[wk->pos_no];

    switch (em->r_no[2]) {
    case 0:
        wk->timer = 240;
        wk->timer2 = 0;
        wk->warned = 0;
        em->r_no[2]++;
    case 1:
        if (em->pos.y > move_pos.y + 500.0f) {
            wk->speed.y = -15.0f;
        }
        if (em->pos.y < move_pos.y - 500.0f) {
            wk->speed.y = 15.0f;
        }
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.93f);
        Em3dSwayMove(em);
        ang = Muku(&em->pos, &target, em->ang.y, PI) * 0.05f;
        if (ang > RAD(2.0f)) {
            ang = RAD(2.0f);
        }
        if (ang < -RAD(2.0f)) {
            ang = -RAD(2.0f);
        }
        em->ang.y += ang;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (wk->target == NULL) {
            Em3dTargetSearch(em);
            if (wk->target) {
                wk->timer2++;
            }
        }
        if (wk->timer == 0) {
            Em3dMissileFire(em);
            em->r_no[2]++;
            break;
        }
        wk->timer--;
        if (wk->voice_timer == 0 && SQ_DIST(&pPL->pos, &target) < 64000000.0f) {
            wk->voice = SndCall(6, 0x6E, &em->pos, 0, 0, em);
            Em3dMesSet(4);
            wk->voice_timer = 90;
            if (wk->warned == 0) {
                wk->warned = 1;
                if (wk->timer > 30 && wk->timer < 240) {
                    wk->timer = 240;
                }
            }
        }
        if (wk->timer < 30) {
            wk->flag |= 4;
        }
        break;
    case 2:
        wk->timer = 45;
        em->r_no[2]++;
    case 3:
        if (em->pos.y > move_pos.y + 500.0f) {
            wk->speed.y = -30.0f;
        }
        if (em->pos.y < move_pos.y - 500.0f) {
            wk->speed.y = 30.0f;
        }
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.95f);
        Em3dSwayMove(em);
        ang = Muku(&em->pos, &target, em->ang.y, PI) * 0.1f;
        if (ang > RAD(12.0f)) {
            ang = RAD(12.0f);
        }
        if (ang < -RAD(12.0f)) {
            ang = -RAD(12.0f);
        }
        em->ang.y += ang;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (wk->timer) {
            wk->timer--;
            break;
        }
        wk->pos_no++;
        if (wk->pos_no >= 8) {
            wk->pos_no = 0;
        }
        if (pG->pl_life > 0 && wk->voice_timer == 0) {
            if (wk->timer2 >= 3) {
                wk->voice = SndCall(6, 0x72, &em->pos, 0, 0, em);
                Em3dMesSet(6);
                wk->voice_timer = 90;
            } else {
                wk->voice = SndCall(6, 0x71, &em->pos, 0, 0, em);
                Em3dMesSet(5);
                wk->voice_timer = 90;
            }
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        break;
    }
    RotMatrix(em->mat, em->ang);
    TransMatrix(em->mat, em->pos);
    ScaleMatrix(em->mat, em->sca);
    em->partsMatCalc();
    ang = Muku(&em->pos, &target, em->ang.y, PI);
    ang = ABSF(ang);
    if (ang < RAD(30.0f)) {
        wk->flag |= 1;
    }
}

/* It comes from the side to the place that was set. */
static void Em3d_R1_03(cEm3d* em)
{
    EM3D_WORK* wk = &em->wk;
    Mtx mat;
    float ang;
    Vec target = em3d_target_pos[wk->pos_no];
    Vec move_pos = em3d_move_pos[wk->pos_no];

    switch (em->r_no[2]) {
    case 0:
        PSMTXRotRad(mat, 'y', em->ang.y);
        wk->speed.x = 1000.0f;
        wk->speed.y = 0.0f;
        wk->speed.z = 0.0f;
        PSMTXMultVecSR(mat, &wk->speed, &wk->speed);
        wk->timer = 45;
        em->r_no[2]++;
    case 1:
        ang = Muku(&em->pos, &move_pos, em->ang.y, PI) * 0.1f;
        if (ang > RAD(2.0f)) {
            ang = RAD(2.0f);
        }
        if (ang < -RAD(2.0f)) {
            ang = -RAD(2.0f);
        }
        em->ang.y += ang;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Muku(&em->pos, &move_pos, em->ang.y, PI);
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.95f);
        Em3dSwayMove(em);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    RotMatrix(em->mat, em->ang);
    TransMatrix(em->mat, em->pos);
    ScaleMatrix(em->mat, em->sca);
    em->partsMatCalc();
}

static void Em3dRotorMove(cEm3d* em)
{
    cParts* parts;

    parts = em->getPartsPtr(10);
    parts->ang.y += RAD(35.0f);
    parts->ang.y = LIMIT_ANGLE(parts->ang.y);
    parts = em->getPartsPtr(11);
    parts->ang.x -= RAD(35.0f);
    parts->ang.y = LIMIT_ANGLE(parts->ang.y);
}

/* Turns the two guns and the camera, and shoots. */
static void Em3dGunMove(cEm3d* em)
{
    EM3D_WORK* wk = &em->wk;
    cParts* parts;
    float body_x;
    float body_y;
    float ang_x;
    float ang_y;
    Vec target;
    Vec aim;
    Vec dir;

    if (wk->flag & 0x40) {
        target = wk->patrol_pos;
        aim = target;
    } else {
        target = em3d_target_pos[wk->pos_no];
        if ((wk->flag & 1) && wk->target) {
            aim = wk->target->pos;
            aim.y += 1000.0f;
        }
    }
    body_x = em->getPartsPtr(0)->ang.x;
    body_y = em->ang.y;
    PSVECSubtract(&aim, &em->getPartsPtr(4)->world, &dir);
    ang_x = -Vu0Atan2f(dir.y, SQRTF(dir.x * dir.x + dir.z * dir.z));
    ang_y = Vu0Atan2f(dir.x, dir.z);
    parts = em->getPartsPtr(2);
    parts->ang.x += Muku2(parts->ang.x, Muku2(body_x, ang_x, RAD(30.0f)), RAD(1.40625f));
    if (parts->ang.x > RAD(30.0f)) {
        parts->ang.x = RAD(30.0f);
    }
    if (parts->ang.x < -RAD(30.0f)) {
        parts->ang.x = -RAD(30.0f);
    }
    parts->ang.x = LIMIT_ANGLE(parts->ang.x);
    parts = em->getPartsPtr(3);
    parts->ang.y += Muku2(parts->ang.y, Muku2(body_y, ang_y, RAD(20.0f)), RAD(1.40625f));
    if (parts->ang.y > RAD(20.0f)) {
        parts->ang.y = RAD(20.0f);
    }
    if (parts->ang.y < -RAD(20.0f)) {
        parts->ang.y = -RAD(20.0f);
    }
    parts->ang.y = LIMIT_ANGLE(parts->ang.y);
    PSVECSubtract(&aim, &em->getPartsPtr(7)->world, &dir);
    ang_x = -Vu0Atan2f(dir.y, SQRTF(dir.x * dir.x + dir.z * dir.z));
    ang_y = Vu0Atan2f(dir.x, dir.z);
    parts = em->getPartsPtr(5);
    parts->ang.x += Muku2(parts->ang.x, Muku2(body_x, ang_x, RAD(30.0f)), RAD(1.40625f));
    if (parts->ang.x > RAD(30.0f)) {
        parts->ang.x = RAD(30.0f);
    }
    if (parts->ang.x < -RAD(30.0f)) {
        parts->ang.x = -RAD(30.0f);
    }
    parts->ang.x = LIMIT_ANGLE(parts->ang.x);
    parts = em->getPartsPtr(6);
    parts->ang.y += Muku2(parts->ang.y, Muku2(body_y, ang_y, RAD(20.0f)), RAD(1.40625f));
    if (parts->ang.y > RAD(20.0f)) {
        parts->ang.y = RAD(20.0f);
    }
    if (parts->ang.y < -RAD(20.0f)) {
        parts->ang.y = -RAD(20.0f);
    }
    parts->ang.y = LIMIT_ANGLE(parts->ang.y);
    parts = em->getPartsPtr(4);
    parts->ang.z += RAD(20.0f);
    parts->ang.z = LIMIT_ANGLE(parts->ang.z);
    parts = em->getPartsPtr(7);
    parts->ang.z += RAD(20.0f);
    parts->ang.z = LIMIT_ANGLE(parts->ang.z);
    PSVECSubtract(&target, &em->getPartsPtr(9)->world, &dir);
    ang_x = -Vu0Atan2f(dir.y, SQRTF(dir.x * dir.x + dir.z * dir.z));
    ang_y = Vu0Atan2f(dir.x, dir.z);
    parts = em->getPartsPtr(8);
    parts->ang.x += Muku2(parts->ang.x, Muku2(body_x, ang_x, RAD(45.0f)), RAD(1.40625f));
    if (parts->ang.x > RAD(45.0f)) {
        parts->ang.x = RAD(45.0f);
    }
    if (parts->ang.x < -RAD(45.0f)) {
        parts->ang.x = -RAD(45.0f);
    }
    parts->ang.x = LIMIT_ANGLE(parts->ang.x);
    parts = em->getPartsPtr(9);
    parts->ang.y += Muku2(parts->ang.y, Muku2(body_y, ang_y, RAD(45.0f)), RAD(1.40625f));
    if (parts->ang.y > RAD(45.0f)) {
        parts->ang.y = RAD(45.0f);
    }
    if (parts->ang.y < -RAD(45.0f)) {
        parts->ang.y = -RAD(45.0f);
    }
    parts->ang.y = LIMIT_ANGLE(parts->ang.y);
    if (!(wk->flag & 1)) {
        return;
    }
    if (wk->gun_timer) {
        wk->gun_timer--;
    } else {
        Vec pos0;
        Vec pos1;
        Vec hit;
        Vec ofs;
        Vec norm;
        Vec ang;

        wk->gun_timer = 2;
        EstSet(em, -1, NULL, NULL, 0x32, 1, 1, 0, em, NULL);
        EstSet(em, -1, NULL, NULL, 0x32, 2, 1, 0, em, NULL);
        SndCall(6, 1, &em->pos, 0, 0, em);
        parts = em->getPartsPtr(4);
        pos0.x = 0.0f;
        pos0.y = 0.0f;
        pos0.z = 0.0f;
        pos1.x = fRand1_1() * 5000.0f;
        pos1.y = fRand1_1() * 5000.0f;
        pos1.z = 100000.0f;
        PSMTXMultVec(parts->mat, &pos0, &pos0);
        PSMTXMultVec(parts->mat, &pos1, &pos1);
        PlWepHitCheck2(NULL, &pos0, &pos1, WEP_HK_SNIPER, 3, 6000.0f);
        if (EatMgr.hitCheck(pos0, pos1, &hit, &norm, 0, 0)) {
            ang.x = -Vu0Atan2f(norm.y, SQRTF(norm.x * norm.x + norm.z * norm.z));
            ang.y = Vu0Atan2f(norm.x, norm.z);
            ang.z = 0.0f;
            PSVECScale(&norm, &ofs, 30.0f);
            PSVECAdd(&hit, &ofs, &hit);
            EstSet(NULL, -1, &hit, &ang, 0x32, 6, 0, 0, NULL, NULL);
            SndCall(6, 0xA, &hit, 0, 0, em);
        }
        parts = em->getPartsPtr(7);
        pos0.x = 0.0f;
        pos0.y = 0.0f;
        pos0.z = 0.0f;
        pos1.x = fRand1_1() * 2000.0f;
        pos1.y = fRand1_1() * 2000.0f;
        pos1.z = 300000.0f;
        PSMTXMultVec(parts->mat, &pos0, &pos0);
        PSMTXMultVec(parts->mat, &pos1, &pos1);
        PlWepHitCheck2(NULL, &pos0, &pos1, WEP_HK_SNIPER, 3, 6000.0f);
        if (EatMgr.hitCheck(pos0, pos1, &hit, &norm, 0, 0)) {
            ang.x = -Vu0Atan2f(norm.y, SQRTF(norm.x * norm.x + norm.z * norm.z));
            ang.y = Vu0Atan2f(norm.x, norm.z);
            ang.z = 0.0f;
            PSVECScale(&norm, &ofs, 30.0f);
            PSVECAdd(&hit, &ofs, &hit);
            EstSet(NULL, -1, &hit, &ang, 0x32, 6, 0, 0, NULL, NULL);
        }
    }
}

/* Its nose goes down when it is fast. */
static void Em3dBodyMove(cEm3d* em)
{
    EM3D_WORK* wk = &em->wk;
    cParts* parts = em->getPartsPtr(0);
    float rate;
    float ang;

    rate = SQRTF(wk->speed.x * wk->speed.x + wk->speed.z * wk->speed.z) * 0.01f;
    if (rate > 1.0f) {
        rate = 1.0f;
    }
    ang = rate * RAD(20.0f) + RAD(15.0f);
    parts->ang.x = parts->ang.x * 0.9f + ang * 0.1f;
}

static void Em3dSwayMove(cEm3d* em)
{
    EM3D_WORK* wk = &em->wk;
    float d;

    wk->sway[0] += wk->sway_speed[0];
    d = SINF(wk->sway[0]) * 20.0f;
    em->pos.x += d;
    wk->sway[1] += wk->sway_speed[1];
    d = SINF(wk->sway[1]) * 10.0f;
    em->pos.y += d;
    wk->sway[2] += wk->sway_speed[2];
    d = SINF(wk->sway[2]) * 20.0f;
    em->pos.z += d;
}

/* Looks for an enemy near the target that it can see. */
static bool Em3dTargetSearch(cEm3d* em)
{
    EM3D_WORK* wk = &em->wk;
    Vec target = em3d_target_pos[wk->pos_no];
    Vec from;
    Vec to;
    Vec dir;
    Vec dir2;

    PSVECSubtract(&target, &em->pos, &dir);
    VECNormalize(&dir, &dir);
    from = em->pos;
    wk->target = NULL;
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* e = EmMgr.fastAt(i);

        if (!(e->be_flag & BE_ALIVE)) {
            continue;
        }
        if (!(e->be_flag & BE_MOVE)) {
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
        if (SQ_DIST(&target, &e->pos) > wk->range * wk->range) {
            continue;
        }
        PSVECSubtract(&e->pos, &em->pos, &dir2);
        VECNormalize(&dir2, &dir2);
        if (acosf(PSVECDotProduct(&dir, &dir2)) > RAD(30.0f)) {
            continue;
        }
        to = e->pos;
        to.y += 1000.0f;
        if (EatMgr.hitCheck(from, to, NULL, NULL, 0, 0x404000)) {
            continue;
        }
        wk->target = e;
        return true;
    }
    return false;
}

/* Forgets the enemy when it is dead or behind a wall. */
static void Em3dTargetCk(cEm3d* em)
{
    EM3D_WORK* wk = &em->wk;

    if (wk->target == NULL) {
        return;
    }
    if (wk->target->hp <= 0) {
        wk->target = NULL;
        return;
    }
    Vec from = em->pos;
    Vec to = wk->target->pos;

    to.y += 1000.0f;
    if (EatMgr.hitCheck(from, to, NULL, NULL, 0, 0x404000)) {
        wk->target = NULL;
    }
}

static void Em3dMissileFire(cEm3d* em)
{
    EM3D_WORK* wk = &em->wk;
    u32 no = wk->pos_no;
    Vec target = em3d_target_pos[no];

    no = 0;
    if (wk->missile[no] == NULL) {
        Vec pos;
        Vec ang;
        cObjMissile* missile;

        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        missile = SetHeliMissile(DataAdr(em->motion_data, 7), DataAdr(em->motion_data, 8), &pos, &ang, 0);
        if (missile) {
            missile->setParent(em, Em3d_missile_tbl[0], 0);
            missile->setFire(&target);
        }
    } else {
        wk->missile[no]->setFire(&target);
        wk->missile[no] = NULL;
    }
}

/* Can the player give it a target? */
bool cEm3d::ckSelectEnable()
{
    if (wk.flag & 2) {
        return true;
    }
    return false;
}

void cEm3d::setTarget(u32 no, float range)
{
    EM3D_WORK* w = &wk;

    w->target_on = 1;
    w->flag |= 0x10;
    w->pos_no = no;
    if (w->pos_no >= 8) {
        w->pos_no = 7;
    }
    w->range = range;
}

void cEm3d::setTargetPos(u32 no, tagVec* p, float ang_y, float range)
{
    EM3D_WORK* w = &wk;

    w->target_on = 1;
    w->pos_no = no;
    if (w->pos_no >= 8) {
        w->pos_no = 7;
    }
    w->flag |= 0x10;
    w->range = range;
    ang.y = ang_y;
    setPos(*p);
    r_no[0] = 1;
    r_no[1] = 3;
    r_no[2] = 0;
    r_no[3] = 0;
}

/* Is it about to fire a missile? */
bool cEm3d::ckMissileFire()
{
    if (wk.flag & 4) {
        return true;
    }
    return false;
}

void cEm3d::setEmLocked()
{
    wk.flag |= 8;
}

void cEm3d::setPatrolPos(tagVec* p)
{
    if (p) {
        wk.patrol_pos = *p;
    }
}

void cEm3d::setFreeFire()
{
    wk.flag |= 0x20;
}
