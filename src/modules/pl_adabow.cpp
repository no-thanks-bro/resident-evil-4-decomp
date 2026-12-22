#include "new.h"
#include "weapon.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "light.h"
#include "motion.h"
#include "obj_adabow.h"
#include "obj_wep.h"
#include "pad.h"
#include "pl_class.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"

static void AdaBow_ready(cPlayer* pl);
static void AdaBow_ready00(cPlayer* pl);
static void AdaBow_ready01(cPlayer* pl);
static void AdaBow_ready02(cPlayer* pl);
static void AdaBow_set(cPlayer* pl);
static void AdaBow_set00(cPlayer* pl);
static void AdaBow_set01(cPlayer* pl);
static void AdaBow_set02(cPlayer* pl);
static void AdaBow_set03(cPlayer* pl);
static void AdaBow_set04(cPlayer* pl);
static void AdaBow_fire(cPlayer* pl);
static void AdaBow_fire00(cPlayer* pl);
static void AdaBow_fire01(cPlayer* pl);
static void AdaBow_down(cPlayer* pl);
static void AdaBow_reload(cPlayer* pl);

static void (*AdaBow_tbl[])(cPlayer*) = {
    AdaBow_ready, AdaBow_set, AdaBow_fire, AdaBow_down, AdaBow_reload,
};

void PlAdaBowMove(cPlayer* pl)
{
    AdaBow_tbl[pl->r_no[2]](pl);
}

/* Takes the weapon up. */
static void AdaBow_ready(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        AdaBow_ready00, AdaBow_ready01, AdaBow_ready02,
    };

    tbl[pl->r_no[3]](pl);
    if (!joyKamae()) {
        if (pl->field_0x524 & 0x40) {
            pl->setRno(0, 0x11, 0, 0);
        } else {
            pl->setRno(0, 6, 3, 6);
        }
    } else if (pl->keyReload() && pl->field_0x958->field_0x34->reloadable()) {
        pl->field_0x958->field_0x26 |= 1;
        pl->setRno(0, 6, 4, 0);
        pl->field_0x4d0 = 1;
    } else {
        Vec target = { 0.0f, 1000.0f, 10000.0f };
        Vec cross;

        PSMTXMultVec(pl->field_0x10, &target, &target);
        SatMgr.hitCheck(pl->getPartsPtr(0)->world, target, &cross, NULL, 0, 0);
        CamCtrlShoulderSetAim(cross);
    }
}

/* How many frames the motion before is blended in. */
inline char AdaBow_blend(cPlayer* pl)
{
    if (!(pl->field_0x524 & 0x40)) {
        return 5;
    }
    return 4;
}

static void AdaBow_ready00(cPlayer* pl)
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
    pl->field_0x95c->init(0, 0, 0);
    pl->field_0x958->field_0x30 = CamCtrl.getCameraDirection();
    pl->field_0x958->field_0x34->setMode(1);

    mot3.set(pl, WepData(26), WepData(26), WepData(26), 0, 3, cMot3::MODE_0, AdaBow_blend(pl), 0);
    mot3.move(m3r.now);
    pl->r_no[3] = 1;
}

static void AdaBow_ready01(cPlayer* pl)
{
    if (pl->motion.field_0xd4 < 4.0f) {
        float turn = pl->field_0x958->field_0x30 / (4.0f - pl->motion.field_0xd4);
        pl->ang.y += turn;
        pl->field_0x958->field_0x30 -= turn;
    }
    if (MotionCheckCrossFrame(&pl->motion, 10.0f)) {
        SndCall(2, 9, &pl->getPartsPtr(4)->world, 0, 0, NULL);
    }
    if (pl->motionMove()) {
        pl->setRno(0, 6, 1, 0);
    }
    mot3.move(m3r.move());
    pl->field_0x960->set(0.0f, 0.4f);
}

static void AdaBow_ready02(cPlayer* pl)
{
    if (MotionMove(pl, NULL)) {
        pl->setRno(0, 6, 1, 0);
    }
    mot3.move(m3r.move());
    pl->field_0x960->set(0.0f, 0.4f);
}

