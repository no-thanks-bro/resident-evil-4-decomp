#include "obj_gondola.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "em.h"
#include "game.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "pad.h"
#include "player.h"
#include "ps2mtx.h"
#include "quake.h"
#include "sub.h"
#include "vu0math.h"

/* From the rope to the floor of the cabin. */
#define ROPE_LENGTH 4828.03f

static void Gondola_Stop(cObjGondola* obj);
static void Gondola_Move(cObjGondola* obj);
static void Gondola_PlUp(cObjGondola* obj);
static void Gondola_PlDown(cObjGondola* obj);
static void Gondola_Fall(cObjGondola* obj);
static void Gondola_SatClear(cObjGondola* obj);
static void Gondola_SatSet(cObjGondola* obj);
static void Gondola_EmMove(cObjGondola* obj, Vec* move);

/* r_no[0]: what it does */
enum { GONDOLA_STOP, GONDOLA_MOVE, GONDOLA_PL_UP, GONDOLA_PL_DOWN, GONDOLA_FALL };

static void (*Gondola_move_tbl[])(cObjGondola*) = {
    Gondola_Stop,
    Gondola_Move,
    Gondola_PlUp,
    Gondola_PlDown,
    Gondola_Fall,
};

static CAMERA Gondola_cam;

cObjGondola* SetGondola(u32 model, u32 tpl, Vec* pos, Vec* ang)
{
    cObjGondola* obj = (cObjGondola*)ObjMgr.create(cObjMgr::ID_GONDOLA);
    if (obj == NULL) {
        return NULL;
    }
    GONDOLA_WORK* wk = &obj->wk;
    if (!obj->modelInit(model, tpl)) {
        ObjMgr.destroy(obj);
        return NULL;
    }
    obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 5000.0f, 5000.0f, 5000.0f }, 16);
    obj->atari_info.init(0.0f, 1000.0f, -700.0f, 350.0f, 700.0f, 700.0f, 1000.0f, 0, 2, 0);
    obj->atari_info.off();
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
    u32 i;
    for (i = 0; i < 5; i++) {
        wk->sat[i] = NULL;
        wk->eat[i] = NULL;
    }
    for (i = 0; i < 5; i++) {
        wk->ride_em[i] = NULL;
    }
    wk->pl_ride = 0;
    wk->sub_ride = 0;
    wk->sub_motion = NULL;
    wk->vib_data = 0;
    wk->break_data = 0;
    obj->r_no[0] = GONDOLA_STOP;
    obj->r_no[1] = 0;
    obj->r_no[2] = 0;
    obj->r_no[3] = 0;
    Gondola_SatSet(obj);
    return obj;
}

void cObjGondola::move()
{
    GONDOLA_WORK* w = &wk;
    Gondola_SatClear(this);
    if (w->wait) {
        w->wait--;
    }
    Gondola_move_tbl[r_no[0]](this);
}

/* It hangs still. */
static void Gondola_Stop(cObjGondola* obj)
{
    obj->matUpdate();
    obj->partsWorldCalc();
}

/* It goes along the rope, with enemies on it. */
static void Gondola_Move(cObjGondola* obj)
{
    GONDOLA_WORK* wk = &obj->wk;
    Vec pos;
    Vec old;
    Vec move;
    wk->pl_ride = 0;
    cParts* parts = obj->getPartsPtr(1);
    old.x = 0.0f;
    old.y = -ROPE_LENGTH;
    old.z = 0.0f;
    PSMTXMultVec(parts->mat, &old, &old);
    MotionMove(obj, NULL);
    obj->partsWorldCalc();
    parts = obj->getPartsPtr(1);
    pos.x = 0.0f;
    pos.y = -ROPE_LENGTH;
    pos.z = 0.0f;
    PSMTXMultVec(parts->mat, &pos, &pos);
    PSVECSubtract(&pos, &old, &move);
    Gondola_EmMove(obj, &move);
}

