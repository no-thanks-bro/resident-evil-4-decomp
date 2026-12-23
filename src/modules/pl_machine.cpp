/* What the player does with a machine gun in the hand. */
#include "new.h"
#include "weapon.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "event.h"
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

static void Machine_ready(cPlayer* pl);
static void Machine_ready00(cPlayer* pl);
static void Machine_ready01(cPlayer* pl);
static void Machine_ready02(cPlayer* pl);
static void Machine_none(cPlayer* pl);
static void Machine_set(cPlayer* pl);
static void Machine_set00(cPlayer* pl);
static void Machine_set01(cPlayer* pl);
static void Machine_set04(cPlayer* pl);
static void Machine_fire(cPlayer* pl);
static void Machine_fire00(cPlayer* pl);
static void Machine_fire01(cPlayer* pl);
static void Machine_down(cPlayer* pl);
static void Machine_reload(cPlayer* pl);

/* The gangster costume reloads the Chicago typewriter in its own way, Ada never reloads it. */
#define IS_LEON_TOMPSON (pG->pl_type == 0 && pG->sub_costume == 2 && pG->wep_no == WEP_TOMPSON)
#define IS_ADA_TOMPSON (pG->pl_type == 2 && pG->wep_no == WEP_TOMPSON)

static u8 Machine_step = 0;

static void (*Machine_tbl[])(cPlayer*) = {
    Machine_ready, Machine_set, Machine_fire, Machine_down, Machine_reload,
};

void PlMachineMove(cPlayer* pl)
{
    Machine_tbl[pl->r_no[2]](pl);
    pl->wep->lockMove();
}

static void Machine_none(cPlayer* pl)
{
}

/* Takes the weapon up. */
static void Machine_ready(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Machine_ready00, Machine_ready01, Machine_ready02, Machine_none, Machine_none, Machine_none,
    };

    tbl[pl->r_no[3]](pl);
    if (!joyKamae()) {
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
        }
    } else if (!IS_ADA_TOMPSON && pl->keyReload() && pl->wep->obj->reloadable()) {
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

static void Machine_ready00(cPlayer* pl)
{
    pl->work1 = 0;
    pl->wep->aim_y = 0.0f;
    pl->work_f = 0.0f;
    pl->wep->turn = CamCtrl.getCameraDirection();

    float pitch = CamCtrl.getCameraPitch();
    if (pitch > 0.0f) {
        pitch += pitch;
    }
    pl->wep->aim_x = pitch;
    pitch *= 2.0f / PI;
    m3r.init(pitch);
    m3r.setKeep(0.0f);
    pl->neck->init(0, 0, 0);
    if (pG->wep_no == WEP_MACHINEGUN) {
        SndCall(2, 9, &pl->getPartsPtr(10)->world, 0, 0, NULL);
    }
    pl->wep->lockInit();
    mot3.set(pl, WepData(26), WepData(26), WepData(26), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    Machine_step = 0;
    pl->r_no[3] = 1;
}

static void Machine_ready01(cPlayer* pl)
{
    if (pl->motion.seq_frame <= 3.0f) {
        float turn = pl->wep->turn / (4.0f - pl->motion.seq_frame);
        pl->ang.y += turn;
        pl->wep->turn -= turn;
    }
    if (MotionCheckCrossFrame(&pl->motion, 2.0f)) {
        u16 se = 0x28;
        if (pl->work2 == 1) {
            se = 0x29;
        }
        SndCall(1, se, &pl->getPartsPtr(0)->world, 0, 0, NULL);
    }
    if (pl->motion.seq_frame >= 5.0f) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 4);
        pl->work0 = 0;
    }
    MotionMove(pl, NULL);
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
}

static void Machine_ready02(cPlayer* pl)
{
    if (MotionMove(pl, NULL)) {
        SndCall(5, 0, &pl->getPartsPtr(20)->world, 0, 0, NULL);
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
        pl->work0 = 0;
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
}

/* Aims. */
static void Machine_set(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Machine_set00, Machine_set01, NULL, NULL, Machine_set04,
    };

    tbl[pl->r_no[3]](pl);
    PlWepLockCtrl(pl, 0);
    pl->setLaserSight(true, false, false);
    if (!joyKamae()) {
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_DOWN, 0);
        }
        return;
    }
    if (joyFireTrg()) {
        if (pl->wep->obj->bulletNum() != 0) {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_FIRE, 0);
            pl->work6 = 0;
            pl->work7 = 0;
            PlWepLockRandInit();
            return;
        }
        if (pl->wep->obj->reloadable()) {
            if (!IS_ADA_TOMPSON) {
                pl->wep->reload_flag |= 1;
                pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_RELOAD, 0);
                return;
            }
        } else {
            SndCall(2, 0x17, &pl->getPartsPtr(4)->world, 0, 0, NULL);
        }
    } else if (joyFireOn() && pl->wep->obj->bulletNum() != 0) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_FIRE, 0);
        pl->work6 = 0;
        pl->work7 = 0;
        PlWepLockRandInit();
        return;
    }
    if (!IS_ADA_TOMPSON && pl->keyReload() && pl->wep->obj->reloadable()) {
        pl->wep->reload_flag |= 1;
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_RELOAD, 0);
        pl->work0 = 1;
    }
}

