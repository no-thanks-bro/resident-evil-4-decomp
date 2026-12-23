/* A chain between two parts of an enemy. */
#include "obj1d.h"
#include "em.h"
#include "math.h"
#include "motion.h"
#include "pen_cloth.h"
#include "ps2mtx.h"
#include "sub.h"
#include "vu0math.h"

static void Chain_Normal(cObjChain* obj);
static void Chain_Vanish(cObjChain* obj);
static void Chain_Delete(cObjChain* obj);
static void Chain_Parent(cObjChain* obj);

/* r_no[1]: what it does */
enum { CHAIN_NORMAL, CHAIN_VANISH, CHAIN_DELETE, CHAIN_PARENT };

static void (*Chain_move_tbl[])(cObjChain*) = {
    Chain_Normal,
    Chain_Vanish,
    Chain_Delete,
    Chain_Parent,
};

cObjChain* SetChain(u32 model, u32 tpl, tagVec* pos, tagVec* ang)
{
    cObjChain* obj = (cObjChain*)ObjMgr.createBack(cObjMgr::ID_CHAIN);

    if (obj) {
        OBJ_CHAIN_WORK* wk = &obj->wk;
        if (obj->modelInit(model, tpl)) {
            obj->atari_info.off();
            obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 100000.0f }, 2);
            obj->pos = *pos;
            obj->old_pos = *pos;
            obj->ang = *ang;
            wk->em = NULL;
            wk->parts_no = 0;
            wk->parts_no2 = 0;
            wk->cloth = NULL;
            obj->setRno(1, CHAIN_NORMAL, 0, 0);
            Chain_move_tbl[0](obj);
            return obj;
        }
        ObjMgr.destroy(obj);
    }
    return NULL;
}

void cObjChain::move()
{
    if (wk.em && !wk.em->isAlive()) {
        ObjMgr.destroy(this);
        return;
    }
    if (motion.data) {
        MotionMove(this, NULL);
    }
    Chain_move_tbl[r_no[1]](this);
    if (isAlive()) {
        chainMove();
    }
}

static void Chain_Normal(cObjChain* obj)
{
    if (obj->motion.data) {
        MotionMove(obj, NULL);
    } else {
        RotMatrix(obj->mat, obj->ang);
        TransMatrix(obj->mat, obj->pos);
        ScaleMatrix(obj->mat, obj->sca);
        obj->partsMatCalc();
    }
    obj->partsWorldCalc();
}

static void Chain_Vanish(cObjChain* obj)
{
    OBJ_CHAIN_WORK* wk = &obj->wk;

    switch (obj->r_no[2]) {
    case 0:
        wk->time = 90;
        obj->r_no[2]++;
    case 1:
        if (wk->time) {
            wk->time--;
        } else {
            obj->alpha -= 0.1f;
            if (obj->alpha <= 0.0f) {
                obj->alpha = 0.0f;
                obj->r_no[0] = 1;
                obj->r_no[1] = CHAIN_DELETE;
                obj->r_no[2] = 0;
                obj->r_no[3] = 0;
                break;
            }
        }
        Vec screen;
        GetScreenPos(obj->pos, &screen);
        if (screen.z > 1.0f) {
            obj->r_no[0] = 1;
            obj->r_no[1] = CHAIN_DELETE;
            obj->r_no[2] = 0;
            obj->r_no[3] = 0;
        }
        break;
    }
    RotMatrix(obj->mat, obj->ang);
    TransMatrix(obj->mat, obj->pos);
    ScaleMatrix(obj->mat, obj->sca);
    obj->partsMatCalc();
    obj->partsWorldCalc();
}

static void Chain_Delete(cObjChain* obj)
{
    if (obj->r_no[2] == 0) {
        obj->be_flag &= ~BE_TRANS;
        obj->be_flag &= ~BE_MOVE;
        obj->r_no[2]++;
        ObjMgr.destroy(obj);
    }
}

/* Hangs in the middle between two parts of an enemy. */
static void Chain_Parent(cObjChain* obj)
{
    OBJ_CHAIN_WORK* wk = &obj->wk;
    cEm* em = wk->em;

    RotMatrix(obj->mat, obj->ang);
    TransMatrix(obj->mat, obj->pos);
    ScaleMatrix(obj->mat, obj->sca);
    if (em && em->parts) {
        Mtx mat;
        Mtx mat2;
        Vec x;
        Vec y;
        Vec z;
        cParts* parts = em->getPartsPtr(wk->parts_no);
        PSMTXConcat(parts->mat, obj->mat, mat);
        cParts* parts2 = em->getPartsPtr(wk->parts_no2);
        PSMTXConcat(parts2->mat, obj->mat, mat2);
        if (!(wk->flag & 2)) {
            MtxNormalizeXYZ(mat, x, y, z);
            MtxNormalizeXYZ(mat2, x, y, z);
        }
        Quaternion q1;
        Quaternion q2;
        Quaternion q;
        C_QUATMtx(&q1, mat);
        C_QUATMtx(&q2, mat2);
        C_QUATSlerp(&q1, &q2, &q, 0.5f);
        PSMTXQuat(obj->mat, &q);
        Vec pos1;
        Vec pos2;
        Vec pos;
        PSMTXMultVec(parts->mat, &wk->offset, &pos1);
        PSMTXMultVec(parts2->mat, &wk->offset2, &pos2);
        PosToPos(&pos1, &pos2, &pos, 0.5f);
        TransMatrix(obj->mat, pos);
    }
    if (obj->motion.data) {
        obj->motion.state |= 0x40000000;
        MotionMove(obj, NULL);
    } else {
        obj->partsMatCalc();
    }
    obj->partsWorldCalc();
}

void cObjChain::setParent(cEm* em, u32 parts_no, tagVec* offset, u32 no_scale)
{
    OBJ_CHAIN_WORK* w = &wk;

    w->em = em;
    w->parts_no = parts_no;
    w->parts_no2 = parts_no;
    w->offset = *offset;
    w->offset2 = *offset;
    if (no_scale) {
        w->flag |= 2;
    } else {
        w->flag &= ~2;
    }
    r_no[0] = 1;
    r_no[1] = CHAIN_PARENT;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cObjChain::setParent2(cEm* em, u32 parts_no, tagVec* offset, u32 parts_no2, tagVec* offset2, u32 no_scale)
{
    OBJ_CHAIN_WORK* w = &wk;

    w->em = em;
    w->parts_no = parts_no;
    w->parts_no2 = parts_no2;
    w->offset = *offset;
    w->offset2 = *offset2;
    if (no_scale) {
        w->flag |= 2;
    } else {
        w->flag &= ~2;
    }
    r_no[0] = 1;
    r_no[1] = CHAIN_PARENT;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cObjChain::setChain(CLOTH_INFO* cloth)
{
    wk.cloth = cloth;
    if (cloth) {
        PenClothSet((cEm*)this, cloth, 100.0f);
    }
}

void cObjChain::chainMove()
{
    if (wk.cloth) {
        PenClothMove((cEm*)this, wk.cloth);
        be_flag &= ~0xC00000;
        be_flag &= ~BE_CLOTH_RESET;
    }
}
