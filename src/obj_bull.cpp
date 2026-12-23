/* The bulldozer that Ashley drives in rooms 30f and 334. */
#include "obj_bull.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "em.h"
#include "em10.h"
#include "em_atck.h"
#include "em_wep.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "roomdata.h"
#include "sub.h"
#include "vu0math.h"

#define RoomData(no) DataAdr(pG->room_data, no)

static void Bull_Wait(cObjBull* obj);
static void Bull_Break1st(cObjBull* obj);
static void Bull_Move1(cObjBull* obj);
static void Bull_Break2nd(cObjBull* obj);
static void Bull_Move2(cObjBull* obj);
static void Bull_LiftWait(cObjBull* obj);
static void Bull_Lift(cObjBull* obj);
static void Bull_Move3(cObjBull* obj);
static void Bull_Break3rd(cObjBull* obj);
static void Bull_Move4(cObjBull* obj);
static void Bull_Break4th(cObjBull* obj);
static void Bull_Goal(cObjBull* obj);
static void Bull_SatOff(cObjBull* obj);
static void Bull_SatSet(cObjBull* obj, int front);
static void Bull_MatSave(cObjBull* obj);
static int Bull_RideCkOld(cObjBull* obj, tagVec* pos);
static int Bull_RideCk(cObjBull* obj, tagVec* pos);
static void Bull_MoveCalc(cObjBull* obj);
static void Bull_Carry(cObjBull* obj, cEm* em);
static void Bull_CarryPl(cObjBull* obj);
static void Bull_CarryEm(cObjBull* obj);
static void Bull_WepHitCk(cObjBull* obj);
static void Bull_SubDrive(cSubChar* sub);
static void Bull_SubStart(cSubChar* sub);
static void Bull_SubLookBack(cSubChar* sub);
static void Bull_SubFinger(cSubChar* sub);
static void Bull_SubDamage(cSubChar* sub);
static int Bull_SubEmCk();

u8 Bull_parts = 2; /* the part of the model that one can stand on */

static void (*Bull_move_tbl[])(cObjBull*) = {
    Bull_Wait,
    Bull_Break1st,
    Bull_Move1,
    Bull_Break2nd,
    Bull_Move2,
    Bull_LiftWait,
    Bull_Lift,
    Bull_Move3,
    Bull_Break3rd,
    Bull_Move4,
    Bull_Break4th,
    Bull_Goal,
};

Mtx Bull_MatOld; /* that part in the frame before */
Vec Bull_vec;    /* how far it has moved */
float Bull_dir;    /* and turned */

cObjBull* SetBull(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u32 start)
{
    cObjBull* obj = (cObjBull*)ObjMgr.create(cObjMgr::ID_BULL);
    BULL_WORK* wk;
    u32 i;

    if (obj == NULL) {
        return NULL;
    }
    wk = &obj->wk;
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
    if (!obj->modelInit(model, tpl)) {
        ObjMgr.destroy(obj);
        return NULL;
    }
    obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 5000.0f, 5000.0f, 5000.0f }, 4);
    obj->atari_info.init(0.0f, 1000.0f, -700.0f, 350.0f, 700.0f, 700.0f, 1000.0f, 0, 2, 0);
    obj->atari_info.off();
    wk->sat = NULL;
    wk->sat_front = NULL;
    wk->eat = NULL;
    wk->ride = 0;
    for (i = 0; i < 12; i++) {
        wk->motion[i] = NULL;
    }
    wk->break_num[0] = 1;
    wk->break_num[1] = 3;
    wk->break_num[2] = 1;
    wk->break_num[3] = 3;
    wk->field_0x50 = wk->start = start;
    wk->adjust = 1;
    obj->setRno(0, 0, 0, 0);
    Bull_SatSet(obj, 0);
    return obj;
}

void cObjBull::move()
{
    Bull_SatOff(this);
    Bull_move_tbl[r_no[0]](this);
}

static void Bull_Wait(cObjBull* obj)
{
    BULL_WORK* wk = &obj->wk;

    Bull_MatSave(obj);
    wk->timer = 0;
    wk->move_frame = 0;
    if (wk->motion[0]) {
        MotionSetCore(obj, &obj->motion, wk->motion[0], NULL, 0, 0x8001, 0);
        MotionMove(obj, NULL);
    } else {
        obj->matUpdate();
    }
    obj->partsWorldCalc();
    Bull_SatSet(obj, 0);
}

