#include "pl_event.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "espgen42.h"
#include "est.h"
#include "global.h"
#include "item.h"
#include "math.h"
#include "motion.h"
#include "new.h"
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

static void Event_motion(cPlayer* pl);
static void Event_walk(cPlayer* pl);
static void Event_foot(cPlayer* pl);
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
static void Knife_fire00(cPlayer* pl);
static void Knife_fire01(cPlayer* pl);
static void Knife_down(cPlayer* pl);
static void Knife_down00(cPlayer* pl);
static void Knife_down01(cPlayer* pl);
static void setWepDisp(cPlayer* pl, bool on);

/* Is the rocket launcher that needs both hands his weapon? */
#define IS_LAUNCHER() (pG->field_0x7ee2 == 13 && pG->field_0x7ee3 == 2)

inline cObjLauncher* getLauncher(cPlayer* pl)
{
    return (cObjLauncher*)pl->field_0x958->field_0x34;
}

/* The player in a scene of the game */
void Pl_R0_Event(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = { Event_motion, Event_walk, Event_foot };

    tbl[pl->r_no[1]](pl);
}

static void Event_motion(cPlayer* pl)
{
    if (pl->r_no[2] == 0) {
        pl->r_no[2] = 1;
    }
    if (pl->motionMove() && pl->field_0x520 & 0x100) {
        pl->field_0x520 &= ~0x100;
        pl->setRno(0, 0, 0, 0);
    }
}

/* Turns to a place and walks there. */
static void Event_walk(cPlayer* pl)
{
    float turn;

    switch (pl->r_no[2]) {
    case 0:
        turn = Muku(&pl->pos, &pl->field_0x500, pl->ang.y, 2.0f * PI);
        if (ABSF(turn) > PI / 3) {
            pl->cModel::motionSet(pl->field_0x528[2], 5, 0, 4, 0);
            pl->r_no[2] = 1;
        } else {
            pl->cModel::motionSet(pl->field_0x528[2], 5, 0, 5, 0);
            pl->r_no[2] = 2;
        }
        break;
    case 1:
        turn = Muku(&pl->pos, &pl->field_0x500, pl->ang.y, pl->field_0x4f0);
        pl->ang.y += turn;
        if (ABSF(turn) < pl->field_0x4f0 * 0.5f) {
            pl->cModel::motionSet(pl->field_0x528[2], 5, 0, 5, 0);
            pl->r_no[2] = 2;
        }
        break;
    case 2:
        pl->ang.y += Muku(&pl->pos, &pl->field_0x500, pl->ang.y, pl->field_0x4f0);
        if (GetDistance(&pl->pos, &pl->field_0x500) < 10000.0f) {
            pl->cModel::motionSet(pl->field_0x528[0], 5, 0, 1, 0);
            pl->field_0x4d0 = 1;
            pl->r_no[2] = 3;
        }
        break;
    }
    pl->motionMove();
}

static void Event_foot(cPlayer* pl)
{
    switch (pl->r_no[2]) {
    case 0:
        if (pl->motionMove()) {
            pl->r_no[2] = 2;
        }
        break;
    case 2:
        pl->setFootwork();
        pl->motionMove();
        pl->r_no[2] = 3;
    case 3:
        pl->motionMove();
        break;
    }
}

void PlKnifeMove(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = { Knife_ready, Knife_set, Knife_fire, Knife_down };

    tbl[pl->r_no[2]](pl);
    pl->field_0x958->lockMove();
    pl->checkXbutton();
}

