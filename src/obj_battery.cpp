#include "new.h"
#include "obj_battery.h"
#include "act_btn.h"
#include "at_check.h"
#include "at_eff_info.h"
#include "atari.h"
#include "em.h"
#include "em_atck.h"
#include "em_hit.h"
#include "esp_sub.h"
#include "esp_array.h"
#include "espgen42.h"
#include "est.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "pad.h"
#include "pl_wep.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "vu0math.h"

static void Battery_Move(cObjBattery* obj);
static void Battery_Break(cObjBattery* obj);
static int Battery_Aim(cObjBattery* obj, int init);
static void Battery_MatCalc(cObjBattery* obj);
static int Battery_Shot(cObjBattery* obj);
static void Battery_HitVib(cObjBattery* obj);

/* r_no[1]: what it does */
enum { BATTERY_MOVE, BATTERY_BREAK };

static void (*Battery_move_tbl[])(cObjBattery*) = {
    Battery_Move,
    Battery_Break,
};

static float hit_y = -900.0f;

/* Frames between two shots */
static int shot_interval = 3;

/* How far the barrel and the mount go, for each type */
static float barrel_limit[2][2] = {
    { -0.785398163f, 0.523598776f },
    { -0.785398163f, 0.523598776f },
};
static float turn_limit[2][2] = {
    { -1.57079633f, 1.57079633f },
    { -1.57079633f, 1.57079633f },
};

cObjBattery* SetObjBattery(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u32 type)
{
    cObjBattery* obj = (cObjBattery*)ObjMgr.create(cObjMgr::ID_BATTERY);
    BATTERY_WORK* wk = &obj->wk;

    if (obj == NULL) {
        return NULL;
    }
    wk->type = type;
    if (!obj->modelInit(model, tpl)) {
        ObjMgr.destroy(obj);
        return NULL;
    }
    obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 3000.0f, 3000.0f, 3000.0f }, 4);
    obj->atari_info.init(0.0f, 1000.0f, 0.0f, 600.0f, 600.0f, 600.0f, 1000.0f, 0, 0x2000, 10);
    obj->atari_info.setPriority(cAtariInfo::PRIORITY_3);
    obj->atari_info.offSca();
    switch (wk->type) {
    case 0:
    default:
        wk->hp = 100;
        break;
    case 1:
        wk->hp = 3;
        break;
    }
    wk->field_0x00 = 0;
    wk->field_0x01 = 0;
    wk->snd_id = 0;
    if (pos) {
        obj->pos = *pos;
    } else {
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = 0.0f;
    }
    obj->old_pos = obj->pos;
    if (ang) {
        obj->ang = *ang;
    } else {
        obj->ang.x = 0.0f;
        obj->ang.y = 0.0f;
        obj->ang.z = 0.0f;
    }
    {
        Vec hit_pos;
        Vec hit_ang;

        hit_pos.x = 0.0f;
        hit_pos.y = 0.0f;
        hit_pos.z = 0.0f;
        hit_ang.x = 0.0f;
        hit_ang.y = 0.0f;
        hit_ang.z = 0.0f;
        wk->hit[0] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &hit_pos, &hit_ang, 1);
        if (wk->hit[0]) {
            wk->hit[0]->setParent((cEm*)obj, 0, 0);
            YarareInitCube(wk->hit[0], 500.0f, hit_y, 750.0f, 600.0f, 2100.0f, 100.0f, 1, 1);
        }
        wk->hit[1] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &hit_pos, &hit_ang, 1);
        if (wk->hit[1]) {
            wk->hit[1]->setParent((cEm*)obj, 0, 0);
            YarareInitCube(wk->hit[1], -500.0f, hit_y, 750.0f, 600.0f, 2100.0f, 100.0f, 1, 1);
        }
        wk->hit[2] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &hit_pos, &hit_ang, 1);
        if (wk->hit[2]) {
            wk->hit[2]->setParent((cEm*)obj, 0, 0);
            YarareInitCube(wk->hit[2], 0.0f, hit_y, -300.0f, 1500.0f, 2100.0f, 1000.0f, 1, 1);
        }
    }
    obj->yarareOnOff(false);
    wk->sat = NULL;
    obj->setRno(1, BATTERY_MOVE, 0, 0);
    wk->turn.x = 0.0f;
    wk->turn.y = 0.0f;
    wk->turn.z = 0.0f;
    wk->barrel.x = 0.0f;
    wk->barrel.y = 0.0f;
    wk->barrel.z = 0.0f;
    return obj;
}

