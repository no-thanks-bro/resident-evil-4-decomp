#include "obj_missile.h"
#include "at_check.h"
#include "atari.h"
#include "em.h"
#include "em_atck.h"
#include "em_hit.h"
#include "est.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "pl_wep.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "roomdata.h"
#include "sub.h"
#include "vu0math.h"

static void Missile_Wait(cObjMissile* obj);
static void Missile_Hang(cObjMissile* obj);
static void Missile_Ignite(cObjMissile* obj);
static void Missile_Fly(cObjMissile* obj);
static void Missile_Delete(cObjMissile* obj);
static void Missile_Bomb(cObjMissile* obj, tagVec* pos);

static void (*Missile_move_tbl[])(cObjMissile*) = {
    Missile_Wait,
    Missile_Hang,
    Missile_Ignite,
    Missile_Fly,
    Missile_Delete,
};

cObjMissile* SetHeliMissile(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u8 type)
{
    cObjMissile* obj = (cObjMissile*)ObjMgr.create(0x38);
    OBJ_MISSILE_WORK* wk = &obj->wk;

    if (obj == NULL) {
        return NULL;
    }
    if (!obj->modelInit(model, tpl)) {
        ObjMgr.destroy(obj);
        return NULL;
    }
    obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 5000.0f, 5000.0f, 5000.0f }, 2);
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
    obj->field_0x11d = type;
    wk->hit = NULL;
    if (obj->field_0x11d == 1) {
        u32* data = pG->field_0x50;
        u32 hit_model = data[8];
        u32 hit_tpl = data[9];
        wk->hit = SetEmHit(hit_model + (u32)data, hit_tpl + (u32)data, &obj->pos, &obj->ang, 1);
        if (wk->hit) {
            wk->hit->hp = 0;
            YarareInitCube(wk->hit, 0.0f, -300.0f, -300.0f, 300.0f, 600.0f, 600.0f, 1, 5);
            wk->hit->setParent((cEm*)obj, 0, 0);
        }
    }
    obj->setRno(0, 0, 0, 0);
    return obj;
}

void cObjMissile::move()
{
    OBJ_MISSILE_WORK* w = &wk;

    if (w->parent) {
        if (!w->parent->isAlive()) {
            if (w->hit) {
                EmMgr.destroy(w->hit);
                w->hit = NULL;
            }
            ObjMgr.destroy(this);
            return;
        }
        if (w->parent->hp <= 0) {
            if (w->hit) {
                EmMgr.destroy(w->hit);
                w->hit = NULL;
            }
            ObjMgr.destroy(this);
            return;
        }
    }
    Missile_move_tbl[r_no[0]](this);
}

static void Missile_Wait(cObjMissile* obj)
{
    obj->matUpdate();
}

static void Missile_Hang(cObjMissile* obj)
{
    OBJ_MISSILE_WORK* wk = &obj->wk;
    cEm* parent = wk->parent;

    RotMatrix(obj->field_0x10, obj->ang);
    TransMatrix(obj->field_0x10, obj->pos);
    ScaleMatrix(obj->field_0x10, obj->sca);
    if (parent && parent->parts) {
        Mtx mat;
        cParts* parts = parent->getPartsPtr(wk->parts_no);
        PSMTXConcat(parts->field_0x10, obj->field_0x10, mat);
        if (wk->scale == 0) {
            MtxNormalize(mat);
        }
        PSMTXCopy(mat, obj->field_0x10);
    }
    if (obj->motion.data) {
        obj->motion.state |= 0x40000000;
        MotionMove(obj, NULL);
    } else {
        obj->partsMatCalc();
    }
    obj->partsWorldCalc();
}

static void Missile_Ignite(cObjMissile* obj)
{
    OBJ_MISSILE_WORK* wk = &obj->wk;
    cEm* parent = wk->parent;

    switch (obj->r_no[2]) {
    case 0:
        wk->time = 15;
        switch (obj->field_0x11d) {
        case 0:
        default:
            EstSet(obj, -1, NULL, NULL, 0x32, 4, 0, 0, obj, NULL);
            break;
        case 1:
            break;
        }
        obj->r_no[2]++;
    case 1:
        if (wk->time) {
            wk->time--;
        } else {
            obj->setRno(3, 0, 0, 0);
        }
        break;
    }
    RotMatrix(obj->field_0x10, obj->ang);
    TransMatrix(obj->field_0x10, obj->pos);
    ScaleMatrix(obj->field_0x10, obj->sca);
    if (parent && parent->parts) {
        Mtx mat;
        cParts* parts = parent->getPartsPtr(wk->parts_no);
        PSMTXConcat(parts->field_0x10, obj->field_0x10, mat);
        if (wk->scale == 0) {
            MtxNormalize(mat);
        }
        PSMTXCopy(mat, obj->field_0x10);
    }
    if (obj->motion.data) {
        obj->motion.state |= 0x40000000;
        MotionMove(obj, NULL);
    } else {
        obj->partsMatCalc();
    }
    obj->partsWorldCalc();
}

