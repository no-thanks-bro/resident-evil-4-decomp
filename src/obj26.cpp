/* A model that grows when it appears and shrinks and fades when it vanishes; it may follow another model. */
#include "new.h"
#include "obj26.h"
#include "math.h"
#include "motion.h"
#include "ps2mtx.h"
#include "vu0math.h"

static void Obj26_Appear(cObj26* obj);
static void Obj26_Vanish(cObj26* obj);
static void Obj26_MatCalc(cObj26* obj);

static void (*Obj26_move_tbl[])(cObj26*) = {
    Obj26_Appear,
    Obj26_Vanish,
};

void cObj26::move()
{
    if (wk.model && !wk.model->isAlive()) {
        ObjMgr.destroy(this);
        return;
    }
    Obj26_move_tbl[r_no[1]](this);
    if (alpha == 0.0f) {
        ObjMgr.destroy(this);
    }
}

static void Obj26_Appear(cObj26* obj)
{
    OBJ26_WORK* wk = &obj->wk;

    switch (obj->r_no[2]) {
    case 0:
        obj->r_no[2]++;
    case 1:
        obj->sca.x = obj->sca.x * 0.9f + wk->scale.x * 0.1f;
        obj->sca.y = obj->sca.y * 0.9f + wk->scale.y * 0.1f;
        obj->sca.z = obj->sca.z * 0.9f + wk->scale.z * 0.1f;
        if (obj->motion.data) {
            MotionMove(obj, NULL);
        }
        break;
    }
    Obj26_MatCalc(obj);
}

static void Obj26_Vanish(cObj26* obj)
{
    switch (obj->r_no[2]) {
    case 0:
        obj->r_no[2]++;
    case 1:
        obj->sca.y = obj->sca.z = obj->sca.x = obj->sca.x * 0.9f;
        obj->alpha *= 0.9f;
        if (obj->alpha <= 0.01f) {
            obj->alpha = 0.0f;
            obj->r_no[2]++;
        } else if (obj->motion.data) {
            MotionMove(obj, NULL);
        }
        break;
    case 2:
        break;
    }
    Obj26_MatCalc(obj);
}

static void Obj26_MatCalc(cObj26* obj)
{
    if (obj->wk.model) {
        cParts* parts = obj->wk.model->getPartsPtr(2);
        RotMatrix(obj->mat, obj->ang);
        TransMatrix(obj->mat, obj->pos);
        ScaleMatrix(obj->mat, obj->sca);
        PSMTXConcat(parts->mat, obj->mat, obj->mat);
        obj->motion.state |= 0x40000000;
    } else {
        RotMatrix(obj->local_mat, obj->ang);
        TransMatrix(obj->local_mat, obj->pos);
        ScaleMatrix(obj->local_mat, obj->sca);
        PSMTXCopy(obj->local_mat, obj->mat);
    }
    obj->partsMatCalc();
    obj->partsWorldCalc();
}

/* GUESS: the game removed this function; known is only its two vectors. */
void Obj26_InitLight(cObj26* obj)
{
    obj->be_flag |= 0x4000;
    obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 1000.0f }, 0x10);
}
