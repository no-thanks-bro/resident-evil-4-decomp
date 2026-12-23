/* What the player does with the knife in the hand. */
#include "new.h"
#include "weapon.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "espgen42.h"
#include "est.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "motion.h"
#include "obj_rocket.h"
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

static void Knife_ready(cPlayer* pl);
static void Knife_ready00(cPlayer* pl);
static void Knife_ready01(cPlayer* pl);
static void Knife_set(cPlayer* pl);
static void Knife_set00(cPlayer* pl);
static void Knife_set01(cPlayer* pl);
static void Knife_set02(cPlayer* pl);
static void Knife_set03(cPlayer* pl);
static void Knife_set04(cPlayer* pl);
static void Knife_fire(cPlayer* pl);
static void Knife_hitCheck(cPlayer* pl, int frame, u32 flag);
static void Knife_fire00(cPlayer* pl);
static void Knife_fire01(cPlayer* pl);
static void Knife_down(cPlayer* pl);
static void Knife_down00(cPlayer* pl);
static void Knife_down01(cPlayer* pl);
static void Knife_dispWeapon(cPlayer* pl, bool disp);

/* r_no[2]: the steps */
enum { KNIFE_READY, KNIFE_SET, KNIFE_FIRE, KNIFE_DOWN };

static void (*Knife_tbl[])(cPlayer*) = {
    Knife_ready, Knife_set, Knife_fire, Knife_down,
};

inline cObjLauncher* getLauncher(cPlayer* pl)
{
    return (cObjLauncher*)pl->wep->obj;
}

/* The knife in its case is a part of the body's model. */
inline void Knife_dispCase(cPlayer* pl, bool disp)
{
    cModelInfo* info = pl->body->knife;
    if (IsValidAdr(info)) {
        if (disp) {
            info->be_flag &= ~INFO_BE_TRANS;
        } else {
            info->be_flag |= INFO_BE_TRANS;
        }
    }
}

void PlKnifeMove(cPlayer* pl)
{
    Knife_tbl[pl->r_no[2]](pl);
    pl->wep->lockMove();
    pl->checkXbutton();
}

/* Draws the knife. */
static void Knife_ready(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Knife_ready00, Knife_ready01,
    };

    pl->work0 = 0;
    if (pl->r_no[3] == 100) {
        pl->r_no[3] = 0;
        pl->work0 = 1;
    }
    if (Key.on & 1) {
        if (pl->wep->aim_dir != 0) {
            pl->wep->aim_dir = 0;
        }
    } else if (Key.on & 2) {
        if (pl->wep->aim_dir != 2) {
            pl->wep->aim_dir = 2;
        }
    } else {
        if (pl->wep->aim_dir != 1) {
            pl->wep->aim_dir = 1;
        }
    }
    tbl[pl->r_no[3]](pl);
    if (!joyLKamae() && pl->r_no[2] == KNIFE_READY && pl->r_no[3] != 3) {
        Knife_dispWeapon(pl, true);
        Knife_dispCase(pl, true);
        pl->setRightHand(1);
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
        }
    } else if (pl->lock_em != NULL) {
        CamCtrlShoulderSetAim(pl->lock_em->pos);
    } else {
        Vec target = { 0.0f, 1000.0f, 10000.0f };
        Vec cross;

        PSMTXMultVec(pl->mat, &target, &target);
        SatMgr.hitCheck(pl->getPartsPtr(0)->world, target, &cross, NULL, 0, 0);
        CamCtrlShoulderSetAim(cross);
    }
}

static void Knife_ready00(cPlayer* pl)
{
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

    u32 data;
    u32 data2;
    if (pG->wep_no == WEP_LAUNCHER && pG->wep_type == 2) {
        data = pl->mot_tbl[89];
        data2 = pl->mot_tbl[90];
    } else if (ItemMgr.bulletNum() && (Key.on & 0x10) && pG->wep_no == WEP_LAUNCHER) {
        data = pl->mot_tbl[85];
        data2 = pl->mot_tbl[86];
    } else {
        data = WepCommonData(35);
        data2 = WepCommonData(36);
    }
    mot3.set(pl, data, data, data, data2, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    pl->motionMove();
    lockCtr = 0;
    pl->r_no[3] = 1;
}

static void Knife_ready01(cPlayer* pl)
{
    if (MotionCheckCrossFrame(&pl->motion, 4.0f)) {
        Knife_dispWeapon(pl, false);
        Knife_dispCase(pl, false);
        pl->setRightHand(11);
    }
    if (pG->wep_no == WEP_LAUNCHER && pG->wep_type == 2) {
        if (MotionCheckCrossFrame(&pl->motion, 10.0f)) {
            getLauncher(pl)->gripBack();
            pl->r_no[2] = KNIFE_SET;
            pl->r_no[3] = 4;
        }
    } else if (pl->motion.seq_frame >= 10.0f) {
        pl->r_no[2] = KNIFE_SET;
        pl->r_no[3] = 4;
    }
    mot3.move(m3r.now);
    pl->motionMove();
}

/* Holds the knife ready. */
static void Knife_set(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Knife_set00, Knife_set01, Knife_set02, Knife_set03, Knife_set04,
    };

    tbl[pl->r_no[3]](pl);
    if (pl->r_no[3] != 4) {
        PlWepLockCtrl(pl, 0);
    }
    if (!joyLKamae()) {
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else if (pG->wep_no == WEP_LAUNCHER && joyKamae()) {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_READY, 2);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_KNIFE, KNIFE_DOWN, 0);
        }
    } else if (joyFireTrg() || joyFireOn()) {
        pl->r_no[2] = KNIFE_FIRE;
        pl->r_no[3] = 0;
    }
}