/* Aims. */
static void AdaBow_set(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        AdaBow_set00, AdaBow_set01, AdaBow_set02, AdaBow_set03, AdaBow_set04,
    };

    tbl[pl->r_no[3]](pl);
    pl->setLaserSight(true, false, false);
    PlWepLockCtrl(pl, 0);
    if (!joyKamae()) {
        if (pl->field_0x524 & 0x40) {
            pl->setRno(0, 0x11, 0, 0);
        } else {
            AdaBow_down(pl);
        }
        return;
    }
    if (joyFireTrg()) {
        if ((pl->field_0x958->field_0x34->field_0x419 & 1) && pl->field_0x958->field_0x34->bulletNum() != 0) {
            pl->field_0x958->field_0x26 |= 1;
            pl->setRno(0, 6, 4, 0);
            pl->field_0x4d0 = 0;
            return;
        }
        if (pl->field_0x958->field_0x34->bulletNum() != 0) {
            pl->setRno(0, 6, 2, 0);
            return;
        }
        SndCall(2, 2, &pl->getPartsPtr(4)->world, 0, 0, NULL);
    } else if (joyFireOn() && pl->field_0x958->field_0x34->bulletNum() != 0) {
        pl->setRno(0, 6, 2, 0);
        return;
    }
    if (pl->keyReload() && pl->field_0x958->field_0x34->reloadable()) {
        pl->setRno(0, 6, 4, 0);
        pl->field_0x4d0 = 1;
    }
}

static void AdaBow_set00(cPlayer* pl)
{
    mot3.set(pl, WepData(28), WepData(30), WepData(32), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    pl->motionMove();
    pl->r_no[3] = 1;
}

static void AdaBow_set01(cPlayer* pl)
{
    pl->motionMove();
}

static void AdaBow_set02(cPlayer* pl)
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

static void AdaBow_set03(cPlayer* pl)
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

static void AdaBow_set04(cPlayer* pl)
{
    if (pl->motionMove()) {
        pl->r_no[3] = 0;
    } else if (Key.on & 0x10F) {
        pl->r_no[3] = 0;
    }
}

/* Shoots. */
static void AdaBow_fire(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        AdaBow_fire00, AdaBow_fire01,
    };

    tbl[pl->r_no[3]](pl);
}

static void AdaBow_fire00(cPlayer* pl)
{
    pl->field_0x958->field_0x34->trigger();
    if (pl->field_0x958->field_0x34->bulletNum() != 0) {
        mot3.set(pl, WepData(34), WepData(35), WepData(36), 0, 0, cMot3::MODE_0, 4, 0);
    } else {
        mot3.set(pl, WepData(29), WepData(31), WepData(33), 0, 0, cMot3::MODE_0, 4, 0);
        pl->field_0x958->field_0x34->field_0x419 |= 1;
    }
    mot3.move(m3r.now);
    MotionMove(pl, NULL);
    pl->field_0x4e0 = pl->field_0x4e4 = 1;
    pl->field_0x958->field_0x34->setMode(3);

    float ratio = m3r.now;
    PlWepLockRand(pl, 2, ratio, pl->field_0x4f0);
    m3r.set(ratio);
    pl->r_no[3] = 1;
}

/* The next arrow is taken from the back and put on. */
static void AdaBow_fire01(cPlayer* pl)
{
    int end;

    if (pl->field_0x958->field_0x34->bulletNum() != 0) {
        end = 65;
        if (MotionCheckCrossFrame(&pl->motion, 22.0f)) {
            if (pl->field_0x958->field_0x38 != NULL) {
                pl->field_0x958->field_0x38->setDisp(1, true);
            }
        } else if (MotionCheckCrossFrame(&pl->motion, 32.0f)) {
            if (pl->field_0x958->field_0x38 != NULL) {
                pl->field_0x958->field_0x38->setDisp(1, false);
            }
            ((cObjAdaBow*)pl->field_0x958->field_0x34)->setDispAllow(true);
            SndCall(2, 0x15, &pl->getPartsPtr(4)->world, 0, 0, NULL);
        } else if (MotionCheckCrossFrame(&pl->motion, 50.0f)) {
            SndCall(2, 0x16, &pl->getPartsPtr(4)->world, 0, 0, NULL);
        } else if (MotionCheckCrossFrame(&pl->motion, 55.0f)) {
            SndCall(2, 0x17, &pl->getPartsPtr(4)->world, 0, 0, NULL);
        } else if (MotionCheckCrossFrame(&pl->motion, 71.0f)) {
            SndCall(2, 9, &pl->getPartsPtr(4)->world, 0, 0, NULL);
        }
    } else {
        end = 25;
    }
    PlWepLockCtrl(pl, 0);
    if (pl->motionMove()) {
        pl->setRno(0, 6, 1, 0);
    } else if (pl->motion.field_0xd4 >= end && !joyKamae()) {
        pl->setRno(0, 6, 3, 13);
    }
}

