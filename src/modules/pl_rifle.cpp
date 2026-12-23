/* What the player does with a rifle in the hand, with the view through the scope. */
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
    pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
    pl->wep->obj->setDisp(1, true);
}

/* The heat picture belongs to the infrared scope. */
inline void Rifle_thermo(cPlayer* pl)
{
    pl->pl_flag |= 0x10;
    if (pG->wep_type == 2 || pG->wep_no == WEP_HUNK_MACHINEGUN) {
        STA_ON(STATUS_FLAG_25);
        pl->pl_flag |= 0x200;
        LightMgr.setThermo();
    }
}

void PlRifleMove(cPlayer* pl)
{
    Rifle_tbl[pl->r_no[2]](pl);
    pl->wep->lockMove();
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
        if (pl->pl_flag & 0x40) {
            Rifle_kneel(pl);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
        }
    } else {
        if (pl->lock_em != NULL) {
            CamCtrlShoulderSetAim(pl->lock_em->pos);
        } else {
            Vec target = { 0.0f, 1000.0f, 10000.0f };
            Vec cross;

            PSMTXMultVec(pl->mat, &target, &target);
            SatMgr.hitCheck(pl->getPartsPtr(0)->world, target, &cross, NULL, 0, 0);
            CamCtrlShoulderSetAim(cross);
        }
        if (pl->keyReload() && pl->wep->obj->reloadable()) {
            pl->wep->reload_flag |= 1;
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_RELOAD, 0);
            pl->wep->obj->setDisp(1, true);
            pl->work0 = 1;
        }
    }
}

static void Rifle_ready00(cPlayer* pl)
{
    pl->wep->aim_x = pl->wep->aim_y = 0.0f;
    pl->wep->turn = CamCtrl.getCameraDirection();
    pl->neck->init(0, 0, 0);
    pl->wep->lockInit();
    mot3.set(pl, WepData(20), WepData(20), WepData(20), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    pl->motionMove();
    pl->work1 = 0;
    pl->work4 = 0;
    pl->r_no[3] = 1;
}

static void Rifle_ready01(cPlayer* pl)
{
    if (pl->motion.seq_frame < 4.0f) {
        float turn = pl->wep->turn / (4.0f - pl->motion.seq_frame);
        pl->ang.y += turn;
        pl->wep->turn -= turn;
    }
    if (pl->motionMove()) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
        pl->work4 = 10;
    }
    pl->waist->set(0.0f, 0.4f);
}

/* Looks through the scope. */
static void Rifle_set(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Rifle_set00, Rifle_set01, Rifle_set02,
    };

    tbl[pl->r_no[3]](pl);
    pl->setLaserSight(false, false, false);
    if (pl->work1 == 0) {
        if (MotionCheckCrossFrame(&pl->motion, 2.0f)) {
            SndCall(2, 9, &pl->parts->world, 0, 0, NULL);
            pl->work1 = 1;
        }
    }
    if (pl->work4 != 0) {
        pl->work4--;
    }
    if (!joyKamae()) {
        if (pl->pl_flag & 0x40) {
            Rifle_kneel(pl);
            pl->work0 = 0;
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_DOWN, 0);
            pl->work0 = 0;
        }

        Vec target;
        CamCtrl.getTrajectory(&pl->work_vec, &target);
        PSVECSubtract(&target, &pl->work_vec, &pl->work_vec);
        return;
    }
    if (joyFireOn() && pl->work4 == 0 && pl->wep->obj->bulletNum() != 0) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_FIRE, 0);
        return;
    }
    if (joyFireTrg() && pl->wep->obj->bulletNum() == 0) {
        if (pl->wep->obj->reloadable()) {
            pl->wep->reload_flag |= 1;
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_RELOAD, 0);
            pl->wep->obj->setDisp(1, true);
            pl->work0 = 0;
            return;
        }
        SndCall(2, 3, &pl->getPartsPtr(4)->world, 0, 0, NULL);
    }
    if (pl->keyReload() && pl->wep->obj->reloadable()) {
        pl->wep->obj->setDisp(1, true);
        pl->wep->reload_flag |= 1;
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_RELOAD, 0);
        pl->work0 = 1;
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

    pl->wep->obj->trigger();
    mot3.set(pl, WepData(21), WepData(21), WepData(21), 0, 0, cMot3::MODE_0, 4, 0);
    pl->motionMove();
    CamCtrl.getTrajectory(&pos, &target);
    if (pG->wep_no == WEP_HK_SNIPER) {
        PSVECSubtract(&target, &pos, &dir);
        VECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 200000.0f);
        PSVECAdd(&pos, &dir, &target);
    }
    PlWepHitCheck2(pl, &pos, &target, pG->wep_no, 0, 6000.0f);
    if (pG->wep_no == WEP_SNIPER) {
        SndCall(2, 0, &pl->getPartsPtr(4)->world, 0, 0, NULL);
    }
    VibSetData(DataAdr(pG->core_data, 7), 0, 1);
    pl->work4 = 0;
    if (pG->wep_no == WEP_HK_SNIPER) {
        pl->wep->obj->setMode(3);
    }
    pl->wep->obj->setDisp(1, false);
    CamCtrl.getTrajectory(&pl->work_vec, &dir);
    PSVECSubtract(&dir, &pl->work_vec, &pl->work_vec);
    pl->r_no[3] = 1;
}

