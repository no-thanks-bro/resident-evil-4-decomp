/* What the player does with the rocket launcher in his hands. */
#include "new.h"
#include "weapon.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "global.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "obj_rocket.h"
#include "obj_wep.h"
#include "pad.h"
#include "pl_class.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "sub.h"
#include "vu0math.h"

static void Rocket_ready(cPlayer* pl);
static void Rocket_ready00(cPlayer* pl);
static void Rocket_ready01(cPlayer* pl);
static void Rocket_ready02(cPlayer* pl);
static void Rocket_ready03(cPlayer* pl);
static void Rocket_set(cPlayer* pl);
static void Rocket_set00(cPlayer* pl);
static void Rocket_set01(cPlayer* pl);
static void Rocket_set02(cPlayer* pl);
static void Rocket_set03(cPlayer* pl);
static void Rocket_set04(cPlayer* pl);
static void Rocket_fire(cPlayer* pl);
static void Rocket_fire00(cPlayer* pl);
static void Rocket_fire01(cPlayer* pl);
static void Rocket_down(cPlayer* pl);
static void Rocket_down00(cPlayer* pl);
static void Rocket_down01(cPlayer* pl);
static void Rocket_down02(cPlayer* pl);
static void Rocket_down03(cPlayer* pl);
static void Rocket_drop(cPlayer* pl);
static void Rocket_next(cPlayer* pl);

static u8 Rocket_work = 0;

static void (*Rocket_tbl[])(cPlayer*) = {
    Rocket_ready, Rocket_set, Rocket_fire, Rocket_down, NULL, Rocket_next, Rocket_drop,
};

inline cObjLauncher* getLauncher(cPlayer* pl)
{
    return (cObjLauncher*)pl->wep->obj;
}

void PlRocketMove(cPlayer* pl)
{
    Rocket_tbl[pl->r_no[2]](pl);
    pl->wep->lockMove();
}

/* Takes the weapon up. */
static void Rocket_ready(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Rocket_ready00, Rocket_ready01, Rocket_ready02, Rocket_ready03,
    };

    tbl[pl->r_no[3]](pl);
    if (!joyKamae() && pl->r_no[3] != 3) {
        getLauncher(pl)->grip(false);
        pl->wep->obj->resetMotion();
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
        }
    }
    if (pl->lock_em != NULL) {
        CamCtrlShoulderSetAim(pl->lock_em->pos);
    } else {
        Vec target = { 0.0f, 1000.0f, 10000.0f };
        Vec cross;

        PSMTXMultVec(pl->mat, &target, &target);
        SatMgr.hitCheck(pl->getPartsPtr(0)->world, target, &cross, NULL, 0, 0);
        CamCtrlShoulderSetAim(cross);
    }
}

static void Rocket_ready00(cPlayer* pl)
{
    pl->work1 = 0;
    pl->wep->aim_y = 0.0f;

    float pitch = CamCtrl.getCameraPitch();
    if (pitch > 0.0f) {
        pitch += pitch;
    }
    pl->wep->aim_x = pitch;
    pitch *= 2.0f / PI;
    m3r.init(pitch);
    m3r.setKeep(0.0f);
    pl->work_f = 0.0f;
    pl->wep->turn = CamCtrl.getCameraDirection();
    pl->neck->init(0, 0, 0);
    pl->wep->lockInit();
    mot3.set(pl, WepData(24), WepData(24), WepData(24), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    m3r.init(0.0f);
    m3r.setKeep(0.0f);
    Rocket_work = 0;
    if (pl->pl_flag & 0x400) {
        pl->wep->obj->setDisp(0, true);
        Flg_off(&pl->pl_flag, 0x15);
        pl->wep->obj->setMotion(pl);
    }
    if (pG->wep_type != 2) {
        getLauncher(pl)->gripBack();
        pl->wep->obj->motionSet(WepData(32), 0, 0, 1, 0);
    }
    pl->r_no[3] = 1;
}

static void Rocket_ready01(cPlayer* pl)
{
    if (pl->motion.seq_frame < 4.0f) {
        float turn = pl->wep->turn / (4.0f - pl->motion.seq_frame);
        pl->ang.y += turn;
        pl->wep->turn -= turn;
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
    pl->motionMove();
    if (MotionCheckCrossFrame(&pl->motion, 11.0f)) {
        getLauncher(pl)->grip(true);
    }
    if (MotionCheckCrossFrame(&pl->motion, 32.0f)) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
    }
}

static void Rocket_ready02(cPlayer* pl)
{
    pl->cModel::motionSet(pl->mot_tbl[87], 5, 0, 0, pl->mot_tbl[88]);
    pl->motionMove();
    pl->r_no[3] = 3;
}

static void Rocket_ready03(cPlayer* pl)
{
    if (MotionCheckCrossFrame(&pl->motion, 5.0f)) {
        cModelInfo* info = pl->body->knife;
        if (IsValidAdr(info)) {
            info->be_flag &= ~INFO_BE_TRANS;
        }
    }
    if (MotionCheckCrossFrame(&pl->motion, 14.0f)) {
        getLauncher(pl)->grip(true);
    }
    if (MotionCheckCrossFrame(&pl->motion, 39.0f)) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
    }
    if (!joyKamae()) {
        cModelInfo* info = pl->body->knife;
        if (IsValidAdr(info)) {
            info->be_flag &= ~INFO_BE_TRANS;
        }
        getLauncher(pl)->grip(false);
        pl->wep->obj->resetMotion();
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
        }
    }
    pl->motionMove();
}

