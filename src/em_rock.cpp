#include "new.h"
#include "em_rock.h"
#include "include_asm.h"
#include "act_btn.h"
#include "at_check.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "cockpit.h"
#include "em_atck.h"
#include "est.h"
#include "flag.h"
#include "game.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "pad.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "quake.h"
#include "rnd.h"
#include "route.h"
#include "sub.h"
#include "vu0math.h"

static void checkDamage(cEmRock* em);
static void r0_init(cEmRock* em);
static void r0_move(cEmRock* em);
static void r1_stand(cEmRock* em);
static void r1_lost(cEmRock* em);
static void r1_parent(cEmRock* em);
static void r1_fall(cEmRock* em);
static void r1_throw(cEmRock* em);
static void r1_throw2(cEmRock* em);
static void r1_roll(cEmRock* em);
static void r1_drop(cEmRock* em);
static void r1_drop2(cEmRock* em);
static void avoidAct(cEmRock* em);
static void plLook(cPlayer* pl);
static void plAvoid(cPlayer* pl);
static int hitPlayer(cEmRock* em);
void openWay(cEmRock* em);
static int getFirstPoint(cEmRock* em);
static int moveToPoint(cEmRock* em);
static int isPlayerNear(cEmRock* em);
static void plRun(cPlayer* pl);
static int getLastPoint();
static int checkGoal(cPlayer* pl);
static void jumpAct(cEmRock* em);
static void cameraRun(cPlayer* pl, float rate);
static void cameraJump(cPlayer* pl, int side);
static void cameraDie(cEmRock* em);
static void cameraLook(cEmRock* em);
static void cameraStart(cEmRock* em);
static void cameraDrop(cEmRock* em);
static void hitGanado(cEmRock* em);
static int checkAttack(cEmRock* em, ATK_INFO* atk, float radius, u32 damage);
static void setPushMotion(cEmRock* em, u32 frame);
static int dropOnPlayer(cEmRock* em);
static int dropOnSub(cEmRock* em);
static int dropOnEm2b(cEmRock* em);
static void plDie(cPlayer* pl);
static void subDie();
static void clearAt(cEmRock* em);
static void setAt(cEmRock* em);

static void (*rock_r0_tbl[4])(cEmRock*) = { r0_init, r0_move };
static void (*rock_r1_tbl[9])(cEmRock*) = {
    r1_stand, r1_lost, r1_parent, r1_fall, r1_throw, r1_throw2, r1_roll, r1_drop, r1_drop2,
};
static ATK_INFO Rock_atk = { 1500.0f, 8, 9999, 0, 10 };
static CAMERA Rock_cam = { { { 0.0f } } };
/* Where the camera is and looks to while the player runs, and when he jumps aside */
static Vec Rock_run_pos = { 500.0f, 200.0f, 3000.0f };
static Vec Rock_run_target = { 250.0f, 1500.0f, 0.0f };
static Vec Rock_jump_pos = { -30.0f, 490.0f, -1424.0f };
static Vec Rock_jump_target = { 397.0f, 1301.0f, 1408.0f };

cEmRock* SetRock(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u8 type)
{
    cEmRock* em = (cEmRock*)EmMgr.createBack(0x5A);
    if (em == NULL) {
        return NULL;
    }
    EM_ROCK_WORK* wk = &em->wk;
    if (pos) {
        em->pos = *(Vec*)pos;
    }
    if (ang) {
        em->ang = *(Vec*)ang;
    }
    if (!em->modelInit(model, tpl)) {
        EmMgr.destroy(em);
        return NULL;
    }
    em->field_0x11d = type;
    switch (em->field_0x11d) {
    case cEmRock::TYPE_THROW:
        break;
    case cEmRock::TYPE_ROLL:
        em->sca.x = 4.2f;
        em->sca.y = 4.2f;
        em->sca.z = 4.2f;
        break;
    }
    if (em->field_0x11d != cEmRock::TYPE_BIG) {
        float h = em->sca.y * 1200.0f;
        float r = em->sca.x * 1200.0f * 0.5f;
        em->atari_info.init(0.0f, -h * 0.5f, 0.0f, r, r, r, h * 0.5f, 0, 0x2000, 10);
    } else {
        em->atari_info.init(0.0f, 2000.0f, 0.0f, 2700.0f, 2700.0f, 2700.0f, 2000.0f, 0, 0x2000, 10);
    }
    em->max_hp = em->hp = 1000;
    if (type != cEmRock::TYPE_ROLL && type != cEmRock::TYPE_BIG) {
        em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 0x10);
    } else {
        em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 8);
    }
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->setStatus((EM_STATUS)1);
    em->setStatus((EM_STATUS)0xB);
    em->be_flag &= ~0x1000000;
    cAtariInfo* atari = &em->atari_info;
    atari->setPriority((cAtariInfo::PRIORITY)3);
    atari->flag &= ~0x100;
    em->be_flag &= ~0x10;
    wk->flag = 0;
    wk->field_0x24 = 0;
    wk->parent = NULL;
    wk->old_parent = NULL;
    wk->atk = NULL;
    wk->field_0xb9 = 0;
    wk->field_0xa4 = 0;
    wk->fall_se_bank = 0xFF;
    wk->fall_se_no = 0xFF;
    wk->fall_se_id = 0;
    wk->se_done = 0;
    wk->hit_se_bank = 0xFF;
    wk->hit_se_no = 0xFF;
    wk->hit_se_id = 0;
    wk->field_0xaf = 0xFF;
    wk->field_0xb0 = 0xFF;
    wk->field_0xb1 = 0;
    wk->field_0xa8 = 0xFF;
    wk->field_0xa9 = 0xFF;
    wk->field_0xaa = 0;
    wk->fly_se_bank = 0xFF;
    wk->fly_se_no = 0xFF;
    wk->fly_se_id = 0;
    wk->fly_se_time = 4;
    wk->fly_snd = 0;
    wk->ground_est_id = 0xFF;
    wk->ground_est_no = 0xFF;
    wk->field_0xb6 = 0xFF;
    wk->field_0xb7 = 0xFF;
    wk->blood_id = 0xFF;
    wk->blood_no = 0xFF;
    if (em->field_0x11d != cEmRock::TYPE_BIG) {
        wk->radius = em->sca.x * 600.0f;
    } else {
        wk->radius = 2000.0f;
    }
    wk->gravity = 20.0f;
    wk->started = 0;
    wk->air_timer = 0;
    em->motion.data = NULL;
    wk->pl_run_motion = 0;
    wk->pl_run_seq[0] = 0;
    wk->pl_run_seq[1] = 0;
    wk->pl_run_seq[2] = 0;
    wk->pl_run_seq[3] = 0;
    wk->pl_run_seq[4] = 0;
    wk->pl_run_seq[5] = 0;
    wk->pl_run_seq[6] = 0;
    wk->pl_run_seq[7] = 0;
    wk->pl_jump_motion = 0;
    wk->drop_motion = 0;
    wk->wait_motion = 0;
    wk->pl_die_motion = 0;
    wk->sub_die_motion = 0;
    wk->sat = NULL;
    wk->eat = NULL;
    wk->esp_no = 0x4E;
    em->setStatus((EM_STATUS)5);
    em->field_0x4ac &= ~1;
    em->setRno(1, 0, 0, 0);
    r0_move(em);
    return em;
}

void cEmRock::beginEvent(u32)
{
}

static void checkDamage(cEmRock* em)
{
    if (em->dmg_info.flag) {
        em->dmg_info.flag = 0;
    }
}

void cEmRock::move()
{
    EM_ROCK_WORK* p = &wk;

    checkDamage(this);
    rock_r0_tbl[r_no[0]](this);
    if (!isAlive()) {
        return;
    }
    atari_info.move();
    if (p->parent) {
        field_0x188 = p->parent->field_0x188;
        field_0x18c = p->parent->field_0x18c;
        if (p->parent->be_flag & 2) {
            be_flag |= 2;
        } else {
            be_flag &= ~2;
        }
    }
    if (p->flag & 2) {
        be_flag &= ~2;
    }
    setAt(this);
}

static void r0_init(cEmRock* em)
{
    em->setRno(1, 0, 0, 0);
}

static void r0_move(cEmRock* em)
{
    rock_r1_tbl[em->r_no[1]](em);
}