static void Missile_Fly(cObjMissile* obj)
{
    OBJ_MISSILE_WORK* wk = &obj->wk;

    if (obj->r_no[2] == 0) {
        obj->pos.x = obj->field_0x10[3][0];
        obj->pos.y = obj->field_0x10[3][1];
        obj->pos.z = obj->field_0x10[3][2];
        obj->old_pos = obj->pos;
        Matrix2AxisAngle(obj->field_0x10, obj->ang);
        if (wk->hit) {
            wk->hit->hp = 1;
        }
        if (wk->target_on) {
            Vec d;
            PSVECSubtract(&wk->target, &obj->pos, &d);
            obj->ang.x = -Vu0Atan2f(d.y, SQRTF(d.x * d.x + d.z * d.z));
            obj->ang.y = Vu0Atan2f(d.x, d.z);
            obj->ang.z = 0.0f;
            RotMatrix(obj->field_0x10, obj->ang);
            TransMatrix(obj->field_0x10, obj->pos);
        }
        wk->time = 90;
        wk->wall_time = 3;
        switch (obj->field_0x11d) {
        case 0:
        default:
            EstSet(obj, -1, NULL, NULL, 0x32, 5, 0, 0, obj, NULL);
            SndCall(6, 2, &obj->pos, 0, 0, obj);
            wk->speed.x = 0.0f;
            wk->speed.y = 0.0f;
            wk->speed.z = 300.0f;
            break;
        case 1:
            wk->speed.x = 0.0f;
            wk->speed.y = 0.0f;
            wk->speed.z = 150.0f;
            break;
        }
        PSMTXMultVecSR(obj->field_0x10, &wk->speed, &wk->speed);
        wk->parent = NULL;
        obj->r_no[2]++;
    }
    PSVECAdd(&obj->pos, &wk->speed, &obj->pos);
    PSVECScale(&wk->speed, &wk->speed, 1.1f);
    if (wk->wall_time) {
        wk->wall_time--;
    } else {
        Vec hit;
        if (EatMgr.hitCheck(obj->old_pos, obj->pos, &hit, NULL, 0, 0)) {
            Vec d;
            PSVECSubtract(&obj->old_pos, &obj->pos, &d);
            if (!(d.x == 0.0f && d.y == 0.0f && d.z == 0.0f)) {
                VECNormalize(&d, &d);
                PSVECScale(&d, &d, 300.0f);
                PSVECAdd(&hit, &d, &hit);
            }
            Missile_Bomb(obj, &hit);
            return;
        }
    }
    if (obj->field_0x11d == 1) {
        Vec hit;
        Vec normal;
        if (EmAtkLineHitCk(&obj->old_pos, &obj->pos, &hit, &normal, NULL)) {
            Missile_Bomb(obj, &hit);
            return;
        }
        if (wk->hit && wk->hit->ckDmgWeapon()) {
            Missile_Bomb(obj, &obj->pos);
            return;
        }
    }
    RotMatrix(obj->field_0x10, obj->ang);
    TransMatrix(obj->field_0x10, obj->pos);
    ScaleMatrix(obj->field_0x10, obj->sca);
    if (obj->motion.data) {
        obj->motion.state |= 0x40000000;
        MotionMove(obj, NULL);
    } else {
        obj->partsMatCalc();
    }
    obj->partsWorldCalc();
    if (wk->time) {
        wk->time--;
    } else {
        obj->setRno(4, 0, 0, 0);
    }
}

static void Missile_Delete(cObjMissile* obj)
{
    OBJ_MISSILE_WORK* wk = &obj->wk;

    obj->be_flag &= ~2;
    if (wk->hit) {
        EmMgr.destroy(wk->hit);
        wk->hit = NULL;
    }
    ObjMgr.destroy(obj);
}

void cObjMissile::setParent(cEm* parent, u32 parts_no, u32 scale)
{
    OBJ_MISSILE_WORK* w = &wk;

    w->parent = parent;
    w->parts_no = parts_no;
    w->scale = scale;
    setRno(1, 0, 0, 0);
}

void cObjMissile::setFire(tagVec* target)
{
    OBJ_MISSILE_WORK* w = &wk;

    w->target_on = 0;
    if (target) {
        w->target = *target;
        w->target_on = 1;
    }
    setRno(2, 0, 0, 0);
}

static void Missile_Bomb(cObjMissile* obj, tagVec* pos)
{
    OBJ_MISSILE_WORK* wk = &obj->wk;

    switch (obj->field_0x11d) {
    case 0:
    default:
        EstSet(NULL, -1, pos, NULL, 0x32, 7, 0, 0, NULL, NULL);
        SndCall(6, 3, &obj->pos, 0, 0, obj);
        PlWepHitCheck2(NULL, &obj->old_pos, &obj->old_pos, 0x12, 3, 8000.0f);
        break;
    case 1:
        EstSet(NULL, -1, pos, NULL, 2, 5, 0, 0, NULL, NULL);
        PlWepHitCheck2(NULL, &obj->old_pos, &obj->old_pos, 0x13, 3, 2000.0f);
        break;
    }
    if (wk->hit) {
        EmMgr.destroy(wk->hit);
        wk->hit = NULL;
    }
    if (pG->room_no == 0x320) {
        RMF_ON(0);
    }
    obj->setRno(4, 0, 0, 0);
}