void cObjBattery::yarareOnOff(bool on)
{
    for (int i = 0; i < 3; i++) {
        if (wk.hit[i]) {
            if (on == true) {
                wk.hit[i]->yarare.flag |= 1;
            } else {
                wk.hit[i]->yarare.flag &= ~1;
            }
        }
    }
}

void cObjBattery::move()
{
    BATTERY_WORK* w = &wk;

    if (be_flag & BE_MOVE) {
        Battery_HitVib(this);
        Battery_move_tbl[r_no[1]](this);
        atari_info.move();
        if (w->sat) {
            if (be_flag & BE_TRANS) {
                w->sat->flag |= 4;
                w->sat->setCoord(pos, ang);
            } else {
                w->sat->flag &= ~4;
            }
        }
    }
}

/* Fires as long as the button is held. */
static void Battery_Fire(cObjBattery* obj)
{
    BATTERY_WORK* wk = &obj->wk;

    wk->firing = 0;
    if (obj->r_no[2] != 0 && obj->r_no[2] != 2) {
        if (Key.trg & 0x80000000) {
            MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 57), NULL, 0, 4, 0);
            SndCall(6, 0x10, &obj->pos, 0, 0, NULL);
            obj->r_no[2] = 2;
        }
        ActBtn.set(ACTION_TYPE_FIRE, SCE_PRIORITY_5, NULL, NULL, 2, ActionButton::BTN_15,
                   ACTION_FUNC_TYPE_CALL, NULL);
        SPF_OFF(STOP_FLAG_17);
    }
    switch (obj->r_no[2]) {
    case 0: {
        MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 55), NULL, 0, 4, 0);
        obj->r_no[2]++;
        Vec zero = { 0.0f, 0.0f, 0.0f };
        cParts* parts = obj->getPartsPtr(0);
        parts->pos = zero;
        parts->ang = zero;
        parts = obj->getPartsPtr(1);
        parts->pos = zero;
        parts->ang = zero;
        wk->turn.x = 0.0f;
        wk->turn.y = 0.0f;
        wk->turn.z = 0.0f;
        wk->barrel.x = 0.0f;
        wk->barrel.y = 0.0f;
        wk->barrel.z = 0.0f;
        break;
    }
    case 1:
        break;
    case 2:
        if (Key.on & 0x80000000) {
            wk->firing_time = shot_interval + 2;
        }
        if (wk->firing_time) {
            wk->firing_time--;
            wk->firing = 1;
        } else {
            MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 56), NULL, 0, 4, 0);
            wk->wait = 15;
            obj->r_no[2]++;
        }
        break;
    case 3:
        if (wk->wait) {
            wk->wait--;
        } else {
            MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 58), NULL, 0, 0, 0);
            SndCall(6, 0x11, &obj->pos, 0, 0, NULL);
            obj->r_no[2]++;
        }
        break;
    case 4:
        if (MotionGetState(obj)) {
            MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 55), NULL, 0, 4, 0);
            obj->r_no[2] = 1;
        }
        break;
    }
    if (wk->firing) {
        if (wk->shot_time == 0) {
            wk->shot = 1;
            EstSet(obj, -1, NULL, NULL, EST_ROOM, 10, 0, 0, obj, NULL);
        }
        wk->shot_time++;
        if (wk->shot_time == shot_interval) {
            wk->shot_time = 0;
        }
    } else {
        wk->shot_time = 0;
    }
}

