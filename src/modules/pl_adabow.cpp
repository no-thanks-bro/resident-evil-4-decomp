/* What Ada does with her bow. */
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
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_DOWN, 6);
        }
    } else if (pl->keyReload() && pl->wep->obj->reloadable()) {
        pl->wep->reload_flag |= 1;
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_RELOAD, 0);
        pl->work0 = 1;
    } else {
        Vec target = { 0.0f, 1000.0f, 10000.0f };
        Vec cross;

        PSMTXMultVec(pl->mat, &target, &target);
        SatMgr.hitCheck(pl->getPartsPtr(0)->world, target, &cross, NULL, 0, 0);
        CamCtrlShoulderSetAim(cross);
    }
}

/* How many frames the motion before is blended in. */
inline char AdaBow_blend(cPlayer* pl)
{
    if (!(pl->pl_flag & 0x40)) {
        return 5;
    }
    return 4;
}

static void AdaBow_ready00(cPlayer* pl)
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

    mot3.set(pl, WepData(26), WepData(26), WepData(26), 0, 3, cMot3::MODE_0, AdaBow_blend(pl), 0);
    mot3.move(m3r.now);
    pl->r_no[3] = 1;
}

static void AdaBow_ready01(cPlayer* pl)
{
    if (pl->motion.seq_frame < 4.0f) {
        float turn = pl->wep->turn / (4.0f - pl->motion.seq_frame);
        pl->ang.y += turn;
        pl->wep->turn -= turn;
    }
    if (MotionCheckCrossFrame(&pl->motion, 10.0f)) {
        SndCall(2, 9, &pl->getPartsPtr(4)->world, 0, 0, NULL);
    }
    if (pl->motionMove()) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
}

static void AdaBow_ready02(cPlayer* pl)
{
    if (MotionMove(pl, NULL)) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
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
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else {
            AdaBow_down(pl);
        }
        return;
    }
    if (joyFireTrg()) {
        if ((pl->wep->obj->state_flag & 1) && pl->wep->obj->bulletNum() != 0) {
            pl->wep->reload_flag |= 1;
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_RELOAD, 0);
            pl->work0 = 0;
            return;
        }
        if (pl->wep->obj->bulletNum() != 0) {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_FIRE, 0);
            return;
        }
        SndCall(2, 2, &pl->getPartsPtr(4)->world, 0, 0, NULL);
    } else if (joyFireOn() && pl->wep->obj->bulletNum() != 0) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_FIRE, 0);
        return;
    }
    if (pl->keyReload() && pl->wep->obj->reloadable()) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_RELOAD, 0);
        pl->work0 = 1;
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
    if (pl->motion.seq_frame > 9.7f && pl->motion.seq_frame < 10.3f) {
        SndCall(5, 0, &pl->getPartsPtr(20)->world, 0, 0, NULL);
    }
    if (pl->motion.seq_frame > 22.7f && pl->motion.seq_frame < 23.3f) {
        SndCall(5, 1, &pl->getPartsPtr(24)->world, 0, 0, NULL);
    }
}

static void AdaBow_set03(cPlayer* pl)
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
    pl->wep->obj->trigger();
    if (pl->wep->obj->bulletNum() != 0) {
        mot3.set(pl, WepData(34), WepData(35), WepData(36), 0, 0, cMot3::MODE_0, 4, 0);
    } else {
        mot3.set(pl, WepData(29), WepData(31), WepData(33), 0, 0, cMot3::MODE_0, 4, 0);
        pl->wep->obj->state_flag |= 1;
    }
    mot3.move(m3r.now);
    MotionMove(pl, NULL);
    pl->work4 = pl->work5 = 1;
    pl->wep->obj->setMode(3);

    float ratio = m3r.now;
    PlWepLockRand(pl, 2, ratio, pl->work_f);
    m3r.set(ratio);
    pl->r_no[3] = 1;
}

/* The next arrow is taken from the back and put on. */
static void AdaBow_fire01(cPlayer* pl)
{
    int end;

    if (pl->wep->obj->bulletNum() != 0) {
        end = 65;
        if (MotionCheckCrossFrame(&pl->motion, 22.0f)) {
            if (pl->wep->obj2 != NULL) {
                pl->wep->obj2->setDisp(1, true);
            }
        } else if (MotionCheckCrossFrame(&pl->motion, 32.0f)) {
            if (pl->wep->obj2 != NULL) {
                pl->wep->obj2->setDisp(1, false);
            }
            ((cObjAdaBow*)pl->wep->obj)->setDispAllow(true);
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
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
    } else if (pl->motion.seq_frame >= end && !joyKamae()) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_DOWN, 13);
    }
}

/* Takes the weapon down. */
static void AdaBow_down(cPlayer* pl)
{
    pl->wep->obj->setMode(4);
    if (dmMotCk()) {
        pl->cModel::motionSet(WepData(27), 15, pl->r_no[3], 1, 0);
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 2, 0);
    } else {
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 1);
        pl->mot_hokan = 15;
        pl->mot_frame = 0;
    }
    pl->motionMove();
}

static void AdaBow_reload(cPlayer* pl)
{
    u32 data;

    switch (pl->r_no[3]) {
    case 0:
        switch (pG->reload_level) {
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
        pl->wep->obj->setMode(5);
        break;
    case 1:
        if (MotionCheckCrossFrame(&pl->motion, 9.0f)) {
            if (pl->wep->obj2 != NULL) {
                pl->wep->obj2->setDisp(1, true);
            }
        } else if (MotionCheckCrossFrame(&pl->motion, 19.0f)) {
            if (pl->wep->obj2 != NULL) {
                pl->wep->obj2->setDisp(1, false);
            }
            ((cObjAdaBow*)pl->wep->obj)->setDispAllow(true);
            pl->wep->obj->state_flag &= ~1;
            SndCall(2, 0x15, &pl->getPartsPtr(4)->world, 0, 0, NULL);
        } else if (MotionCheckCrossFrame(&pl->motion, 37.0f)) {
            SndCall(2, 0x16, &pl->getPartsPtr(4)->world, 0, 0, NULL);
        } else if (MotionCheckCrossFrame(&pl->motion, 42.0f)) {
            SndCall(2, 0x17, &pl->getPartsPtr(4)->world, 0, 0, NULL);
        } else if (MotionCheckCrossFrame(&pl->motion, 58.0f)) {
            SndCall(2, 9, &pl->getPartsPtr(4)->world, 0, 0, NULL);
        }
        if (m3r.now < -0.1f || m3r.now > 0.1f) {
            if (PlReloadEndTbl[pG->wep_no][pG->reload_level] <= pl->motion.frame) {
                if (joyKamae()) {
                    pl->r_no[3] = 2;
                } else if (pl->pl_flag & 0x40) {
                    pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
                } else {
                    AdaBow_down(pl);
                    pl->r_no[3] = 1;
                }
            }
        } else if (!joyKamae() && PlReloadEndTbl[pG->wep_no][pG->reload_level] <= pl->motion.frame) {
            if (pl->pl_flag & 0x40) {
                pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
            } else {
                AdaBow_down(pl);
                pl->r_no[3] = 1;
            }
        } else if (pl->motion.seq_frame >= pl->motion.seq_max_frame - 1) {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
        }
        pl->motionMove();
        break;
    case 2:
        mot3.set(pl, WepData(28), WepData(30), WepData(32), 0, 9, cMot3::MODE_0, 4, 0);
        pl->work0 = 0;
        pl->r_no[3] = 3;
    case 3:
        if (++pl->work0 > 8) {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
        }
        mot3.move(m3r.now);
        pl->motionMove();
        break;
    }
}
