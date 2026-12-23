/* The Mine Thrower in Leon's hand: how he aims, shoots and reloads it. */
#include "new.h"
#include "light.h"
#include "weapon.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "eff_sys.h"
#include "global.h"
#include "item.h"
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

static void Mine_ready(cPlayer* pl);
static void Mine_ready00(cPlayer* pl);
static void Mine_ready01(cPlayer* pl);
static void Mine_ready02(cPlayer* pl);
static void Mine_ready03(cPlayer* pl);
static void Mine_set(cPlayer* pl);
static void Mine_set00(cPlayer* pl);
static void Mine_set01(cPlayer* pl);
static void Mine_set02(cPlayer* pl);
static void Mine_set03(cPlayer* pl);
static void Mine_set04(cPlayer* pl);
static void Mine_fire(cPlayer* pl);
static void Mine_fire00(cPlayer* pl);
static void Mine_fire01(cPlayer* pl);
static void Mine_down(cPlayer* pl);
static void Mine_reload(cPlayer* pl);
static cObjWep* Mine_create(cPlayer* pl);

static Vec wall_pos;
static Vec wall_target;

static u8 Mine_work = 0;

static void (*Mine_tbl[])(cPlayer*) = {
    Mine_ready, Mine_set, Mine_fire, Mine_down, Mine_reload,
};

inline float getPitch(Vec* from, Vec* to)
{
    float dist = GetDistance3(from, to);

    return Vu0Atan2f(to->y - from->y, dist);
}

inline bool Mine_noScope()
{
    return (pG->wep_type & 1) == 0;
}

void Wep14_init(cPlayer* pl)
{
    cObjWep* obj = Mine_create(pl);

    if (IsValidAdr(obj)) {
        pl->wep->obj = obj;
        obj->setMotion(pl);
        EspDataLoad(WepData(6), 0x4B, ESP_DATALOAD_FLG_1);
        obj->setHand();
    }
}

void Wep14_move(cPlayer* pl)
{
    Mine_tbl[pl->r_no[2]](pl);
    pl->wep->lockMove();
}

/* Takes the weapon up. */
static void Mine_ready(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Mine_ready00, Mine_ready01, Mine_ready02, Mine_ready03,
    };

    STA_ON(STATUS_FLAG_52);
    tbl[pl->r_no[3]](pl);
    if (!joyKamae() && pl->r_no[3] != 3) {
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
            pl->wep->obj->setMode(4);
        }
        wep14changeRightHand(pl, WepData(9));
    }
    if (pl->keyReload() && pl->wep->obj->reloadable()) {
        wep14changeRightHand(pl, WepData(9));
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

static void Mine_ready00(cPlayer* pl)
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
    pl->wep->turn = CamCtrl.getCameraDirection();
    wep14changeRightHand(pl, WepData(10));
    pl->neck->init(0, 0, 0);
    pl->wep->lockInit();

    /* without the scope the motion before is not left at once */
    u16 flag = 4;
    if (Mine_noScope()) {
        flag |= 0x100;
    }
    mot3.set(pl, WepData(18), WepData(18), WepData(18), 0, 0, cMot3::MODE_0, flag, 0);
    mot3.move(m3r.now);
    pl->motionMove();
    m3r.init(0.0f);
    m3r.setKeep(0.0f);
    Mine_work = 0;
    pl->wep->obj->setMode(1);
    pl->r_no[3] = 1;
}

static void Mine_ready01(cPlayer* pl)
{
    if (pl->motion.seq_frame < 4.0f) {
        float turn = pl->wep->turn / (4.0f - pl->motion.seq_frame);
        pl->ang.y += turn;
        pl->wep->turn -= turn;
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
    if (pl->motionMove()) {
        SndCall(2, 9, &pl->getPartsPtr(10)->world, 0, 0, NULL);
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
    }
}

static void Mine_ready02(cPlayer* pl)
{
    if (pl->motionMove()) {
        SndCall(5, 0, &pl->getPartsPtr(20)->world, 0, 0, NULL);
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
}

/* Turns to the edge of the cover. */
static void Mine_ready03(cPlayer* pl)
{
    if (pl->motionMove()) {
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
static void Mine_set(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Mine_set00, Mine_set01, Mine_set02, Mine_set03, Mine_set04,
    };

    tbl[pl->r_no[3]](pl);
    if (Mine_noScope()) {
        pl->setLaserSight(true, false, false);
    } else {
        pl->setLaserSight(false, false, false);
    }
    if (!joyKamae()) {
        if (pl->pl_flag & 0x40) {
            pl->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
        } else {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_DOWN, 0);
        }
        return;
    }
    if (joyFireTrg()) {
        if (pl->wep->obj->bulletNum()) {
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
    } else if (joyFireOn() && pl->wep->obj->bulletNum()) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_FIRE, 0);
        return;
    }
    if (pl->keyReload() && pl->wep->obj->reloadable()) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_RELOAD, 0);
        pl->work0 = 1;
    }
}