/* Fires once, then the barrel must come back. */
static void Battery_FireOnce(cObjBattery* obj)
{
    BATTERY_WORK* wk = &obj->wk;

    wk->firing = 0;
    switch (obj->r_no[2]) {
    case 0: {
        MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 53), NULL, 0, 4, 0);
        obj->r_no[2]++;
        Vec zero = { 0.0f, 0.0f, 0.0f };
        cParts* parts = obj->getPartsPtr(0);
        parts->pos = zero;
        parts->ang = zero;
        parts = obj->getPartsPtr(1);
        parts->pos = zero;
        parts->ang = zero;
        wk->turn.x = 0.0f;
        wk->turn.y = 0.0f;
        wk->turn.z = 0.0f;
        wk->barrel.x = 0.0f;
        wk->barrel.y = 0.0f;
        wk->barrel.z = 0.0f;
    }
    case 1:
        if (Key.trg & 0x80000000) {
            MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 54), NULL, 0, 0, 0);
            wk->shot = 1;
            EstSet(obj, -1, NULL, NULL, EST_ROOM, 4, 0, 0, obj, NULL);
            obj->r_no[2]++;
        }
        ActBtn.set(ACTION_TYPE_FIRE, SCE_PRIORITY_5, NULL, NULL, 2, ActionButton::BTN_15,
                   ACTION_FUNC_TYPE_CALL, NULL);
        SPF_OFF(STOP_FLAG_17);
        break;
    case 2:
        if (MotionGetState(obj)) {
            MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 53), NULL, 0, 4, 0);
            obj->r_no[2] = 1;
        }
        break;
    }
}

/* The player sits at it. */
static void Battery_Move(cObjBattery* obj)
{
    BATTERY_WORK* wk = &obj->wk;
    int init = 0;

    if (obj->r_no[2] == 0) {
        init = 1;
    }
    wk->shot = 0;
    switch (wk->type) {
    case 0:
        Battery_Fire(obj);
        break;
    case 1:
        Battery_FireOnce(obj);
        break;
    }
    if (wk->shot == 1) {
        Battery_Shot(obj);
    }
    Battery_Aim(obj, init);
    MotionMove(obj, NULL);
    Battery_MatCalc(obj);
}

static void Battery_Break(cObjBattery* obj)
{
    BATTERY_WORK* wk = &obj->wk;

    if (obj->r_no[2] == 0) {
        SndStop(wk->snd_id, 0);
        for (u32 i = 0; i < 3; i++) {
            if (wk->hit[i]) {
                wk->hit[i]->hp = 0;
                wk->hit[i] = NULL;
            }
        }
        obj->be_flag &= ~BE_TRANS;
        obj->atari_info.off();
        if (wk->sat) {
            wk->sat->flag &= ~4;
        }
        obj->r_no[2]++;
    }
}