/* Drives against a gate until it breaks. */
static void Bull_Break1st(cObjBull* obj)
{
    BULL_WORK* wk = &obj->wk;

    Bull_MatSave(obj);
    switch (obj->r_no[2]) {
    case 0:
        SndCall(6, 0x6, &obj->parts[2].world, 0, 0, obj);
        SndCall(6, 0x7, &obj->parts[2].world, 0, 0, obj);
        wk->field_0x62 = 0;
        wk->move_frame = 0;
        obj->r_no[2]++;
    case 1:
        MotionSetCore(obj, &obj->motion, wk->motion[0], NULL, 0, 0x8001, 0);
        MotionMove(obj, NULL);
        if (pG->sub_life > 0) {
            SetSubBulldozer(Bull_SubStart, Bull_SubDamage);
        }
        obj->r_no[2]++;
        break;
    case 2:
        MotionSetCore(obj, &obj->motion, wk->motion[0], NULL, 0, 0x8001, 0);
        if (wk->break_num[0] == 0 || --wk->break_num[0] == 0) {
            wk->flag |= 2;
        }
        obj->r_no[2]++;
    case 3:
        if (MotionMove(obj, NULL)) {
            if (wk->break_num[0] == 0) {
                obj->setRno(2, 0, 0, 0);
            } else {
                obj->r_no[2] = 0;
            }
        }
        break;
    }
    obj->partsWorldCalc();
    Bull_MoveCalc(obj);
    if (wk->ride) {
        Bull_CarryPl(obj);
    }
    Bull_CarryEm(obj);
    Bull_SatSet(obj, 1);
    Bull_WepHitCk(obj);
    wk->move_frame++;
}

static void Bull_Move1(cObjBull* obj)
{
    BULL_WORK* wk = &obj->wk;

    Bull_MatSave(obj);
    switch (obj->r_no[2]) {
    case 0:
        wk->move_frame = 0;
        MotionSetCore(obj, &obj->motion, wk->motion[1], NULL, 0, 0x8001, 0);
        SndCall(6, 0x8, &obj->parts[2].world, 0, 0, obj);
        SndCall(6, 0x9, &obj->parts[2].world, 0, 0, obj);
        obj->r_no[2]++;
    case 1:
        wk->timer++;
        if (MotionMove(obj, NULL)) {
            obj->setRno(3, 0, 0, 0);
        }
        break;
    }
    obj->partsWorldCalc();
    Bull_MoveCalc(obj);
    if (wk->ride) {
        Bull_CarryPl(obj);
    }
    Bull_CarryEm(obj);
    Bull_SatSet(obj, 1);
    Bull_WepHitCk(obj);
    wk->move_frame++;
}

static void Bull_Break2nd(cObjBull* obj)
{
    BULL_WORK* wk = &obj->wk;

    Bull_MatSave(obj);
    switch (obj->r_no[2]) {
    case 0:
        wk->move_frame = 0;
        SndCall(6, 0xA, &obj->parts[2].world, 0, 0, obj);
        SndCall(6, 0xB, &obj->parts[2].world, 0, 0, obj);
        wk->field_0x62 = 0;
        obj->r_no[2]++;
    case 1:
        MotionSetCore(obj, &obj->motion, wk->motion[2], NULL, 0, 0x8001, 0);
        MotionMove(obj, NULL);
        if (pG->sub_life > 0) {
            SetSubBulldozer(Bull_SubStart, Bull_SubDamage);
        }
        obj->r_no[2]++;
        break;
    case 2:
        MotionSetCore(obj, &obj->motion, wk->motion[2], NULL, 0, 0x8001, 0);
        if (wk->break_num[1] == 0 || --wk->break_num[1] == 0) {
            wk->flag |= 4;
        }
        obj->r_no[2]++;
    case 3:
        if (MotionMove(obj, NULL)) {
            if (wk->break_num[1] == 0) {
                obj->setRno(4, 0, 0, 0);
            } else {
                obj->r_no[2] = 0;
            }
        }
        break;
    }
    obj->partsWorldCalc();
    Bull_MoveCalc(obj);
    if (wk->ride) {
        Bull_CarryPl(obj);
    }
    Bull_CarryEm(obj);
    Bull_SatSet(obj, 1);
    Bull_WepHitCk(obj);
    wk->move_frame++;
}

static void Bull_Move2(cObjBull* obj)
{
    BULL_WORK* wk = &obj->wk;

    Bull_MatSave(obj);
    switch (obj->r_no[2]) {
    case 0:
        wk->move_frame = 0;
        SndCall(6, 0x8, &obj->parts[2].world, 0, 0, obj);
        SndCall(6, 0x9, &obj->parts[2].world, 0, 0, obj);
        MotionSetCore(obj, &obj->motion, wk->motion[3], NULL, 0, 0x8001, 0);
        obj->r_no[2]++;
    case 1:
        wk->timer++;
        if (MotionMove(obj, NULL)) {
            obj->setRno(5, 0, 0, 0);
        }
        break;
    }
    obj->partsWorldCalc();
    Bull_MoveCalc(obj);
    if (wk->ride) {
        Bull_CarryPl(obj);
    }
    Bull_CarryEm(obj);
    Bull_SatSet(obj, 1);
    Bull_WepHitCk(obj);
    wk->move_frame++;
}