static void r1_stand(cEmRock* em)
{
    EM_ROCK_WORK* wk = &em->wk;

    if (em->motion.data) {
        MotionMove(em, NULL);
    } else {
        RotMatrix(em->field_0x10, em->ang);
        TransMatrix(em->field_0x10, em->pos);
        ScaleMatrix(em->field_0x10, em->sca);
        em->partsMatCalc();
    }
    em->partsWorldCalc();
    switch (em->r_no[2]) {
    case 0:
        em->r_no[2]++;
        break;
    case 1:
        if (wk->started == 0 && em->field_0x11d == cEmRock::TYPE_ROLL && isPlayerNear(em)) {
            wk->started = 1;
            em->field_0x4ac |= 1;
            em->r_no[0] = 1;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void r1_lost(cEmRock* em)
{
    EM_ROCK_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->hp = 0;
        em->be_flag &= ~2;
        em->clearStatus((EM_STATUS)5);
        EffectEspgenDelete(0, wk->esp_no, em);
        em->r_no[2]++;
        wk->timer = 30;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            EmMgr.destroy(em);
        }
        break;
    }
}

/* It moves with a part of its parent. */
static void r1_parent(cEmRock* em)
{
    EM_ROCK_WORK* wk = &em->wk;
    cEm* parent = wk->parent;
    Mtx mat;

    RotMatrix(em->field_0x10, em->ang);
    TransMatrix(em->field_0x10, em->pos);
    ScaleMatrix(em->field_0x10, em->sca);
    if (parent && parent->parts) {
        PSMTXConcat(parent->getPartsPtr(wk->parent_parts)->field_0x10, em->field_0x10, mat);
        if (!(em->wk.flag & 1)) {
            MtxNormalize(mat)
        }
        PSMTXCopy(mat, em->field_0x10);
    }
    if (em->motion.data) {
        em->motion.state |= 0x40000000;
        MotionMove(em, NULL);
    } else {
        em->partsMatCalc();
    }
    em->partsWorldCalc();
}

static void r1_fall(cEmRock* em)
{
    EM_ROCK_WORK* wk = &em->wk;
    Vec d;
    Vec adjust;

    switch (em->r_no[2]) {
    case 0:
        wk->life = 60;
        em->r_no[2]++;
    case 1:
        if (wk->life) {
            wk->life--;
        } else {
            em->pos.x = em->field_0x10[3][0];
            em->pos.y = em->field_0x10[3][1];
            em->pos.z = em->field_0x10[3][2];
            Matrix2AxisAngle(em->field_0x10, em->ang);
            em->setRno(1, 1, 0, 0);
            EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 8, 0, 0, NULL, NULL);
        }
        break;
    }
    wk->speed.y -= wk->gravity;
    PSVECAdd(&em->pos, &wk->speed, &em->pos);
    adjust.x = 0.0f;
    adjust.y = 0.0f;
    adjust.z = 0.0f;
    EatMgr.adjust(&adjust, &em->old_pos, &em->pos, wk->radius, 0x2001, 0);
    if (adjust.x != 0.0f || adjust.y != 0.0f || adjust.z != 0.0f) {
        em->be_flag &= ~2;
        em->pos.x = em->field_0x10[3][0];
        em->pos.y = em->field_0x10[3][1];
        em->pos.z = em->field_0x10[3][2];
        Matrix2AxisAngle(em->field_0x10, em->ang);
        em->setRno(1, 1, 0, 0);
        EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 8, 0, 0, NULL, NULL);
        return;
    }
    if (wk->atk) {
        checkAttack(em, wk->atk, wk->radius, 0);
    }
    {
        Mtx mat;
        Vec axis;
        Vec front;

        PSVECSubtract(&em->pos, &em->old_pos, &d);
        float ang = Vu0Atan2f(d.x, d.z);
        PSMTXRotRad(mat, 'y', ang);
        float dist = SQRTF(SQ_DIST(&em->pos, &em->old_pos));
        if (dist > 500.0f) {
            dist = 500.0f;
        }
        float roll = dist * 0.002f * (PI / 5);
        axis.x = 0.0f;
        axis.y = 1.0f;
        axis.z = 0.0f;
        front.x = 0.0f;
        front.y = 0.0f;
        front.z = 1.0f;
        PSMTXMultVecSR(mat, &front, &front);
        if (front.x == 0.0f) {
            front.y = 0.0f;
        }
        VECNormalize(&front, &front);
        ang = acosf(PSVECDotProduct(&axis, &front));
        if (ang > 0.01f && ang < PI - 0.01f) {
            PSVECCrossProduct(&axis, &front, &axis);
            PSMTXRotAxisRad(mat, &axis, roll);
            PSMTXConcat(mat, em->field_0x10, em->field_0x10);
        }
    }
    TransMatrix(em->field_0x10, em->pos);
    em->partsWorldCalc();
    openWay(em);
}

/* It jumps off the ground. */
static void r1_throw(cEmRock* em)
{
    EM_ROCK_WORK* wk = &em->wk;
    Vec d;
    Vec adjust;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = 0;
        wk->life = 60;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->timer = wk->fly_se_time;
            if (wk->fly_se_bank != 0xFF && wk->fly_se_no != 0xFF) {
                wk->fly_snd = SndCall(wk->fly_se_bank, wk->fly_se_no, &em->pos, wk->fly_se_id, 0, em);
            }
        }
        if (wk->life) {
            wk->life--;
        } else {
            em->pos.x = em->field_0x10[3][0];
            em->pos.y = em->field_0x10[3][1];
            em->pos.z = em->field_0x10[3][2];
            Matrix2AxisAngle(em->field_0x10, em->ang);
            em->setRno(1, 1, 0, 0);
            EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 8, 0, 0, NULL, NULL);
        }
        break;
    }
    wk->speed.y -= wk->gravity;
    PSVECAdd(&em->pos, &wk->speed, &em->pos);
    adjust.x = 0.0f;
    adjust.y = 0.0f;
    adjust.z = 0.0f;
    EatMgr.adjust(&adjust, &em->old_pos, &em->pos, wk->radius, 0x2001, 0);
    if (adjust.x != 0.0f || adjust.y != 0.0f || adjust.z != 0.0f) {
        float len = RootSumSquare3(&wk->speed);
        C_VECReflect(&wk->speed, &adjust, &d);
        PSVECScale(&d, &wk->speed, len * 0.99f);
        if (adjust.y < 0.5f) {
            em->be_flag &= ~2;
            em->pos.x = em->field_0x10[3][0];
            em->pos.y = em->field_0x10[3][1];
            em->pos.z = em->field_0x10[3][2];
            Matrix2AxisAngle(em->field_0x10, em->ang);
            em->setRno(1, 1, 0, 0);
            EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 8, 0, 0, NULL, NULL);
            return;
        }
        if (wk->speed.y > 50.0f) {
            if (wk->fall_se_bank != 0xFF && wk->fall_se_no != 0xFF) {
                SndCall(wk->fall_se_bank, wk->fall_se_no, &em->pos, wk->fall_se_id, 0, em);
            }
            if (wk->ground_est_id != 0xFF && wk->ground_est_no != 0xFF) {
                Vec pos = em->pos;
                pos.y = EatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
                EstSet(NULL, 0xFFFFFFFF, &pos, NULL, wk->ground_est_id, wk->ground_est_no, 0, 0, NULL, NULL);
            }
            QuakeExec(0, 0, 5, 22.0f, 2);
        }
    }
    if (wk->atk) {
        checkAttack(em, wk->atk, wk->radius, 1);
    }
    {
        Mtx mat;
        Vec axis;
        Vec front;

        PSVECSubtract(&em->pos, &em->old_pos, &d);
        float ang = Vu0Atan2f(d.x, d.z);
        PSMTXRotRad(mat, 'y', ang);
        float dist = SQRTF(SQ_DIST(&em->pos, &em->old_pos));
        if (dist > 500.0f) {
            dist = 500.0f;
        }
        float roll = dist * 0.002f * (PI / 5);
        axis.x = 0.0f;
        axis.y = 1.0f;
        axis.z = 0.0f;
        front.x = 0.0f;
        front.y = 0.0f;
        front.z = 1.0f;
        PSMTXMultVecSR(mat, &front, &front);
        if (front.x == 0.0f) {
            front.y = 0.0f;
        }
        VECNormalize(&front, &front);
        ang = acosf(PSVECDotProduct(&axis, &front));
        if (ang > 0.01f && ang < PI - 0.01f) {
            PSVECCrossProduct(&axis, &front, &axis);
            PSMTXRotAxisRad(mat, &axis, roll);
            PSMTXConcat(mat, em->field_0x10, em->field_0x10);
        }
    }
    TransMatrix(em->field_0x10, em->pos);
    em->partsWorldCalc();
    openWay(em);
}

