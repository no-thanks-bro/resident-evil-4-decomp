/* What the player does with a shotgun in the hand. */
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
    pl->wep->lockMove();
    if (pl->wep->field_0x23) {
        pl->wep->field_0x23--;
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
        pl->motion.seq_speed = 1.0f;
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
        }
    } else if (pl->keyReload() && pl->wep->obj->reloadable()) {
        pl->motion.seq_speed = 1.0f;
        pl->wep->reload_flag |= 1;
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_RELOAD, 0);
        pl->work0 = 1;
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

/* How many frames the motion before is blended in. */
inline char Shotgun_blend(cPlayer* pl)
{
    if (!(pl->pl_flag & 0x40)) {
        return 5;
    }
    return 4;
}

static void Shotgun_ready00(cPlayer* pl)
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
    pl->wep->lockInit();
    mot3.set(pl, WepData(24), WepData(24), WepData(24), 0, 3, cMot3::MODE_0, Shotgun_blend(pl), 0);
    if (pG->wep_no == WEP_STRIKER) {
        pl->motion.seq_speed = 1.4f;
    }
    mot3.move(m3r.now);
    pl->r_no[3] = 1;
}

static void Shotgun_ready01(cPlayer* pl)
{
    if (pl->motion.seq_frame >= 5.0f) {
        PlWepLockCtrl(pl, 0);
    }
    if (pl->motion.seq_frame > 1.7f && pl->motion.seq_frame < 2.3f) {
        u16 se = 0x28;
        if (pl->work2 == 1) {
            se = 0x29;
        }
        SndCall(1, se, &pl->getPartsPtr(0)->world, 0, 0, NULL);
    }
    if (pl->motion.seq_frame < 4.0f) {
        float turn = pl->wep->turn / (4.0f - pl->motion.seq_frame);
        pl->ang.y += turn;
        pl->wep->turn -= turn;
    }
    pl->motionMove();

    float end = pG->wep_no == WEP_STRIKER ? 8.0f : 10.0f;
    if (pl->motion.seq_frame >= end) {
        pl->motion.seq_speed = 1.0f;
        SndCall(2, 9, &pl->getPartsPtr(10)->world, 0, 0, NULL);
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
}

static void Shotgun_ready02(cPlayer* pl)
{
    if (MotionMove(pl, NULL)) {
        SndCall(5, 0, &pl->getPartsPtr(20)->world, 0, 0, NULL);
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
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
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else {
            Shotgun_down(pl);
        }
        return;
    }
    if (joyFireTrg()) {
        if (pl->wep->obj->bulletNum() != 0) {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_FIRE, 0);
            return;
        }
        if (pl->wep->obj->reloadable()) {
            pl->wep->reload_flag |= 1;
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_RELOAD, 0);
            pl->work0 = 0;
            return;
        }
        SndCall(2, 3, &pl->getPartsPtr(4)->world, 0, 0, NULL);
    } else if (joyFireOn() && pl->wep->obj->bulletNum() != 0) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_FIRE, 0);
        return;
    }
    if (pl->keyReload() && pl->wep->obj->reloadable()) {
        pl->wep->reload_flag |= 1;
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_RELOAD, 0);
        pl->work0 = 1;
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
    if (pl->motion.seq_frame > 9.7f && pl->motion.seq_frame < 10.3f) {
        SndCall(5, 0, &pl->getPartsPtr(20)->world, 0, 0, NULL);
    }
    if (pl->motion.seq_frame > 22.7f && pl->motion.seq_frame < 23.3f) {
        SndCall(5, 1, &pl->getPartsPtr(24)->world, 0, 0, NULL);
    }
}

