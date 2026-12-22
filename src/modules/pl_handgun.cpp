#include "new.h"
#include "weapon.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "light.h"
#include "motion.h"
#include "obj_wep.h"
#include "pad.h"
#include "pl_class.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"

static void Handgun_ready(cPlayer* pl);
static void Handgun_ready00(cPlayer* pl);
static void Handgun_ready01(cPlayer* pl);
static void Handgun_ready02(cPlayer* pl);
static void Handgun_ready03(cPlayer* pl);
static void Handgun_set(cPlayer* pl);
static void Handgun_set00(cPlayer* pl);
static void Handgun_set01(cPlayer* pl);
static void Handgun_set04(cPlayer* pl);
static void Handgun_fire(cPlayer* pl);
static void Handgun_fire00(cPlayer* pl);
static void Handgun_fire01(cPlayer* pl);
static void Handgun_down(cPlayer* pl);
static void Handgun_reload(cPlayer* pl);

inline float getPitch(Vec* from, Vec* to)
{
    float dist = GetDistance3(from, to);

    return Vu0Atan2f(to->y - from->y, dist);
}

static Vec wall_pos = { 0.0f, 0.0f, 0.0f };
static Vec wall_target = { 0.0f, 0.0f, 0.0f };

static void (*Handgun_tbl[])(cPlayer*) = {
    Handgun_ready, Handgun_set, Handgun_fire, NULL, Handgun_reload,
};

void PlHandgunMove(cPlayer* pl)
{
    Handgun_tbl[pl->r_no[2]](pl);
    pl->field_0x958->lockMove();
}