/* Turns the mount and the barrel with the stick or the buttons; is the fire button held? */
static int Battery_Aim(cObjBattery* obj, int init)
{
    BATTERY_WORK* wk = &obj->wk;
    int fire = 0;
    float acc;
    float max;

    static float key_time = 0.0f; /* how long a direction is held */
    if (Joy[0].stick_x || Joy[0].on & 3 || Joy[0].stick_y || Joy[0].on & 0xC) {
        if (key_time < 7.0f) {
            key_time += 1.0f;
        }
    } else {
        key_time = 0.0f;
    }

    static float turn_key = 0.0628318563f;
    static float turn_acc0 = 0.0200000014f;
    static float turn_acc1 = 0.016f;
    static float turn_max0 = 0.03f;
    static float turn_max1 = 0.02f;
    static float turn_speed = 0.0f;
    if (init) {
        turn_speed = 0.0f;
    }
    switch (wk->type) {
    case 0:
    default:
        acc = turn_acc0;
        max = turn_max0;
        break;
    case 1:
        acc = turn_acc1;
        max = turn_max1;
        break;
    }
    if (Joy[0].stick_x || Joy[0].on & 3) {
        float add = acc * Joy[0].stick_x * -0.05f * DEG_TO_RAD;
        if (Joy[0].on & 1) {
            add += acc * turn_key * key_time / 7.0f;
        }
        if (Joy[0].on & 2) {
            add -= acc * turn_key * key_time / 7.0f;
        }
        turn_speed += add;
        if (turn_speed < -max) {
            turn_speed = -max;
        }
        if (turn_speed > max) {
            turn_speed = max;
        }
    } else {
        if (turn_speed <= -acc * turn_key) {
            turn_speed += acc * turn_key;
        } else if (turn_speed < 0.0f) {
            turn_speed = 0.0f;
        }
        if (turn_speed >= acc * turn_key) {
            turn_speed -= acc * turn_key;
        } else if (turn_speed > 0.0f) {
            turn_speed = 0.0f;
        }
    }
    wk->turn.y += turn_speed;
    if (wk->turn.y < turn_limit[wk->type][0]) {
        wk->turn.y = turn_limit[wk->type][0];
        turn_speed = 0.0f;
    }
    if (wk->turn.y > turn_limit[wk->type][1]) {
        wk->turn.y = turn_limit[wk->type][1];
        turn_speed = 0.0f;
    }

    static float barrel_key = 0.0628318563f;
    static float barrel_acc0 = 0.0200000014f;
    static float barrel_acc1 = 0.016f;
    static float barrel_max0 = 0.03f;
    static float barrel_max1 = 0.02f;
    static float barrel_speed = 0.0f;
    if (init) {
        barrel_speed = 0.0f;
    }
    switch (wk->type) {
    case 0:
    default:
        acc = barrel_acc0;
        max = barrel_max0;
        break;
    case 1:
        acc = barrel_acc1;
        max = barrel_max1;
        break;
    }
    if (Joy[0].stick_y || Joy[0].on & 0xC) {
        float add = acc * Joy[0].stick_y * -0.05f * DEG_TO_RAD;
        if (Joy[0].on & 8) {
            add -= acc * barrel_key * key_time / 7.0f;
        }
        if (Joy[0].on & 4) {
            add += acc * barrel_key * key_time / 7.0f;
        }
        if (pSys->option_flag & 0x80000000) {
            add = -add;
        }
        barrel_speed += add;
        if (barrel_speed < -max) {
            barrel_speed = -max;
        }
        if (barrel_speed > max) {
            barrel_speed = max;
        }
    } else {
        if (barrel_speed <= -acc * barrel_key) {
            barrel_speed += acc * barrel_key;
        } else if (barrel_speed < 0.0f) {
            barrel_speed = 0.0f;
        }
        if (barrel_speed >= acc * barrel_key) {
            barrel_speed -= acc * barrel_key;
        } else if (barrel_speed > 0.0f) {
            barrel_speed = 0.0f;
        }
    }
    wk->barrel.x += barrel_speed;
    if (wk->barrel.x < barrel_limit[wk->type][0]) {
        wk->barrel.x = barrel_limit[wk->type][0];
        barrel_speed = 0.0f;
    }
    if (wk->barrel.x > barrel_limit[wk->type][1]) {
        wk->barrel.x = barrel_limit[wk->type][1];
        barrel_speed = 0.0f;
    }

    if (Key.on & 0x80000000) {
        fire = 1;
    }
    cParts* mount = obj->getPartsPtr(0);
    cParts* barrel = obj->getPartsPtr(1);
    barrel->ang = wk->barrel;
    mount->ang = wk->turn;
    return fire;
}

static void Battery_MatCalc(cObjBattery* obj)
{
    RotMatrix(obj->local_mat, obj->ang);
    TransMatrix(obj->local_mat, obj->pos);
    ScaleMatrix(obj->local_mat, obj->sca);
    PSMTXCopy(obj->local_mat, obj->mat);
    if (obj->motion.data == NULL) {
        obj->partsMatCalc();
    }
    obj->partsWorldCalc();
}

/* The bullet that is seen: from pos in the direction dir. */
static void Battery_BulletSet(Vec pos, Vec dir)
{
    cEsp* esp;

    if (EspEstSetSelect(EST_ROOM, 12, 0, &esp, 0)) {
        esp->pos = pos;
        esp->speed = dir;
        VECNormalize(&esp->speed, &esp->speed);
        PSVECScale(&esp->speed, &esp->speed, 3000.0f);
        if (STA_CK(STATUS_FLAG_46)) {
            esp->core.flag |= 1;
        }
    }
}

static float shot_x = 0.0f;
static float shot_z = 1500.0f;
static float shot_spread = 1000.0f;
static float shot_length = 50000.0f;