/* The player goes up with it. */
static void Gondola_PlUp(cObjGondola* obj)
{
    GONDOLA_WORK* wk = &obj->wk;
    Vec pos;
    Vec old;
    Vec move;
    wk->pl_ride = 1;
    cParts* parts = obj->getPartsPtr(1);
    old.x = 0.0f;
    old.y = -ROPE_LENGTH;
    old.z = 0.0f;
    PSMTXMultVec(parts->mat, &old, &old);
    MotionMove(obj, NULL);
    obj->partsWorldCalc();
    parts = obj->getPartsPtr(1);
    pos.x = 0.0f;
    pos.y = -ROPE_LENGTH;
    pos.z = 0.0f;
    PSMTXMultVec(parts->mat, &pos, &pos);
    PSVECSubtract(&pos, &old, &move);
    PSVECAdd(&pPL->pos, &move, &pos);
    pPL->setPos(pos);
    pG->camera_move = move;
    if (pSUB && wk->sub_ride) {
        PSVECAdd(&pSUB->pos, &move, &pos);
        pSUB->setPos(pos);
    }
    Gondola_SatSet(obj);
}

/* The player goes down with it and gets off at the end. */
static void Gondola_PlDown(cObjGondola* obj)
{
    GONDOLA_WORK* wk = &obj->wk;
    Vec pos;
    Vec old;
    Vec move;
    wk->pl_ride = 1;
    cParts* parts = obj->getPartsPtr(1);
    old.x = 0.0f;
    old.y = -ROPE_LENGTH;
    old.z = 0.0f;
    PSMTXMultVec(parts->mat, &old, &old);
    MotionMove(obj, NULL);
    obj->partsWorldCalc();
    parts = obj->getPartsPtr(1);
    pos.x = 0.0f;
    pos.y = -ROPE_LENGTH;
    pos.z = 0.0f;
    PSMTXMultVec(parts->mat, &pos, &pos);
    PSVECSubtract(&pos, &old, &move);
    PSVECAdd(&pPL->pos, &move, &pos);
    pPL->setPos(pos);
    pG->camera_move = move;
    if (pSUB && wk->sub_ride) {
        PSVECAdd(&pSUB->pos, &move, &pos);
        pSUB->setPos(pos);
    }
    Gondola_SatSet(obj);
    if (obj->motion.seq_frame >= 4105.0f && obj->motion.seq_frame <= 4105.0f) {
        pos.x = 21722.0f;
        pos.y = 10274.0f;
        pos.z = -35327.0f;
        pPL->ang.y = -0.49f;
        pPL->setPos(pos);
        if (pSUB && wk->sub_ride) {
            pos.x = 22577.0f;
            pos.y = 10274.0f;
            pos.z = -35864.0f;
            pSUB->ang.y = -0.49f;
            pSUB->setPos(pos);
        }
        STA_OFF(STATUS_FLAG_1A);
        wk->pl_ride = 0;
        obj->r_no[0] = GONDOLA_MOVE;
        obj->r_no[1] = 0;
        obj->r_no[2] = 0;
        obj->r_no[3] = 0;
    }
}

/* Starts one of its own motions over the one along the rope. */
#define Gondola_SubMotionSet(obj, wk, data)                                    \
    (wk)->sub_motion->state |= 0x10000000;                                     \
    MotionSetCore(obj, (wk)->sub_motion, (void*)(data), NULL, 0, 0, 0);        \
    (wk)->sub_motion->state &= ~0x10000000;                                    \
    (obj)->blend_motion = (wk)->sub_motion;                                     \
    (obj)->blend_motion->blend_ratio = 1.0f;                                    \
    (obj)->blend_motion->state |= 0x80000000