/* Stands at the end of its way until the lift is there. */
static void Bull_LiftWait(cObjBull* obj)
{
    BULL_WORK* wk = &obj->wk;

    Bull_MatSave(obj);
    switch (obj->r_no[2]) {
    case 0:
        wk->move_frame = 0;
        SndCall(6, 0xA, &obj->parts[2].world, 0, 0, obj);
        SndCall(6, 0xB, &obj->parts[2].world, 0, 0, obj);
        obj->r_no[2]++;
    case 1:
        MotionSetCore(obj, &obj->motion, wk->motion[3], NULL, 0, 0x8001, (*(u16*)wk->motion[3] & 0x3FFF) - 1);
        MotionMove(obj, NULL);
        if (RMF_CK(RMF_LIFT_GOES)) {
            obj->setRno(6, 0, 0, 0);
        }
        break;
    }
    obj->partsWorldCalc();
    Bull_MoveCalc(obj);
    if (wk->ride) {
        Bull_CarryPl(obj);
    }
    Bull_CarryEm(obj);
    Bull_SatSet(obj, 0);
    wk->move_frame++;
}

static void Bull_Lift(cObjBull* obj)
{
    BULL_WORK* wk = &obj->wk;

    Bull_MatSave(obj);
    switch (obj->r_no[2]) {
    case 0:
        wk->move_frame = 0;
        MotionSetCore(obj, &obj->motion, wk->motion[4], NULL, 0, 0x8001, 0);
        SndCall(6, 0xA, &obj->parts[2].world, 0, 0, obj);
        SndCall(6, 0xB, &obj->parts[2].world, 0, 0, obj);
        wk->flag |= 0x20;
        obj->r_no[2]++;
    case 1:
        wk->timer++;
        if (MotionMove(obj, NULL)) {
            wk->flag |= 0x100;
            obj->r_no[2]++;
        }
        break;
    case 2:
        obj->r_no[2]++;
    case 3:
        MotionMove(obj, NULL);
        if (RMF_CK(RMF_LIFT_LEAVE)) {
            obj->setRno(7, 0, 0, 0);
        }
        break;
    }
    obj->partsWorldCalc();
    Bull_MoveCalc(obj);
    if (wk->ride) {
        Bull_CarryPl(obj);
    }
    Bull_CarryEm(obj);
    Bull_SatSet(obj, 0);
    wk->move_frame++;
}

static void Bull_Move3(cObjBull* obj)
{
    BULL_WORK* wk = &obj->wk;

    Bull_MatSave(obj);
    switch (obj->r_no[2]) {
    case 0:
        wk->move_frame = 0;
        MotionSetCore(obj, &obj->motion, wk->motion[5], NULL, 0, 0x8001, 0);
        SndCall(6, 0x8, &obj->parts[2].world, 0, 0, obj);
        SndCall(6, 0x9, &obj->parts[2].world, 0, 0, obj);
        wk->flag &= ~0x20;
        obj->r_no[2]++;
    case 1:
        wk->timer++;
        if (MotionMove(obj, NULL)) {
            obj->setRno(8, 0, 0, 0);
        }
        break;
    }
    obj->partsWorldCalc();
    Bull_MoveCalc(obj);
    if (wk->ride) {
        Bull_CarryPl(obj);
    }
    Bull_CarryEm(obj);
    Bull_SatSet(obj, 1);
    Bull_WepHitCk(obj);
    wk->move_frame++;
}

static void Bull_Break3rd(cObjBull* obj)
{
    BULL_WORK* wk = &obj->wk;

    Bull_MatSave(obj);
    switch (obj->r_no[2]) {
    case 0:
        wk->move_frame = 0;
        SndCall(6, 0xA, &obj->parts[2].world, 0, 0, obj);
        SndCall(6, 0xB, &obj->parts[2].world, 0, 0, obj);
        wk->field_0x62 = 0;
        obj->r_no[2]++;
    case 1:
        MotionSetCore(obj, &obj->motion, wk->motion[6], NULL, 0, 0x8001, 0);
        MotionMove(obj, NULL);
        if (pG->sub_life > 0) {
            SetSubBulldozer(Bull_SubStart, Bull_SubDamage);
        }
        obj->r_no[2]++;
        break;
    case 2:
        MotionSetCore(obj, &obj->motion, wk->motion[6], NULL, 0, 0x8001, 0);
        if (wk->break_num[2] == 0 || --wk->break_num[2] == 0) {
            wk->flag |= 8;
        }
        obj->r_no[2]++;
    case 3:
        if (MotionMove(obj, NULL)) {
            if (wk->break_num[2] == 0) {
                obj->setRno(9, 0, 0, 0);
            } else {
                obj->r_no[2] = 0;
            }
        }
        break;
    }
    obj->partsWorldCalc();
    Bull_MoveCalc(obj);
    if (wk->ride) {
        Bull_CarryPl(obj);
    }
    Bull_CarryEm(obj);
    Bull_SatSet(obj, 1);
    Bull_WepHitCk(obj);
    wk->move_frame++;
}

