#include "new.h"
#include "weapon.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "global.h"
#include "light.h"
#include "motion.h"
#include "obj_laser.h"
#include "obj_wep.h"
#include "pad.h"
#include "pl_class.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"

static void Laser_ready(cPlayer* pl);
static void Laser_ready00(cPlayer* pl);
static void Laser_ready01(cPlayer* pl);
static void Laser_ready02(cPlayer* pl);
static void Laser_set(cPlayer* pl);
static void Laser_set00(cPlayer* pl);
static void Laser_set01(cPlayer* pl);
static void Laser_set02(cPlayer* pl);
static void Laser_set03(cPlayer* pl);
static void Laser_set04(cPlayer* pl);
static void Laser_fire(cPlayer* pl);
static void Laser_fire00(cPlayer* pl);
static void Laser_fire01(cPlayer* pl);
static void Laser_down(cPlayer* pl);

static u8 Laser_work = 0;

static void (*Laser_tbl[])(cPlayer*) = {
    Laser_ready, Laser_set, Laser_fire, Laser_down,
};

inline cObjLaser* getLaser(cPlayer* pl)
{
    return (cObjLaser*)pl->field_0x958->field_0x34;
}

void Wep51_move(cPlayer* pl)
{
    Laser_tbl[pl->r_no[2]](pl);
    pl->field_0x958->lockMove();
}

/* Takes the weapon up. */
static void Laser_ready(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Laser_ready00, Laser_ready01, Laser_ready02,
    };

    STA_ON(STATUS_FLAG_52);
    tbl[pl->r_no[3]](pl);
    if (!joyKamae() && pl->r_no[3] != 3) {
        if (pl->field_0x524 & 0x40) {
            pl->setRno(0, 0x11, 0, 0);
        } else {
            pl->setRno(0, 0, 0, 0);
        }
        pl->field_0x958->field_0x34->setMode(4);
        pl->field_0x958->field_0x34->atari_info.offOba();
        wep51changeRightHand(pl, WepData(9));
    }

    Vec target = { 0.0f, 1000.0f, 10000.0f };
    Vec cross;

    PSMTXMultVec(pl->field_0x10, &target, &target);
    SatMgr.hitCheck(pl->getPartsPtr(0)->world, target, &cross, NULL, 0, 0);
    CamCtrlShoulderSetAim(cross);
}

/* The motion before is not left at once. */
inline u16 Laser_blend()
{
    return 0x100;
}

static void Laser_ready00(cPlayer* pl)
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
    pl->field_0x958->field_0x30 = CamCtrl.getCameraDirection();
    wep51changeRightHand(pl, WepData(10));
    pl->neck->init(0, 0, 0);
    mot3.set(pl, WepData(18), WepData(18), WepData(18), 0, 0, cMot3::MODE_0, Laser_blend(), 0);
    mot3.move(m3r.now);
    pl->motionMove();
    m3r.init(0.0f);
    m3r.setKeep(0.0f);
    Laser_work = 0;
    pl->field_0x958->field_0x34->setMode(1);
    pl->r_no[3] = 1;
}