/* The rope breaks and it falls. */
static void Gondola_Fall(cObjGondola* obj)
{
    GONDOLA_WORK* wk = &obj->wk;
    Vec pos;
    Vec old;
    Vec move;
    switch (obj->r_no[2]) {
    case 0:
        wk->field_0x20.x = 0.0f;
        wk->field_0x20.y = 0.0f;
        wk->field_0x20.z = 0.0f;
        if (wk->pl_ride) {
            pG->pl_life = 0;
            DiedemoExec(60, 0);
        }
        wk->timer = 42;
        obj->r_no[2]++;
    case 1: {
        cParts* parts = obj->getPartsPtr(0);
        move.x = -2000.0f;
        move.y = 0.0f;
        move.z = -1115.0f;
        PSMTXMultVec(parts->mat, &move, &move);
        Gondola_cam.pos = move;
        parts = obj->getPartsPtr(1);
        move.x = 0.0f;
        move.y = -2757.0f;
        move.z = 0.0f;
        PSMTXMultVec(parts->mat, &move, &move);
        Gondola_cam.target = move;
        Gondola_cam.fovy = 50.0f;
        Gondola_cam.up.x = 0.0f;
        Gondola_cam.up.y = -1.0f;
        Gondola_cam.up.z = 0.0f;
        Gondola_cam.distance = SQRTF(SquareDistance(&Gondola_cam.pos, &Gondola_cam.target));
        CameraSetOrientationUp(&Gondola_cam);
        CamCtrl.SetExtraCamera(&Gondola_cam);
        if (wk->timer && --wk->timer == 0 && wk->sub_motion && wk->break_data) {
            Gondola_SubMotionSet(obj, wk, wk->break_data);
        }
        break;
    }
    }
    cParts* parts = obj->getPartsPtr(1);
    old.x = 0.0f;
    old.y = -ROPE_LENGTH;
    old.z = 0.0f;
    PSMTXMultVec(parts->mat, &old, &old);
    MotionMove(obj, NULL);
    obj->partsWorldCalc();
    parts = obj->getPartsPtr(1);
    pos.x = 0.0f;
    pos.y = -ROPE_LENGTH;
    pos.z = 0.0f;
    PSMTXMultVec(parts->mat, &pos, &pos);
    PSVECSubtract(&pos, &old, &move);
    if (wk->pl_ride) {
        PSVECAdd(&pPL->pos, &move, &pos);
        pPL->setPos(pos);
        pG->camera_move = move;
        if (pSUB && wk->sub_ride) {
            PSVECAdd(&pSUB->pos, &move, &pos);
            pSUB->setPos(pos);
        }
        Gondola_SatSet(obj);
    }
}

/* The floor and walls of this frame do not count any more. */
static void Gondola_SatClear(cObjGondola* obj)
{
    GONDOLA_WORK* wk = &obj->wk;
    for (u32 i = 0; i < 5; i++) {
        if (wk->sat[i]) {
            SatFlagOff(wk->sat[i], 4);
        }
        if (wk->eat[i]) {
            SatFlagOff(wk->eat[i], 4);
        }
    }
}

/* Puts the walls around the cabin where it is now. */
static void Gondola_SatSet(cObjGondola* obj)
{
    GONDOLA_WORK* wk = &obj->wk;
    Vec pos;
    Vec ang;
    Vec dir;
    Vec vtx[4];
    cParts* parts = obj->getPartsPtr(0);
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    PSMTXMultVecSR(parts->mat, &dir, &dir);
    ang.x = 0.0f;
    ang.y = Vu0Atan2f(dir.x, dir.z);
    ang.z = 0.0f;
    pos = parts->world;
    pos.y -= ROPE_LENGTH;
    for (u32 i = 0; i < 1; i++) {
        float w, h, d, x, y, z;
        switch (i) {
        case 0:
        default:
            w = 1000.0f;
            h = 3000.0f;
            d = 1500.0f;
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
            break;
        case 1:
            w = 1000.0f;
            h = 1100.0f;
            d = 100.0f;
            x = 0.0f;
            y = -100.0f;
            z = 1500.0f;
            break;
        case 2:
            w = 1000.0f;
            h = 1100.0f;
            d = 100.0f;
            x = 0.0f;
            y = -100.0f;
            z = -1500.0f;
            break;
        case 3:
            w = 100.0f;
            h = 1100.0f;
            d = 1500.0f;
            x = 1000.0f;
            y = -100.0f;
            z = 0.0f;
            break;
        case 4:
            w = 100.0f;
            h = 1100.0f;
            d = 1500.0f;
            x = -1000.0f;
            y = -100.0f;
            z = 0.0f;
            break;
        }
        vtx[0].x = -w + x;
        vtx[0].y = y;
        vtx[0].z = -d + z;
        vtx[1].x = -w + x;
        vtx[1].y = y;
        vtx[1].z = d + z;
        vtx[2].x = w + x;
        vtx[2].y = y;
        vtx[2].z = d + z;
        vtx[3].x = w + x;
        vtx[3].y = y;
        vtx[3].z = -d + z;
        if (wk->sat[i]) {
            wk->sat[i]->flag |= 4;
            wk->sat[i]->setCoord(pos, ang);
        } else {
            wk->sat[i] = SatMgr.create(&pos, &ang, vtx, h, 0, 0x100);
        }
    }
}