static void Bull_Move4(cObjBull* obj)
{
    BULL_WORK* wk = &obj->wk;

    Bull_MatSave(obj);
    switch (obj->r_no[2]) {
    case 0:
        wk->move_frame = 0;
        MotionSetCore(obj, &obj->motion, wk->motion[7], NULL, 0, 0x8001, 0);
        SndCall(6, 0x8, &obj->parts[2].world, 0, 0, obj);
        SndCall(6, 0x9, &obj->parts[2].world, 0, 0, obj);
        obj->r_no[2]++;
    case 1:
        wk->timer++;
        if (MotionMove(obj, NULL)) {
            obj->setRno(10, 0, 0, 0);
        }
        break;
    }
    obj->partsWorldCalc();
    Bull_MoveCalc(obj);
    if (wk->ride) {
        Bull_CarryPl(obj);
    }
    Bull_CarryEm(obj);
    Bull_SatSet(obj, 1);
    Bull_WepHitCk(obj);
    wk->move_frame++;
}

static void Bull_Break4th(cObjBull* obj)
{
    BULL_WORK* wk = &obj->wk;

    Bull_MatSave(obj);
    switch (obj->r_no[2]) {
    case 0:
        wk->move_frame = 0;
        wk->field_0x62 = 0;
        SndCall(6, 0xA, &obj->parts[2].world, 0, 0, obj);
        SndCall(6, 0xB, &obj->parts[2].world, 0, 0, obj);
        obj->r_no[2]++;
    case 1:
        MotionSetCore(obj, &obj->motion, wk->motion[8], NULL, 0, 0x8001, 0);
        MotionMove(obj, NULL);
        if (pG->sub_life > 0) {
            SetSubBulldozer(Bull_SubStart, Bull_SubDamage);
        }
        obj->r_no[2]++;
        break;
    case 2:
        MotionSetCore(obj, &obj->motion, wk->motion[8], NULL, 0, 0x8001, 0);
        if (wk->break_num[3] == 0 || --wk->break_num[3] == 0) {
            wk->flag |= 0x10;
        }
        obj->r_no[2]++;
    case 3:
        if (MotionMove(obj, NULL)) {
            if (wk->break_num[3] == 0) {
                obj->setRno(11, 0, 0, 0);
            } else {
                obj->r_no[2] = 0;
            }
        }
        break;
    }
    obj->partsWorldCalc();
    Bull_MoveCalc(obj);
    if (wk->ride) {
        Bull_CarryPl(obj);
    }
    Bull_CarryEm(obj);
    Bull_SatSet(obj, 1);
    Bull_WepHitCk(obj);
    wk->move_frame++;
}

/* The last part of the way: the truck is hit, or missed. */
static void Bull_Goal(cObjBull* obj)
{
    BULL_WORK* wk = &obj->wk;

    Bull_MatSave(obj);
    switch (obj->r_no[2]) {
    case 0:
        wk->move_frame = 0;
        MotionSetCore(obj, &obj->motion, wk->motion[9], NULL, 0, 0x8001, 0);
        SndCall(6, 0x8, &obj->parts[2].world, 0, 0, obj);
        SndCall(6, 0x9, &obj->parts[2].world, 0, 0, obj);
        wk->lift_frame = (*(u16*)wk->motion[9] & 0x3FFF) - 30;
        wk->flag |= 0x40;
        wk->field_0x62 = 0;
        wk->break_truck = 0;
        obj->r_no[2]++;
    case 1:
        wk->timer++;
        if (MotionMove(obj, NULL)) {
            if (wk->break_truck) {
                obj->r_no[2] = 2;
            } else {
                obj->r_no[2] = 4;
            }
        }
        break;
    case 2:
        MotionSetCore(obj, &obj->motion, wk->motion[10], NULL, 0, 0x8201, 0);
        if (pG->sub_life > 0) {
            SetSubBulldozer(Bull_SubStart, Bull_SubDamage);
        }
        obj->r_no[2]++;
    case 3:
        wk->timer++;
        if (MotionMove(obj, NULL)) {
            wk->flag |= 1;
        }
        break;
    case 4:
        MotionSetCore(obj, &obj->motion, wk->motion[11], NULL, 0, 0x8001, 0);
        wk->flag |= 0x80;
        obj->r_no[2]++;
    case 5:
        wk->timer++;
        MotionMove(obj, NULL);
        break;
    }
    obj->partsWorldCalc();
    Bull_MoveCalc(obj);
    if (wk->ride) {
        Bull_CarryPl(obj);
    }
    Bull_CarryEm(obj);
    Bull_SatSet(obj, 1);
    Bull_WepHitCk(obj);
    wk->move_frame++;
}

static void Bull_SatOff(cObjBull* obj)
{
    BULL_WORK* wk = &obj->wk;

    if (wk->sat) {
        wk->sat->flag &= ~4;
    }
    if (wk->sat_front) {
        wk->sat_front->flag &= ~4;
    }
    if (wk->eat) {
        wk->eat->flag &= ~4;
    }
}

