/* What the player does with a grenade or an egg in the hand: lifts the arm, throws. */
#include "new.h"
#include "weapon.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "est.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "obj_subwep.h"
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

static void Grenade_ready(cPlayer* pl);
static void Grenade_ready00(cPlayer* pl);
static void Grenade_ready01(cPlayer* pl);
static void Grenade_ready02(cPlayer* pl);
static void Grenade_ready03(cPlayer* pl);
static void Grenade_set(cPlayer* pl);
static void Grenade_set00(cPlayer* pl);
static void Grenade_set01(cPlayer* pl);
static void Grenade_set02(cPlayer* pl);
static void Grenade_set03(cPlayer* pl);
static void Grenade_set04(cPlayer* pl);
static void Grenade_fire(cPlayer* pl);
static void Grenade_fire00(cPlayer* pl);
static void Grenade_fire01(cPlayer* pl);
static void Grenade_down(cPlayer* pl);
static void Grenade_next(cPlayer* pl);
static void Grenade_take(cPlayer* pl);
static void Grenade_throw(cPlayer* pl);

static void (*Grenade_tbl[])(cPlayer*) = {
    Grenade_ready, Grenade_set, Grenade_fire, Grenade_down, NULL, Grenade_next,
};

void PlGrenadeMove(cPlayer* pl)
{
    pl->wep->lockMove();
    Grenade_tbl[pl->r_no[2]](pl);
}

/* Lifts the arm to throw. */
static void Grenade_ready(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Grenade_ready00, Grenade_ready01, Grenade_ready02, Grenade_ready03,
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
    if (!joyKamae() && pl->r_no[3] != 3) {
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
        }
    }
    if (pl->lock_em != NULL) {
        CamCtrlShoulderSetAim(pl->lock_em->pos);
    } else {
        Vec target = { 0.0f, 1000.0f, 10000.0f };
        Vec cross;

        PSMTXMultVec(pl->mat, &target, &target);
        SatMgr.hitCheck(pl->getPartsPtr(0)->world, target, &cross, NULL, 0, 0);
        CamCtrlShoulderSetAim(cross);
    }
}

static void Grenade_ready00(cPlayer* pl)
{
    pl->work1 = 0;
    pl->wep->aim_y = 0.0f;
    pl->wep->turn = CamCtrl.getCameraDirection();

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
    pl->wep->lockInit();
    mot3.set(pl, WepData(15), WepData(15), WepData(15), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    m3r.init(0.0f);
    m3r.setKeep(0.0f);
    SndCall(1, 40, &pl->parts->world, 0, 0, NULL);
    lockCtr = 0;
    pl->r_no[3] = 1;
}

static void Grenade_ready01(cPlayer* pl)
{
    if (pl->motion.seq_frame < 4.0f) {
        float turn = pl->wep->turn / (4.0f - pl->motion.seq_frame);
        pl->ang.y += turn;
        pl->wep->turn -= turn;
    }
    pl->motionMove();
    if (pl->motion.seq_frame >= 4.0f) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 4);
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
}

static void Grenade_ready02(cPlayer* pl)
{
    MotionMove(pl, NULL);
    if (pl->motion.seq_frame >= 4.0f) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 4);
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
}

/* The place to throw from, and where to. */
static Vec Grenade_pos;
static Vec Grenade_target;

/* How far up the way from one place to the other goes. */
inline float getPitch(Vec* from, Vec* to)
{
    float dist = GetDistance3(from, to);
    return Vu0Atan2f(to->y - from->y, dist);
}

