/* The Matilda in Leon's hand: how he aims, shoots and reloads it. */
#include "new.h"
#include "light.h"
#include "weapon.h"
#include "global.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "item.h"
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
#include "sub.h"
#include "vu0math.h"

static void Vp70_ready(cPlayer* pl);
static bool Vp70_findEnemy(cPlayer* pl);
static void Vp70_ready00(cPlayer* pl);
static void Vp70_ready01(cPlayer* pl);
static void Vp70_ready02(cPlayer* pl);
static void Vp70_ready03(cPlayer* pl);
static void Vp70_set(cPlayer* pl);
static void Vp70_set00(cPlayer* pl);
static void Vp70_set01(cPlayer* pl);
static void Vp70_set02(cPlayer* pl);
static void Vp70_set03(cPlayer* pl);
static void Vp70_set04(cPlayer* pl);
static void Vp70_fire(cPlayer* pl);
static void Vp70_fire00(cPlayer* pl);
static void Vp70_fire01(cPlayer* pl);
static void Vp70_down(cPlayer* pl);
static void Vp70_reload(cPlayer* pl);
static cObjWep* Vp70_create(cPlayer* pl);

inline float getPitch(Vec* from, Vec* to)
{
    float dist = GetDistance3(from, to);

    return Vu0Atan2f(to->y - from->y, dist);
}

static Vec wall_pos;
static Vec wall_target;
static cEm* target_em;

static void (*Vp70_tbl[])(cPlayer*) = {
    Vp70_ready, Vp70_set, Vp70_fire, NULL, Vp70_reload,
};

void Wep17_init(cPlayer* pl)
{
    cObjWep* obj = Vp70_create(pl);

    if (IsValidAdr(obj)) {
        pl->wep->obj = obj;
        obj->setMotion(pl);
        if (pG->wep_no == WEP_MAUSER) {
            pl->mot_tbl[0x00] = WepData(10);
            pl->mot_tbl[0x01] = 0;
            pl->mot_tbl[0x02] = WepData(13);
            pl->mot_tbl[0x03] = WepData(29);
            pl->mot_tbl[0x06] = WepData(15);
            pl->mot_tbl[0x07] = WepData(31);
            pl->mot_tbl[0x08] = WepData(14);
            pl->mot_tbl[0x09] = WepData(30);
            pl->mot_tbl[0x0B] = WepData(16);
            pl->mot_tbl[0x0C] = WepData(32);
            pl->mot_tbl[0x0D] = WepData(11);
            pl->mot_tbl[0x0E] = WepData(27);
            pl->mot_tbl[0x0F] = WepData(12);
            pl->mot_tbl[0x10] = WepData(28);
        }
        EspDataLoad(WepData(4), 0x4E, ESP_DATALOAD_FLG_1);
    }
}

void Wep17_move(cPlayer* pl)
{
    Vp70_tbl[pl->r_no[2]](pl);
    pl->wep->lockMove();
}

/* Takes the weapon up. */
static void Vp70_ready(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Vp70_ready00, Vp70_ready01, Vp70_ready02, Vp70_ready03,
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
            pl->wep->obj->atari_info.offOba();
        }
    }
    if (pl->keyReload() && pl->wep->obj->reloadable()) {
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

/* Looks for an enemy in front that no wall hides. */
static bool Vp70_findEnemy(cPlayer* pl)
{
    target_em = NULL;
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);

        if (!em->isAlive()) {
            continue;
        }
        if (em->checkThrow() && Front_check(pl, em, PI / 2)) {
            if (!SatMgr.hitCheck(pl->parts->world, em->parts->world, NULL, NULL, 0, 0)) {
                target_em = em;
                return true;
            }
        }
    }
    return false;
}