/* Puts the hit models where it is now. */
static void Bull_SatSet(cObjBull* obj, int front)
{
    BULL_WORK* wk = &obj->wk;
    Vec pos;
    Vec ang;
    Vec dir;

    cParts* parts = obj->getPartsPtr(Bull_parts);
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    PSMTXMultVecSR(parts->mat, &dir, &dir);
    ang.x = 0.0f;
    ang.y = Vu0Atan2f(dir.x, dir.z);
    ang.z = 0.0f;
    pos = parts->world;
    pos.y += 500.0f;
    if (wk->sat) {
        wk->sat->flag |= 4;
        wk->sat->setCoord(pos, ang);
    } else if (pG->room_no == 0x334) {
        wk->sat = SatMgr.create(RoomData(42), 0, &pos, &ang, 3);
    } else {
        wk->sat = SatMgr.create(RoomData(42), 0, &pos, &ang, 5);
    }
    if (wk->eat) {
        wk->eat->flag |= 4;
        wk->eat->setCoord(pos, ang);
    } else if (pG->room_no == 0x334) {
        wk->eat = EatMgr.create(RoomData(42), 0, &pos, &ang, 4);
    } else {
        wk->eat = EatMgr.create(RoomData(42), 0, &pos, &ang, 1);
    }
    if (front) {
    if (wk->sat_front) {
            wk->sat_front->flag |= 4;
            wk->sat_front->setCoord(pos, ang);
        } else if (pG->room_no == 0x334) {
            wk->sat_front = SatMgr.create(RoomData(42), 0, &pos, &ang, 5);
        } else {
            wk->sat_front = SatMgr.create(RoomData(42), 0, &pos, &ang, 2);
        }
    }
}

void cObjBull::setMotion(u32* data)
{
    BULL_WORK* w = &wk;

    w->motion[0] = (void*)data[0];
    w->motion[1] = (void*)data[1];
    w->motion[2] = (void*)data[2];
    w->motion[3] = (void*)data[3];
    w->motion[4] = (void*)data[4];
    w->motion[5] = (void*)data[5];
    w->motion[6] = (void*)data[6];
    w->motion[7] = (void*)data[7];
    w->motion[8] = (void*)data[8];
    w->motion[9] = (void*)data[9];
    w->motion[10] = (void*)data[10];
    w->motion[11] = (void*)data[11];
    MotionSetCore(this, &motion, (void*)data[0], NULL, 0, 0x8001, 0);
}

static void Bull_MatSave(cObjBull* obj)
{
    PSMTXCopy(obj->getPartsPtr(Bull_parts)->mat, Bull_MatOld);
}

/* Was this place on it in the frame before? */
static int Bull_RideCkOld(cObjBull* obj, tagVec* pos)
{
    Mtx inv;
    Vec v;

    PSMTXInverse(Bull_MatOld, inv);
    PSMTXMultVec(inv, pos, &v);
    if (v.x > -2300.0f && v.x < 2300.0f && v.y > -500.0f && v.y < 1000.0f && v.z > -4400.0f && v.z < 4400.0f) {
        return 1;
    }
    return 0;
}

/* Is it there now? */
static int Bull_RideCk(cObjBull* obj, tagVec* pos)
{
    Mtx inv;
    Vec v;

    PSMTXInverse(obj->getPartsPtr(Bull_parts)->mat, inv);
    PSMTXMultVec(inv, pos, &v);
    if (v.x > -2300.0f && v.x < 2300.0f && v.y > 0.0f && v.y < 1000.0f && v.z > -4400.0f && v.z < 4400.0f) {
        return 1;
    }
    return 0;
}

static void Bull_MoveCalc(cObjBull* obj)
{
    Vec pos;
    Vec old;
    Vec dir;

    old.x = 0.0f;
    old.y = 500.0f;
    old.z = 0.0f;
    PSMTXMultVec(Bull_MatOld, &old, &old);
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    PSMTXMultVecSR(Bull_MatOld, &dir, &dir);
    float old_ang = Vu0Atan2f(dir.x, dir.z);
    cParts* parts = obj->getPartsPtr(Bull_parts);
    pos.x = 0.0f;
    pos.y = 500.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->mat, &pos, &pos);
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    PSMTXMultVecSR(parts->mat, &dir, &dir);
    float ang = Vu0Atan2f(dir.x, dir.z);
    PSVECSubtract(&pos, &old, &Bull_vec);
    Bull_dir = Muku2(old_ang, ang, 3.14159265f);
}