/* It breaks where it hits, and hurts who is near. */
static void r1_throw2(cEmRock* em)
{
    EM_ROCK_WORK* wk = &em->wk;
    Vec d;
    Vec adjust;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = 0;
        wk->life = 180;
        em->atari_info.off();
        SndCall(6, 0x49, &em->pos, 0, 0, em);
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->timer = wk->fly_se_time;
            if (wk->fly_se_bank != 0xFF && wk->fly_se_no != 0xFF) {
                wk->fly_snd = SndCall(wk->fly_se_bank, wk->fly_se_no, &em->pos, wk->fly_se_id, 0, em);
            }
        }
        if (wk->life) {
            wk->life--;
        } else {
            em->pos.x = em->field_0x10[3][0];
            em->pos.y = em->field_0x10[3][1];
            em->pos.z = em->field_0x10[3][2];
            Matrix2AxisAngle(em->field_0x10, em->ang);
            em->setRno(1, 1, 0, 0);
        }
        break;
    }
    wk->speed.y -= wk->gravity;
    PSVECAdd(&em->pos, &wk->speed, &em->pos);
    adjust.x = 0.0f;
    adjust.y = 0.0f;
    adjust.z = 0.0f;
    EatMgr.adjust(&adjust, &em->old_pos, &em->pos, wk->radius, 0x2001, 0);
    if (adjust.x != 0.0f || adjust.y != 0.0f || adjust.z != 0.0f) {
        RootSumSquare3(&wk->speed);
        C_VECReflect(&wk->speed, &adjust, &d);
        if (pG->pl_life > 500) {
            wk->atk->field_0x0a |= 4;
        } else {
            wk->atk->field_0x0a &= ~4;
        }
        Vec pos = em->pos;
        pos.y += 1000.0f;
        PlWepHitCheck2(NULL, &pos, &pos, 0x12, 3, 5000.0f);
        EffectEspgenDelete(0, wk->esp_no, em);
        if (adjust.y > 0.7f) {
            EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 1, 0, 0, NULL, NULL);
        } else {
            EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 2, 0, 0, NULL, NULL);
        }
        SndCall(6, 0x4A, &em->pos, 0, 0, em);
        em->be_flag &= ~2;
        em->setRno(1, 1, 0, 0);
        return;
    }
    {
        Mtx mat;
        Vec axis;
        Vec front;

        PSVECSubtract(&em->pos, &em->old_pos, &d);
        float ang = Vu0Atan2f(d.x, d.z);
        PSMTXRotRad(mat, 'y', ang);
        float dist = SQRTF(SQ_DIST(&em->pos, &em->old_pos));
        if (dist > 500.0f) {
            dist = 500.0f;
        }
        float roll = dist * 0.002f * (PI / 5);
        axis.x = 0.0f;
        axis.y = 1.0f;
        axis.z = 0.0f;
        front.x = 0.0f;
        front.y = 0.0f;
        front.z = 1.0f;
        PSMTXMultVecSR(mat, &front, &front);
        if (front.x == 0.0f) {
            front.y = 0.0f;
        }
        VECNormalize(&front, &front);
        ang = acosf(PSVECDotProduct(&axis, &front));
        if (ang > 0.01f && ang < PI - 0.01f) {
            PSVECCrossProduct(&axis, &front, &axis);
            PSMTXRotAxisRad(mat, &axis, roll);
            PSMTXConcat(mat, em->field_0x10, em->field_0x10);
        }
    }
    TransMatrix(em->field_0x10, em->pos);
    em->partsWorldCalc();
    openWay(em);
}

/* It rolls after the player, from point to point. */
static void r1_roll(cEmRock* em)
{
    EM_ROCK_WORK* wk = &em->wk;
    Vec d;

    switch (em->r_no[2]) {
    case 0:
        KeyStop(0x540EFCF1000);
        if (!getFirstPoint(em)) {
            em->pos.x = em->field_0x10[3][0];
            em->pos.y = em->field_0x10[3][1];
            em->pos.z = em->field_0x10[3][2];
            Matrix2AxisAngle(em->field_0x10, em->ang);
            em->setRno(1, 0, 0, 0);
            return;
        }
        switch (pG->room) {
        case 4:
            SndStrReq(1, 62, 0x80000003, 0, 0, 0.0f);
            break;
        case 6:
            SndStrReq(1, 60, 0x80000003, 0, 0, 0.0f);
            break;
        case 10:
            SndStrReq(1, 61, 0x80000003, 0, 0, 0.0f);
            break;
        }
        setPushMotion(em, 0);
        em->atari_info.flag &= ~0x200;
        pPL->ang.y = em->ang.y;
        SetPlDamage(em, plRun);
        wk->start_timer = 75;
        wk->speed.x = 0.0f;
        wk->speed.y = 0.0f;
        wk->speed.z = 0.0f;
        if (pG->room_no == 0x104) {
            wk->grounded = 1;
            wk->air_timer = 0;
        } else {
            wk->grounded = 0;
            wk->air_timer = 25;
        }
        em->r_no[2]++;
    case 1:
        if (wk->start_timer) {
            wk->start_timer--;
            if (wk->start_timer == 0) {
                wk->roll_snd = SndCall(6, 5, &em->pos, 0, 0, em);
            }
            return;
        }
        if (moveToPoint(em)) {
            SndStop(wk->roll_snd, 0);
            SndCall(6, 6, &em->pos, 0, 0, em);
            EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 0x1F, 0, 0, NULL, NULL);
            em->be_flag &= ~2;
            em->setRno(1, 1, 0, 0);
            return;
        }
        break;
    }
    wk->speed.y -= 10.0f;
    PSVECAdd(&em->pos, &wk->speed, &em->pos);
    if (wk->air_timer) {
        wk->air_timer--;
    } else {
        float floor = EatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0) + wk->radius;
        if (em->pos.y < floor) {
            em->pos.y = floor;
            wk->speed.y *= -0.5f;
            if (wk->speed.y > 50.0f) {
                Vec pos = em->pos;
                pos.y -= wk->radius;
                EstSet(NULL, 0xFFFFFFFF, &pos, NULL, 0xCC, 0, 0, 0, NULL, NULL);
                SndCall(6, 7, &em->pos, 0, 0, em);
                if (wk->grounded == 0) {
                    wk->speed.z = 0.0f;
                    wk->speed.x = 0.0f;
                    wk->grounded = 1;
                }
            }
        }
    }
    hitPlayer(em);
    hitGanado(em);
    {
        Mtx mat;
        Vec axis;
        Vec front;

        PSVECSubtract(&em->pos, &em->old_pos, &d);
        float ang = Vu0Atan2f(d.x, d.z);
        PSMTXRotRad(mat, 'y', ang);
        float dist = SQRTF(SQ_DIST(&em->pos, &em->old_pos));
        if (dist > 500.0f) {
            dist = 500.0f;
        }
        float roll = dist * 0.002f * (PI / 10);
        axis.x = 0.0f;
        axis.y = 1.0f;
        axis.z = 0.0f;
        front.x = 0.0f;
        front.y = 0.0f;
        front.z = 1.0f;
        PSMTXMultVecSR(mat, &front, &front);
        if (front.x == 0.0f) {
            front.y = 0.0f;
        }
        VECNormalize(&front, &front);
        ang = acosf(PSVECDotProduct(&axis, &front));
        if (ang > 0.01f && ang < PI - 0.01f) {
            PSVECCrossProduct(&axis, &front, &axis);
            PSMTXRotAxisRad(mat, &axis, roll);
            PSMTXConcat(mat, em->field_0x10, em->field_0x10);
        }
    }
    TransMatrix(em->field_0x10, em->pos);
    em->partsWorldCalc();
    openWay(em);
}

