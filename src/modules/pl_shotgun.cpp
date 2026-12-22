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
#include "vu0math.h"
#include "espgen42.h"

static void Shotgun_ready(cPlayer* pl);
static void Shotgun_ready00(cPlayer* pl);
static void Shotgun_ready01(cPlayer* pl);
static void Shotgun_ready02(cPlayer* pl);
static void Shotgun_set(cPlayer* pl);
static void Shotgun_set00(cPlayer* pl);
static void Shotgun_set01(cPlayer* pl);
static void Shotgun_set02(cPlayer* pl);
static void Shotgun_set03(cPlayer* pl);
static void Shotgun_set04(cPlayer* pl);
static void Shotgun_fire(cPlayer* pl);
static void Shotgun_fire00(cPlayer* pl);
static void Shotgun_fire01(cPlayer* pl);
static void Shotgun_down(cPlayer* pl);
static void Shotgun_reload(cPlayer* pl);

static void (*Shotgun_tbl[])(cPlayer*) = {
    Shotgun_ready, Shotgun_set, Shotgun_fire, NULL, Shotgun_reload,
};

void PlShotgunMove(cPlayer* pl)
{
    Shotgun_tbl[pl->r_no[2]](pl);
    pl->field_0x958->lockMove();
    if (pl->field_0x958->field_0x23) {
        pl->field_0x958->field_0x23--;
    }
}

/* Takes the weapon up. */
static void Shotgun_ready(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Shotgun_ready00, Shotgun_ready01, Shotgun_ready02,
    };

    tbl[pl->r_no[3]](pl);
    if (!joyKamae()) {
        pl->motion.field_0xd8 = 1.0f;
        if (pl->field_0x524 & 0x40) {
            pl->setRno(0, 0x11, 0, 0);
        } else {
            pl->setRno(0, 0, 0, 0);
        }
    } else if (pl->keyReload() && pl->field_0x958->field_0x34->reloadable()) {
        pl->motion.field_0xd8 = 1.0f;
        pl->field_0x958->field_0x26 |= 1;
        pl->setRno(0, 6, 4, 0);
        pl->field_0x4d0 = 1;
    } else if (pl->field_0x62c != NULL) {
        CamCtrlShoulderSetAim(pl->field_0x62c->pos);
    } else {
        Vec target = { 0.0f, 1000.0f, 10000.0f };
        Vec cross;

        PSMTXMultVec(pl->field_0x10, &target, &target);
        SatMgr.hitCheck(pl->getPartsPtr(0)->world, target, &cross, NULL, 0, 0);
        CamCtrlShoulderSetAim(cross);
    }
}

/* How many frames the motion before is blended in. */
inline char Shotgun_blend(cPlayer* pl)
{
    if (!(pl->field_0x524 & 0x40)) {
        return 5;
    }
    return 4;
}

static void Shotgun_ready00(cPlayer* pl)
{
    pl->field_0x4d4 = 0;
    pl->field_0x958->field_0x23 = 0;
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
    pl->field_0x958->lockInit();
    mot3.set(pl, WepData(24), WepData(24), WepData(24), 0, 3, cMot3::MODE_0, Shotgun_blend(pl), 0);
    if (pG->field_0x7ee2 == 8) {
        pl->motion.field_0xd8 = 1.4f;
    }
    mot3.move(m3r.now);
    pl->r_no[3] = 1;
}

static void Shotgun_ready01(cPlayer* pl)
{
    if (pl->motion.field_0xd4 >= 5.0f) {
        PlWepLockCtrl(pl, 0);
    }
    if (pl->motion.field_0xd4 > 1.7f && pl->motion.field_0xd4 < 2.3f) {
        u16 se = 0x28;
        if (pl->field_0x4d8 == 1) {
            se = 0x29;
        }
        SndCall(1, se, &pl->getPartsPtr(0)->world, 0, 0, NULL);
    }
    if (pl->motion.field_0xd4 < 4.0f) {
        float turn = pl->field_0x958->field_0x30 / (4.0f - pl->motion.field_0xd4);
        pl->ang.y += turn;
        pl->field_0x958->field_0x30 -= turn;
    }
    pl->motionMove();

    float end = pG->field_0x7ee2 == 8 ? 8.0f : 10.0f;
    if (pl->motion.field_0xd4 >= end) {
        pl->motion.field_0xd8 = 1.0f;
        SndCall(2, 9, &pl->getPartsPtr(10)->world, 0, 0, NULL);
        pl->setRno(0, 6, 1, 0);
    }
    mot3.move(m3r.move());
    pl->field_0x960->set(0.0f, 0.4f);
}

