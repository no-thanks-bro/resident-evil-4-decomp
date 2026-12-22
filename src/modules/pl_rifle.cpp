#include "new.h"
#include "weapon.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "global.h"
#include "light.h"
#include "math.h"
#include "motion.h"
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

static void Rifle_ready(cPlayer* pl);
static void Rifle_ready00(cPlayer* pl);
static void Rifle_ready01(cPlayer* pl);
static void Rifle_set(cPlayer* pl);
static void Rifle_set00(cPlayer* pl);
static void Rifle_set01(cPlayer* pl);
static void Rifle_set02(cPlayer* pl);
static void Rifle_fire(cPlayer* pl);
static void Rifle_fire00(cPlayer* pl);
static void Rifle_fire01(cPlayer* pl);
static void Rifle_fire02(cPlayer* pl);
static void Rifle_fire03(cPlayer* pl);
static void Rifle_down(cPlayer* pl);
static void Rifle_reload(cPlayer* pl);
static void Rifle_next(cPlayer* pl);

static void (*Rifle_tbl[])(cPlayer*) = {
    Rifle_ready, Rifle_set, Rifle_fire, Rifle_down, Rifle_reload, Rifle_next,
};

/* The time between two shots, by weapon and level. */
static const float RifleWaitTbl[][5] = {
    { 20.0f, 20.0f, 20.0f, 20.0f, 20.0f },
    { 43.0f, 12.0f, 12.0f, 12.0f, 12.0f },
};

/* Back to the state for a kneeling player, with the weapon in the hands. */
inline void Rifle_kneel(cPlayer* pl)
{
    pl->setRno(0, 0x11, 0, 0);
    pl->field_0x958->field_0x34->setDisp(1, true);
}

/* The heat picture belongs to the infrared scope. */
inline void Rifle_thermo(cPlayer* pl)
{
    pl->field_0x524 |= 0x10;
    if (pG->field_0x7ee3 == 2 || pG->field_0x7ee2 == 0x1d) {
        STA_ON(STATUS_FLAG_25);
        pl->field_0x524 |= 0x200;
        LightMgr.setThermo();
    }
}

void PlRifleMove(cPlayer* pl)
{
    Rifle_tbl[pl->r_no[2]](pl);
    pl->field_0x958->lockMove();
}

/* Takes the weapon up. */
static void Rifle_ready(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Rifle_ready00, Rifle_ready01,
    };

    STA_ON(STATUS_FLAG_52);
    tbl[pl->r_no[3]](pl);
    if (!joyKamae() && pl->r_no[3] != 3) {
        if (pl->field_0x524 & 0x40) {
            Rifle_kneel(pl);
        } else {
            pl->setRno(0, 0, 0, 0);
        }
    } else {
        if (pl->field_0x62c != NULL) {
            CamCtrlShoulderSetAim(pl->field_0x62c->pos);
        } else {
            Vec target = { 0.0f, 1000.0f, 10000.0f };
            Vec cross;

            PSMTXMultVec(pl->field_0x10, &target, &target);
            SatMgr.hitCheck(pl->getPartsPtr(0)->world, target, &cross, NULL, 0, 0);
            CamCtrlShoulderSetAim(cross);
        }
        if (pl->keyReload() && pl->field_0x958->field_0x34->reloadable()) {
            pl->field_0x958->field_0x26 |= 1;
            pl->setRno(0, 6, 4, 0);
            pl->field_0x958->field_0x34->setDisp(1, true);
            pl->field_0x4d0 = 1;
        }
    }
}