/* Looks through the sight. */
static void Rocket_set(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Rocket_set00, Rocket_set01, Rocket_set02, Rocket_set03, Rocket_set04,
    };

    tbl[pl->r_no[3]](pl);
    pl->setLaserSight(false, false, false);
    if (!joyKamae()) {
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
            pl->wep->obj->setDisp(1, true);
            getLauncher(pl)->grip(false);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_DOWN, 0);
        }
    } else if (joyFireOn() && pl->wep->obj->bulletNum() != 0) {
        Vec aim;
        Vec pos;
        Vec target;

        CamCtrl.getTrajectory(&pl->work_vec, &aim);
        PSVECSubtract(&aim, &pl->work_vec, &pl->work_vec);
        m3r.init(VecElevation(pl->work_vec));
        m3r.setKeep(0.0f);
        CameraMove();
        CamCtrl.getTrajectory(&pos, &target);

        cObjLauncher* wep = getLauncher(pl);
        wep->start = pos;
        wep->target = target;
        pl->endCamera();
        pl->wep->obj->setDisp(1, true);
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_FIRE, 0);
    }
}

static void Rocket_set00(cPlayer* pl)
{
    mot3.set(pl, WepData(15), WepData(18), WepData(20), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    pl->motionMove();
    pl->wep->obj->setDisp(1, false);
    SndCall(2, 9, &pl->parts->world, 0, 0, NULL);
    if (!(pl->pl_flag & 0x10)) {
        CamCtrl.startScope(NULL, NULL);
        pl->pl_flag |= 0x10;
    }
    pl->r_no[3] = 1;
}

static void Rocket_set01(cPlayer* pl)
{
    MotionMove(pl, NULL);
}

static void Rocket_set02(cPlayer* pl)
{
    if (!(Key.on & 4)) {
        pl->r_no[3] = 0;
    }
    MotionMove(pl, NULL);
    if (pl->motion.seq_frame > 9.7f && pl->motion.seq_frame < 10.3f) {
        SndCall(5, 0, &pl->getPartsPtr(20)->world, 0, 0, NULL);
    }
    if (pl->motion.seq_frame > 22.7f && pl->motion.seq_frame < 23.3f) {
        SndCall(5, 1, &pl->getPartsPtr(24)->world, 0, 0, NULL);
    }
}

static void Rocket_set03(cPlayer* pl)
{
    if (!(Key.on & 8)) {
        pl->r_no[3] = 0;
    }
    MotionMove(pl, NULL);
    if (pl->motion.seq_frame > 9.7f && pl->motion.seq_frame < 10.3f) {
        SndCall(5, 0, &pl->getPartsPtr(20)->world, 0, 0, NULL);
    }
    if (pl->motion.seq_frame > 22.7f && pl->motion.seq_frame < 23.3f) {
        SndCall(5, 1, &pl->getPartsPtr(24)->world, 0, 0, NULL);
    }
}

static void Rocket_set04(cPlayer* pl)
{
    if (MotionMove(pl, NULL) || (Key.on & 0x10f)) {
        pl->r_no[3] = 0;
    }
}

static void Rocket_fire(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Rocket_fire00, Rocket_fire01,
    };

    tbl[pl->r_no[3]](pl);
}

static void Rocket_fire00(cPlayer* pl)
{
    pl->wep->obj->trigger();
    mot3.set(pl, WepData(17), WepData(19), WepData(21), 0, 0, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    MotionMove(pl, NULL);
    pl->wep->obj->setDisp(1, true);
    pl->wep->obj->setMode(3);
    VibSetData(DataAdr(pG->core_data, 7), 0, 1);

    float ratio = m3r.now;
    PlWepLockRand(pl, 2, ratio, pl->work_f);
    m3r.set(ratio);
    pl->r_no[3] = 1;
}

/* The tube is thrown away after the shot, except for the one without an end. */
static void Rocket_fire01(cPlayer* pl)
{
    pl->motionMove();
    if (pG->wep_type != 2) {
        if (MotionCheckCrossFrame(&pl->motion, 39.0f)) {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_DROP, 0);
        }
    } else {
        if (!joyKamae() && pl->motion.seq_frame >= 45.0f) {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_DOWN, 0);
        }
        if (MotionGetState(pl)) {
            if (joyKamae()) {
                CamCtrl.startScope(NULL, NULL);
                CameraMove();
                pl->pl_flag |= 0x10;
                pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
            } else {
                pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_DOWN, 0);
            }
        }
    }
}