static void Vp70_ready00(cPlayer* pl)
{
    pl->work1 = 0;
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
    SndCall(2, 9, &pl->getPartsPtr(10)->world, 0, 0, NULL);
    pl->wep->obj->setMode(1);
    pl->wep->obj->atari_info.onOba();

    if (pG->stage >= 2 && pl->work0 == 0 && STA_CK(STATUS_FLAG_64)) {
        Vec normal;
        Vec from;
        Vec to;

        from.x = 0.0f;
        from.y = 1000.0f;
        from.z = 0.0f;
        PSVECAdd(&from, &pl->pos, &from);
        to.x = 0.0f;
        to.y = 0.0f;
        to.z = 1000.0f;
        RotVector(&to, &pl->ang, &to);
        PSVECAdd(&to, &from, &to);
        if (SatMgr.hitCheck(from, to, NULL, &normal, 0, 0)) {
            /* a wall in front: is its left end near? */
            to.x = 0.0f;
            to.y = 500.0f;
            to.z = 0.0f;
            PSVECAdd(&to, &pl->pos, &to);
            from.x = -1000.0f;
            from.y = 0.0f;
            from.z = 0.0f;
            RotVector(&from, &pl->ang, &from);
            PSVECAdd(&from, &to, &from);
            if (!SatMgr.hitCheck(to, from, NULL, NULL, 0, 0)) {
                to.x = 0.0f;
                to.y = 0.0f;
                to.z = 2000.0f;
                RotVector(&to, &pl->ang, &to);
                PSVECAdd(&to, &from, &to);
                if (!SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
                    pl->work0 = 0;
                    pl->work1 = 1;
                    pl->r_no[2] = 6;
                    pl->r_no[3] = 0;
                    from.x = -normal.x;
                    from.y = 0.0f;
                    from.z = -normal.z;
                    pl->ang.y += Muku3(pl->ang.y, &from, PI);
                    return;
                }
            }
            /* or its right end? */
            to.x = 0.0f;
            to.y = 500.0f;
            to.z = 0.0f;
            PSVECAdd(&to, &pl->pos, &to);
            from.x = 1000.0f;
            from.y = 0.0f;
            from.z = 0.0f;
            RotVector(&from, &pl->ang, &from);
            PSVECAdd(&from, &to, &from);
            if (!SatMgr.hitCheck(to, from, NULL, NULL, 0, 0)) {
                to.x = 0.0f;
                to.y = 0.0f;
                to.z = 2000.0f;
                RotVector(&to, &pl->ang, &to);
                PSVECAdd(&to, &from, &to);
                if (!SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
                    pl->work0 = 1;
                    pl->work1 = 1;
                    pl->r_no[2] = 6;
                    pl->r_no[3] = 0;
                    from.x = -normal.x;
                    from.y = 0.0f;
                    from.z = -normal.z;
                    pl->ang.y += Muku3(pl->ang.y, &from, PI);
                    return;
                }
            }
        }
        if (Vp70_findEnemy(pl)) {
            pl->work0 = (Key.on & 4) == 0;
            pl->work1 = 0;
            pl->r_no[2] = 6;
            pl->r_no[3] = 0;
            return;
        }
    }
    pl->wep->lockInit();
    mot3.set(pl, WepData(17), WepData(17), WepData(17), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    pl->r_no[3] = 1;
}

static void Vp70_ready01(cPlayer* pl)
{
    if (pl->motion.seq_frame > 1.7f && pl->motion.seq_frame < 2.3f) {
        u32 se;

        if (pl->work2 == 1) {
            se = 0x29;
        } else {
            se = 0x28;
        }
        SndCall(1, se, &pl->getPartsPtr(0)->world, 0, 0, NULL);
    }
    MotionMove(pl, NULL);
    if (pl->motion.seq_frame >= 4.0f) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 4);
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
}

static void Vp70_ready02(cPlayer* pl)
{
    MotionMove(pl, NULL);
    if (pl->motion.seq_frame >= 4.0f) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 4);
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
}