/* Takes the weapon down. */
static void AdaBow_down(cPlayer* pl)
{
    pl->field_0x958->field_0x34->setMode(4);
    if (dmMotCk()) {
        pl->cModel::motionSet(WepData(27), 15, pl->r_no[3], 1, 0);
        pl->setRno(0, 0, 2, 0);
    } else {
        pl->setRno(0, 0, 0, 1);
        pl->field_0x621 = 15;
        pl->field_0x620 = 0;
    }
    pl->motionMove();
}

static void AdaBow_reload(cPlayer* pl)
{
    u32 data;

    switch (pl->r_no[3]) {
    case 0:
        switch (pG->field_0x7eec) {
        default:
            data = WepData(37);
            break;
        case 1:
            data = WepData(37);
            break;
        case 2:
            data = WepData(37);
            break;
        }
        MotionSetCore(pl, &pl->motion, (void*)data, NULL, 3, 1, 0);
        pl->motionMove();
        pl->r_no[3] = 1;
        pl->field_0x958->field_0x34->setMode(5);
        break;
    case 1:
        if (MotionCheckCrossFrame(&pl->motion, 9.0f)) {
            if (pl->field_0x958->field_0x38 != NULL) {
                pl->field_0x958->field_0x38->setDisp(1, true);
            }
        } else if (MotionCheckCrossFrame(&pl->motion, 19.0f)) {
            if (pl->field_0x958->field_0x38 != NULL) {
                pl->field_0x958->field_0x38->setDisp(1, false);
            }
            ((cObjAdaBow*)pl->field_0x958->field_0x34)->setDispAllow(true);
            pl->field_0x958->field_0x34->field_0x419 &= ~1;
            SndCall(2, 0x15, &pl->getPartsPtr(4)->world, 0, 0, NULL);
        } else if (MotionCheckCrossFrame(&pl->motion, 37.0f)) {
            SndCall(2, 0x16, &pl->getPartsPtr(4)->world, 0, 0, NULL);
        } else if (MotionCheckCrossFrame(&pl->motion, 42.0f)) {
            SndCall(2, 0x17, &pl->getPartsPtr(4)->world, 0, 0, NULL);
        } else if (MotionCheckCrossFrame(&pl->motion, 58.0f)) {
            SndCall(2, 9, &pl->getPartsPtr(4)->world, 0, 0, NULL);
        }
        if (m3r.now < -0.1f || m3r.now > 0.1f) {
            if (PlReloadEndTbl[pG->field_0x7ee2][pG->field_0x7eec] <= pl->motion.frame) {
                if (joyKamae()) {
                    pl->r_no[3] = 2;
                } else if (pl->field_0x524 & 0x40) {
                    pl->setRno(0, 0x11, 0, 0);
                } else {
                    AdaBow_down(pl);
                    pl->r_no[3] = 1;
                }
            }
        } else if (!joyKamae() && PlReloadEndTbl[pG->field_0x7ee2][pG->field_0x7eec] <= pl->motion.frame) {
            if (pl->field_0x524 & 0x40) {
                pl->setRno(0, 0x11, 0, 0);
            } else {
                AdaBow_down(pl);
                pl->r_no[3] = 1;
            }
        } else if (pl->motion.field_0xd4 >= pl->motion.field_0xdc - 1) {
            pl->setRno(0, 6, 1, 0);
        }
        pl->motionMove();
        break;
    case 2:
        mot3.set(pl, WepData(28), WepData(30), WepData(32), 0, 9, cMot3::MODE_0, 4, 0);
        pl->field_0x4d0 = 0;
        pl->r_no[3] = 3;
    case 3:
        if (++pl->field_0x4d0 > 8) {
            pl->setRno(0, 6, 1, 0);
        }
        mot3.move(m3r.now);
        pl->motionMove();
        break;
    }
}