static void Knife_set00(cPlayer* pl)
{
    mot3.set(pl, WepCommonData(129), WepCommonData(131), WepCommonData(133), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    Knife_dispWeapon(pl, false);
    Knife_dispCase(pl, false);
    pl->setRightHand(11);
    pl->motionMove();
    pl->r_no[3] = 1;
}

static void Knife_set01(cPlayer* pl)
{
    pl->motionMove();
}

static void Knife_set02(cPlayer* pl)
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

static void Knife_set03(cPlayer* pl)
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

static void Knife_set04(cPlayer* pl)
{
    if (MotionMove(pl, NULL) || (Key.on & 0x10f)) {
        pl->r_no[3] = 0;
    }
}

/* Strikes. */
static void Knife_fire(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Knife_fire00, Knife_fire01,
    };

    tbl[pl->r_no[3]](pl);
    PlWepLockCtrl(pl, 0);
}

/* Where the point of the blade was in the frame before. */
static Vec Knife_point;

/* Checks along the blade, and at the start of a strike also on the way there from the last place. */
static void Knife_hitCheck(cPlayer* pl, int frame, u32 flag)
{
    float grip;
    float point;

    switch (pG->pl_type) {
    case 0:
    default:
        grip = 0.0f;
        point = 750.0f;
        break;
    case 2:
        grip = 500.0f;
        point = 900.0f;
        break;
    case 4:
        grip = 0.0f;
        point = 1200.0f;
        break;
    }

    Vec pos;
    Vec target;
    cParts* parts;

    if (pG->pl_type == 2) {
        parts = pl->getPartsPtr(9);
    } else {
        parts = pl->getPartsPtr(2);
    }
    pos.x = grip;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->mat, &pos, &pos);
    if (pG->pl_type == 2) {
        parts = pl->getPartsPtr(10);
    } else {
        parts = pl->getPartsPtr(9);
    }
    target.x = -point;
    target.y = 0.0f;
    target.z = 0.0f;
    PSMTXMultVec(parts->mat, &target, &target);

    Vec pos0;
    Vec target0;
    pos0 = pos;
    target0 = target;

    if (!(flag & 8)) {
        Vec step;

        PSVECSubtract(&target, &Knife_point, &step);
        PSVECScale(&step, &step, 0.1f);
        PSVECAdd(&Knife_point, &step, &Knife_point);
        PlWepHitCheck2(pl, &pos, &Knife_point, WEP_KNIFE, flag | 1, 6000.0f);
        PSVECAdd(&Knife_point, &step, &Knife_point);
        PlWepHitCheck2(pl, &pos, &Knife_point, WEP_KNIFE, flag | 1, 6000.0f);
        PSVECAdd(&Knife_point, &step, &Knife_point);
        PlWepHitCheck2(pl, &pos, &Knife_point, WEP_KNIFE, flag | 1, 6000.0f);
        PSVECAdd(&Knife_point, &step, &Knife_point);
        PlWepHitCheck2(pl, &pos, &Knife_point, WEP_KNIFE, flag | 1, 6000.0f);
    }
    flag &= ~8;
    Knife_point = target;
    PlWepHitCheck2(pl, &pos, &target, WEP_KNIFE, flag | 1, 6000.0f);
    pos.y += 200.0f;
    target.y += 400.0f;
    PlWepHitCheck2(pl, &pos, &target, WEP_KNIFE, flag | 1, 6000.0f);
    pos.y -= 300.0f;
    target.y -= 600.0f;
    PlWepHitCheck2(pl, &pos, &target, WEP_KNIFE, flag | 1, 6000.0f);
}

static void Knife_fire00(cPlayer* pl)
{
    mot3.set(pl, WepCommonData(130), WepCommonData(132), WepCommonData(134), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.move());
    MotionMove(pl, NULL);
    pl->waist->set(pl->work_f, 0.4f);
    EstSet(pl, 0xffffffff, NULL, NULL, 0, 43, 0, 10, NULL, NULL);
    pl->body->waistMove();
    pl->partsWorldCalc();
    pl->r_no[3] = 1;
}