/* Takes the weapon down. */
static void Rocket_down(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Rocket_down00, Rocket_down01, Rocket_down02, Rocket_down03,
    };

    tbl[pl->r_no[3]](pl);
    pl->ang.y -= pl->waist->set(0.0f, 0.4f);
    STA_ON(STATUS_FLAG_06);
    pl->checkCtrl();
}

static void Rocket_down00(cPlayer* pl)
{
    CamCtrl.endScope();
    CameraMove();
    Flg_off(&pl->pl_flag, 0x1b);
    pl->wep->obj->setDisp(1, true);
    if (joyLKamae()) {
        u32 data = pl->mot_tbl[85];
        u32 data2 = pl->mot_tbl[86];

        mot3.set(pl, data, data, data, data2, 3, cMot3::MODE_0, 4, 0);
        mot3.move(m3r.now);
        pl->r_no[3] = 3;
    } else {
        MotionSetCore(pl, &pl->motion, (void*)WepData(25), NULL, 7, 5, 0);
        pl->r_no[3] = 1;
    }
    pl->motionMove();
}

static void Rocket_down01(cPlayer* pl)
{
    int end = pl->motionMove();

    if (!dmMotCk() && pl->motion.seq_frame >= 15.0f) {
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 1);
        pl->mot_hokan = 15;
        pl->mot_frame = 0;
    } else if (end) {
        SndCall(5, 2, &pl->getPartsPtr(20)->world, 0, 0, NULL);
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
    }
    if (MotionCheckCrossFrame(&pl->motion, 13.0f)) {
        getLauncher(pl)->grip(false);
    }
    if (MotionCheckCrossFrame(&pl->motion, 18.0f)) {
        SndCall(2, 2, &pl->parts->world, 0, 0, NULL);
    }
    if (joyLKamae()) {
        getLauncher(pl)->grip(false);
        pl->setRno(PL_R0_MOVE, PL_R1_KNIFE, 0, 0);
    } else if (joyKamae()) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_READY, 0);
    } else if (Key.on & 0x10f) {
        getLauncher(pl)->grip(false);
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
    }
}

static void Rocket_down02(cPlayer* pl)
{
    MotionSetCore(pl, &pl->motion, (void*)pl->mot_tbl[0], NULL, 3, 5, 0);
    pl->r_no[3] = 1;
}

/* Changes to the knife. */
static void Rocket_down03(cPlayer* pl)
{
    if (MotionCheckCrossFrame(&pl->motion, 9.0f)) {
        if (pG->wep_type == 2) {
            getLauncher(pl)->gripBack();
        } else {
            getLauncher(pl)->grip(false);
        }
    }
    if (MotionCheckCrossFrame(&pl->motion, 13.0f)) {
        cModelInfo* info = pl->body->knife;
        if (IsValidAdr(info)) {
            info->be_flag |= INFO_BE_TRANS;
        }
    }
    if (!joyLKamae()) {
        getLauncher(pl)->grip(false);

        cModelInfo* info = pl->body->knife;
        if (IsValidAdr(info)) {
            info->be_flag &= ~INFO_BE_TRANS;
        }
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
    }
    if (pl->motionMove()) {
        SndCall(5, 2, &pl->getPartsPtr(20)->world, 0, 0, NULL);
        pl->setRno(PL_R0_MOVE, PL_R1_KNIFE, 1, 0);
    }
}

/* Throws the empty tube away. */
static void Rocket_drop(cPlayer* pl)
{
    switch (pl->r_no[3]) {
    case 0:
        pl->cModel::motionSet(WepData(22), 7, 0, 1, 0);
        SndCall(2, 2, &pl->parts->world, 0, 0, NULL);
        pl->r_no[3] = 1;
    case 1:
        if (MotionCheckCrossFrame(&pl->motion, 18.0f)) {
            pl->pl_flag |= 0x400;
            pl->wep->obj->setMode(6);
            pl->wep->obj->setMotion(pl);
            pl->setRno(PL_R0_MOVE, PL_R1_STAND, 2, 0);
        }
        pl->motionMove();
        break;
    }
}

/* Turns to the next enemy. */
static void Rocket_next(cPlayer* pl)
{
    cEm* em = pl->lock_em;

    switch (pl->r_no[3]) {
    case 0:
        pl->work0 = 0;
        pl->work1 = 0;
        pl->r_no[3] = 1;
    case 1:
        if (GetDistance3(&pl->pos, &em->pos) > 200.0f) {
            pl->ang.y += Muku(&pl->pos, &em->pos, pl->ang.y, PI / 10.0f);
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        }
        pl->work_f = 0.0f;
        pl->waist->set(pl->work_f, 0.4f);
        pl->body->waistMove();
        pl->motionMove();
        if (pl->work0++ >= 10) {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
        }
        break;
    }
    if (Key.trg & 0x20) {
        if (pl->wep->lockNext()) {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_NEXT, 0);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
        }
    } else if (!joyKamae()) {
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
        }
    }
}