static void Rifle_ready00(cPlayer* pl)
{
    pl->field_0x958->field_0x28 = pl->field_0x958->field_0x2c = 0.0f;
    pl->field_0x958->field_0x30 = CamCtrl.getCameraDirection();
    pl->field_0x95c->init(0, 0, 0);
    pl->field_0x958->lockInit();
    mot3.set(pl, WepData(20), WepData(20), WepData(20), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    pl->motionMove();
    pl->field_0x4d4 = 0;
    pl->field_0x4e0 = 0;
    pl->r_no[3] = 1;
}

static void Rifle_ready01(cPlayer* pl)
{
    if (pl->motion.field_0xd4 < 4.0f) {
        float turn = pl->field_0x958->field_0x30 / (4.0f - pl->motion.field_0xd4);
        pl->ang.y += turn;
        pl->field_0x958->field_0x30 -= turn;
    }
    if (pl->motionMove()) {
        pl->setRno(0, 6, 1, 0);
        pl->field_0x4e0 = 10;
    }
    pl->field_0x960->set(0.0f, 0.4f);
}

/* Looks through the scope. */
static void Rifle_set(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Rifle_set00, Rifle_set01, Rifle_set02,
    };

    tbl[pl->r_no[3]](pl);
    pl->setLaserSight(false, false, false);
    if (pl->field_0x4d4 == 0) {
        if (MotionCheckCrossFrame(&pl->motion, 2.0f)) {
            SndCall(2, 9, &pl->parts->world, 0, 0, NULL);
            pl->field_0x4d4 = 1;
        }
    }
    if (pl->field_0x4e0 != 0) {
        pl->field_0x4e0--;
    }
    if (!joyKamae()) {
        if (pl->field_0x524 & 0x40) {
            Rifle_kneel(pl);
            pl->field_0x4d0 = 0;
        } else {
            pl->setRno(0, 6, 3, 0);
            pl->field_0x4d0 = 0;
        }

        Vec target;
        CamCtrl.getTrajectory(&pl->field_0x500, &target);
        PSVECSubtract(&target, &pl->field_0x500, &pl->field_0x500);
        return;
    }
    if (joyFireOn() && pl->field_0x4e0 == 0 && pl->field_0x958->field_0x34->bulletNum() != 0) {
        pl->setRno(0, 6, 2, 0);
        return;
    }
    if (joyFireTrg() && pl->field_0x958->field_0x34->bulletNum() == 0) {
        if (pl->field_0x958->field_0x34->reloadable()) {
            pl->field_0x958->field_0x26 |= 1;
            pl->setRno(0, 6, 4, 0);
            pl->field_0x958->field_0x34->setDisp(1, true);
            pl->field_0x4d0 = 0;
            return;
        }
        SndCall(2, 3, &pl->getPartsPtr(4)->world, 0, 0, NULL);
    }
    if (pl->keyReload() && pl->field_0x958->field_0x34->reloadable()) {
        pl->field_0x958->field_0x34->setDisp(1, true);
        pl->field_0x958->field_0x26 |= 1;
        pl->setRno(0, 6, 4, 0);
        pl->field_0x4d0 = 1;
    }
}

static void Rifle_set00(cPlayer* pl)
{
    CamCtrl.startScope(NULL, NULL);
    CameraMove();
    Rifle_thermo(pl);
    pl->cModel::motionSet(WepData(21), 5, 0, 1, 0);
    pl->motionMove();
    pl->r_no[3] = 1;
}

static void Rifle_set01(cPlayer* pl)
{
    pl->motionMove();
}

static void Rifle_set02(cPlayer* pl)
{
    if (pl->motionMove()) {
        pl->r_no[3] = 0;
    }
}

static void Rifle_fire(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Rifle_fire00, Rifle_fire01, Rifle_fire02, Rifle_fire03,
    };

    tbl[pl->r_no[3]](pl);
}

static void Rifle_fire00(cPlayer* pl)
{
    Vec pos;
    Vec target;
    Vec dir;

    pl->field_0x958->field_0x34->trigger();
    mot3.set(pl, WepData(21), WepData(21), WepData(21), 0, 0, cMot3::MODE_0, 4, 0);
    pl->motionMove();
    CamCtrl.getTrajectory(&pos, &target);
    if (pG->field_0x7ee2 == 10) {
        PSVECSubtract(&target, &pos, &dir);
        VECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 200000.0f);
        PSVECAdd(&pos, &dir, &target);
    }
    PlWepHitCheck2(pl, &pos, &target, pG->field_0x7ee2, 0, 6000.0f);
    if (pG->field_0x7ee2 == 9) {
        SndCall(2, 0, &pl->getPartsPtr(4)->world, 0, 0, NULL);
    }
    VibSetData(DataAdr(pG->field_0x50, 7), 0, 1);
    pl->field_0x4e0 = 0;
    if (pG->field_0x7ee2 == 10) {
        pl->field_0x958->field_0x34->setMode(3);
    }
    pl->field_0x958->field_0x34->setDisp(1, false);
    CamCtrl.getTrajectory(&pl->field_0x500, &dir);
    PSVECSubtract(&dir, &pl->field_0x500, &pl->field_0x500);
    pl->r_no[3] = 1;
}

static void Rifle_fire01(cPlayer* pl)
{
    float wait = RifleWaitTbl[pG->field_0x7ee2 - 9][pG->field_0x7ee6];

    pl->motionMove();
    pl->field_0x4e0++;
    if (pl->field_0x4e0 > wait) {
        if (pG->field_0x7ee2 != 9 || pl->field_0x958->field_0x34->bulletNum() == 0) {
            pl->setRno(0, 6, 1, 0);
            pl->field_0x4e0 = 10;
        } else {
            pl->r_no[3] = 2;
        }
    } else if (pG->field_0x7ee2 != 9 && pl->field_0x4e0 > 10 && !joyKamae()) {
        pl->setRno(0, 6, 3, 0);
        pl->field_0x4d0 = 0;
    }
}

/* Loads the next bullet by hand. */
static void Rifle_fire02(cPlayer* pl)
{
    m3r.init(0.0f);
    CamCtrl.saveScopeParam();
    pl->endCamera();
    pl->field_0x958->field_0x34->setDisp(1, true);
    MotionSetCore(pl, &pl->motion, (void*)WepData(27), NULL, 3, 5, 0);
    pl->motionMove();
    pl->field_0x958->field_0x34->setMode(3);
    pl->r_no[3] = 3;
}