static void Vp70_ready03(cPlayer* pl)
{
    if (MotionMove(pl, NULL)) {
        SndCall(5, 0, &pl->getPartsPtr(20)->world, 0, 0, NULL);
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
    }
    pl->ang.y += Muku(&pl->pos, &wall_target, pl->ang.y, PI / 8);
    pl->pos.x = pl->pos.x * 0.6f + wall_pos.x * 0.4f;
    pl->pos.z = pl->pos.z * 0.6f + wall_pos.z * 0.4f;

    float pitch = getPitch(&wall_pos, &wall_target);
    float now = m3r.now;
    float add = pitch / (PI / 4) - now;
    if (add > 0.05f) {
        add = 0.05f;
    }
    if (add < -0.05f) {
        add = -0.05f;
    }
    m3r.set(add + m3r.target);
    m3r.limit(-1.0f, 1.0f);
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
}

/* Aims. */
static void Vp70_set(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Vp70_set00, Vp70_set01, Vp70_set02, Vp70_set03, Vp70_set04,
    };

    tbl[pl->r_no[3]](pl);
    if (pl->r_no[3] != 4) {
        PlWepLockCtrl(pl, 0);
    }
    pl->setLaserSight(true, false, false);
    if (!joyKamae()) {
        if (!(pl->pl_flag & 0x40)) {
            Vp70_down(pl);
            return;
        }
        pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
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
        SndCall(2, 0x17, &pl->getPartsPtr(4)->world, 0, 0, NULL);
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

static void Vp70_set00(cPlayer* pl)
{
    mot3.set(pl, WepData(18), WepData(23), WepData(25), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    pl->motionMove();
    pl->work4 = 0;
    pl->r_no[3] = 1;
}

static void Vp70_set01(cPlayer* pl)
{
    MotionMove(pl, NULL);
}

static void Vp70_set02(cPlayer* pl)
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

static void Vp70_set03(cPlayer* pl)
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

static void Vp70_set04(cPlayer* pl)
{
    if (pl->motionMove()) {
        pl->r_no[3] = 0;
    } else if (Key.on & 0x10F) {
        pl->r_no[3] = 0;
    }
}

/* Shoots. */
static void Vp70_fire(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Vp70_fire00, Vp70_fire01,
    };

    tbl[pl->r_no[3]](pl);
    PlWepLockCtrl(pl, 0);
}

static void Vp70_fire00(cPlayer* pl)
{
    u32 up;
    u32 mid;
    u32 low;

    pl->wep->obj->trigger();
    if (pG->wep_no == WEP_VP70) {
        up = WepData(61);
        mid = WepData(62);
        low = WepData(63);
    } else if (pG->wep_type == 2) {
        up = WepData(20);
        mid = WepData(24);
        low = WepData(26);
    } else {
        up = WepData(33);
        mid = WepData(34);
        low = WepData(35);
    }
    mot3.set(pl, up, mid, low, 0, 0, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    MotionMove(pl, NULL);
    mot3.move(m3r.move());
    pl->waist->set(pl->work_f, 0.4f);
    pl->wep->obj->atari_info.offOba();
    pl->body->waistMove();
    pl->partsWorldCalc();

    cParts* parts = pl->getPartsPtr(10);
    Vec pos;
    Vec target;
    pos.x = 234.5f;
    pos.y = -24.0f;
    pos.z = 38.33f;
    PSMTXMultVec(parts->mat, &pos, &pos);
    target.x = -50000.0f;
    target.y = fRand1_1() * 200.0f;
    target.z = fRand1_1() * 200.0f;
    PSMTXMultVecSR(parts->mat, &target, &target);
    PSVECAdd(&pos, &target, &target);
    PlWepHitCheck2(pl, &pos, &target, pG->wep_no, 0, 6000.0f);
    pl->work4++;
    pl->wep->obj->setMode(3);

    float ratio = m3r.now;
    PlWepLockRand(pl, 2, ratio, pl->work_f);
    m3r.set(ratio);
    pl->r_no[3] = 1;
}

/* With the stock it shoots three times. */
static void Vp70_fire01(cPlayer* pl)
{
    pl->motionMove();
    if (joyKamae() && joyFireOn() && pG->wep_no == WEP_VP70 && MotionCheckCrossFrame(&pl->motion, 1.0f)
        && pl->work4 < 3 && pl->wep->obj->bulletNum() != 0) {
        pl->r_no[3] = 0;
    }
    if (MotionCheckCrossFrame(&pl->motion, 5.0f)) {
        pl->work4 = 0;
        pl->wep->obj->atari_info.onOba();
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 4);
    }
}

/* Takes the weapon down. */
static void Vp70_down(cPlayer* pl)
{
    if (dmMotCk()) {
        u8 frame;
        u16 start;

        if (pl->r_no[3] == 0) {
            frame = 3;
            start = 0;
        } else {
            frame = 5;
            start = 7;
        }
        MotionSetCore(pl, &pl->motion, (void*)WepData(21), NULL, frame, 5, start);
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 2, 0);
    } else {
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 1);
        pl->mot_hokan = 15;
        pl->mot_frame = 0;
    }
    pl->motionMove();
    pl->wep->obj->setMode(4);
    pl->wep->obj->atari_info.offOba();
    pl->ang.y -= pl->waist->set(0.0f, 0.4f);
}

