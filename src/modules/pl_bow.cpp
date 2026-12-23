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
    return (cObjBow*)pl->field_0x958->field_0x34;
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
        if (pl->field_0x524 & 0x40) {
            pl->setRno(0, 0x11, 0, 0);
        } else {
            pl->setRno(0, 6, 3, 13);
        }
    } else {
        Vec target = { 0.0f, 1000.0f, 10000.0f };
        Vec cross;

        PSMTXMultVec(pl->field_0x10, &target, &target);
        SatMgr.hitCheck(pl->getPartsPtr(0)->world, target, &cross, NULL, 0, 0);
        CamCtrlShoulderSetAim(cross);
    }
}

/* How many frames the motion before is blended in. */
inline char Bow_blend(cPlayer* pl)
{
    if (!(pl->field_0x524 & 0x40)) {
        return 5;
    }
    return 4;
}

static void Bow_ready00(cPlayer* pl)
{
    pl->field_0x4d4 = 0;
    pl->field_0x958->field_0x2c = 0.0f;

    float pitch = CamCtrl.getCameraPitch();
    if (pitch > 0.0f) {
        pitch += pitch;
    }
    pl->field_0x958->field_0x28 = pitch;
    pitch *= 2.0f / PI;
    m3r.init(pitch);
    m3r.setKeep(0.0f);
    pl->field_0x4f0 = 0.0f;
    pl->neck->init(0, 0, 0);
    pl->field_0x958->field_0x30 = CamCtrl.getCameraDirection();
    pl->field_0x958->field_0x34->setMode(1);
    mot3.set(pl, WepData(31), WepData(31), WepData(31), 0, 3, cMot3::MODE_0, Bow_blend(pl), 0);
    mot3.move(m3r.now);
    pl->r_no[3] = 1;
}

static void Bow_ready01(cPlayer* pl)
{
    if (pl->motion.field_0xd4 < 4.0f) {
        float turn = pl->field_0x958->field_0x30 / (4.0f - pl->motion.field_0xd4);
        pl->ang.y += turn;
        pl->field_0x958->field_0x30 -= turn;
    }
    if (MotionCheckCrossFrame(&pl->motion, 4.0f)) {
        pl->field_0x958->field_0x38->setDisp(1, true);
        pl->setRightHand(1);
    } else if (MotionCheckCrossFrame(&pl->motion, 11.0f)) {
        pl->field_0x958->field_0x38->setDisp(1, false);
        getBow(pl)->setDispAllow(true);
    }
    if (pl->motionMove()) {
        pl->setRno(0, 6, 1, 0);
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
}

static void Bow_ready02(cPlayer* pl)
{
    if (MotionMove(pl, NULL)) {
        pl->setRno(0, 6, 1, 0);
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
        if (pl->field_0x524 & 0x40) {
            pl->setRno(0, 0x11, 0, 0);
        } else {
            Bow_down(pl);
        }
    } else if ((joyFireTrg() || joyFireOn()) && pl->field_0x958->field_0x34->bulletNum() != 0) {
        pl->setRno(0, 6, 2, 0);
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
    if (pl->motion.field_0xd4 > 9.7f && pl->motion.field_0xd4 < 10.3f) {
        SndCall(5, 0, &pl->getPartsPtr(20)->world, 0, 0, NULL);
    }
    if (pl->motion.field_0xd4 > 22.7f && pl->motion.field_0xd4 < 23.3f) {
        SndCall(5, 1, &pl->getPartsPtr(24)->world, 0, 0, NULL);
    }
}

static void Bow_set03(cPlayer* pl)
{
    if (!(Key.on & 8)) {
        pl->r_no[3] = 0;
    }
    MotionMove(pl, NULL);
    if (pl->motion.field_0xd4 > 9.7f && pl->motion.field_0xd4 < 10.3f) {
        SndCall(5, 0, &pl->getPartsPtr(20)->world, 0, 0, NULL);
    }
    if (pl->motion.field_0xd4 > 22.7f && pl->motion.field_0xd4 < 23.3f) {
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
    pl->field_0x958->field_0x34->trigger();
    mot3.set(pl, WepData(34), WepData(37), WepData(40), 0, 0, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    MotionMove(pl, NULL);
    pl->field_0x4e0 = pl->field_0x4e4 = 1;
    pl->field_0x958->field_0x34->setMode(3);
    pl->setRightHand(0);

    float ratio = m3r.now;
    PlWepLockRand(pl, 2, ratio, pl->field_0x4f0);
    m3r.set(ratio);
    pl->r_no[3] = 1;
}

/* The next arrow is taken out and laid on the string. */
static void Bow_fire01(cPlayer* pl)
{
    int end = 5;

    PlWepLockCtrl(pl, 0);
    if (MotionCheckCrossFrame(&pl->motion, 16.0f)) {
        pl->field_0x958->field_0x38->setDisp(1, true);
        pl->setRightHand(1);
    } else if (MotionCheckCrossFrame(&pl->motion, 35.0f)) {
        pl->field_0x958->field_0x38->setDisp(1, false);
        getBow(pl)->setDispAllow(true);
    }
    if (pl->motionMove()) {
        pl->setRno(0, 6, 1, 0);
    } else if (pl->motion.field_0xd4 >= end && !joyKamae()) {
        pl->setRno(0, 6, 3, 13);
    }
}

/* Takes the bow down. */
static void Bow_down(cPlayer* pl)
{
    pl->setRightHand(0);
    pl->field_0x958->field_0x38->setDisp(1, false);
    pl->field_0x958->field_0x34->setMode(4);
    if (dmMotCk()) {
        pl->cModel::motionSet(WepData(32), 3, pl->r_no[3], 1, 0);
        pl->setRno(0, 0, 2, 0);
    } else {
        pl->setRno(0, 0, 0, 1);
        pl->field_0x621 = 15;
        pl->field_0x620 = 0;
    }
    pl->motionMove();
}
