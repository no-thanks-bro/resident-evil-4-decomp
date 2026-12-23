/* What Krauser does with his bow. */
#include "new.h"
#include "weapon.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "global.h"
#include "light.h"
#include "motion.h"
#include "obj_bow.h"
#include "obj_wep.h"
#include "pad.h"
#include "pl_class.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"

static void Bow_ready(cPlayer* pl);
static void Bow_ready00(cPlayer* pl);
static void Bow_ready01(cPlayer* pl);
static void Bow_ready02(cPlayer* pl);
static void Bow_set(cPlayer* pl);
static void Bow_set00(cPlayer* pl);
static void Bow_set01(cPlayer* pl);
static void Bow_set02(cPlayer* pl);
static void Bow_set03(cPlayer* pl);
static void Bow_set04(cPlayer* pl);
static void Bow_fire(cPlayer* pl);
static void Bow_fire00(cPlayer* pl);
static void Bow_fire01(cPlayer* pl);
static void Bow_down(cPlayer* pl);

static void (*Bow_tbl[])(cPlayer*) = {
    Bow_ready, Bow_set, Bow_fire, Bow_down, NULL, NULL,
};

inline cObjBow* getBow(cPlayer* pl)
{
    return (cObjBow*)pl->wep->obj;
}

void PlBowMove(cPlayer* pl)
{
    Bow_tbl[pl->r_no[2]](pl);
}

/* Takes the bow up. */
static void Bow_ready(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Bow_ready00, Bow_ready01, Bow_ready02,
    };

    tbl[pl->r_no[3]](pl);
    if (!joyKamae()) {
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_DOWN, 13);
        }
    } else {
        Vec target = { 0.0f, 1000.0f, 10000.0f };
        Vec cross;

        PSMTXMultVec(pl->mat, &target, &target);
        SatMgr.hitCheck(pl->getPartsPtr(0)->world, target, &cross, NULL, 0, 0);
        CamCtrlShoulderSetAim(cross);
    }
}

/* How many frames the motion before is blended in. */
inline char Bow_blend(cPlayer* pl)
{
    if (!(pl->pl_flag & 0x40)) {
        return 5;
    }
    return 4;
}

static void Bow_ready00(cPlayer* pl)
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
    pl->neck->init(0, 0, 0);
    pl->wep->turn = CamCtrl.getCameraDirection();
    pl->wep->obj->setMode(1);
    mot3.set(pl, WepData(31), WepData(31), WepData(31), 0, 3, cMot3::MODE_0, Bow_blend(pl), 0);
    mot3.move(m3r.now);
    pl->r_no[3] = 1;
}

static void Bow_ready01(cPlayer* pl)
{
    if (pl->motion.seq_frame < 4.0f) {
        float turn = pl->wep->turn / (4.0f - pl->motion.seq_frame);
        pl->ang.y += turn;
        pl->wep->turn -= turn;
    }
    if (MotionCheckCrossFrame(&pl->motion, 4.0f)) {
        pl->wep->obj2->setDisp(1, true);
        pl->setRightHand(1);
    } else if (MotionCheckCrossFrame(&pl->motion, 11.0f)) {
        pl->wep->obj2->setDisp(1, false);
        getBow(pl)->setDispAllow(true);
    }
    if (pl->motionMove()) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
}

static void Bow_ready02(cPlayer* pl)
{
    if (MotionMove(pl, NULL)) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
}

/* Aims. */
static void Bow_set(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Bow_set00, Bow_set01, Bow_set02, Bow_set03, Bow_set04,
    };

    tbl[pl->r_no[3]](pl);
    pl->setLaserSight(true, false, false);
    PlWepLockCtrl(pl, 0);
    if (!joyKamae()) {
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else {
            Bow_down(pl);
        }
    } else if ((joyFireTrg() || joyFireOn()) && pl->wep->obj->bulletNum() != 0) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_FIRE, 0);
    }
}

static void Bow_set00(cPlayer* pl)
{
    mot3.set(pl, WepData(33), WepData(36), WepData(39), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    pl->motionMove();
    pl->r_no[3] = 1;
}

static void Bow_set01(cPlayer* pl)
{
    pl->motionMove();
}

static void Bow_set02(cPlayer* pl)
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

static void Bow_set03(cPlayer* pl)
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

static void Bow_set04(cPlayer* pl)
{
    if (pl->motionMove()) {
        pl->r_no[3] = 0;
    } else if (Key.on & 0x10f) {
        pl->r_no[3] = 0;
    }
}

/* Shoots. */
static void Bow_fire(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Bow_fire00, Bow_fire01,
    };

    tbl[pl->r_no[3]](pl);
}

static void Bow_fire00(cPlayer* pl)
{
    pl->wep->obj->trigger();
    mot3.set(pl, WepData(34), WepData(37), WepData(40), 0, 0, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    MotionMove(pl, NULL);
    pl->work4 = pl->work5 = 1;
    pl->wep->obj->setMode(3);
    pl->setRightHand(0);

    float ratio = m3r.now;
    PlWepLockRand(pl, 2, ratio, pl->work_f);
    m3r.set(ratio);
    pl->r_no[3] = 1;
}

/* The next arrow is taken out and laid on the string. */
static void Bow_fire01(cPlayer* pl)
{
    int end = 5;

    PlWepLockCtrl(pl, 0);
    if (MotionCheckCrossFrame(&pl->motion, 16.0f)) {
        pl->wep->obj2->setDisp(1, true);
        pl->setRightHand(1);
    } else if (MotionCheckCrossFrame(&pl->motion, 35.0f)) {
        pl->wep->obj2->setDisp(1, false);
        getBow(pl)->setDispAllow(true);
    }
    if (pl->motionMove()) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
    } else if (pl->motion.seq_frame >= end && !joyKamae()) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_DOWN, 13);
    }
}

/* Takes the bow down. */
static void Bow_down(cPlayer* pl)
{
    pl->setRightHand(0);
    pl->wep->obj2->setDisp(1, false);
    pl->wep->obj->setMode(4);
    if (dmMotCk()) {
        pl->cModel::motionSet(WepData(32), 3, pl->r_no[3], 1, 0);
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 2, 0);
    } else {
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 1);
        pl->mot_hokan = 15;
        pl->mot_frame = 0;
    }
    pl->motionMove();
}