/* It is pushed down from above. */
static void r1_drop(cEmRock* em)
{
    EM_ROCK_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->atari_info.flag &= ~0x200;
        MotionSetCore(em, &em->motion, (void*)wk->wait_motion, NULL, 0, 1, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (!(em->field_0x4ac & 1)) {
            break;
        }
        em->r_no[2]++;
    case 2:
        MotionSetCore(em, &em->motion, (void*)wk->drop_motion, NULL, 0, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 1, 4, 0, wk->esp_no, em, NULL);
        SndCall(6, 8, &em->pos, 0, 0, em);
        wk->timer = 37;
        em->r_no[2]++;
    case 3:
        if (wk->timer) {
            wk->timer--;
            dropOnPlayer(em);
            dropOnSub(em);
            if (dropOnEm2b(em)) {
                em->be_flag &= ~2;
                em->hp = 0;
                em->atari_info.flag &= ~0x200;
                em->setRno(1, 1, 0, 0);
                EffectEspgenDelete(0, wk->esp_no, em);
                EstSet(NULL, 0xFFFFFFFF, &em->getPartsPtr(0)->world, NULL, 1, 1, 0, 0, NULL, NULL);
                SndCall(6, 7, &em->pos, 0, 0, em);
                break;
            }
            if (wk->timer == 0) {
                SndCall(6, 7, &em->pos, 0, 0, em);
                em->atari_info.flag |= 0x200;
            }
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 4:
        break;
    }
    em->partsWorldCalc();
}

/* The same, but the player sees it and can jump aside. */
static void r1_drop2(cEmRock* em)
{
    EM_ROCK_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->atari_info.flag &= ~0x200;
        em->r_no[2]++;
    case 1:
        MotionSetCore(em, &em->motion, (void*)wk->drop_motion, NULL, 0, 1, 0);
        MotionMove(em, NULL);
        if (!(em->field_0x4ac & 1)) {
            break;
        }
        if (pG->pl_life <= 0) {
            break;
        }
        KeyStop(0x540EFCF1000);
        em->r_no[2]++;
    case 2:
        wk->timer = 25;
        setPushMotion(em, 50);
        pPL->ang.y = -0.1f;
        pPL->pos.x = -4924.0f;
        pPL->pos.y = -11950.0f;
        pPL->pos.z = -14770.0f;
        pPL->setPos(pPL->pos);
        pPL->dmg_info.time = 2;
        SetPlDamage(em, plLook);
        em->r_no[2]++;
    case 3:
        MotionSetCore(em, &em->motion, (void*)wk->drop_motion, NULL, 0, 1, 0);
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, (void*)wk->drop_motion, NULL, 0, 1, 0);
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 5, 0, 0, NULL, NULL);
        SndCall(6, 4, &em->pos, 0, 0, em);
        wk->timer = 31;
        wk->button = Rnd() & 1;
        wk->pushed = 0;
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            SndCall(6, 5, &em->pos, 0, 0, em);
            em->be_flag &= ~2;
            em->setRno(1, 1, 0, 0);
            break;
        }
        if (wk->timer) {
            wk->timer--;
            if (wk->timer == 0 && wk->pushed == 0 && pG->pl_life > 0) {
                wk->pushed = 1;
                SetPlDamage(em, plDie);
                pPL->r_no[3] = 1;
                break;
            }
            if (wk->pushed == 0) {
                switch (wk->button) {
                case 0:
                default:
                    ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)5, (void*)avoidAct, em, 0x42, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
                    break;
                case 1:
                    ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)5, (void*)avoidAct, em, 0x42, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
                    break;
                }
            }
        }
        break;
    }
    em->partsWorldCalc();
}

static void avoidAct(cEmRock* em)
{
    em->wk.pushed = 1;
    pPL->dmg_info.time = 2;
    SetPlDamage(em, plAvoid);
}