static void Shotgun_set03(cPlayer* pl)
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
    pl->wep->obj->trigger();
    mot3.set(pl, WepData(30), WepData(33), WepData(35), 0, 0, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    MotionMove(pl, NULL);
    pl->body->waistMove();
    pl->partsWorldCalc();

    float ang = fRand1_1();
    u32 num = 13;
    if (pG->wep_no == WEP_STRIKER) {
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

            Vec* muzzle = &pl->wep->obj->aim_pos;
            float height;
            if (GetWaterHeight(*muzzle, &height) && muzzle->y <= height) {
                SndCall(2, 11, muzzle, 0, 0, NULL);
            }
        }
        PSMTXMultVec(parts->mat, &pos, &pos);
        PSMTXMultVecSR(parts->mat, &target, &target);
        PSVECAdd(&pos, &target, &target);

        u32 flag = (i & 3) != 0;
        if (i != 0) {
            flag |= 4;
        }
        PlWepHitCheck2(pl, &pos, &target, pG->wep_no, flag, 6000.0f);
    }
    pl->work4 = pl->work5 = 1;
    pl->wep->obj->setMode(3);

    float ratio = m3r.now;
    PlWepLockRand(pl, 2, ratio, pl->work_f);
    m3r.set(ratio);
    pl->r_no[3] = 1;
}

static void Shotgun_fire01(cPlayer* pl)
{
    int end;

    if (pG->pl_type == 2) {
        end = 37;
    } else {
        switch (pG->wep_no) {
        case WEP_STRIKER:
            end = 32;
            break;
        case WEP_SHOTGUN:
        case WEP_RIOT_GUN:
        default:
            end = 40;
            break;
        }
    }
    if (pl->motion.seq_frame >= 10.0f && joyKamae()) {
        PlWepLockCtrl(pl, 0);
    }
    pl->motionMove();
    if (pl->motion.seq_frame >= end) {
        if (joyKamae() && joyFireOn() && pl->wep->obj->bulletNum() == 0) {
            SndCall(2, 3, &pl->getPartsPtr(4)->world, 0, 0, NULL);
        }
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 4);
    }
    if (pl->motion.seq_frame >= 10.0f) {
        pl->body->waistMove();
        pl->partsWorldCalc();
    }
}

/* Takes the weapon down. */
static void Shotgun_down(cPlayer* pl)
{
    if (dmMotCk()) {
        MotionSetCore(pl, &pl->motion, (void*)WepData(31), NULL, 3, 5, 0);
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 2, 0);
    } else {
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 1);
        pl->mot_hokan = 15;
        pl->mot_frame = 0;
    }
    pl->motionMove();
}

static void Shotgun_reload(cPlayer* pl)
{
    u32 data;

    switch (pl->r_no[3]) {
    case 0:
        switch (pG->reload_level) {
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
        pl->wep->field_0x21 = 0;
        pl->wep->aim_dir = 1;
        pl->r_no[3] = 1;
        pl->wep->obj->setMode(5);
        break;
    case 1:
        pl->motionMove();
        if (m3r.now < -0.1f || m3r.now > 0.1f) {
            if (pl->motion.seq_frame >= PlReloadEndTbl[pG->wep_no][pG->reload_level]) {
                if (joyKamae()) {
                    pl->r_no[3] = 2;
                } else if (pl->pl_flag & 0x40) {
                    pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
                } else {
                    pl->mot_frame = 0;
                    pl->mot_hokan = 9;
                    pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 2);
                }
            }
        } else {
            if (!joyKamae() && pl->motion.seq_frame >= PlReloadEndTbl[pG->wep_no][pG->reload_level]) {
                if (pl->pl_flag & 0x40) {
                    pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
                } else {
                    pl->mot_frame = 0;
                    pl->mot_hokan = 9;
                    pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 2);
                }
            }
            if (pl->motion.seq_frame >= pl->motion.seq_max_frame - 1) {
                pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
            }
        }
        break;
    case 2:
        mot3.set(pl, WepData(26), WepData(32), WepData(34), 0, 9, cMot3::MODE_0, 4, 0);
        pl->work0 = 0;
        pl->r_no[3] = 3;
    case 3:
        if (++pl->work0 > 8) {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
        }
        mot3.move(m3r.now);
        pl->motionMove();
        break;
    }
}