static void Rifle_fire03(cPlayer* pl)
{
    if (!joyKamae() && pl->motion.field_0xd4 >= 25.0f) {
        if (pl->field_0x524 & 0x40) {
            Rifle_kneel(pl);
        } else {
            pl->setRno(0, 6, 3, 0);
            pl->field_0x4d0 = 1;
        }
    } else if (pl->motionMove()) {
        if (joyKamae()) {
            CamCtrl.startScope(NULL, NULL);
            CamCtrl.loadScopeParam();
            CameraMove();
            Rifle_thermo(pl);
            pl->setRno(0, 6, 1, 0);
        } else if (pl->field_0x524 & 0x40) {
            Rifle_kneel(pl);
        } else {
            pl->setRno(0, 6, 3, 0);
            pl->field_0x4d0 = 1;
        }
    }
}

/* Takes the weapon down. */
static void Rifle_down(cPlayer* pl)
{
    pl->endCamera();
    m3r.init(VecElevation(pl->field_0x500));
    m3r.setKeep(0.0f);
    pl->field_0x958->field_0x34->setDisp(1, true);
    if (dmMotCk()) {
        if (pG->field_0x7ee2 == 10) {
            mot3.set(pl, WepData(22), WepData(22), WepData(22), 0, 5, cMot3::MODE_0, 4, 0);
        } else if (pl->field_0x4d0 == 0) {
            mot3.set(pl, WepData(22), WepData(25), WepData(26), 0, 0, cMot3::MODE_0, 4, 0);
        } else {
            mot3.set(pl, WepData(28), WepData(28), WepData(28), 0, 0, cMot3::MODE_0, 4, 0);

            cObjWep* wep = pl->field_0x958->field_0x34;
            wep->motionSet(WepData(36), 0, 0, 1, 0);
            wep->setMode(0);
        }
        mot3.move(m3r.now);
        pl->setRno(0, 0, 2, 0);
    } else {
        pl->setRno(0, 0, 0, 1);
        pl->field_0x621 = 15;
        pl->field_0x620 = 0;
    }
    pl->motionMove();
}

static void Rifle_reload(cPlayer* pl)
{
    switch (pl->r_no[3]) {
    case 0: {
        u32 data;

        m3r.init(0.0f);
        pl->endCamera();
        switch (pG->field_0x7eec) {
        default:
            data = WepData(23);
            break;
        case 1:
            data = WepData(29);
            break;
        case 2:
            data = WepData(30);
            break;
        }
        MotionSetCore(pl, &pl->motion, (void*)data, NULL, 3, 5, 0);
        pl->motionMove();
        pl->field_0x958->field_0x24 = 1;
        pl->r_no[3] = 1;
        pl->field_0x958->field_0x34->setMode(5);
        break;
    }
    case 1:
        if (!joyKamae()) {
            cPlWep* wep = pl->field_0x958;

            if (PlReloadEndTbl[pG->field_0x7ee2][pG->field_0x7eec] <= pl->motion.frame) {
                if (pl->field_0x524 & 0x40) {
                    pl->setRno(0, 0x11, 0, 0);
                    wep->field_0x34->setDisp(1, true);
                } else {
                    pl->setRno(0, 6, 3, 0);
                    pl->field_0x4d0 = 1;
                }
            }
        }
        if (pl->motion.field_0xd4 >= pl->motion.field_0xdc - 5) {
            CamCtrl.startScope(NULL, NULL);
            CameraMove();
            Rifle_thermo(pl);
            SndCall(2, 9, &pl->parts->world, 0, 0, NULL);
            pl->field_0x4d4 = 1;
            pl->setRno(0, 6, 1, 2);
            pl->field_0x4e0 = 10;
        }
        MotionMove(pl, NULL);
        break;
    }
}

/* Turns to the next enemy. */
static void Rifle_next(cPlayer* pl)
{
    cEm* em = pl->field_0x62c;

    switch (pl->r_no[3]) {
    case 0:
        pl->field_0x4d0 = 0;
        pl->r_no[3] = 1;
    case 1:
        if (em != NULL && GetDistance3(&pl->pos, &em->pos) > 200.0f) {
            pl->ang.y += Muku(&pl->pos, &em->pos, pl->ang.y, PI / 10.0f);
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        }
        if (pl->field_0x4d0++ >= 10) {
            pl->setRno(0, 6, 1, 0);
        }
        break;
    }
    if (Key.trg & 0x20) {
        if (pl->field_0x958->lockNext()) {
            pl->setRno(0, 6, 5, 0);
        } else {
            pl->setRno(0, 6, 1, 0);
        }
        return;
    }
    if (!joyKamae()) {
        if (pl->field_0x524 & 0x40) {
            Rifle_kneel(pl);
        } else {
            pl->setRno(0, 6, 1, 0);
        }
    }
    CameraMove();
    pl->motionMove();
}