static void plLook(cPlayer* pl)
{
    EM_ROCK_WORK* wk = &((cEmRock*)pl->field_0x490)->wk;

    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.time = 2;
    switch (pl->r_no[2]) {
    case 0:
        pl->field_0x4d0 = 25;
        pl->r_no[2]++;
    case 1:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
            MotionSetCore(pl, &pl->motion, (void*)wk->pl_look_motion, NULL, 3, 1, 0);
            cameraLook((cEmRock*)pl->field_0x490);
        } else {
            cameraDrop((cEmRock*)pl->field_0x490);
        }
        if (MotionMove(pl, NULL)) {
            SPF_OFF((STOP_FLAG)0);
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void plAvoid(cPlayer* pl)
{
    EM_ROCK_WORK* wk = &((cEmRock*)pl->field_0x490)->wk;

    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, (void*)wk->pl_avoid_motion, NULL, 3, 1, 0);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 0x14, 0, 0, pl, NULL);
        SndCall(1, 0x43, &pl->getPartsPtr(4)->world, 0, 0, pl);
        SndCall(1, 0x44, &pl->getPartsPtr(4)->world, 0, 0, pl);
        pPL->dmg_info.time = 30;
        pl->r_no[2]++;
    case 1:
        if (pl->motion.field_0xd4 > 20.7f && pl->motion.field_0xd4 < 21.3f) {
            SndCall(5, 2, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 33.7f && pl->motion.field_0xd4 < 34.3f) {
            SndCall(5, 3, &pl->pos, 0, 0, pl);
        }
        if (MotionMove(pl, NULL)) {
            SPF_OFF((STOP_FLAG)0);
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static int hitPlayer(cEmRock* em)
{
    EM_ROCK_WORK* wk = &em->wk;

    if (pG->pl_life <= 0) {
        return 0;
    }
    if (pPL->dmg_info.isDamage()) {
        return 0;
    }
    if (SQ_DIST_XZ(&em->pos, &pPL->pos) > wk->radius * wk->radius) {
        return 0;
    }
    VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
    QuakeExec(0, 0, 5, 22.0f, 2);
    pG->pl_life = 0;
    PlSetDamage(8, 0, 0);
    return 1;
}

void cEmRock::setParent(cEm* em, u32 parts_no, u32 scale)
{
    EM_ROCK_WORK* p = &wk;

    p->parent = em;
    p->parent_parts = parts_no;
    if (scale) {
        wk.flag |= 1;
    } else {
        wk.flag &= ~1;
    }
    setRno(1, 2, 0, 0);
    atari_info.flag &= ~0x200;
}

void cEmRock::setFall(ATK_INFO* atk)
{
    EM_ROCK_WORK* p = &wk;
    Mtx mat;

    p->speed.x = 0.0f;
    p->speed.y = 0.0f;
    p->speed.z = 0.0f;
    pos.x = field_0x10[3][0];
    pos.y = field_0x10[3][1];
    pos.z = field_0x10[3][2];
    RotMatrix(field_0x10, ang);
    PSMTXRotRad(mat, 'z', PI / 2);
    PSMTXConcat(field_0x10, mat, field_0x10);
    TransMatrix(field_0x10, pos);
    old_pos = pos;
    if (p->parent) {
        p->old_parent = p->parent;
    }
    p->parent = NULL;
    hp = 1;
    setYarareCube(400.0f, 800.0f, 400.0f, NULL);
    if (atk) {
        p->atk = atk;
    } else {
        p->atk = &Rock_atk;
        Rock_atk.field_0x00 = p->radius;
    }
    setRno(1, 3, 0, 0);
}

void cEmRock::setThrow(tagVec* speed, ATK_INFO* atk)
{
    EM_ROCK_WORK* p = &wk;
    Vec v;
    Mtx mat;

    if (speed) {
        v = *(Vec*)speed;
    } else {
        v.x = fRand1_1() * 10.0f + 20.0f;
        v.y = fRand1_1() * 10.0f + 75.0f;
        v.z = fRand1_1() * 10.0f + 350.0f;
        if (p->parent) {
            PSMTXMultVecSR(p->parent->field_0x10, &v, &v);
        } else {
            PSMTXMultVecSR(field_0x10, &v, &v);
        }
    }
    p->speed.x = v.x;
    p->speed.y = v.y;
    p->speed.z = v.z;
    ang.x = 0.0f;
    ang.y = Vu0Atan2f(v.x, v.z);
    ang.z = 0.0f;
    pos.x = field_0x10[3][0];
    pos.y = field_0x10[3][1];
    pos.z = field_0x10[3][2];
    RotMatrix(field_0x10, ang);
    PSMTXRotRad(mat, 'z', PI / 2);
    PSMTXConcat(field_0x10, mat, field_0x10);
    TransMatrix(field_0x10, pos);
    old_pos = pos;
    if (p->parent) {
        p->old_parent = p->parent;
    }
    p->parent = NULL;
    hp = 1;
    setYarareCube(400.0f, 800.0f, 400.0f, NULL);
    if (atk) {
        p->atk = atk;
    } else {
        p->atk = &Rock_atk;
        Rock_atk.field_0x00 = p->radius;
    }
    setRno(1, 4, 0, 0);
}

void cEmRock::setThrow2(tagVec* speed, ATK_INFO* atk)
{
    EM_ROCK_WORK* p = &wk;
    Vec v;
    Mtx mat;

    if (speed) {
        v = *(Vec*)speed;
    } else {
        v.x = fRand1_1() * 10.0f + 20.0f;
        v.y = fRand1_1() * 10.0f + 75.0f;
        v.z = fRand1_1() * 10.0f + 350.0f;
        if (p->parent) {
            PSMTXMultVecSR(p->parent->field_0x10, &v, &v);
        } else {
            PSMTXMultVecSR(field_0x10, &v, &v);
        }
    }
    p->speed.x = v.x;
    p->speed.y = v.y;
    p->speed.z = v.z;
    ang.x = 0.0f;
    ang.y = Vu0Atan2f(v.x, v.z);
    ang.z = 0.0f;
    pos.x = field_0x10[3][0];
    pos.y = field_0x10[3][1];
    pos.z = field_0x10[3][2];
    RotMatrix(field_0x10, ang);
    PSMTXRotRad(mat, 'z', PI / 2);
    PSMTXConcat(field_0x10, mat, field_0x10);
    TransMatrix(field_0x10, pos);
    old_pos = pos;
    if (p->parent) {
        p->old_parent = p->parent;
    }
    p->parent = NULL;
    hp = 1;
    setYarareCube(400.0f, 800.0f, 400.0f, NULL);
    if (atk) {
        p->atk = atk;
    } else {
        p->atk = &Rock_atk;
        Rock_atk.field_0x00 = p->radius;
    }
    setRno(1, 5, 0, 0);
}

void cEmRock::setSeFall(u8 bank, u8 no, u8 id)
{
    EM_ROCK_WORK* p = &wk;

    p->fall_se_bank = bank;
    p->fall_se_no = no;
    p->fall_se_id = id;
    p->se_done = 0;
}

void cEmRock::setEffFall(u8 id, u8 no)
{
    EM_ROCK_WORK* p = &wk;

    p->ground_est_id = id;
    p->ground_est_no = no;
}

void cEmRock::setEffAlways(u8 id, u8 no)
{
    EstSet(this, 0xFFFFFFFF, NULL, NULL, id, no, 0, wk.esp_no, this, NULL);
}

void cEmRock::setYarareCube(float w, float h, float d, tagVec* pos)
{
    if (pos) {
        YarareInitCube(this, pos->x, pos->y, pos->z, w, h, d, 0, 1);
    } else {
        YarareInitCube(this, 0.0f, -400.0f, 0.0f, w, h, d, 0, 1);
    }
    hp = 1;
}

void cEmRock::setTransMode(u32 on)
{
    if (on) {
        wk.flag &= ~2;
    } else {
        wk.flag |= 2;
    }
}

/* Where it has been, the enemies do not go any more. */
void openWay(cEmRock* em)
{
    if (pG->emi == NULL) {
        return;
    }
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* point = &pG->emi->point[i];
        if (point->type != 3) {
            continue;
        }
        if (point->field_0x16 == 3) {
            continue;
        }
        if (SQ_DIST_XZ(&point->pos, &em->pos) > 9000000.0f) {
            continue;
        }
        if (pG->room_no == 0x119) {
            if (point->field_0x16 == 0) {
                switch (point->kind) {
                case 0:
                    Flg_on(pG->room_flag, 0);
                    Flg_on(pG->room_flag, 3);
                    break;
                case 1:
                    Flg_on(pG->room_flag, 1);
                    Flg_on(pG->room_flag, 4);
                    break;
                case 2:
                    Flg_on(pG->room_flag, 2);
                    Flg_on(pG->room_flag, 5);
                    break;
                }
            } else {
                switch (point->kind) {
                case 0:
                    Flg_on(pG->room_flag, 0);
                    break;
                case 1:
                    Flg_on(pG->room_flag, 1);
                    break;
                case 2:
                    Flg_on(pG->room_flag, 2);
                    break;
                }
            }
        }
        point->field_0x16 = 3;
    }
}

static int getFirstPoint(cEmRock* em)
{
    EM_ROCK_WORK* wk = &em->wk;
    EMI_POINT* point;
    int no;

    if (pG->emi == NULL) {
        return 0;
    }
    no = -1;
    for (int i = 0; i < pG->emi->num; i++) {
        point = &pG->emi->point[i];
        if (point->type == 6) {
            no = i;
            break;
        }
    }
    if (no == -1) {
        return 0;
    }
    wk->point_no = no;
    point = &pG->emi->point[no];
    wk->point = point;
    return 1;
}

/* Returns 1 when there is no further point. */
static int moveToPoint(cEmRock* em)
{
    EM_ROCK_WORK* wk = &em->wk;
    EMI_POINT* point;
    Vec dir;
    float len;

    if (pG->emi == NULL) {
        return 1;
    }
    point = wk->point;
    len = SQ_DIST_XZ(&point->pos, &em->pos);
    if (len < 250000.0f) {
        int no = -1;
        for (int i = wk->point_no + 1; i < pG->emi->num; i++) {
            point = &pG->emi->point[i];
            if (point->type == 6) {
                no = i;
                break;
            }
        }
        if (no == -1) {
            return 1;
        }
        wk->point_no = no;
        point = &pG->emi->point[no];
        wk->point = point;
    }
    PSVECSubtract(&point->pos, &em->pos, &dir);
    dir.y = 0.0f;
    if (dir.x == dir.y && dir.z == dir.y) {
        dir.z = dir.y;
        dir.x = dir.y;
    } else {
        PSVECNormalize(&dir, &dir);
    }
    len = SQRTF(wk->speed.x * wk->speed.x + wk->speed.z * wk->speed.z);
    if (wk->grounded) {
        float add = 1.3f;
        if (pG->rank < 4) {
            add = 1.27f;
        }
        len += add;
    } else {
        len += 3.0f;
    }
    if (len < 50.0f) {
        len = 50.0f;
    }
    if (len > 500.0f) {
        len = 500.0f;
    }
    PSVECScale(&dir, &dir, len);
    wk->speed.x = dir.x;
    wk->speed.z = dir.z;
    return 0;
}

/* Is he at the place where it begins to roll? */
static int isPlayerNear(cEmRock* em)
{
    EMI_DATA* emi = pG->emi;

    if (emi == NULL) {
        return 0;
    }
    if (pG->pl_life <= 0) {
        return 0;
    }
    if (pPL->dmg_info.isDamage()) {
        return 0;
    }
    for (int i = 0; i < emi->num; i++) {
        EMI_POINT* point = &emi->point[i];
        if (point->type == 8) {
            if (SQ_DIST(&point->pos, &pPL->pos) > 9000000.0f) {
                return 0;
            }
            return 1;
        }
    }
    return 0;
}

/* The player runs away from the rock; the faster the button is pressed, the faster he is. */
static void plRun(cPlayer* pl)
{
    EM_ROCK_WORK* wk = &((cEmRock*)pl->field_0x490)->wk;
    Vec v;

    pl->field_0x480 = pl->field_0x490->field_0x480;
    void* run_motion = (void*)wk->pl_run_motion;
    void* run_seq = (void*)wk->pl_run_seq[0];
    switch (pl->r_no[2]) {
    case 0:
        pl->field_0x4d0 = 85;
        Cckpt.lifeMeterDisp(false);
        pl->field_0x958->setTrans(false, 0);
        switch (pG->room) {
        case 4:
        default:
            pPL->pos.x = 57947.0f;
            pPL->pos.y = 3273.0f;
            pPL->pos.z = -27900.0f;
            pl->ang.y = 1.67f;
            break;
        case 6:
            pPL->pos.x = 28428.0f;
            pPL->pos.y = -5465.0f;
            pPL->pos.z = 2765.0f;
            pl->ang.y = -1.99f;
            break;
        case 10:
            pPL->pos.x = -38340.0f;
            pPL->pos.y = 5111.0f;
            pPL->pos.z = 68313.0f;
            pl->ang.y = -1.86f;
            break;
        }
        pl->r_no[2]++;
    case 1:
        pl->dmg_info.time = 30;
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
            cameraLook((cEmRock*)pl->field_0x490);
            MotionSetCore(pl, &pl->motion, (void*)wk->pl_find_motion, (void*)wk->pl_find_seq, 0, 1, 0);
            pl->ang.y += Muku(&pl->pos, &pl->field_0x490->pos, pl->ang.y, PI);
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
            MotionMove(pl, NULL);
        } else {
            cameraStart((cEmRock*)pl->field_0x490);
            ActBtn.set((ACTION_TYPE)0x18, (SCE_PRIORITY)5, NULL, NULL, 2, (ActionButton::DISP_FLAG)2, (ACTION_FUNC_TYPE)0, NULL);
            if (MotionMove(pl, NULL)) {
                pl->r_no[2]++;
            }
        }
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, run_motion, run_seq, 10, 5, 0);
        pl->field_0x4d0 = 0;
        pl->field_0x4d4 = 0;
        pl->field_0x4d8 = 0;
        pl->field_0x4dc = getLastPoint();
        pl->field_0x4e0 = 0;
        pl->field_0x4e4 = 0;
        pl->field_0x4e8 = 0;
        pl->field_0x4ec = Rnd() & 1;
        pl->field_0x4f0 = 0.1f;
        wk->pushed = 0;
        pl->r_no[2]++;
    case 3: {
        cameraRun(pl, pl->field_0x4f0);
        pl->field_0x4f0 += 0.05f;
        if (pl->field_0x4f0 > 1.0f) {
            pl->field_0x4f0 = 1.0f;
        }
        int max = 8;
        if (pG->rank <= 1) {
            max = 12;
        }
        if (pG->rank <= 3) {
            max = 10;
        }
        if (pG->rank >= 7) {
            max = 7;
        }
        if (pG->rank >= 10) {
            max = 5;
        }
        pl->field_0x4e0++;
        if (pl->field_0x4e0 > max) {
            pl->field_0x4e0 = max;
            pl->field_0x4d0 -= 5;
            if (pl->field_0x4d0 < 0) {
                pl->field_0x4d0 = 0;
            }
        }
        int speed = pl->field_0x4d0 / 20;
        if (speed > 7) {
            speed = 7;
        }
        if (speed != pl->field_0x4d4) {
            u16* seq;
            pl->field_0x4d4 = speed;
            switch (speed) {
            case 0:
            default:
                seq = (u16*)wk->pl_run_seq[0];
                break;
            case 1:
                seq = (u16*)wk->pl_run_seq[1];
                break;
            case 2:
                seq = (u16*)wk->pl_run_seq[2];
                break;
            case 3:
                seq = (u16*)wk->pl_run_seq[3];
                break;
            case 4:
                seq = (u16*)wk->pl_run_seq[4];
                break;
            case 5:
                seq = (u16*)wk->pl_run_seq[5];
                break;
            case 6:
                seq = (u16*)wk->pl_run_seq[6];
                break;
            case 7:
                seq = (u16*)wk->pl_run_seq[7];
                break;
            }
            float rate = pl->motion.field_0xd4 / pl->motion.field_0xdc;
            u32 num = *seq;
            u32 frame = (u32)(num * rate) + 1;
            if (frame >= num) {
                frame = 0;
            }
            MotionSetCore(pl, &pl->motion, run_motion, seq, pl->motion.hokan_count, 5, frame);
        }
        if (Key.trg & 0x10000000000) {
            pl->field_0x4d0 += pl->field_0x4e0;
            pl->field_0x4e0 = 0;
            if (pl->field_0x4d0 >= 160) {
                pl->field_0x4d0 = 159;
            }
        }
        if (pl->field_0x4dc != -1) {
            RouteCkToPos(pl, &pG->emi->point[pl->field_0x4dc].pos, &v, 0, NULL);
            pl->ang.y += Muku(&pl->pos, &v, pl->ang.y, PI / 128);
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        }
        MotionMove(pl, NULL);
        if (pl->field_0x4e8 == 0 && checkGoal(pl)) {
            pl->field_0x4e8 = 1;
        }
        if (pl->field_0x4e8 && wk->pushed == 0) {
            if (pl->field_0x4ec) {
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)5, (void*)jumpAct, pl, 0x42, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
            } else {
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)5, (void*)jumpAct, pl, 0x42, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
            }
        } else {
            ActBtn.set((ACTION_TYPE)0x18, (SCE_PRIORITY)5, NULL, NULL, 2, (ActionButton::DISP_FLAG)2, (ACTION_FUNC_TYPE)0, NULL);
        }
        break;
    }
    case 4:
        MotionSetCore(pl, &pl->motion, (void*)wk->pl_jump_motion, NULL, 3, pl->field_0x4e4 ? 0x41 : 1, 0);
        pl->field_0x4d0 = 20;
        SndCall(1, 0x48, &pl->getPartsPtr(4)->world, 0, 0, pl);
        SndCall(1, 0x11, &pl->getPartsPtr(4)->world, 0, 0, pl);
        pl->r_no[2]++;
    case 5:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
            cameraRun(pl, 1.0f);
        } else {
            cameraJump(pl, pl->field_0x4e4);
        }
        pl->dmg_info.time = 120;
        if (pl->motion.field_0xd4 > 11.7f && pl->motion.field_0xd4 < 12.3f) {
            EstSet(NULL, 0xFFFFFFFF, &pl->pos, NULL, 3, 0x13, 0, 0, NULL, NULL);
            SndCall(5, 5, &pl->pos, 0, 0, pl);
        }
        if (MotionMove(pl, NULL)) {
            SPF_OFF((STOP_FLAG)0);
            Cckpt.lifeMeterDisp(true);
            pl->field_0x958->setTrans(true, 0);
            GameSave.save(pSaveData, -1);
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

void cEmRock::setPlMotion(u32* data)
{
    EM_ROCK_WORK* p = &wk;

    p->pl_find_motion = *data++;
    p->pl_find_seq = *data++;
    p->pl_run_motion = *data++;
    p->pl_run_seq[0] = *data++;
    p->pl_run_seq[1] = *data++;
    p->pl_run_seq[2] = *data++;
    p->pl_run_seq[3] = *data++;
    p->pl_run_seq[4] = *data++;
    p->pl_run_seq[5] = *data++;
    p->pl_run_seq[6] = *data++;
    p->pl_run_seq[7] = *data++;
    p->pl_jump_motion = *data++;
    p->field_0xfc = *data++;
    p->push_motion[0] = *data++;
    p->push_motion[1] = *data++;
    p->push_motion[2] = *data++;
}

void cEmRock::setScale(float scale)
{
    sca.x = sca.y = sca.z = scale;
    wk.radius = scale * 600.0f;
}

/* -1 = none */
static int getLastPoint()
{
    if (pG->emi == NULL) {
        return -1;
    }
    for (int i = pG->emi->num - 1; i >= 0; i--) {
        if (pG->emi->point[i].type == 6) {
            return i;
        }
    }
    return -1;
}

/* Is he where he can jump aside? */
static int checkGoal(cPlayer* pl)
{
    EMI_POINT* point;

    if (pG->emi == NULL) {
        return 0;
    }
    int no = -1;
    for (int i = 0; i < pG->emi->num; i++) {
        point = &pG->emi->point[i];
        if (point->type == 7) {
            no = i;
            break;
        }
    }
    if (no == -1) {
        return 0;
    }
    point = &pG->emi->point[no];
    if (SQ_DIST_XZ(&pl->pos, &point->pos) > 9000000.0f) {
        return 0;
    }
    pl->field_0x4e4 = point->kind;
    return 1;
}

static void jumpAct(cEmRock* em)
{
    em->wk.pushed = 1;
    em->r_no[2]++;
}

static void cameraRun(cPlayer* pl, float rate)
{
    GLOBAL_WORK* g = pG;
    Vec pos;
    Vec target;
    Vec rnd;
    Vec hit;
    Vec d;

    Rock_cam.fovy = 27.0f;
    PSMTXMultVec(pl->field_0x10, &Rock_run_pos, &pos);
    PSMTXMultVec(pl->field_0x10, &Rock_run_target, &target);
    PosToPos(&g->camera.target, &target, &Rock_cam.target, rate);
    PosToPos(&g->camera.pos, &pos, &Rock_cam.pos, rate);
    rnd.x = fRand1_1() * 10.0f;
    rnd.y = fRand1_1() * 10.0f;
    rnd.z = fRand1_1() * 10.0f;
    PSVECAdd(&Rock_cam.pos, &rnd, &Rock_cam.pos);
    PSVECAdd(&Rock_cam.target, &rnd, &Rock_cam.target);
    if (EatMgr.hitCheck(Rock_cam.target, Rock_cam.pos, &hit, NULL, 0x8000, 0)) {
        PSVECSubtract(&hit, &Rock_cam.target, &d);
        f32 len = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z) - 250.0f;
        VECNormalize(&d, &d);
        PSVECScale(&d, &d, len);
        PSVECAdd(&Rock_cam.target, &d, &Rock_cam.pos);
    }
    Rock_cam.up.x = 0.0f;
    Rock_cam.up.y = -1.0f;
    Rock_cam.up.z = 0.0f;
    Rock_cam.distance = SQRTF(SquareDistance(&Rock_cam.pos, &Rock_cam.target));
    CameraSetOrientationUp(&Rock_cam);
    CamCtrl.SetExtraCamera(&Rock_cam);
}