static void Rifle_fire01(cPlayer* pl)
{
    float wait = RifleWaitTbl[pG->wep_no - 9][pG->speed_level];

    pl->motionMove();
    pl->work4++;
    if (pl->work4 > wait) {
        if (pG->wep_no != WEP_SNIPER || pl->wep->obj->bulletNum() == 0) {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
            pl->work4 = 10;
        } else {
            pl->r_no[3] = 2;
        }
    } else if (pG->wep_no != WEP_SNIPER && pl->work4 > 10 && !joyKamae()) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_DOWN, 0);
        pl->work0 = 0;
    }
}

/* Loads the next bullet by hand. */
static void Rifle_fire02(cPlayer* pl)
{
    m3r.init(0.0f);
    CamCtrl.saveScopeParam();
    pl->endCamera();
    pl->wep->obj->setDisp(1, true);
    MotionSetCore(pl, &pl->motion, (void*)WepData(27), NULL, 3, 5, 0);
    pl->motionMove();
    pl->wep->obj->setMode(3);
    pl->r_no[3] = 3;
}

static void Rifle_fire03(cPlayer* pl)
{
    if (!joyKamae() && pl->motion.seq_frame >= 25.0f) {
        if (pl->pl_flag & 0x40) {
            Rifle_kneel(pl);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_DOWN, 0);
            pl->work0 = 1;
        }
    } else if (pl->motionMove()) {
        if (joyKamae()) {
            CamCtrl.startScope(NULL, NULL);
            CamCtrl.loadScopeParam();
            CameraMove();
            Rifle_thermo(pl);
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
        } else if (pl->pl_flag & 0x40) {
            Rifle_kneel(pl);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_DOWN, 0);
            pl->work0 = 1;
        }
    }
}

/* Takes the weapon down. */
static void Rifle_down(cPlayer* pl)
{
    pl->endCamera();
    m3r.init(VecElevation(pl->work_vec));
    m3r.setKeep(0.0f);
    pl->wep->obj->setDisp(1, true);
    if (dmMotCk()) {
        if (pG->wep_no == WEP_HK_SNIPER) {
            mot3.set(pl, WepData(22), WepData(22), WepData(22), 0, 5, cMot3::MODE_0, 4, 0);
        } else if (pl->work0 == 0) {
            mot3.set(pl, WepData(22), WepData(25), WepData(26), 0, 0, cMot3::MODE_0, 4, 0);
        } else {
            mot3.set(pl, WepData(28), WepData(28), WepData(28), 0, 0, cMot3::MODE_0, 4, 0);

            cObjWep* wep = pl->wep->obj;
            wep->motionSet(WepData(36), 0, 0, 1, 0);
            wep->setMode(0);
        }
        mot3.move(m3r.now);
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 2, 0);
    } else {
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 1);
        pl->mot_hokan = 15;
        pl->mot_frame = 0;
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
        switch (pG->reload_level) {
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
        pl->wep->aim_dir = 1;
        pl->r_no[3] = 1;
        pl->wep->obj->setMode(5);
        break;
    }
    case 1:
        if (!joyKamae()) {
            cPlWep* wep = pl->wep;

            if (PlReloadEndTbl[pG->wep_no][pG->reload_level] <= pl->motion.frame) {
                if (pl->pl_flag & 0x40) {
                    pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
                    wep->obj->setDisp(1, true);
                } else {
                    pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_DOWN, 0);
                    pl->work0 = 1;
                }
            }
        }
        if (pl->motion.seq_frame >= pl->motion.seq_max_frame - 5) {
            CamCtrl.startScope(NULL, NULL);
            CameraMove();
            Rifle_thermo(pl);
            SndCall(2, 9, &pl->parts->world, 0, 0, NULL);
            pl->work1 = 1;
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 2);
            pl->work4 = 10;
        }
        MotionMove(pl, NULL);
        break;
    }
}

/* Turns to the next enemy. */
static void Rifle_next(cPlayer* pl)
{
    cEm* em = pl->lock_em;

    switch (pl->r_no[3]) {
    case 0:
        pl->work0 = 0;
        pl->r_no[3] = 1;
    case 1:
        if (em != NULL && GetDistance3(&pl->pos, &em->pos) > 200.0f) {
            pl->ang.y += Muku(&pl->pos, &em->pos, pl->ang.y, PI / 10.0f);
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        }
        if (pl->work0++ >= 10) {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
        }
        break;
    }
    if (Key.trg & 0x20) {
        if (pl->wep->lockNext()) {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_NEXT, 0);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
        }
        return;
    }
    if (!joyKamae()) {
        if (pl->pl_flag & 0x40) {
            Rifle_kneel(pl);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
        }
    }
    CameraMove();
    pl->motionMove();
}