static void Mine_set00(cPlayer* pl)
{
    if (pG->wep_type & 1) {
        CamCtrl.startScope(NULL, NULL);
        CameraMove();
        pl->pl_flag |= 0x10;
    }
    mot3.set(pl, WepData(19), WepData(23), WepData(25), 0, 3, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    pl->motionMove();
    pl->r_no[3] = 1;
}

static void Mine_set01(cPlayer* pl)
{
    if (Mine_noScope()) {
        PlWepLockCtrl(pl, 0);
    }
    pl->motionMove();
}

static void Mine_set02(cPlayer* pl)
{
    if (!(Key.on & 4)) {
        pl->r_no[3] = 0;
    }
    MotionMove(pl, NULL);
}

static void Mine_set03(cPlayer* pl)
{
    if (!(Key.on & 8)) {
        pl->r_no[3] = 0;
    }
    pl->motionMove();
}

static void Mine_set04(cPlayer* pl)
{
    if (MotionMove(pl, NULL) || (Key.on & 0x10f)) {
        pl->r_no[3] = 0;
    }
}

/* Shoots. */
static void Mine_fire(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = {
        Mine_fire00, Mine_fire01,
    };

    tbl[pl->r_no[3]](pl);
}

static void Mine_fire00(cPlayer* pl)
{
    pl->wep->obj->trigger();
    mot3.set(pl, WepData(20), WepData(24), WepData(26), 0, 0, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    pl->motionMove();
    pl->wep->obj->setMode(3);

    float ratio = m3r.now;
    PlWepLockRand(pl, 2, ratio, pl->work_f);
    m3r.set(ratio);
    Flg_off(&pl->pl_flag, 0x1a);
    pl->r_no[3] = 1;
}

/* The next mine is put in by hand. */
static void Mine_fire01(cPlayer* pl)
{
    if (MotionCheckCrossFrame(&pl->motion, 23.0f)) {
        SndCall(2, 4, &pl->getPartsPtr(4)->world, 0, 0, NULL);
        pl->pl_flag |= 0x20;
        pl->setLeftHand(5);
    }
    if (MotionCheckCrossFrame(&pl->motion, 30.0f)) {
        Flg_off(&pl->pl_flag, 0x1a);
        pl->setLeftHand(4);
    }
    pl->motionMove();
    if (pl->motion.seq_frame >= pl->motion.seq_max_frame - 1 || (pl->motion.seq_frame >= 31.0f && !joyKamae())) {
        pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
    }
}

/* Takes the weapon down. */
static void Mine_down(cPlayer* pl)
{
    if (pG->wep_type & 1) {
        CamCtrl.endScope();
        CameraMove();
        Flg_off(&pl->pl_flag, 0x1b);
    }
    if (dmMotCk()) {
        pl->cModel::motionSet(WepData(21), 7, 0, 1, 0);
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 2, 0);
    } else {
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 1);
        pl->mot_hokan = 15;
        pl->mot_frame = 0;
    }
    pl->motionMove();
    pl->wep->obj->setMode(4);
    pl->wep->obj->atari_info.offOba();
    wep14changeRightHand(pl, WepData(9));
    pl->ang.y -= pl->waist->set(0.0f, 0.4f);
}

static void Mine_reload(cPlayer* pl)
{
    switch (pl->r_no[3]) {
    case 0: {
        u32 data;

        if (pG->wep_type & 1) {
            pl->endCamera();
        }
        switch (pG->reload_level) {
        default:
            data = WepData(22);
            break;
        case 1:
            data = WepData(27);
            break;
        }
        MotionSetCore(pl, &pl->motion, (void*)data, NULL, 3, 5, 0);
        wep14changeRightHand(pl, WepData(10));
        pl->r_no[3] = 1;
        pl->wep->obj->setMode(5);
    }
    case 1:
        if (pl->motionMove()) {
            if (pG->wep_type & 1) {
                CamCtrl.startScope(NULL, NULL);
                CameraMove();
                pl->pl_flag |= 0x10;
            }
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_SET, 0);
        } else if (PlReloadEndTbl[pG->wep_no][pG->reload_level] <= pl->motion.seq_frame && !joyKamae()) {
            pl->setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_DOWN, 0);
        }
        break;
    }
}

static cObjWep* Mine_create(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_MINE);

    obj->init(pl);
    return obj;
}

/* Gives the player the hand of this data file. */
void wep14changeRightHand(cPlayer* pl, u32 data)
{
    pl->setRightHand(0);
    pl->body->initWepHand(data);
    pl->setRightHand(1);
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep14_init;
    WeaponMoveFunc = Wep14_move;
    ObjInitFunc[cObjMgr::ID_MINE] = ObjMine_init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}