static void cameraJump(cPlayer* pl, int side)
{
    CAMERA* cam = &pG->camera;
    Vec pos;
    Vec target;
    Vec rnd;

    Rock_cam.fovy = 50.0f;
    if (side) {
        Rock_jump_pos.x = 30.0f;
        Rock_jump_target.x = -397.0f;
    } else {
        Rock_jump_pos.x = -30.0f;
        Rock_jump_target.x = 397.0f;
    }
    if (pG->room_no == 0x106) {
        Rock_jump_pos.y = 690.0f;
    } else {
        Rock_jump_pos.y = 490.0f;
    }
    PSMTXMultVec(pl->field_0x10, &Rock_jump_pos, &pos);
    PSMTXMultVec(pl->field_0x10, &Rock_jump_target, &target);
    PosToPos(&cam->target, &target, &Rock_cam.target, 1.0f);
    PosToPos(&cam->pos, &pos, &Rock_cam.pos, 1.0f);
    rnd.x = fRand1_1() * 10.0f;
    rnd.y = fRand1_1() * 10.0f;
    rnd.z = fRand1_1() * 10.0f;
    PSVECAdd(&Rock_cam.pos, &rnd, &Rock_cam.pos);
    PSVECAdd(&Rock_cam.target, &rnd, &Rock_cam.target);
    Rock_cam.up.x = 0.0f;
    Rock_cam.up.y = -1.0f;
    Rock_cam.up.z = 0.0f;
    Rock_cam.distance = SQRTF(SquareDistance(&Rock_cam.pos, &Rock_cam.target));
    CameraSetOrientationUp(&Rock_cam);
    CamCtrl.SetExtraCamera(&Rock_cam);
}