static void Laser_ready01(cPlayer* pl)
{
    if (pl->motion.field_0xd4 < 4.0f) {
        float turn = pl->field_0x958->field_0x30 / (4.0f - pl->motion.field_0xd4);
        pl->ang.y += turn;
        pl->field_0x958->field_0x30 -= turn;
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
    if (pl->motionMove()) {
        SndCall(2, 9, &pl->getPartsPtr(10)->world, 0, 0, NULL);
        pl->setRno(0, 6, 1, 0);
    }
}

static void Laser_ready02(cPlayer* pl)
{
    if (pl->motionMove()) {
        SndCall(5, 0, &pl->getPartsPtr(20)->world, 0, 0, NULL);
        pl->setRno(0, 6, 1, 0);
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
}

/* Aims. The weapon is charged as long as the button is held and shoots when it is let go. */
static void Laser_set(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Laser_set00, Laser_set01, Laser_set02, Laser_set03, Laser_set04,
    };

    tbl[pl->r_no[3]](pl);

    cObjLaser* wep = getLaser(pl);
    bool full = ckState(wep, cObjLaser::FLAG_FULL);
    if (!ckState(wep, cObjLaser::FLAG_SCOPE)) {
        pl->setLaserSight(true, false, full);
    } else {
        pl->setLaserSight(false, false, full);
    }
    if (!joyKamae()) {
        if (pl->field_0x524 & 0x40) {
            pl->setRno(0, 0x11, 0, 0);
        } else {
            pl->setRno(0, 6, 3, 0);
        }
        pl->field_0x958->field_0x34->setMode(4);
        pl->field_0x958->field_0x34->atari_info.offOba();
        wep51changeRightHand(pl, WepData(9));
    } else if (ckState(wep, cObjLaser::FLAG_READY)) {
        if (!ckState(wep, cObjLaser::FLAG_CHARGE)) {
            if (joyFireOn() && !ckState(wep, cObjLaser::FLAG_CHARGE)) {
                wep->field_0x419 |= cObjLaser::FLAG_CHARGE;
                wep->charge = 0;
                mot3.set(pl, WepData(39), WepData(40), WepData(41), 0, 10, cMot3::MODE_0, 4, 0);
            }
        } else {
            if (++wep->charge >= wep->charge_max) {
                wep->charge = wep->charge_max;
                wep->field_0x419 |= cObjLaser::FLAG_FULL;
                if (pG->field_0x7ee3 & 1) {
                    wep->field_0x419 |= cObjLaser::FLAG_SCOPE;
                    CamCtrl.startScope(NULL, NULL);
                    CameraMove();
                    pl->field_0x524 |= 0x10;
                }
            }
            if (joyFireOff()) {
                pl->setRno(0, 6, 2, 0);
                if (ckState(wep, cObjLaser::FLAG_SCOPE)) {
                    CamCtrl.endScope();
                    CameraMove();
                    Flg_off(&pl->field_0x524, 0x1b);
                }
            }
        }
    } else {
        joyFireTrg();
    }
}

static void Laser_set00(cPlayer* pl)
{
    pl->field_0x958->field_0x34->setMode(2);
    mot3.set(pl, WepData(19), WepData(21), WepData(22), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    pl->motionMove();
    pl->r_no[3] = 1;
}

static void Laser_set01(cPlayer* pl)
{
    if (!ckState(getLaser(pl), cObjLaser::FLAG_SCOPE)) {
        PlWepLockCtrl(pl, 0);
    }
    pl->motionMove();
}

static void Laser_set02(cPlayer* pl)
{
    if (!(Key.on & 4)) {
        pl->r_no[3] = 0;
    }
    MotionMove(pl, NULL);
}

static void Laser_set03(cPlayer* pl)
{
    if (!(Key.on & 8)) {
        pl->r_no[3] = 0;
    }
    pl->motionMove();
}

static void Laser_set04(cPlayer* pl)
{
    if (MotionMove(pl, NULL) || (Key.on & 0x10f)) {
        pl->r_no[3] = 0;
    }
}

/* Shoots. */
static void Laser_fire(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Laser_fire00, Laser_fire01,
    };

    tbl[pl->r_no[3]](pl);
}

static void Laser_fire00(cPlayer* pl)
{
    cObjLaser* wep = getLaser(pl);

    wep->trigger();
    if (!ckState(wep, cObjLaser::FLAG_FULL)) {
        mot3.set(pl, WepData(42), WepData(43), WepData(44), 0, 0, cMot3::MODE_0, 0, 0);
    } else {
        mot3.set(pl, WepData(45), WepData(46), WepData(47), 0, 0, cMot3::MODE_0, 0, 0);
    }
    mot3.move(m3r.now);
    pl->motionMove();
    pl->field_0x958->field_0x34->setMode(3);

    float ratio = m3r.now;
    PlWepLockRand(pl, 2, ratio, pl->field_0x4f0);
    m3r.set(ratio);
    Flg_off(&pl->field_0x524, 0x1a);
    pl->r_no[3]++;
}

static void Laser_fire01(cPlayer* pl)
{
    pl->motionMove();
    if (pl->motion.field_0xd4 >= pl->motion.field_0xdc - 1 || (pl->motion.field_0xd4 >= 31.0f && !joyKamae())) {
        pl->setRno(0, 6, 1, 0);
    }
}

/* Takes the weapon down. */
static void Laser_down(cPlayer* pl)
{
    if (ckState(getLaser(pl), cObjLaser::FLAG_SCOPE)) {
        CamCtrl.endScope();
        CameraMove();
        Flg_off(&pl->field_0x524, 0x1b);
    }
    if (dmMotCk()) {
        pl->cModel::motionSet(WepData(20), 7, 0, 1, 0);
        pl->setRno(0, 0, 2, 0);
    } else {
        pl->setRno(0, 0, 0, 1);
        pl->field_0x621 = 15;
        pl->field_0x620 = 0;
    }
    pl->motionMove();
    pl->field_0x958->field_0x34->setMode(4);
    pl->field_0x958->field_0x34->atari_info.offOba();
    wep51changeRightHand(pl, WepData(9));
    pl->ang.y -= pl->waist->set(0.0f, 0.4f);
}

/* Gives the player the hand of this data file. */
void wep51changeRightHand(cPlayer* pl, u32 data)
{
    pl->setRightHand(0);
    pl->body->initWepHand(data);
    pl->setRightHand(1);
}