/* Moves somebody who stands on it with it. */
static void Bull_Carry(cObjBull* obj, cEm* em)
{
    BULL_WORK* wk = &obj->wk;

    if (Bull_RideCkOld(obj, &em->pos)) {
        em->be_flag |= BE_RIDE;
        if (wk->adjust) {
            Mtx inv;
            Vec pos;
            Vec move;
            cParts* parts = obj->getPartsPtr(Bull_parts);
            PSMTXInverse(Bull_MatOld, inv);
            PSMTXMultVec(inv, &em->pos, &pos);
            PSMTXMultVec(parts->mat, &pos, &pos);
            PSVECSubtract(&pos, &em->pos, &move);
            PSVECAdd(&em->catch_pos, &move, &em->catch_pos);
            em->ang.y += Bull_dir;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
            em->setPos(pos);
            if (em->id == 0) {
                if (CamCtrl.extra) {
                    PSVECAdd(&CamCtrl.extra->target, &move, &CamCtrl.extra->target);
                    PSVECAdd(&CamCtrl.extra->pos, &move, &CamCtrl.extra->pos);
                }
                pG->camera_move = move;
            }
        }
    }
}

static void Bull_CarryPl(cObjBull* obj)
{
    if (obj->wk.adjust_func) {
        obj->wk.adjust_func();
    }
    Bull_Carry(obj, pPL);
}

static void Bull_CarryEm(cObjBull* obj)
{
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (em->isAlive()) {
            if (em->id == EM_ID_WEP) {
                ((cEmWep*)em)->setParentMatCalc(1);
            } else if (em->id == 3) {
                Bull_Carry(obj, em);
            } else if (em->id >= 0x10) {
                if (em->id < EM_ID_DOOR) {
                    Bull_Carry(obj, em);
                }
            }
        }
    }
}

/* Is this place on it? Then local becomes the place in the part that carries it. */
int cObjBull::ckBullRide(tagVec* pos, u8* parts, tagVec* local)
{
    if (!Bull_RideCk(this, pos)) {
        return 0;
    } else {
        Mtx inv;
        getPartsPtr(Bull_parts);
        PSMTXInverse(Bull_MatOld, inv);
        if (local) {
            PSMTXMultVec(inv, pos, local);
        }
        if (parts) {
            *parts = Bull_parts;
        }
        return 1;
    }
}

/* Where does it take this place in this frame? */
int cObjBull::ckBullRideAdjust(tagVec* pos, tagVec* moved)
{
    if (!Bull_RideCkOld(this, pos)) {
        return 0;
    }
    Mtx inv;
    Vec v;
    cParts* parts = getPartsPtr(Bull_parts);
    PSMTXInverse(Bull_MatOld, inv);
    PSMTXMultVec(inv, pos, &v);
    PSMTXMultVec(parts->mat, &v, moved);
    return 1;
}

/* Hits what stands in front of its shovel while it is fast. */
static void Bull_WepHitCk(cObjBull* obj)
{
    cParts* parts = obj->getPartsPtr(4);
    Vec v;

    if (SquareDistance(&parts->world, &parts->older_world) < 2500.0f) {
        return;
    }
    v.x = 0.0f;
    v.y = 500.0f;
    v.z = 2500.0f;
    PSMTXMultVec(parts->mat, &v, &v);
    PlWepHitCheck2(NULL, &v, &v, WEP_BLAST, 3, 1000.0f);
    v.x = 1000.0f;
    v.y = 500.0f;
    v.z = 2500.0f;
    PSMTXMultVec(parts->mat, &v, &v);
    PlWepHitCheck2(NULL, &v, &v, WEP_BLAST, 3, 1000.0f);
    v.x = 2000.0f;
    v.y = 500.0f;
    v.z = 2500.0f;
    PSMTXMultVec(parts->mat, &v, &v);
    PlWepHitCheck2(NULL, &v, &v, WEP_BLAST, 3, 1000.0f);
    v.x = -1000.0f;
    v.y = 500.0f;
    v.z = 2500.0f;
    PSMTXMultVec(parts->mat, &v, &v);
    PlWepHitCheck2(NULL, &v, &v, WEP_BLAST, 3, 1000.0f);
    v.x = -2000.0f;
    v.y = 500.0f;
    v.z = 2500.0f;
    PSMTXMultVec(parts->mat, &v, &v);
    PlWepHitCheck2(NULL, &v, &v, WEP_BLAST, 3, 1000.0f);
}

int cObjBull::ckGoal()
{
    return wk.flag & 1;
}

/* The ride begins; stay: 0 = the player is put on it */
void cObjBull::setRide(u32 stay)
{
    cObjBull* obj = this;
    BULL_WORK* w = &obj->wk;
    cParts* parts = obj->getPartsPtr(Bull_parts);
    Vec pos;

    if (stay == 0) {
        pos = parts->world;
        pos.y += 1000.0f;
        pPL->setPos(pos);
    }
    STA_ON(STATUS_FLAG_1A);
    w->ride = 1;
    if (pSUB) {
        pos = parts->world;
        pos.y += 1000.0f;
        pos.z += -500.0f;
        pSUB->setPos(pos);
    }
    w->move_frame = 0;
    switch (w->start) {
    case 0:
    default:
        obj->setRno(1, 0, 0, 0);
        break;
    case 1:
        obj->setRno(4, 0, 0, 0);
        break;
    case 2:
        obj->setRno(5, 0, 0, 0);
        break;
    case 3:
        obj->setRno(7, 0, 0, 0);
        break;
    case 4:
        obj->setRno(9, 0, 0, 0);
        break;
    }
}