static void Vp70_reload(cPlayer* pl)
{
    u32 data;

    switch (pl->r_no[3]) {
    case 0:
        /* FAKE: the game reads the height of the aim here and does nothing with it. A choice that the next lines
           make again does that; what it chose is not known. */
        switch (pl->wep->aim_dir) {
        case 0:
            data = WepData(36);
            break;
        case 1:
            data = WepData(36);
            break;
        case 2:
            data = WepData(36);
            break;
        }
        if (pG->wep_no == WEP_VP70) {
            switch (pG->reload_level) {
            default:
                data = WepData(64);
                break;
            case 1:
                data = WepData(39);
                break;
            case 2:
                data = WepData(42);
                break;
            }
        } else if (pG->wep_type == 2) {
            data = WepData(22);
        } else {
            data = WepData(36);
        }
        MotionSetCore(pl, &pl->motion, (void*)data, NULL, 3, 5, 0);
        MotionMove(pl, NULL);
        pl->wep->aim_dir = 1;
        pl->r_no[3] = 1;
        pl->wep->obj->setMode(5);
        break;
    case 1:
        if (!joyKamae() && PlReloadEndTbl[pG->wep_no][pG->reload_level] <= pl->motion.frame) {
            if (pl->pl_flag & 0x40) {
                pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
            } else {
                Vp70_down(pl);
                pl->r_no[3] = 1;
            }
        } else if (MotionMove(pl, NULL)) {
            if (joyKamae()) {
                pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
            } else if (pl->pl_flag & 0x40) {
                pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
            } else {
                Vp70_down(pl);
            }
        }
        break;
    }
}

static cObjWep* Vp70_create(cPlayer* pl)
{
    u32 no;

    switch (pG->wep_no) {
    case WEP_MAUSER:
    default:
        no = 0x27;
        break;
    case WEP_VP70:
        no = 0x34;
        break;
    }

    cObjWep* obj = (cObjWep*)ObjMgr.createBack(no);
    obj->init(pl);
    return obj;
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep17_init;
    WeaponMoveFunc = Wep17_move;
    ObjInitFunc[cObjMgr::ID_MAUSER] = ObjMauser_init;
    ObjInitFunc[cObjMgr::ID_VP70] = ObjVp70_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[cObjMgr::ID_MAUSER] = NULL;
    ObjInitFunc[cObjMgr::ID_VP70] = NULL;
}

extern "C" void _unresolved()
{
}