/* Draws the knife. */
static void Knife_ready(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = { Knife_ready00, Knife_ready01 };

    pl->field_0x4d0 = 0;
    if (pl->r_no[3] == 100) {
        pl->r_no[3] = 0;
        pl->field_0x4d0 = 1;
    }
    if ((int)(Key.on & 1)) {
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
        setWepDisp(pl, true);
        cModelInfo* info = pl->body->knife;
        if (IsValidAdr(info)) {
            info->be_flag &= ~8;
        }
        pl->setRightHand(1);
        if (pl->field_0x524 & 0x40) {
            pl->setRno(0, 0x11, 0, 0);
        } else {
            pl->setRno(0, 0, 0, 0);
        }
    } else if (pl->field_0x62c) {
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
    u32 mot;
    u32 seq;

    pl->field_0x958->field_0x2c = 0.0f;
    float pitch = CamCtrl.getCameraPitch();
    if (pitch > 0.0f) {
        pitch *= 2.0f;
    }
    pl->field_0x958->field_0x28 = pitch;
    pitch *= 2.0f / PI;
    m3r.init(pitch);
    m3r.setKeep(0.0f);
    pl->field_0x4f0 = 0.0f;
    pl->neck->init(0, 0, 0);
    if (IS_LAUNCHER()) {
        mot = pl->field_0x528[89];
        seq = pl->field_0x528[90];
    } else if (ItemMgr.bulletNum() && Key.on & 0x10 && pG->field_0x7ee2 == 13) {
        mot = pl->field_0x528[85];
        seq = pl->field_0x528[86];
    } else {
        mot = PlData(35);
        seq = PlData(36);
    }
    mot3.set(pl, mot, mot, mot, seq, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    pl->motionMove();
    lockCtr = 0;
    pl->r_no[3] = 1;
}

static void Knife_ready01(cPlayer* pl)
{
    if (MotionCheckCrossFrame(&pl->motion, 4.0f)) {
        setWepDisp(pl, false);
        cModelInfo* info = pl->body->knife;
        if (IsValidAdr(info)) {
            info->be_flag |= 8;
        }
        pl->setRightHand(11);
    }
    if (IS_LAUNCHER()) {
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
    static void (*tbl[])(cPlayer*) = { Knife_set00, Knife_set01, Knife_set02, Knife_set03, Knife_set04 };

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
            pl->setRno(0, 0xB, 3, 0);
        }
    } else if (joyFireTrg() || joyFireOn()) {
        pl->r_no[2] = 2;
        pl->r_no[3] = 0;
    }
}

static void Knife_set00(cPlayer* pl)
{
    mot3.set(pl, PlData(129), PlData(131), PlData(133), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    setWepDisp(pl, false);
    cModelInfo* info = pl->body->knife;
    if (IsValidAdr(info)) {
        info->be_flag |= 8;
    }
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
    if (MotionMove(pl, NULL) || Key.on & 0x10F) {
        pl->r_no[3] = 0;
    }
}

/* Cuts with the knife. */
static void Knife_fire(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = { Knife_fire00, Knife_fire01 };

    tbl[pl->r_no[3]](pl);
    PlWepLockCtrl(pl, 0);
}

/* What the blade hits in this frame of the cut. `flag` 8 = the first frame: there is no place before it. */
static void Knife_hit(cPlayer* pl, int frame, u32 flag)
{
    static Vec knife_pos;
    float start;
    float length;
    cParts* p;
    Vec from;
    Vec to;
    Vec from0;
    Vec to0;

    switch (pG->field_0x7eea) {
    case 0:
    default:
        start = 0.0f;
        length = 750.0f;
        break;
    case 2:
        start = 500.0f;
        length = 900.0f;
        break;
    case 4:
        start = 0.0f;
        length = 1200.0f;
        break;
    }
    if (pG->field_0x7eea == 2) {
        p = pl->getPartsPtr(9);
    } else {
        p = pl->getPartsPtr(2);
    }
    from.x = start;
    from.y = 0.0f;
    from.z = 0.0f;
    PSMTXMultVec(p->field_0x10, &from, &from);
    if (pG->field_0x7eea == 2) {
        p = pl->getPartsPtr(10);
    } else {
        p = pl->getPartsPtr(9);
    }
    to.x = -length;
    to.y = 0.0f;
    to.z = 0.0f;
    PSMTXMultVec(p->field_0x10, &to, &to);
    from0 = from;
    to0 = to;
    if (!(flag & 8)) {
        Vec step;

        PSVECSubtract(&to, &knife_pos, &step);
        PSVECScale(&step, &step, 0.1f);
        PSVECAdd(&knife_pos, &step, &knife_pos);
        PlWepHitCheck2(pl, &from, &knife_pos, 0x10, flag | 1, 6000.0f);
        PSVECAdd(&knife_pos, &step, &knife_pos);
        PlWepHitCheck2(pl, &from, &knife_pos, 0x10, flag | 1, 6000.0f);
        PSVECAdd(&knife_pos, &step, &knife_pos);
        PlWepHitCheck2(pl, &from, &knife_pos, 0x10, flag | 1, 6000.0f);
        PSVECAdd(&knife_pos, &step, &knife_pos);
        PlWepHitCheck2(pl, &from, &knife_pos, 0x10, flag | 1, 6000.0f);
    }
    flag &= ~8;
    knife_pos = to;
    PlWepHitCheck2(pl, &from, &to, 0x10, flag | 1, 6000.0f);
    from.y += 200.0f;
    to.y += 400.0f;
    PlWepHitCheck2(pl, &from, &to, 0x10, flag | 1, 6000.0f);
    from.y -= 300.0f;
    to.y -= 600.0f;
    PlWepHitCheck2(pl, &from, &to, 0x10, flag | 1, 6000.0f);
}

static void Knife_fire00(cPlayer* pl)
{
    mot3.set(pl, PlData(130), PlData(132), PlData(134), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.move());
    MotionMove(pl, NULL);
    pl->waist->set(pl->field_0x4f0, 0.4f);
    EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0, 0x2B, 0, 10, NULL, NULL);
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
    float water;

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
        Knife_hit(pl, (int)(pl->motion.field_0xd4 - start), flag);
    }
    if (MotionCheckCrossFrame(&pl->motion, start)) {
        Vec* pos = &pl->getPartsPtr(10)->world;

        if (GetWaterHeight(*pos, &water) && pos->y < water + 100.0f) {
            if (pG->room_no == 0x10A || pG->room_no == 0x11A) {
                EstSet(pl, 0xFFFFFFFF, NULL, NULL, 1, 0x25, 0, 0, pl, NULL);
            } else {
                EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 0, 0, 0, pl, NULL);
            }
            SndCall(1, 0x51, &pl->getPartsPtr(10)->world, 0, 0, NULL);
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
    static void (*tbl[])(cPlayer*) = { Knife_down00, Knife_down01 };

    tbl[pl->r_no[3]](pl);
    pl->ang.y -= pl->waist->set(0.0f, 0.4f);
    STA_ON(STATUS_FLAG_06);
    pl->checkCtrl();
}

static void Knife_down00(cPlayer* pl)
{
    u32 mot;
    u32 seq;
    u16 flag = 0;

    if (joyKamae() && pG->field_0x7ee2 != 13) {
        pl->field_0x958->field_0x34->setMode(1);
        mot = pl->field_0x528[87];
        seq = pl->field_0x528[88];
        pl->field_0x4d0 = 1;
    } else if (dmMotCk()) {
        mot = pl->field_0x528[91];
        seq = pl->field_0x528[92];
        if (pG->field_0x7eea == 2 && pG->field_0x7ee2 == 10) {
            flag = 0x100;
        }
        pl->field_0x4d0 = 0;
    } else {
        mot = PlData(135);
        seq = 0;
        pl->field_0x4d0 = 0;
    }
    if (mot == 0) {
        cModelInfo* info = pl->body->knife;
        if (IsValidAdr(info)) {
            info->be_flag &= ~8;
        }
        pl->setRightHand(1);
        setWepDisp(pl, true);
        pl->setRno(0, 0, 0, 0);
    } else {
        if (pG->field_0x7ee2 == 14 && pG->field_0x7ee3 == 0) {
            flag = 0x100;
        }
        if (pG->field_0x7ee2 == 46) {
            flag = 0x100;
        }
        pl->cModel::motionSet(mot, 5, 0, flag, seq);
        pl->motionMove();
        pl->r_no[3] = 1;
    }
}

static void Knife_down01(cPlayer* pl)
{
    if (MotionCheckCrossFrame(&pl->motion, 4.0f)) {
        cModelInfo* info = pl->body->knife;
        if (IsValidAdr(info)) {
            info->be_flag &= ~8;
        }
        pl->setRightHand(1);
        setWepDisp(pl, true);
    }
    if (MotionCheckCrossFrame(&pl->motion, 15.0f) && IS_LAUNCHER()) {
        getLauncher(pl)->grip(false);
    }
    if (pl->motionMove()) {
        if (pl->field_0x4d0) {
            cPlWep* wep;

            pl->setRno(0, 6, 1, 0);
            wep = pl->field_0x958;
            wep->field_0x28 = 0.0f;
            m3r.init(wep->field_0x28);
            pl->field_0x4d4 = 0;
        } else {
            pl->setRno(0, 0, 0, 0);
        }
    } else if (Key.on & 0x10F || (pl->field_0x4d0 && !joyKamae()) || (pl->field_0x4d0 == 0 && joyKamae())) {
        cModelInfo* info = pl->body->knife;
        if (IsValidAdr(info)) {
            info->be_flag &= ~8;
        }
        pl->setRightHand(1);
        setWepDisp(pl, true);
        if (IS_LAUNCHER()) {
            getLauncher(pl)->grip(false);
        }
        pl->setRno(0, 0, 0, 0);
    }
}

/* Shows or hides the weapon in his hand. */
static void setWepDisp(cPlayer* pl, bool on)
{
    switch (pG->field_0x7ee2) {
    default:
        pl->field_0x958->field_0x34->setDisp(1, on);
        break;
    case 19:
    case 22:
    case 23:
    case 25:
    case 31:
    case 32:
        pl->field_0x958->field_0x38->setDisp(1, on);
        break;
    case 13:
        break;
    }
}