static void Shotgun_ready02(cPlayer* pl)
{
    if (MotionMove(pl, NULL)) {
        SndCall(5, 0, &pl->getPartsPtr(20)->world, 0, 0, NULL);
        pl->setRno(0, 6, 1, 0);
    }
    mot3.move(m3r.move());
    pl->field_0x960->set(0.0f, 0.4f);
}

/* Aims. */
static void Shotgun_set(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Shotgun_set00, Shotgun_set01, Shotgun_set02, Shotgun_set03, Shotgun_set04,
    };

    tbl[pl->r_no[3]](pl);
    PlWepLockCtrl(pl, 0);
    pl->setLaserSight(true, false, false);
    if (!joyKamae()) {
        if (pl->field_0x524 & 0x40) {
            pl->setRno(0, 0x11, 0, 0);
        } else {
            Shotgun_down(pl);
        }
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
        SndCall(2, 3, &pl->getPartsPtr(4)->world, 0, 0, NULL);
    } else if (joyFireOn() && pl->field_0x958->field_0x34->bulletNum() != 0) {
        pl->setRno(0, 6, 2, 0);
        return;
    }
    if (pl->keyReload() && pl->field_0x958->field_0x34->reloadable()) {
        pl->field_0x958->field_0x26 |= 1;
        pl->setRno(0, 6, 4, 0);
        pl->field_0x4d0 = 1;
    }
}

static void Shotgun_set00(cPlayer* pl)
{
    mot3.set(pl, WepData(26), WepData(32), WepData(34), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    pl->motionMove();
    pl->r_no[3] = 1;
}

static void Shotgun_set01(cPlayer* pl)
{
    MotionMove(pl, NULL);
}

static void Shotgun_set02(cPlayer* pl)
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

static void Shotgun_set03(cPlayer* pl)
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

static void Shotgun_set04(cPlayer* pl)
{
    if (pl->motionMove()) {
        pl->r_no[3] = 0;
    } else if (Key.on & 0x10F) {
        pl->r_no[3] = 0;
    }
}

/* Shoots. */
static void Shotgun_fire(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Shotgun_fire00, Shotgun_fire01,
    };

    tbl[pl->r_no[3]](pl);
}