int cObjBull::ckBreak1st()
{
    if (wk.flag & 2) {
        return 1;
    }
    return 0;
}

int cObjBull::ckBreak2nd()
{
    if (wk.flag & 4) {
        return 1;
    }
    return 0;
}

int cObjBull::ckBreak3rd()
{
    if (wk.flag & 8) {
        return 1;
    }
    return 0;
}

int cObjBull::ckBreak4th()
{
    if (wk.flag & 0x10) {
        return 1;
    }
    return 0;
}

int cObjBull::ckLift()
{
    if (wk.flag & 0x20) {
        return 1;
    }
    return 0;
}

int cObjBull::ckTruckGo()
{
    if (wk.flag & 0x40) {
        return 1;
    }
    return 0;
}

int cObjBull::ckLiftWait()
{
    if (wk.flag & 0x100) {
        return 1;
    }
    return 0;
}

/* The partner sits at the wheel. */
inline void Bull_SubPosSet(cSubChar* sub)
{
    if (sub->catch_em) {
        cParts* parts = sub->catch_em->getPartsPtr(2);
        Vec v;
        v.x = 0.0f;
        v.y = 452.29f;
        v.z = 3173.64f;
        PSMTXMultVec(parts->mat, &v, &sub->pos);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 1.0f;
        PSMTXMultVecSR(parts->mat, &v, &v);
        sub->ang.y = Vu0Atan2f(v.x, v.z);
    }
}

static void Bull_SubDrive(cSubChar* sub)
{
    STA_ON(STATUS_FLAG_48);
    sub->setStatus(EM_STATUS_3);
    switch (sub->r_no[2]) {
    case 0:
        sub->atari_info.off();
        if (sub->r_no[3]) {
            MotionSetCore(sub, &sub->motion, (void*)RoomData(23), NULL, 0, 5, 0);
        } else {
            MotionSetCore(sub, &sub->motion, (void*)RoomData(23), NULL, 3, 5, 0);
        }
        sub->work0 = Rnd() % 100;
        sub->r_no[2]++;
    case 1:
        Bull_SubPosSet(sub);
        MotionMove(sub, NULL);
        if (sub->work0) {
            sub->work0--;
        } else if (Bull_SubEmCk()) {
            if (pG->sub_life > 0) {
                SetSubBulldozer(Bull_SubLookBack, Bull_SubDamage);
            }
        }
        break;
    }
}

static void Bull_SubStart(cSubChar* sub)
{
    STA_ON(STATUS_FLAG_48);
    sub->setStatus(EM_STATUS_3);
    switch (sub->r_no[2]) {
    case 0:
        sub->atari_info.off();
        if (pG->sub_costume == 2) {
            MotionClear(sub, 1);
        }
        MotionSetCore(sub, &sub->motion, (void*)RoomData(24), NULL, 3, 1, 0);
        sub->r_no[2]++;
    case 1:
        Bull_SubPosSet(sub);
        if (MotionMove(sub, NULL)) {
            if (pG->sub_life > 0) {
                SetSubBulldozer(Bull_SubDrive, Bull_SubDamage);
            }
        }
        break;
    }
}

/* An enemy is on it. */
static void Bull_SubLookBack(cSubChar* sub)
{
    cParts* parts;

    STA_ON(STATUS_FLAG_48);
    sub->setStatus(EM_STATUS_3);
    switch (sub->r_no[2]) {
    case 0:
        sub->atari_info.off();
        MotionSetCore(sub, &sub->motion, (void*)RoomData(39), NULL, 3, 1, 0);
        parts = sub->getPartsPtr(3);
        if (sub->r_no[3]) {
            SndStop(sub->snd_id, 0);
            sub->snd_id = SndCall(6, 3, &parts->world, 0, 0, sub);
        } else {
            SndStop(sub->snd_id, 0);
            sub->snd_id = SndCall(6, 0x19, &parts->world, 0, 0, sub);
        }
        sub->r_no[2]++;
    case 1:
        Bull_SubPosSet(sub);
        if (MotionMove(sub, NULL)) {
            if (pG->sub_life > 0) {
                SetSubBulldozer(Bull_SubDrive, Bull_SubDamage);
            }
        }
        break;
    }
}

