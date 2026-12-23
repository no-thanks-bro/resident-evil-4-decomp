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

static void (*Knife_tbl[])(cPlayer*) = {
    Knife_ready, Knife_set, Knife_fire, Knife_down,
};

inline cObjLauncher* getLauncher(cPlayer* pl)
{
    return (cObjLauncher*)pl->field_0x958->field_0x34;
}

/* The knife in its case is a part of the body's model. */
inline void Knife_dispCase(cPlayer* pl, bool disp)
{
    cModelInfo* info = pl->body->knife;
    if (IsValidAdr(info)) {
        if (disp) {
            info->be_flag &= ~8;
        } else {
            info->be_flag |= 8;
        }
    }
}

void PlKnifeMove(cPlayer* pl)
{
    Knife_tbl[pl->r_no[2]](pl);
    pl->field_0x958->lockMove();
    pl->checkXbutton();
}

/* Draws the knife. */
static void Knife_ready(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Knife_ready00, Knife_ready01,
    };

    pl->field_0x4d0 = 0;
    if (pl->r_no[3] == 100) {
        pl->r_no[3] = 0;
        pl->field_0x4d0 = 1;
    }
    if (Key.on & 1) {
        if (pl->field_0x958->field_0x24 != 0) {
            pl->field_0x958->field_0x24 = 0;
        }
    } else if (Key.on & 2) {
        if (pl->field_0x958->field_0x24 != 2) {
            pl->field_0x958->field_0x24 = 2;
        }
    } else {
        if (pl->field_0x958->field_0x24 != 1) {
            pl->field_0x958->field_0x24 = 1;
        }
    }
    tbl[pl->r_no[3]](pl);
    if (!joyLKamae() && pl->r_no[2] == 0 && pl->r_no[3] != 3) {
        Knife_dispWeapon(pl, true);
        Knife_dispCase(pl, true);
        pl->setRightHand(1);
        if (pl->field_0x524 & 0x40) {
            pl->setRno(0, 0x11, 0, 0);
        } else {
            pl->setRno(0, 0, 0, 0);
        }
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

static void Knife_ready00(cPlayer* pl)
{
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
    pl->neck->init(0, 0, 0);

    u32 data;
    u32 data2;
    if (pG->field_0x7ee2 == 13 && pG->field_0x7ee3 == 2) {
        data = pl->field_0x528[89];
        data2 = pl->field_0x528[90];
    } else if (ItemMgr.bulletNum() && (Key.on & 0x10) && pG->field_0x7ee2 == 13) {
        data = pl->field_0x528[85];
        data2 = pl->field_0x528[86];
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
    if (pG->field_0x7ee2 == 13 && pG->field_0x7ee3 == 2) {
        if (MotionCheckCrossFrame(&pl->motion, 10.0f)) {
            getLauncher(pl)->gripBack();
            pl->r_no[2] = 1;
            pl->r_no[3] = 4;
        }
    } else if (pl->motion.field_0xd4 >= 10.0f) {
        pl->r_no[2] = 1;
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
        if (pl->field_0x524 & 0x40) {
            pl->setRno(0, 0x11, 0, 0);
        } else if (pG->field_0x7ee2 == 13 && joyKamae()) {
            pl->setRno(0, 6, 0, 2);
        } else {
            pl->setRno(0, 11, 3, 0);
        }
    } else if (joyFireTrg() || joyFireOn()) {
        pl->r_no[2] = 2;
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
    if (pl->motion.field_0xd4 > 9.7f && pl->motion.field_0xd4 < 10.3f) {
        SndCall(5, 0, &pl->getPartsPtr(20)->world, 0, 0, NULL);
    }
    if (pl->motion.field_0xd4 > 22.7f && pl->motion.field_0xd4 < 23.3f) {
        SndCall(5, 1, &pl->getPartsPtr(24)->world, 0, 0, NULL);
    }
}

static void Knife_set03(cPlayer* pl)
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

    switch (pG->field_0x7eea) {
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

    if (pG->field_0x7eea == 2) {
        parts = pl->getPartsPtr(9);
    } else {
        parts = pl->getPartsPtr(2);
    }
    pos.x = grip;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    if (pG->field_0x7eea == 2) {
        parts = pl->getPartsPtr(10);
    } else {
        parts = pl->getPartsPtr(9);
    }
    target.x = -point;
    target.y = 0.0f;
    target.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &target, &target);

    Vec pos0;
    Vec target0;
    pos0 = pos;
    target0 = target;

    if (!(flag & 8)) {
        Vec step;

        PSVECSubtract(&target, &Knife_point, &step);
        PSVECScale(&step, &step, 0.1f);
        PSVECAdd(&Knife_point, &step, &Knife_point);
        PlWepHitCheck2(pl, &pos, &Knife_point, 16, flag | 1, 6000.0f);
        PSVECAdd(&Knife_point, &step, &Knife_point);
        PlWepHitCheck2(pl, &pos, &Knife_point, 16, flag | 1, 6000.0f);
        PSVECAdd(&Knife_point, &step, &Knife_point);
        PlWepHitCheck2(pl, &pos, &Knife_point, 16, flag | 1, 6000.0f);
        PSVECAdd(&Knife_point, &step, &Knife_point);
        PlWepHitCheck2(pl, &pos, &Knife_point, 16, flag | 1, 6000.0f);
    }
    flag &= ~8;
    Knife_point = target;
    PlWepHitCheck2(pl, &pos, &target, 16, flag | 1, 6000.0f);
    pos.y += 200.0f;
    target.y += 400.0f;
    PlWepHitCheck2(pl, &pos, &target, 16, flag | 1, 6000.0f);
    pos.y -= 300.0f;
    target.y -= 600.0f;
    PlWepHitCheck2(pl, &pos, &target, 16, flag | 1, 6000.0f);
}

static void Knife_fire00(cPlayer* pl)
{
    mot3.set(pl, WepCommonData(130), WepCommonData(132), WepCommonData(134), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.move());
    MotionMove(pl, NULL);
    pl->waist->set(pl->field_0x4f0, 0.4f);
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

    if (pG->field_0x7eea == 2) {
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
    if (pl->motion.field_0xd4 >= start && pl->motion.field_0xd4 <= end) {
        u32 flag = pl->motion.field_0xd4 >= strong_start && pl->motion.field_0xd4 <= strong_end ? 0 : 4;
        if (pl->motion.field_0xd4 > start - 0.3f && pl->motion.field_0xd4 < start + 0.3f) {
            flag |= 8;
        }
        Knife_hitCheck(pl, (int)(pl->motion.field_0xd4 - start), flag);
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
    if (pl->motion.field_0xd4 >= pl->motion.field_0xdc - 2) {
        pl->r_no[2] = 1;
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

    if (joyKamae() && pG->field_0x7ee2 != 13) {
        pl->field_0x958->field_0x34->setMode(1);
        data = pl->field_0x528[87];
        data2 = pl->field_0x528[88];
        pl->field_0x4d0 = 1;
    } else if (dmMotCk()) {
        data = pl->field_0x528[91];
        data2 = pl->field_0x528[92];
        if (pG->field_0x7eea == 2 && pG->field_0x7ee2 == 10) {
            flag = 0x100;
        }
        pl->field_0x4d0 = 0;
    } else {
        data = WepCommonData(135);
        data2 = 0;
        pl->field_0x4d0 = 0;
    }
    if (data == 0) {
        Knife_dispCase(pl, true);
        pl->setRightHand(1);
        Knife_dispWeapon(pl, true);
        pl->setRno(0, 0, 0, 0);
    } else {
        if (pG->field_0x7ee2 == 14 && pG->field_0x7ee3 == 0) {
            flag = 0x100;
        }
        if (pG->field_0x7ee2 == 46) {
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
        if (pG->field_0x7ee2 == 13 && pG->field_0x7ee3 == 2) {
            getLauncher(pl)->grip(false);
        }
    }
    if (pl->motionMove()) {
        if (pl->field_0x4d0 != 0) {
            pl->setRno(0, 6, 1, 0);

            cPlWep* wep = pl->field_0x958;
            wep->field_0x28 = 0.0f;
            m3r.init(wep->field_0x28);
            pl->field_0x4d4 = 0;
        } else {
            pl->setRno(0, 0, 0, 0);
        }
    } else if ((Key.on & 0x10f) || (pl->field_0x4d0 != 0 && !joyKamae()) ||
               (pl->field_0x4d0 == 0 && joyKamae())) {
        Knife_dispCase(pl, true);
        pl->setRightHand(1);
        Knife_dispWeapon(pl, true);
        if (pG->field_0x7ee2 == 13 && pG->field_0x7ee3 == 2) {
            getLauncher(pl)->grip(false);
        }
        pl->setRno(0, 0, 0, 0);
    }
}

/* Shows or hides the weapon in the other hand; some hang on the second model. */
static void Knife_dispWeapon(cPlayer* pl, bool disp)
{
    switch (pG->field_0x7ee2) {
    case 13:
        break;
    default:
        pl->field_0x958->field_0x34->setDisp(1, disp);
        break;
    case 19:
    case 22:
    case 23:
    case 25:
    case 31:
    case 32:
        pl->field_0x958->field_0x38->setDisp(1, disp);
        break;
    }
}