/* Takes the weapon up. */
static void Handgun_ready(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Handgun_ready00, Handgun_ready01, Handgun_ready02, Handgun_ready03,
    };

    tbl[pl->r_no[3]](pl);
    if (!joyKamae() && pl->r_no[3] != 3) {
        if (pl->field_0x524 & 0x40) {
            pl->setRno(0, 0x11, 0, 0);
        } else {
            pl->setRno(0, 0, 0, 0);
        }
        pl->field_0x958->field_0x34->atari_info.offOba();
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

static void Handgun_ready00(cPlayer* pl)
{
    pl->field_0x4d4 = 0;
    pl->field_0x958->field_0x2c = 0.0f;
    pl->field_0x958->lockInit();
    PlSetLockPitch(pl);
    pl->field_0x4f0 = 0.0f;
    pl->field_0x95c->init(0, 0, 0);
    pl->field_0x958->field_0x34->setMode(1);
    if (pG->field_0x7ee2 == 2) {
        pl->field_0x958->field_0x34->atari_info.onOba();
    }
    pl->field_0x958->field_0x30 = CamCtrl.getCameraDirection();
    mot3.set(pl, WepData(34), WepData(34), WepData(34), WepData(35), 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    pl->r_no[3] = 1;
}

static void Handgun_ready01(cPlayer* pl)
{
    if (pl->motion.field_0xd4 > 1.7f && pl->motion.field_0xd4 < 2.3f) {
        if (pl->field_0x4d8 == 1) {
            SndCall(1, 0x29, &pl->getPartsPtr(0)->world, 0, 0, NULL);
        } else {
            SndCall(1, 0x28, &pl->getPartsPtr(0)->world, 0, 0, NULL);
        }
    }
    if (pl->motion.field_0xd4 < 4.0f) {
        float turn = pl->field_0x958->field_0x30 / (4.0f - pl->motion.field_0xd4);
        pl->ang.y += turn;
        pl->field_0x958->field_0x30 -= turn;
    }
    pl->motionMove();
    if (pl->motion.field_0xd4 >= 4.0f) {
        pl->setRno(0, 6, 1, 4);
    }
    mot3.move(m3r.move());
    pl->field_0x960->set(0.0f, 0.4f);
}

static void Handgun_ready02(cPlayer* pl)
{
    MotionMove(pl, NULL);
    if (pl->motion.field_0xd4 >= 4.0f) {
        pl->setRno(0, 6, 1, 4);
    }
    mot3.move(m3r.move());
    pl->field_0x960->set(0.0f, 0.4f);
}

static void Handgun_ready03(cPlayer* pl)
{
    if (MotionMove(pl, NULL)) {
        SndCall(5, 0, &pl->getPartsPtr(20)->world, 0, 0, NULL);
        pl->setRno(0, 6, 1, 0);
    }
    pl->ang.y += Muku(&pl->pos, &wall_target, pl->ang.y, PI / 8);
    pl->pos.x = pl->pos.x * 0.6f + wall_pos.x * 0.4f;
    pl->pos.z = pl->pos.z * 0.6f + wall_pos.z * 0.4f;

    float pitch = getPitch(&wall_pos, &wall_target);
    float now = m3r.now;
    float add = pitch / (PI / 4) - now;
    if (add > 0.05f) {
        add = 0.05f;
    }
    if (add < -0.05f) {
        add = -0.05f;
    }
    m3r.set(add + m3r.target);
    m3r.limit(-1.0f, 1.0f);
    mot3.move(m3r.move());
    pl->field_0x960->set(0.0f, 0.4f);
}

/* Aims. */
static void Handgun_set(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Handgun_set00, Handgun_set01, NULL, NULL, Handgun_set04,
    };

    tbl[pl->r_no[3]](pl);
    PlWepLockCtrl(pl, 0);
    pl->setLaserSight(true, false, false);
    if (!joyKamae()) {
        if (pl->field_0x524 & 0x40) {
            pl->setRno(0, 0x11, 0, 0);
        } else {
            Handgun_down(pl);
        }
        pl->field_0x958->field_0x34->atari_info.offOba();
        return;
    }
    if (joyFireTrg()) {
        if (pl->field_0x958->field_0x34->bulletNum() != 0) {
            pl->setRno(0, 6, 2, 0);
            return;
        }
        if (pl->field_0x958->field_0x34->reloadable()) {
            pl->field_0x958->field_0x26 |= 1;
            pl->setRno(0, 6, 4, 0);
            pl->field_0x4d0 = 0;
            return;
        }
        SndCall(2, 0x17, &pl->getPartsPtr(4)->world, 0, 0, NULL);
    } else if (joyFireOn() && pl->field_0x958->field_0x34->bulletNum() != 0) {
        pl->setRno(0, 6, 2, 0);
        return;
    }
    if (pl->keyReload() && pl->field_0x958->field_0x34->reloadable()) {
        pl->setRno(0, 6, 4, 0);
        pl->field_0x4d0 = 1;
    }
}

static void Handgun_set00(cPlayer* pl)
{
    mot3.set(pl, WepData(38), WepData(39), WepData(40), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    pl->motionMove();
    pl->r_no[3] = 1;
}

static void Handgun_set01(cPlayer* pl)
{
    pl->motionMove();
}

static void Handgun_set04(cPlayer* pl)
{
    if (pl->motionMove()) {
        pl->r_no[3] = 0;
    } else if (Key.on & 0x10F) {
        pl->r_no[3] = 0;
    }
}

/* Shoots. */
static void Handgun_fire(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Handgun_fire00, Handgun_fire01,
    };

    tbl[pl->r_no[3]](pl);
    PlWepLockCtrl(pl, 0);
}

static void Handgun_fire00(cPlayer* pl)
{
    pl->field_0x958->field_0x34->trigger();
    mot3.set(pl, WepData(41), WepData(42), WepData(43), 0, 0, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    MotionMove(pl, NULL);
    mot3.move(m3r.move());
    pl->field_0x960->set(pl->field_0x4f0, 0.4f);
    pl->field_0x958->field_0x34->atari_info.offOba();
    pl->field_0x964->waistMove();
    pl->partsWorldCalc();

    cParts* parts = pl->getPartsPtr(10);
    Vec pos;
    Vec target;
    pos.x = 234.5f;
    pos.y = -24.0f;
    pos.z = 38.33f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    target.x = -50000.0f;
    target.y = fRand1_1() * 200.0f;
    target.z = fRand1_1() * 200.0f;
    PSMTXMultVecSR(parts->field_0x10, &target, &target);
    PSVECAdd(&pos, &target, &target);
    PlWepHitCheck2(pl, &pos, &target, pG->field_0x7ee2, 0, 6000.0f);
    pl->field_0x4e0 = pl->field_0x4e4 = 1;
    pl->field_0x958->field_0x34->setMode(3);

    float ratio = m3r.now;
    PlWepLockRand(pl, 2, ratio, pl->field_0x4f0);
    m3r.set(ratio);
    pl->r_no[3] = 1;
}

static void Handgun_fire01(cPlayer* pl)
{
    pl->motionMove();
    if (MotionCheckCrossFrame(&pl->motion, (u8)PlShotFrameTbl[pG->field_0x7ee2][pG->field_0x7ee6] - 2)) {
        if (pG->field_0x7ee2 == 2) {
            pl->field_0x958->field_0x34->atari_info.onOba();
        }
        pl->setRno(0, 6, 1, 4);
    }
}

/* Takes the weapon down. */
static void Handgun_down(cPlayer* pl)
{
    if (dmMotCk()) {
        u8 frame;
        u16 start;

        if (pl->r_no[3] == 0) {
            frame = 3;
            start = 0;
        } else {
            frame = 5;
            start = 3;
        }
        MotionSetCore(pl, &pl->motion, (void*)WepData(36), (void*)WepData(37), frame, 5, start);
        pl->setRno(0, 0, 2, 0);
    } else {
        pl->setRno(0, 0, 0, 1);
        pl->field_0x621 = 15;
        pl->field_0x620 = 0;
    }
    pl->motionMove();
    pl->field_0x958->field_0x34->setMode(4);
    pl->field_0x958->field_0x34->atari_info.offOba();
    pl->ang.y -= pl->field_0x960->set(0.0f, 0.4f);
}

static void Handgun_reload(cPlayer* pl)
{
    u32 data;

    switch (pl->r_no[3]) {
    case 0:
        switch (pG->field_0x7eec) {
        default:
            data = WepData(45);
            break;
        case 1:
            data = WepData(46);
            break;
        case 2:
            data = WepData(47);
            break;
        }
        MotionSetCore(pl, &pl->motion, (void*)data, NULL, 3, 1, 0);
        pl->motionMove();
        pl->r_no[3] = 1;
        pl->field_0x958->field_0x34->setMode(5);
        break;
    case 1:
        if (m3r.now < -0.1f || m3r.now > 0.1f) {
            if (PlReloadEndTbl[pG->field_0x7ee2][pG->field_0x7eec] <= pl->motion.frame) {
                if (joyKamae()) {
                    pl->r_no[3] = 2;
                } else if (pl->field_0x524 & 0x40) {
                    pl->setRno(0, 0x11, 0, 0);
                } else {
                    Handgun_down(pl);
                    pl->r_no[3] = 1;
                }
            }
        } else if (!joyKamae() && PlReloadEndTbl[pG->field_0x7ee2][pG->field_0x7eec] <= pl->motion.frame) {
            if (pl->field_0x524 & 0x40) {
                pl->setRno(0, 0x11, 0, 0);
            } else {
                Handgun_down(pl);
                pl->r_no[3] = 1;
            }
        } else if (pl->motion.field_0xd4 >= pl->motion.field_0xdc - 1) {
            pl->setRno(0, 6, 1, 0);
        }
        pl->motionMove();
        break;
    case 2:
        mot3.set(pl, WepData(38), WepData(39), WepData(40), 0, 9, cMot3::MODE_0, 4, 0);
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