static void Bull_SubFinger(cSubChar* sub)
{
    STA_ON(STATUS_FLAG_48);
    sub->setStatus(EM_STATUS_3);
    switch (sub->r_no[2]) {
    case 0:
        sub->atari_info.off();
        MotionSetCore(sub, &sub->motion, (void*)RoomData(40), NULL, 3, 1, 0);
        sub->r_no[2]++;
    case 1:
        Bull_SubPosSet(sub);
        if (MotionMove(sub, NULL)) {
            if (pG->sub_life > 0) {
                SetSubBulldozer(Bull_SubDrive, Bull_SubDamage);
            }
        }
        break;
    }
}

static void Bull_SubDamage(cSubChar* sub)
{
    int damage;

    STA_ON(STATUS_FLAG_48);
    sub->setStatus(EM_STATUS_3);
    sub->dmg_info.time = 2;
    switch (sub->r_no[2]) {
    case 0:
        sub->atari_info.off();
        damage = 0;
        switch (sub->dmg_info.kind) {
        case WEP_LAUNCHER:
        case WEP_BLAST:
        case WEP_HAND_GRE:
            if (!(sub->dmg_info.dist2 < 9000000.0f)) {
                damage = 500;
                break;
            }
        default:
            damage = 9999;
            break;
        case WEP_ENEMY:
            damage = 500;
            break;
        case WEP_MINE:
        case WEP_GRE_LIGHT:
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
        case WEP_KLAUSER_GRE_LIGHT:
            break;
        }
        LifeDownSet(sub, damage, 0);
        if (pG->sub_life <= 0) {
            MotionSetCore(sub, &sub->motion, (void*)RoomData(26), NULL, 3, 1, 0);
            SndStop(sub->snd_id, 0);
            sub->snd_id = SndCall(8, 0xD, &sub->parts->world, sub->id, 0, NULL);
        } else {
            MotionSetCore(sub, &sub->motion, (void*)RoomData(25), NULL, 3, 1, 0);
            sub->dmg_info.time = 1;
            SndStop(sub->snd_id, 0);
            sub->snd_id = SndCall(8, 9, &sub->parts->world, sub->id, 0, NULL);
        }
        sub->r_no[2]++;
    case 1:
        Bull_SubPosSet(sub);
        if (MotionMove(sub, NULL)) {
            if (pG->sub_life > 0) {
                SetSubBulldozer(Bull_SubDrive, Bull_SubDamage);
            }
        }
        break;
    }
}

void cObjBull::setSubBullDrive()
{
    if (pSUB) {
        if (pG->sub_life > 0) {
            SetSubBulldozer(Bull_SubDrive, Bull_SubDamage);
            pSUB->r_no[3] = 1;
            pSUB->catch_em = (cEm*)this;
        }
    }
}

void cObjBull::setSubBullFinger()
{
    if (pSUB) {
        if (pG->sub_life > 0) {
            SetSubBulldozer(Bull_SubFinger, Bull_SubDamage);
            pSUB->catch_em = (cEm*)this;
        }
    }
}

void cObjBull::setSubBullLookBack()
{
    if (pSUB) {
        if (pG->sub_life > 0) {
            SetSubBulldozer(Bull_SubLookBack, Bull_SubDamage);
            pSUB->r_no[3] = 1;
            pSUB->catch_em = (cEm*)this;
        }
    }
}

int cObjBull::getMoveFrameToLift()
{
    return wk.move_frame;
}

int cObjBull::getMoveFrameRtn()
{
    return wk.move_frame;
}

void cObjBull::setAdjustMode(u32 on, void (*func)())
{
    BULL_WORK* w = &wk;

    w->adjust = on;
    w->adjust_func = func;
}

void cObjBull::setBreakTruck()
{
    wk.break_truck = 1;
}

/* Is there an enemy near the partner? The place between z and her counts. */
static int Bull_SubEmCk()
{
    Mtx inv;
    Vec v;

    if (pSUB == NULL) {
        return 0;
    }
    PSMTXInverse(pSUB->mat, inv);
    float z = -1000.0f;
    PSMTXMultVec(inv, &pPL->pos, &v);
    if (v.x < -2000.0f) {
        z = -6000.0f;
    }
    if (v.x < -2000.0f) {
        z = -6000.0f;
    }
    if (v.z < -6000.0f) {
        z = -6000.0f;
    }
    if (v.z > 0.0f) {
        z = -6000.0f;
    }
    if (v.y < -1000.0f) {
        z = -6000.0f;
    }
    if (v.y > 2000.0f) {
        z = -6000.0f;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (em->isAlive() && IsGanado(em->id) && em->hp > 0 && em->be_flag & BE_TRANS) {
            PSMTXMultVec(inv, &em->pos, &v);
            if (v.x < -2000.0f) {
                continue;
            }
            if (v.x > 2000.0f) {
                continue;
            }
            if (v.z < z) {
                continue;
            }
            if (v.z > 0.0f) {
                continue;
            }
            if (v.y < -1000.0f) {
                continue;
            }
            if (v.y > 2000.0f) {
                continue;
            }
            return 1;
        }
    }
    return 0;
}