static void cameraDie(cEmRock* em)
{
    CAMERA* cam = &pG->camera;
    Vec v;

    Rock_cam.fovy = 50.0f;
    if (Muku(&em->pos, &pPL->pos, em->ang.y, PI) < 0.0f) {
        v.x = -10000.0f;
        v.y = 5000.0f;
        v.z = 0.0f;
    } else {
        v.x = 10000.0f;
        v.y = 5000.0f;
        v.z = 0.0f;
    }
    PSMTXMultVec(em->field_0x10, &v, &v);
    cParts* parts = pPL->getPartsPtr(0);
    PosToPos(&cam->target, &parts->world, &Rock_cam.target, 0.1f);
    PosToPos(&cam->pos, &v, &Rock_cam.pos, 0.1f);
    Rock_cam.up.x = 0.0f;
    Rock_cam.up.y = -1.0f;
    Rock_cam.up.z = 0.0f;
    Rock_cam.distance = SQRTF(SquareDistance(&Rock_cam.pos, &Rock_cam.target));
    CameraSetOrientationUp(&Rock_cam);
    CamCtrl.SetExtraCamera(&Rock_cam);
}

/* Looks at the rock from a place that depends on the room. */
static void cameraLook(cEmRock* em)
{
    CAMERA* cam = &pG->camera;
    Vec pos;

    Rock_cam.fovy = 50.0f;
    switch (pG->room) {
    case 4:
    default:
        pos.x = 83070.0f;
        pos.y = 11064.0f;
        pos.z = -29906.0f;
        break;
    case 6:
        pos.x = 15434.0f;
        pos.y = 4482.0f;
        pos.z = -7368.0f;
        break;
    case 10:
        pos.x = -51287.0f;
        pos.y = 15308.0f;
        pos.z = 65768.0f;
        break;
    case 0:
        pos.x = -6801.0f;
        pos.y = -1833.0f;
        pos.z = -9193.0f;
        break;
    }
    cParts* parts = em->getPartsPtr(0);
    PosToPos(&cam->target, &parts->world, &Rock_cam.target, 1.0f);
    Rock_cam.pos = pos;
    Rock_cam.up.x = 0.0f;
    Rock_cam.up.y = -1.0f;
    Rock_cam.up.z = 0.0f;
    Rock_cam.distance = SQRTF(SquareDistance(&Rock_cam.pos, &Rock_cam.target));
    CameraSetOrientationUp(&Rock_cam);
    CamCtrl.SetExtraCamera(&Rock_cam);
}

static void cameraStart(cEmRock* em)
{
    Vec pos;
    Vec target;

    Rock_cam.fovy = 27.0f;
    switch (pG->room) {
    case 4:
    default:
        pos.x = 53244.0f;
        pos.y = 3116.0f;
        pos.z = -28110.0f;
        target.x = 58819.0f;
        target.y = 4385.0f;
        target.z = -28363.0f;
        break;
    case 6:
        pos.x = 32002.0f;
        pos.y = -6025.0f;
        pos.z = 4672.0f;
        target.x = 27490.0f;
        target.y = -3769.0f;
        target.z = 2875.0f;
        break;
    case 10:
        pos.x = -34645.0f;
        pos.y = 4086.0f;
        pos.z = 67755.0f;
        target.x = -39140.0f;
        target.y = 6867.0f;
        target.z = 69202.0f;
        break;
    }
    Rock_cam.pos = pos;
    Rock_cam.target = target;
    Rock_cam.up.x = 0.0f;
    Rock_cam.up.y = -1.0f;
    Rock_cam.up.z = 0.0f;
    Rock_cam.distance = SQRTF(SquareDistance(&Rock_cam.pos, &Rock_cam.target));
    CameraSetOrientationUp(&Rock_cam);
    CamCtrl.SetExtraCamera(&Rock_cam);
}

static void cameraDrop(cEmRock* em)
{
    Vec pos;
    Vec target;

    Rock_cam.fovy = 50.0f;
    pos.x = -5217.81f;
    pos.y = -12316.48f;
    pos.z = -16037.2f;
    target.x = -5256.36f;
    target.y = -10495.61f;
    target.z = -15051.18f;
    Rock_cam.pos = pos;
    Rock_cam.target = target;
    Rock_cam.up.x = 0.0f;
    Rock_cam.up.y = -1.0f;
    Rock_cam.up.z = 0.0f;
    Rock_cam.distance = SQRTF(SquareDistance(&Rock_cam.pos, &Rock_cam.target));
    CameraSetOrientationUp(&Rock_cam);
    CamCtrl.SetExtraCamera(&Rock_cam);
}