static void Machine_set00(cPlayer* pl)
{
    u32 flag = pl->work0 ? 0 : 3;

    mot3.set(pl, WepData(27), WepData(31), WepData(33), 0, flag, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    pl->motionMove();
    pl->r_no[3] = 1;
}

static void Machine_set01(cPlayer* pl)
{
    pl->motionMove();
}

static void Machine_set04(cPlayer* pl)
{
    if (pl->motionMove()) {
        pl->r_no[3] = 0;
    } else if (Key.on & 0x10F) {
        pl->r_no[3] = 0;
    }
}

/* Shoots. */
static void Machine_fire(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Machine_fire00, Machine_fire01,
    };

    PlWepLockCtrl(pl, 0);
    tbl[pl->r_no[3]](pl);
}

/* The way of a bullet. */
static Vec shot_pos;
static Vec shot_target;

inline void Machine_shot(cPlayer* pl)
{
    pl->body->waistMove();
    pl->partsWorldCalc();

    cParts* parts = pl->getPartsPtr(10);
    shot_pos.x = 0.0f;
    shot_pos.y = -24.0f;
    shot_pos.z = 38.33f;
    PSMTXMultVec(parts->mat, &shot_pos, &shot_pos);
    shot_target.x = -50000.0f;
    shot_target.y = fRand1_1() * 200.0f;
    shot_target.z = fRand1_1() * 200.0f;
    PSMTXMultVecSR(parts->mat, &shot_target, &shot_target);
    PSVECAdd(&shot_pos, &shot_target, &shot_target);
    PlWepHitCheck2(pl, &shot_pos, &shot_target, pG->wep_no, 0, 6000.0f);
}

static void Machine_fire00(cPlayer* pl)
{
    pl->wep->obj->trigger();
    if (pl->work7 == 0) {
        Machine_shot(pl);
        mot3.set(pl, WepData(28), WepData(32), WepData(34), 0, 0, cMot3::MODE_0, 4, 0);
        mot3.move(m3r.now);
        MotionMove(pl, NULL);
    } else {
        mot3.set(pl, WepData(28), WepData(32), WepData(34), 0, 0, cMot3::MODE_0, 4, 0);
        mot3.move(m3r.now);
        MotionMove(pl, NULL);
        Machine_shot(pl);
    }
    pl->work7 = 1;
    pl->wep->obj->setMode(3);
    pl->work4 = pl->work5 = 1;

    float ratio = m3r.now;
    PlWepLockRand(pl, 2, ratio, pl->work_f);
    m3r.set(ratio);
    pl->wep->obj->drawLaserSight(true, false, false);
    pl->r_no[3] = 1;
}

static void Machine_fire01(cPlayer* pl)
{
    pl->motionMove();
    pl->wep->obj->drawLaserSight(true, true, false);
    if (pl->motion.seq_frame >= 3.0f) {
        if (joyKamae()) {
            if (joyFireOn()) {
                if (pl->wep->obj->bulletNum() == 0) {
                    SndCall(2, 0x17, &pl->getPartsPtr(4)->world, 0, 0, NULL);
                    pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
                } else {
                    pl->r_no[3] = 0;
                }
                pl->work0 = 1;
            } else {
                pl->work0 = 0;
                pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
            }
        } else if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_DOWN, 0);
        }
    }
}

/* Takes the weapon down. */
static void Machine_down(cPlayer* pl)
{
    if (dmMotCk()) {
        MotionSetCore(pl, &pl->motion, (void*)WepData(29), NULL, 3, 5, 0);
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 2, 0);
    } else {
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 1);
        pl->mot_hokan = 15;
        pl->mot_frame = 0;
    }
    pl->motionMove();
}

inline void Machine_stopVoice(cPlayer* pl)
{
    if (IS_LEON_TOMPSON) {
        if (pl->wep->obj->voice_id != 0xFFFFFFFF) {
            SndStrStopBlock(pl->wep->obj->voice_id);
            pl->wep->obj->voice_id = 0xFFFFFFFF;
        }
    }
}

static void Machine_reload(cPlayer* pl)
{
    u32 data;

    switch (pl->r_no[3]) {
    case 0:
        switch (pG->reload_level) {
        default:
            data = WepData(30);
            break;
        case 1:
            data = WepData(35);
            break;
        case 2:
            data = WepData(36);
            break;
        }
        if (IS_LEON_TOMPSON) {
            pl->wep->obj->count++;
            if (pl->wep->obj->count >= 4) {
                pl->wep->obj->count = 0;
                data = WepData(36);
                pl->wep->obj->voice_id = SndStrPlayBlock(1, 0x10A, 0.0f);
            } else {
                data = WepData(35);
                pl->wep->obj->voice_id = SndStrPlayBlock(1, 0x10B, 0.0f);
            }
        }
        MotionSetCore(pl, &pl->motion, (void*)data, NULL, 3, 5, 0);
        MotionMove(pl, NULL);
        pl->wep->aim_dir = 1;
        pl->r_no[3] = 1;
        pl->wep->obj->setMode(5);
        break;
    case 1:
        if (!IS_LEON_TOMPSON) {
            if (MotionCheckCrossFrame(&pl->motion, PlReloadEndTbl[pG->wep_no][pG->reload_level]) && !joyKamae()) {
                if (pl->pl_flag & 0x40) {
                    Machine_stopVoice(pl);
                    pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
                } else {
                    pl->r_no[2] = PL_WEP_DOWN;
                }
                break;
            }
        }
        if (MotionMove(pl, NULL)) {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
            pl->work0 = 0;
        }
        break;
    case 3:
        if (MotionMove(pl, NULL)) {
            Machine_stopVoice(pl);
            pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
        }
        break;
    }
}