void cObjGondola::setMoveMotion(u32 data, u16 frame)
{
    MotionSetCore(this, &motion, (void*)data, NULL, 0, 0x8005, frame);
    r_no[0] = GONDOLA_MOVE;
    r_no[1] = 0;
    r_no[2] = 0;
    r_no[3] = 0;
}

int cObjGondola::ckRide()
{
    return wk.pl_ride != 0;
}

/* The enemy stands in the first free place. */
void cObjGondola::setRideEm(cEm* em)
{
    GONDOLA_WORK* w = &wk;
    cParts* parts = getPartsPtr(0);
    for (u32 i = 0; i < 5; i++) {
        if (w->ride_em[i] == NULL) {
            Vec v;
            w->ride_em[i] = em;
            v.x = 0.0f;
            v.y = -ROPE_LENGTH;
            v.z = -1000.0f + i * 300.0f;
            if (i & 1) {
                v.x = -300.0f;
            }
            em->atari_info.off();
            PSMTXMultVec(parts->mat, &v, &v);
            em->setPos(v);
            break;
        }
    }
}

void cObjGondola::setGetOffEm(cEm* em)
{
    for (u32 i = 0; i < 5; i++) {
        if (wk.ride_em[i] == em) {
            wk.ride_em[i] = NULL;
        }
    }
}

void cObjGondola::setDamage()
{
    QuakeExec(0, 0, 5, 22.0f, 2);
    VibSetData(DataAdr(pG->core_data, 7), 7, 1);
}

void cObjGondola::setBreak()
{
    QuakeExec(0, 0, 10, 30.0f, 2);
    VibSetData(DataAdr(pG->core_data, 7), 7, 1);
    r_no[0] = GONDOLA_FALL;
    r_no[1] = 0;
    r_no[2] = 0;
    r_no[3] = 0;
}

/* Takes the enemies along; who is too far away is not on it any more. */
static void Gondola_EmMove(cObjGondola* obj, Vec* move)
{
    GONDOLA_WORK* wk = &obj->wk;
    Vec pos;
    cParts* parts = obj->getPartsPtr(1);
    pos.x = 0.0f;
    pos.y = -ROPE_LENGTH;
    pos.z = 0.0f;
    PSMTXMultVec(parts->mat, &pos, &pos);
    for (u32 i = 0; i < 5; i++) {
        if (wk->ride_em[i]) {
            PSVECAdd(&wk->ride_em[i]->pos, move, &wk->ride_em[i]->pos);
            wk->ride_em[i]->setPos(wk->ride_em[i]->pos);
            if (SquareDistance(&pos, &wk->ride_em[i]->pos) > 16000000.0f) {
                wk->ride_em[i] = NULL;
            }
        }
    }
}

void cObjGondola::setRidePL()
{
    GONDOLA_WORK* w = &wk;
    Vec pos;
    MotionMove(this, NULL);
    partsWorldCalc();
    cParts* parts = getPartsPtr(0);
    pos = parts->world;
    pos.y -= ROPE_LENGTH;
    pPL->ang.y = 2.84f;
    pPL->setPos(pos);
    w->sub_ride = 0;
    if (pSUB) {
        Vec v;
        v.x = -500.0f;
        v.y = 0.0f;
        v.z = -800.0f;
        PSMTXMultVec(pPL->mat, &v, &v);
        pSUB->ang.y = 2.84f;
        pSUB->setPos(v);
        w->sub_ride = 1;
    }
    STA_ON(STATUS_FLAG_1A);
    r_no[0] = GONDOLA_PL_UP;
    r_no[1] = 0;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cObjGondola::setGetOffPL()
{
    STA_OFF(STATUS_FLAG_1A);
    r_no[0] = GONDOLA_MOVE;
    r_no[1] = 0;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cObjGondola::setSubMotion(MOTION_INFO* motion, u32 vib, u32 fall)
{
    GONDOLA_WORK* w = &wk;
    w->sub_motion = motion;
    w->vib_data = vib;
    w->break_data = fall;
}

/* It shakes from a hit. */
void cObjGondola::setVib()
{
    GONDOLA_WORK* w = &wk;
    if (w->sub_motion && w->vib_data) {
        Gondola_SubMotionSet(this, w, w->vib_data);
        QuakeExec(0, 0, 10, 30.0f, 2);
        VibSetData(DataAdr(pG->core_data, 7), 7, 1);
    }
}