/* The first bullet flies straight, the others leave the barrel in rings of six around it. */
static void Shotgun_fire00(cPlayer* pl)
{
    pl->field_0x958->field_0x34->trigger();
    mot3.set(pl, WepData(30), WepData(33), WepData(35), 0, 0, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    MotionMove(pl, NULL);
    pl->field_0x964->waistMove();
    pl->partsWorldCalc();

    float ang = fRand1_1();
    u32 num = 13;
    if (pG->field_0x7ee2 == 8) {
        num = 19;
    }
    for (u32 i = 0; i < num; i++) {
        cParts* parts = pl->getPartsPtr(10);
        Vec pos;
        Vec target;
        Vec ofs;

        pos.x = i == 0 ? -15.5f : 234.5f;
        pos.y = -24.0f;
        pos.z = 38.33f;
        target.x = -50000.0f;
        target.y = 0.0f;
        target.z = 0.0f;
        if (i != 0) {
            float ring = (i - 1) / 6 + 1.0f;

            switch ((i - 1) % 6) {
            case 0:
                ofs.x = 0.0f;
                ofs.y = 0.5f;
                ofs.z = 0.866f;
                break;
            case 1:
                ofs.x = 0.0f;
                ofs.y = 0.5f;
                ofs.z = -0.866f;
                break;
            case 2:
                ofs.x = 0.0f;
                ofs.y = -0.5f;
                ofs.z = 0.866f;
                break;
            case 3:
                ofs.x = 0.0f;
                ofs.y = -0.5f;
                ofs.z = -0.866f;
                break;
            case 4:
                ofs.x = 0.0f;
                ofs.y = 1.0f;
                ofs.z = 0.0f;
                break;
            case 5:
                ofs.x = 0.0f;
                ofs.y = -1.0f;
                ofs.z = 0.0f;
                break;
            }
            pos.y += ring * 150.0f * ofs.y;
            pos.z += ring * 150.0f * ofs.z;
            ang += fRand0_1() + PI;
            ofs.y = Vu0Sinf(ang);
            ofs.z = Vu0Cosf(ang);
            ring = (i - 1) / 3 + 1.0f;
            target.y += ring * ofs.y * 1500.0f;
            target.z += ring * ofs.z * 1500.0f;
        } else {
            target.y += fRand1_1() * 100.0f;
            target.z += fRand1_1() * 100.0f;

            Vec* muzzle = &pl->field_0x958->field_0x34->field_0x420;
            float height;
            if (GetWaterHeight(*muzzle, &height) && muzzle->y <= height) {
                SndCall(2, 11, muzzle, 0, 0, NULL);
            }
        }
        PSMTXMultVec(parts->field_0x10, &pos, &pos);
        PSMTXMultVecSR(parts->field_0x10, &target, &target);
        PSVECAdd(&pos, &target, &target);

        u32 flag = (i & 3) != 0;
        if (i != 0) {
            flag |= 4;
        }
        PlWepHitCheck2(pl, &pos, &target, pG->field_0x7ee2, flag, 6000.0f);
    }
    pl->field_0x4e0 = pl->field_0x4e4 = 1;
    pl->field_0x958->field_0x34->setMode(3);

    float ratio = m3r.now;
    PlWepLockRand(pl, 2, ratio, pl->field_0x4f0);
    m3r.set(ratio);
    pl->r_no[3] = 1;
}

inline char Shotgun_fireEnd()
{
    if (pG->field_0x7ee2 == 8) {
        return 32;
    }
    return 40;
}

static void Shotgun_fire01(cPlayer* pl)
{
    int start; /* FAKE: set but never read; without it the choice of end has no branches */
    int end;

    if (pG->field_0x7eea == 2) {
        start = 10;
        end = 37;
    } else if (pG->field_0x7ee2 == 8) {
        start = 10;
        end = 32;
    } else {
        start = 10;
        end = 40;
    }
    if (pl->motion.field_0xd4 >= 10.0f && joyKamae()) {
        PlWepLockCtrl(pl, 0);
    }
    pl->motionMove();
    if (pl->motion.field_0xd4 >= end) {
        if (joyKamae() && joyFireOn() && pl->field_0x958->field_0x34->bulletNum() == 0) {
            SndCall(2, 3, &pl->getPartsPtr(4)->world, 0, 0, NULL);
        }
        pl->setRno(0, 6, 1, 4);
    }
    if (pl->motion.field_0xd4 >= 10.0f) {
        pl->field_0x964->waistMove();
        pl->partsWorldCalc();
    }
}

/* Takes the weapon down. */
static void Shotgun_down(cPlayer* pl)
{
    if (dmMotCk()) {
        MotionSetCore(pl, &pl->motion, (void*)WepData(31), NULL, 3, 5, 0);
        pl->setRno(0, 0, 2, 0);
    } else {
        pl->setRno(0, 0, 0, 1);
        pl->field_0x621 = 15;
        pl->field_0x620 = 0;
    }
    pl->motionMove();
}

static void Shotgun_reload(cPlayer* pl)
{
    u32 data;

    switch (pl->r_no[3]) {
    case 0:
        switch (pG->field_0x7eec) {
        default:
            data = WepData(42);
            break;
        case 1:
            data = WepData(44);
            break;
        case 2:
            data = WepData(46);
            break;
        }
        MotionSetCore(pl, &pl->motion, (void*)data, NULL, 3, 5, 0);
        pl->motionMove();
        pl->field_0x958->field_0x21 = 0;
        pl->field_0x958->field_0x24 = 1;
        pl->r_no[3] = 1;
        pl->field_0x958->field_0x34->setMode(5);
        break;
    case 1:
        pl->motionMove();
        if (m3r.now < -0.1f || m3r.now > 0.1f) {
            if (pl->motion.field_0xd4 >= PlReloadEndTbl[pG->field_0x7ee2][pG->field_0x7eec]) {
                if (joyKamae()) {
                    pl->r_no[3] = 2;
                } else if (pl->field_0x524 & 0x40) {
                    pl->setRno(0, 0x11, 0, 0);
                } else {
                    pl->field_0x620 = 0;
                    pl->field_0x621 = 9;
                    pl->setRno(0, 0, 0, 2);
                }
            }
        } else {
            if (!joyKamae() && pl->motion.field_0xd4 >= PlReloadEndTbl[pG->field_0x7ee2][pG->field_0x7eec]) {
                if (pl->field_0x524 & 0x40) {
                    pl->setRno(0, 0x11, 0, 0);
                } else {
                    pl->field_0x620 = 0;
                    pl->field_0x621 = 9;
                    pl->setRno(0, 0, 0, 2);
                }
            }
            if (pl->motion.field_0xd4 >= pl->motion.field_0xdc - 1) {
                pl->setRno(0, 6, 1, 0);
            }
        }
        break;
    case 2:
        mot3.set(pl, WepData(26), WepData(32), WepData(34), 0, 9, cMot3::MODE_0, 4, 0);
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