static void Grenade_ready03(cPlayer* pl)
{
    if (MotionMove(pl, NULL)) {
        SndCall(5, 0, &pl->getPartsPtr(20)->world, 0, 0, NULL);
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
    }
    pl->ang.y += Muku(&pl->pos, &Grenade_target, pl->ang.y, PI / 8.0f);
    pl->pos.x = pl->pos.x * 0.6f + Grenade_pos.x * 0.4f;
    pl->pos.z = pl->pos.z * 0.6f + Grenade_pos.z * 0.4f;

    float turn = getPitch(&Grenade_pos, &Grenade_target);
    float ratio = m3r.now;
    turn = turn / (PI / 4.0f) - ratio;
    if (turn > 0.05f) {
        turn = 0.05f;
    }
    if (turn < -0.05f) {
        turn = -0.05f;
    }
    m3r.set(turn + m3r.target);
    m3r.limit(-1.0f, 1.0f);
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
}

/* Aims. */
static void Grenade_set(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Grenade_set00, Grenade_set01, Grenade_set02, Grenade_set03, Grenade_set04,
    };

    tbl[pl->r_no[3]](pl);
    PlWepLockCtrl(pl, 0);
    if (lockCtr != 0) {
        lockCtr--;
    }
    if (!joyKamae()) {
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_DOWN, 0);
        }
    } else if ((joyFireTrg() || joyFireOn()) && ItemMgr.bulletNum() != 0) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_FIRE, 0);
    }
}

/* Draws the way a grenade would fly. */
void dispTrack(cPlayer* pl, float ratio)
{
    static Vec rise = { RAD(-15.0f), 0.0f, 0.0f };

    cParts* parts = pl->getPartsPtr(2);
    Vec pos = { 200.0f, 500.0f, 300.0f };
    PSMTXMultVec(parts->mat, &pos, &pos);

    Vec speed = { 0.0f, 100.0f * 0.3f, 945.0f * 0.3f };
    Vec rot;
    if (ratio > 0.1f) {
        PSVECScale(&speed, &speed, ratio + 1.0f);
    } else if (ratio < -0.2f) {
        PSVECScale(&speed, &speed, ratio * 0.4f + 1.0f);
    } else {
        RotVector(&speed, &rise, &speed);
    }
    rot.y = rot.z = 0.0f;
    rot.x = ratio * -(PI / 4.0f);
    RotVector(&speed, &rot, &speed);
    PSMTXMultVecSR(pl->mat, &speed, &speed);
    for (u32 i = 0; i < 50; i++) {
        EstSet(NULL, 0xffffffff, &pos, NULL, 0u, 78, 0, 0, NULL, NULL);
        PSVECAdd(&pos, &speed, &pos);
        speed.y -= 20.0f;
    }
}

static void Grenade_set00(cPlayer* pl)
{
    mot3.set(pl, WepData(17), WepData(20), WepData(23), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    pl->motionMove();
    pl->r_no[3] = 1;
}

static void Grenade_set01(cPlayer* pl)
{
    pl->motionMove();
}

static void Grenade_set02(cPlayer* pl)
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

static void Grenade_set03(cPlayer* pl)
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

static void Grenade_set04(cPlayer* pl)
{
    if (MotionMove(pl, NULL)) {
        pl->r_no[3] = 0;
    }
}

/* Throws. */
static void Grenade_fire(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Grenade_fire00, Grenade_fire01,
    };

    tbl[pl->r_no[3]](pl);
    if (joyKamae()) {
        PlWepLockCtrl(pl, 0);
    }
}

/* With the last one the hand does not take another. */
static void Grenade_fire00(cPlayer* pl)
{
    if (ItemMgr.bulletNum() > 1) {
        mot3.set(pl, WepData(18), WepData(21), WepData(24), 0, 3, cMot3::MODE_0, 4, 0);
        pl->work4 = 0;
    } else {
        mot3.set(pl, WepData(19), WepData(22), WepData(25), 0, 3, cMot3::MODE_0, 4, 0);
        pl->work4 = 1;
    }
    mot3.move(m3r.now);
    MotionMove(pl, NULL);
    SndCall(1, 1, &pl->parts->world, 0, 0, NULL);
    mot3.move(m3r.move());
    pl->waist->set(pl->work_f, 0.4f);
    pl->r_no[3] = 1;
}

