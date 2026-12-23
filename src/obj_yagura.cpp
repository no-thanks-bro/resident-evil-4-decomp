/* The tower of wood that shakes when something hits it. */
#include "obj_yagura.h"
#include "motion.h"

static void Yagura_Move(cObjYagura* obj);

static void (*Yagura_move_tbl[])(cObjYagura*) = {
    Yagura_Move,
};

cObjYagura* SetYagura(u32 model, u32 tpl, tagVec* pos, tagVec* ang)
{
    cObjYagura* obj = (cObjYagura*)ObjMgr.create(cObjMgr::ID_YAGURA);
    OBJ_YAGURA_WORK* wk = &obj->wk;

    if (obj == NULL) {
        return NULL;
    }
    if (!obj->modelInit(model, tpl)) {
        ObjMgr.destroy(obj);
        return NULL;
    }
    obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 5000.0f, 5000.0f, 5000.0f }, 0x10);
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
    wk->motion_vib = 0;
    obj->setRno(0, 0, 0, 0);
    return obj;
}

void cObjYagura::move()
{
    Yagura_move_tbl[r_no[0]](this);
}

static void Yagura_Move(cObjYagura* obj)
{
    if (obj->motion.data) {
        if (MotionMove(obj, NULL)) {
            obj->motion.data = NULL;
        }
    } else {
        obj->matUpdate();
    }
}

void cObjYagura::setMotionVib(u32 motion)
{
    wk.motion_vib = motion;
}

void cObjYagura::setVib()
{
    if (wk.motion_vib) {
        MotionSetCore(this, &motion, (void*)wk.motion_vib, NULL, 0, 0, 0);
    }
}