static void Knife_fire01(cPlayer* pl)
{
    float start;
    float end;
    float strong_start;
    float strong_end;

    if (pG->pl_type == 2) {
        start = 7.0f;
        end = 12.0f;
        strong_start = 8.0f;
        strong_end = 10.0f;
    } else {
        start = 6.0f;
        end = 10.0f;
        strong_start = 7.0f;
        strong_end = 8.0f;
    }
    if (MotionCheckCrossFrame(&pl->motion, 3.0f)) {
        SndCall(1, 3, &pl->getPartsPtr(4)->world, 0, 0, NULL);
    }
    pl->motionMove();
    if (pl->motion.seq_frame >= start && pl->motion.seq_frame <= end) {
        u32 flag = pl->motion.seq_frame >= strong_start && pl->motion.seq_frame <= strong_end ? 0 : 4;
        if (pl->motion.seq_frame > start - 0.3f && pl->motion.seq_frame < start + 0.3f) {
            flag |= 8;
        }
        Knife_hitCheck(pl, (int)(pl->motion.seq_frame - start), flag);
    }
    if (MotionCheckCrossFrame(&pl->motion, start)) {
        Vec* pos = &pl->getPartsPtr(10)->world;
        float height;

        if (GetWaterHeight(*pos, &height) && pos->y < height + 100.0f) {
            if (pG->room_no == 0x10a || pG->room_no == 0x11a) {
                EstSet(pl, 0xffffffff, NULL, NULL, 1, 37, 0, 0, pl, NULL);
            } else {
                EstSet(pl, 0xffffffff, NULL, NULL, 3, 0, 0, 0, pl, NULL);
            }
            SndCall(1, 81, &pl->getPartsPtr(10)->world, 0, 0, NULL);
        }
    }
    if (pl->motion.seq_frame >= pl->motion.seq_max_frame - 2) {
        pl->r_no[2] = KNIFE_SET;
        pl->r_no[3] = 4;
    }
}

/* Puts the knife away. */
static void Knife_down(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Knife_down00, Knife_down01,
    };

    tbl[pl->r_no[3]](pl);
    pl->ang.y -= pl->waist->set(0.0f, 0.4f);
    STA_ON(STATUS_FLAG_06);
    pl->checkCtrl();
}

static void Knife_down00(cPlayer* pl)
{
    u32 data;
    u32 data2;
    u16 flag = 0;

    if (joyKamae() && pG->wep_no != WEP_LAUNCHER) {
        pl->wep->obj->setMode(1);
        data = pl->mot_tbl[87];
        data2 = pl->mot_tbl[88];
        pl->work0 = 1;
    } else if (dmMotCk()) {
        data = pl->mot_tbl[91];
        data2 = pl->mot_tbl[92];
        if (pG->pl_type == 2 && pG->wep_no == WEP_HK_SNIPER) {
            flag = 0x100;
        }
        pl->work0 = 0;
    } else {
        data = WepCommonData(135);
        data2 = 0;
        pl->work0 = 0;
    }
    if (data == 0) {
        Knife_dispCase(pl, true);
        pl->setRightHand(1);
        Knife_dispWeapon(pl, true);
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
    } else {
        if (pG->wep_no == WEP_MINE && pG->wep_type == 0) {
            flag = 0x100;
        }
        if (pG->wep_no == WEP_LASER) {
            flag = 0x100;
        }
        pl->cModel::motionSet(data, 5, 0, flag, data2);
        pl->motionMove();
        pl->r_no[3] = 1;
    }
}

static void Knife_down01(cPlayer* pl)
{
    if (MotionCheckCrossFrame(&pl->motion, 4.0f)) {
        Knife_dispCase(pl, true);
        pl->setRightHand(1);
        Knife_dispWeapon(pl, true);
    }
    if (MotionCheckCrossFrame(&pl->motion, 15.0f)) {
        if (pG->wep_no == WEP_LAUNCHER && pG->wep_type == 2) {
            getLauncher(pl)->grip(false);
        }
    }
    if (pl->motionMove()) {
        if (pl->work0 != 0) {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);

            cPlWep* wep = pl->wep;
            wep->aim_x = 0.0f;
            m3r.init(wep->aim_x);
            pl->work1 = 0;
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
        }
    } else if ((Key.on & 0x10f) || (pl->work0 != 0 && !joyKamae()) ||
               (pl->work0 == 0 && joyKamae())) {
        Knife_dispCase(pl, true);
        pl->setRightHand(1);
        Knife_dispWeapon(pl, true);
        if (pG->wep_no == WEP_LAUNCHER && pG->wep_type == 2) {
            getLauncher(pl)->grip(false);
        }
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
    }
}

/* Shows or hides the weapon in the other hand; some hang on the second model. */
static void Knife_dispWeapon(cPlayer* pl, bool disp)
{
    switch (pG->wep_no) {
    case WEP_LAUNCHER:
        break;
    default:
        pl->wep->obj->setDisp(1, disp);
        break;
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        pl->wep->obj2->setDisp(1, disp);
        break;
    }
}