static int Battery_Shot(cObjBattery* obj)
{
    BATTERY_WORK* wk = &obj->wk;
    Vec from;
    Vec to;
    Vec hit;
    Vec normal;
    u32 attr;

    switch (wk->type) {
    case 0:
    default:
        SndCall(6, 0xF, &obj->pos, 0, 0, NULL);
        break;
    case 1:
        SndCall(6, 0x12, &obj->pos, 0, 0, NULL);
        break;
    }
    switch (wk->type) {
    case 0:
    default: {
        from.x = shot_x;
        from.y = shot_x;
        from.z = shot_z;
        to.x = fRand1_1() * shot_spread;
        to.y = fRand1_1() * shot_spread;
        to.z = shot_length;
        cParts* parts = obj->getPartsPtr(1);
        PSMTXMultVec(parts->mat, &from, &from);
        PSMTXMultVec(parts->mat, &to, &to);
        PlWepHitCheck2(NULL, &from, &to, WEP_MAGNUM, 3, 6000.0f);
        Vec dir;
        PSVECSubtract(&to, &from, &dir);
        Battery_BulletSet(from, dir);
        break;
    }
    case 1: {
        /* from the middle of the picture */
        Vec ofs[1] = { { 0.0f, 0.0f, 0.0f } };
        int num = 1;
        for (int i = 0; i < num; i++) {
            from.x = ofs[i].x;
            from.y = ofs[i].y;
            from.z = shot_z * -2.5f;
            to.x = ofs[i].x;
            to.y = ofs[i].y;
            to.z = -shot_length;
            PSMTXMultVec(pG->camera.mtx, &from, &from);
            PSMTXMultVec(pG->camera.mtx, &to, &to);
            PlWepHitCheck2(NULL, &from, &to, WEP_LAUNCHER, 3, 6000.0f);
        }
        break;
    }
    }
    EmAtkLineHitCk(&from, &to, &hit, &normal, &attr);
    EatGetEffectType(attr);

    Vec ofs;
    Vec ang;
    /* FAKE: 1 in a variable; with a switch as in the other places it is loaded only behind SQRTF */
    u32 once = 1;
    float len = SQRTF(normal.x * normal.x + normal.z * normal.z);
    if (wk->type == 0 || wk->type != once) {
        ang.x = -Vu0Atan2f(normal.y, len);
        ang.y = Vu0Atan2f(normal.x, normal.z);
    } else {
        ang.x = 0.0f;
        ang.y = 1.0f;
    }
    ang.z = 0.0f;
    PSVECScale(&normal, &ofs, 30.0f);
    PSVECAdd(&hit, &ofs, &hit);
    switch (wk->type) {
    case 0:
    default: {
        float height;
        if (GetWaterHeight(hit, &height) && hit.y <= height) {
            hit.y = height;
            EstSet(NULL, -1, &hit, NULL, EST_ROOM, 13, 0, 0, NULL, NULL);
        } else {
            EstSet(NULL, -1, &hit, &ang, EST_ROOM, 11, 0, 0, NULL, NULL);
        }
        break;
    }
    case 1:
        EstSet(NULL, -1, &hit, &ang, EST_ROOM, 5, 0, 0, NULL, NULL);
        SndCall(6, 5, &hit, 0, 0, NULL);
        break;
    }
    return 0;
}

/* The pad shakes when something explodes on it. */
static void Battery_HitVib(cObjBattery* obj)
{
    BATTERY_WORK* wk = &obj->wk;
    static u32 vib_time0 = 10;
    static u32 vib_power0 = 0xFF;
    static u32 vib_time1 = 5;
    static u32 vib_power1 = 0x20;

    for (int i = 0; i < 3; i++) {
        if (wk->hit[i]) {
            u8 wep = wk->hit[i]->ckDmgWeapon();
            wk->hit[i]->clearDmgWeapon();
            switch (wep) {
            case WEP_BLAST:
                VibSet(vib_time0, vib_power0, 0, 1);
                break;
            case WEP_TOMPSON:
                VibSet(vib_time1, vib_power1, 0, 1);
                break;
            }
        }
    }
}

void cObjBattery::setBreak()
{
    for (u32 i = 0; i < 3; i++) {
        if (wk.hit[i]) {
            wk.hit[i]->hp = 0;
            wk.hit[i] = NULL;
        }
    }
    be_flag &= ~BE_TRANS;
}

Mtx* cObjBattery::getBarrelMtx()
{
    return &getPartsPtr(1)->mat;
}