static void Grenade_fire01(cPlayer* pl)
{
    pl->motionMove();
    if (MotionCheckCrossFrame(&pl->motion, 5.0f)) {
        Grenade_throw(pl);
        if (ItemMgr.bulletNum() != 0) {
            if (pl->wep->obj2 != NULL) {
                pl->wep->obj2->setDisp(1, false);
            }
        } else {
            if (pl->wep->obj2 != NULL) {
                pl->wep->obj2->setDisp(0, false);
            }
        }
    }
    if (pl->work4 == 0) {
        if (pl->motion.seq_frame > 24.7f && pl->motion.seq_frame < 25.3f) {
            Grenade_take(pl);
            SndCall(1, 0, &pl->parts->world, 0, 0, NULL);
        }
        if (pl->motion.seq_frame >= 30.0f) {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 4);
        }
    } else if (pl->motion.seq_frame >= 15.0f) {
        pl->setRightHand(1);
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_STAND, 2, 0);
        }
    }
}

/* Lowers the arm. */
static void Grenade_down(cPlayer* pl)
{
    if (dmMotCk()) {
        MotionSetCore(pl, &pl->motion, (void*)WepData(16), NULL, 3, 5, 0);
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 2, 0);
    } else {
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 1);
        pl->mot_hokan = 15;
        pl->mot_frame = 0;
    }
    pl->motionMove();
    pl->ang.y -= pl->waist->set(0.0f, 0.4f);
}

/* Turns to the next enemy. */
static void Grenade_next(cPlayer* pl)
{
    cEm* em = pl->lock_em;

    switch (pl->r_no[3]) {
    case 0:
        pl->work0 = 0;
        pl->work1 = 0;
        pl->r_no[3] = 1;
    case 1:
        if (GetDistance3(&pl->pos, &em->pos) > 200.0f) {
            pl->ang.y += Muku(&pl->pos, &em->pos, pl->ang.y, PI / 10.0f);
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        }
        pl->work_f = 0.0f;
        pl->waist->set(pl->work_f, 0.4f);
        pl->body->waistMove();
        pl->motionMove();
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
    } else if (!joyKamae()) {
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
        }
    }
}

/* Takes the next grenade into the hand; the last one no longer hangs at the belt. */
static void Grenade_take(cPlayer* pl)
{
    if (pl->wep->obj2 != NULL) {
        pl->wep->obj2->setDisp(1, true);
        if (ItemMgr.bulletNum() == 1) {
            pl->wep->obj->setDisp(0, false);
        }
    }
}

/* Lets the grenade fly. */
static void Grenade_throw(cPlayer* pl)
{
    u32 id;

    switch (pG->wep_no) {
    case WEP_HAND_GRE:
    default:
        id = 0x1a;
        break;
    case WEP_GRE_FIRE:
        id = 0x29;
        break;
    case WEP_GRE_LIGHT:
    case WEP_KLAUSER_GRE_LIGHT:
        id = 0x2a;
        break;
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        id = 0x3a;
        break;
    }

    cSubWep* wep = (cSubWep*)ObjMgr.createBack(id);
    if (wep != NULL) {
        switch (pG->wep_no) {
        case WEP_HAND_GRE:
            wep->type = 0;
            break;
        case WEP_GRE_FIRE:
            wep->type = 1;
            break;
        case WEP_GRE_LIGHT:
            wep->type = 2;
            break;
        case WEP_EGG:
            wep->type = 3;
            break;
        case WEP_EGG_BROWN:
            wep->type = 4;
            break;
        case WEP_EGG_GOLD:
            wep->type = 5;
            break;
        }

        float pitch = m3r.now;
        Vec ang;
        ang = pl->ang;
        ang.y += pl->work_f;
        wep->init(&ang, pitch);
        ItemMgr.trigger();
    }
}