static void hitGanado(cEmRock* em)
{
    EM_ROCK_WORK* wk = &em->wk;
    cParts* parts = em->getPartsPtr(0);

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* other = EmMgr.fastAt(i);
        if (other->isAlive() && IsGanado(other->id) && other->hp > 0 && other != em) {
            Vec pos = other->pos;
            pos.y += 1000.0f;
            float r = wk->radius * 1.5f;
            if (SQ_DIST(&parts->world, &pos) < r * r) {
                other->hp = 0;
                other->setRno(3, 4, 0, 0);
            }
        }
    }
}

static int checkAttack(cEmRock* em, ATK_INFO* atk, float radius, u32 damage)
{
    EM_ROCK_WORK* wk = &em->wk;

    if (atk) {
        ATK_INFO info = *atk;
        info.field_0x00 = wk->radius;
        if (EmAtkHitCk(&info, &em->pos, &em->old_pos, 1)) {
            VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
            if (wk->hit_se_bank != 0xFF && wk->hit_se_no != 0xFF) {
                SndCall(wk->hit_se_bank, wk->hit_se_no, &em->pos, wk->hit_se_id, 0, em);
            }
            SndStop(wk->fly_snd, 0);
            QuakeExec(0, 0, 5, 22.0f, 2);
            if (damage) {
                PlSetDamage(8, 0, 0);
            }
            if (wk->blood_id != 0xFF && wk->blood_no != 0xFF) {
                EmPlBloodSet2(em, &em->pos, 1, wk->blood_id, wk->blood_no);
            } else {
                EmPlBloodSet2(em, &em->pos, 1, 0xFF, 0xFF);
            }
            return 1;
        }
    }
    return 0;
}

/* The enemies who push it down. */
static void setPushMotion(cEmRock* em, u32 frame)
{
    EM_ROCK_WORK* wk = &em->wk;
    u32 no = 0;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* other = EmMgr.fastAt(i);
        if (other->isAlive() && IsGanado(other->id) && other->field_0x4bd == 0x1C) {
            switch (no) {
            case 0:
            default:
                MotionSetCore(other, &other->motion, (void*)wk->push_motion[0], NULL, 3, 1, frame);
                break;
            case 1:
                MotionSetCore(other, &other->motion, (void*)wk->push_motion[1], NULL, 3, 1, frame);
                break;
            case 2:
                MotionSetCore(other, &other->motion, (void*)wk->push_motion[2], NULL, 3, 1, frame);
                break;
            }
            other->field_0x4ac |= 1;
            other->be_flag |= 2;
            no++;
            if (no >= 3) {
                no = 0;
            }
        }
    }
}

void cEmRock::setDropMot(u32 wait_motion, u32 drop_motion, u32 pl_motion, u32 sub_motion)
{
    EM_ROCK_WORK* p = &wk;

    p->wait_motion = wait_motion;
    p->drop_motion = drop_motion;
    p->pl_die_motion = pl_motion;
    p->sub_die_motion = sub_motion;
    setRno(1, 7, 0, 0);
}

void cEmRock::setDropMot2(u32 drop_motion, u32 pl_die_motion, u32 pl_avoid_motion, u32 pl_look_motion,
                          u32 push_motion0, u32 push_motion1, u32 push_motion2)
{
    EM_ROCK_WORK* p = &wk;

    p->drop_motion = drop_motion;
    p->pl_die_motion = pl_die_motion;
    p->pl_avoid_motion = pl_avoid_motion;
    p->pl_look_motion = pl_look_motion;
    p->push_motion[0] = push_motion0;
    p->push_motion[1] = push_motion1;
    p->push_motion[2] = push_motion2;
    setRno(1, 8, 0, 0);
}

static int dropOnPlayer(cEmRock* em)
{
    EM_ROCK_WORK* wk = &em->wk;

    if (pG->pl_life > 0) {
        if (pPL->dmg_info.isDamage()) {
            return 0;
        }
        if (wk->pl_die_motion) {
            cParts* parts = em->getPartsPtr(0);
            float r = wk->radius + 1000.0f;
            if (SQ_DIST(&parts->world, &pPL->pos) > r * r) {
                return 0;
            }
            SetPlDamage(em, plDie);
            return 1;
        }
    }
    return 0;
}

static int dropOnSub(cEmRock* em)
{
    EM_ROCK_WORK* wk = &em->wk;

    if (pSUB == NULL) {
        return 0;
    }
    if (pG->sub_life <= 0) {
        return 0;
    }
    if (pSUB->dmg_info.isDamage()) {
        return 0;
    }
    if (wk->sub_die_motion && pG->field_0x7eed != 2) {
        cParts* parts = em->getPartsPtr(0);
        float r = wk->radius + 1000.0f;
        if (SQ_DIST(&parts->world, &pSUB->pos) > r * r) {
            return 0;
        }
        SetSubDamage(em, subDie);
        return 1;
    }
    return 0;
}

/* The giant is hurt by it. */
static int dropOnEm2b(cEmRock* em)
{
    EM_ROCK_WORK* wk = &em->wk;
    cParts* parts = em->getPartsPtr(0);

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* other = EmMgr.fastAt(i);
        if (other->isAlive() && other->id == 0x2B && other->hp > 0 && other != em) {
            cParts* other_parts = other->getPartsPtr(2);
            float r = wk->radius + 2000.0f;
            if (SQ_DIST(&other_parts->world, &parts->world) < r * r) {
                if (!(other->field_0x4ac & 8)) {
                    other->r_no[0] = 2;
                    other->r_no[1] = 4;
                    other->r_no[2] = 0;
                    other->r_no[3] = 0;
                }
                return 1;
            }
        }
    }
    return 0;
}

static void plDie(cPlayer* pl)
{
    EM_ROCK_WORK* wk = &((cEmRock*)pl->field_0x490)->wk;

    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, (void*)wk->pl_die_motion, NULL, 3, 1, 0);
        pG->pl_life = 0;
        PlSetDamageSe(13);
        pl->r_no[2]++;
    case 1:
        if (pl->r_no[3] == 0) {
            cameraDie((cEmRock*)pl->field_0x490);
        } else {
            cameraDrop((cEmRock*)pl->field_0x490);
        }
        MotionMove(pl, NULL);
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void subDie()
{
    cPlayer* pl = pSUB;
    EM_ROCK_WORK* wk = &((cEmRock*)pl->field_0x490)->wk;

    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, (void*)wk->sub_die_motion, NULL, 3, 1, 0);
        pG->sub_life = 0;
        pl->r_no[2]++;
    case 1:
        MotionMove(pl, NULL);
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

void cEmRock::setBreakR11E()
{
    EM_ROCK_WORK* p = &wk;

    EstSet(NULL, 0xFFFFFFFF, &getPartsPtr(0)->world, NULL, 1, 2, 0, 0, NULL, NULL);
    SndCall(6, 7, &pos, 0, 0, this);
    be_flag &= ~2;
    hp = 0;
    atari_info.flag &= ~0x200;
    setRno(1, 1, 0, 0);
    EffectEspgenDelete(0, p->esp_no, this);
}

static void clearAt(cEmRock* em)
{
    EM_ROCK_WORK* wk = &em->wk;

    if (pG->room_no == 0x11E && em->field_0x11d == cEmRock::TYPE_BIG) {
        if (wk->sat) {
            wk->sat->flag &= ~4;
        }
        if (wk->eat) {
            wk->eat->flag &= ~4;
        }
    }
}

/* The big one is a wall as long as it is to be seen. */
static void setAt(cEmRock* em)
{
    EM_ROCK_WORK* wk = &em->wk;

    if (pG->room_no == 0x11E && em->field_0x11d == cEmRock::TYPE_BIG) {
        clearAt(em);
        if (em->be_flag & 2) {
            cParts* parts = em->getPartsPtr(0);
            Vec pos = parts->world;
            Vec ang;
            pos.y -= 2800.0f;
            ang.x = 0.0f;
            ang.y = 0.0f;
            ang.z = 0.0f;
            if (wk->sat) {
                wk->sat->flag |= 4;
                wk->sat->setCoord(pos, ang);
            } else {
                wk->sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 2);
            }
            if (wk->eat) {
                wk->eat->flag |= 4;
                wk->eat->setCoord(pos, ang);
            } else {
                wk->eat = EatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 1);
            }
        }
    }
}
