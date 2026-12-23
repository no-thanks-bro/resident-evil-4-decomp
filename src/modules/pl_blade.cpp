/* What Krauser does with the blade of his arm. */
#include "new.h"
#include "weapon.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "global.h"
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

static void Blade_ready(cPlayer* pl);
static void Blade_ready00(cPlayer* pl);
static void Blade_ready01(cPlayer* pl);
static void Blade_ready02(cPlayer* pl);
static void Blade_set(cPlayer* pl);
static void Blade_set00(cPlayer* pl);
static void Blade_set01(cPlayer* pl);
static void Blade_fire(cPlayer* pl);
static void Blade_fire00(cPlayer* pl);
static void Blade_fire01(cPlayer* pl);
static void Blade_down(cPlayer* pl);

static void (*Blade_tbl[])(cPlayer*) = {
    Blade_ready, Blade_set, Blade_fire, NULL, NULL, NULL,
};

void PlBladeMove(cPlayer* pl)
{
    Blade_tbl[pl->r_no[2]](pl);
}

/* Lifts the blade. */
static void Blade_ready(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Blade_ready00, Blade_ready01, Blade_ready02,
    };

    tbl[pl->r_no[3]](pl);
    if (!joyKamae()) {
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
    } else {
        Vec target = { 0.0f, 1000.0f, 10000.0f };
        Vec cross;

        PSMTXMultVec(pl->mat, &target, &target);
        SatMgr.hitCheck(pl->getPartsPtr(0)->world, target, &cross, NULL, 0, 0);
        CamCtrlShoulderSetAim(cross);
    }
}

/* How many frames the motion before is blended in. */
inline char Blade_blend(cPlayer* pl)
{
    if (!(pl->pl_flag & 0x40)) {
        return 5;
    }
    return 4;
}

static void Blade_ready00(cPlayer* pl)
{
    pl->work1 = 0;
    pl->wep->field_0x23 = 0;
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
    mot3.set(pl, WepCommonData(143), WepCommonData(143), WepCommonData(143), 0, 3, cMot3::MODE_0, Blade_blend(pl), 0);
    mot3.move(m3r.now);
    pl->r_no[3] = 1;
}

static void Blade_ready01(cPlayer* pl)
{
    if (pl->motion.seq_frame >= 5.0f) {
        PlWepLockCtrl(pl, 0);
    }
    if (pl->motionMove()) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
}

static void Blade_ready02(cPlayer* pl)
{
    if (MotionMove(pl, NULL)) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
}

/* Holds it ready. */
static void Blade_set(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Blade_set00, Blade_set01,
    };

    tbl[pl->r_no[3]](pl);
    PlWepLockCtrl(pl, 0);
    if (!joyKamae()) {
        Blade_down(pl);
    } else if (joyFireOn()) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_FIRE, 0);
    }
}

static void Blade_set00(cPlayer* pl)
{
    mot3.set(pl, WepCommonData(145), WepCommonData(147), WepCommonData(74), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    pl->motionMove();
    pl->r_no[3] = 1;
}

static void Blade_set01(cPlayer* pl)
{
    pl->motionMove();
}

/* Strikes. */
static void Blade_fire(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Blade_fire00, Blade_fire01,
    };

    tbl[pl->r_no[3]](pl);
}

static void Blade_fire00(cPlayer* pl)
{
    mot3.set(pl, WepCommonData(146), WepCommonData(148), WepCommonData(75), 0, 0, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    MotionMove(pl, NULL);
    pl->body->waistMove();
    pl->partsWorldCalc();
    pl->r_no[3] = 1;
}

static void Blade_fire01(cPlayer* pl)
{
    if (pl->motionMove()) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
    }
}

/* Lowers it. */
static void Blade_down(cPlayer* pl)
{
    pl->motionMove();
    if (dmMotCk()) {
        MotionSetCore(pl, &pl->motion, (void*)WepCommonData(144), NULL, 3, 5, 0);
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 2, 0);
    } else {
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 1);
        pl->mot_hokan = 15;
        pl->mot_frame = 0;
    }
}
