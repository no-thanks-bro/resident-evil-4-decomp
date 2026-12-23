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
    return (pG->field_0x7ee3 & 1) == 0;
}

void Wep14_init(cPlayer* pl)
{
    cObjWep* obj = Mine_create(pl);

    if (IsValidAdr(obj)) {
        pl->field_0x958->field_0x34 = obj;
        obj->setMotion(pl);
        EspDataLoad(WepData(6), 0x4B, ESP_DATALOAD_FLG_1);
        obj->setHand();
    }
}

void Wep14_move(cPlayer* pl)
{
    Mine_tbl[pl->r_no[2]](pl);
    pl->field_0x958->lockMove();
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
        if (pl->field_0x524 & 0x40) {
            pl->setRno(0, 0x11, 0, 0);
        } else {
            pl->setRno(0, 0, 0, 0);
            pl->field_0x958->field_0x34->setMode(4);
        }
        wep14changeRightHand(pl, WepData(9));
    }
    if (pl->keyReload() && pl->field_0x958->field_0x34->reloadable()) {
        wep14changeRightHand(pl, WepData(9));
        pl->setRno(0, 6, 4, 0);
        pl->field_0x4d0 = 1;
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

static void Mine_ready00(cPlayer* pl)
{
    pl->field_0x4d4 = 0;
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
    pl->field_0x958->field_0x30 = CamCtrl.getCameraDirection();
    wep14changeRightHand(pl, WepData(10));
    pl->neck->init(0, 0, 0);
    pl->field_0x958->lockInit();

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
    pl->field_0x958->field_0x34->setMode(1);
    pl->r_no[3] = 1;
}

static void Mine_ready01(cPlayer* pl)
{
    if (pl->motion.field_0xd4 < 4.0f) {
        float turn = pl->field_0x958->field_0x30 / (4.0f - pl->motion.field_0xd4);
        pl->ang.y += turn;
        pl->field_0x958->field_0x30 -= turn;
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
    if (pl->motionMove()) {
        SndCall(2, 9, &pl->getPartsPtr(10)->world, 0, 0, NULL);
        pl->setRno(0, 6, 1, 0);
    }
}

static void Mine_ready02(cPlayer* pl)
{
    if (pl->motionMove()) {
        SndCall(5, 0, &pl->getPartsPtr(20)->world, 0, 0, NULL);
        pl->setRno(0, 6, 1, 0);
    }
    mot3.move(m3r.move());
    pl->waist->set(0.0f, 0.4f);
}

/* Turns to the edge of the cover. */
static void Mine_ready03(cPlayer* pl)
{
    if (pl->motionMove()) {
        SndCall(5, 0, &pl->getPartsPtr(20)->world, 0, 0, NULL);
        pl->setRno(0, 6, 1, 0);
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
        if (pl->field_0x524 & 0x40) {
            pl->setRno(0, 0x11, 0, 0);
        } else {
            pl->setRno(0, 6, 3, 0);
        }
        return;
    }
    if (joyFireTrg()) {
        if (pl->field_0x958->field_0x34->bulletNum()) {
            pl->setRno(0, 6, 2, 0);
            return;
        }
        if (pl->field_0x958->field_0x34->reloadable()) {
            pl->field_0x958->field_0x26 |= 1;
            pl->setRno(0, 6, 4, 0);
            pl->field_0x4d0 = 0;
            return;
        }
        SndCall(2, 3, &pl->getPartsPtr(4)->world, 0, 0, NULL);
    } else if (joyFireOn() && pl->field_0x958->field_0x34->bulletNum()) {
        pl->setRno(0, 6, 2, 0);
        return;
    }
    if (pl->keyReload() && pl->field_0x958->field_0x34->reloadable()) {
        pl->setRno(0, 6, 4, 0);
        pl->field_0x4d0 = 1;
    }
}

static void Mine_set00(cPlayer* pl)
{
    if (pG->field_0x7ee3 & 1) {
        CamCtrl.startScope(NULL, NULL);
        CameraMove();
        pl->field_0x524 |= 0x10;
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
    pl->field_0x958->field_0x34->trigger();
    mot3.set(pl, WepData(20), WepData(24), WepData(26), 0, 0, cMot3::MODE_0, 4, 0);
    mot3.move(m3r.now);
    pl->motionMove();
    pl->field_0x958->field_0x34->setMode(3);

    float ratio = m3r.now;
    PlWepLockRand(pl, 2, ratio, pl->field_0x4f0);
    m3r.set(ratio);
    Flg_off(&pl->field_0x524, 0x1a);
    pl->r_no[3] = 1;
}

/* The next mine is put in by hand. */
static void Mine_fire01(cPlayer* pl)
{
    if (MotionCheckCrossFrame(&pl->motion, 23.0f)) {
        SndCall(2, 4, &pl->getPartsPtr(4)->world, 0, 0, NULL);
        pl->field_0x524 |= 0x20;
        pl->setLeftHand(5);
    }
    if (MotionCheckCrossFrame(&pl->motion, 30.0f)) {
        Flg_off(&pl->field_0x524, 0x1a);
        pl->setLeftHand(4);
    }
    pl->motionMove();
    if (pl->motion.field_0xd4 >= pl->motion.field_0xdc - 1 || (pl->motion.field_0xd4 >= 31.0f && !joyKamae())) {
        pl->setRno(0, 6, 1, 0);
    }
}

/* Takes the weapon down. */
static void Mine_down(cPlayer* pl)
{
    if (pG->field_0x7ee3 & 1) {
        CamCtrl.endScope();
        CameraMove();
        Flg_off(&pl->field_0x524, 0x1b);
    }
    if (dmMotCk()) {
        pl->cModel::motionSet(WepData(21), 7, 0, 1, 0);
        pl->setRno(0, 0, 2, 0);
    } else {
        pl->setRno(0, 0, 0, 1);
        pl->field_0x621 = 15;
        pl->field_0x620 = 0;
    }
    pl->motionMove();
    pl->field_0x958->field_0x34->setMode(4);
    pl->field_0x958->field_0x34->atari_info.offOba();
    wep14changeRightHand(pl, WepData(9));
    pl->ang.y -= pl->waist->set(0.0f, 0.4f);
}

static void Mine_reload(cPlayer* pl)
{
    switch (pl->r_no[3]) {
    case 0: {
        u32 data;

        if (pG->field_0x7ee3 & 1) {
            pl->endCamera();
        }
        switch (pG->field_0x7eec) {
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
        pl->field_0x958->field_0x34->setMode(5);
    }
    case 1:
        if (pl->motionMove()) {
            if (pG->field_0x7ee3 & 1) {
                CamCtrl.startScope(NULL, NULL);
                CameraMove();
                pl->field_0x524 |= 0x10;
            }
            pl->setRno(0, 6, 1, 0);
        } else if (PlReloadEndTbl[pG->field_0x7ee2][pG->field_0x7eec] <= pl->motion.field_0xd4 && !joyKamae()) {
            pl->setRno(0, 6, 3, 0);
        }
        break;
    }
}

static cObjWep* Mine_create(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(0x36);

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
    ObjInitFunc[0x36] = ObjMine_init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}
