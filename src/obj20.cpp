/* A model that only an enemy's collision needs. */
#include "obj20.h"
#include "em.h"
#include "global.h"
#include "math.h"
#include "ps2mtx.h"
#include "vu0math.h"

cObjObaModel* SetObaModel(cEm* em, u32 parts_no, tagVec* offset, float radius, float height, u8 type)
{
    cObjObaModel* obj = (cObjObaModel*)ObjMgr.create(cObjMgr::ID_OBA_MODEL);

    if (obj) {
        OBJ_OBA_MODEL_WORK* wk = &obj->wk;
        u32* data = pG->core_data;
        u32 model = data[8];
        u32 tpl = data[9];
        if (obj->modelInit(model + (u32)data, tpl + (u32)data)) {
            obj->type = type;
            obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 0x10);
            obj->atari_info.init(0.0f, 0.0f, 0.0f, radius, radius, radius, height, 0, 0x2000, 0xA);
            obj->atari_info.offSca();
            obj->atari_info.setPriority(cAtariInfo::PRIORITY_1);
            obj->be_flag &= ~BE_TRANS;
            wk->em = em;
            wk->offset = *offset;
            wk->parts_no = parts_no;
            obj->move();
            return obj;
        }
        ObjMgr.destroy(obj);
    }
    return NULL;
}

void cObjObaModel::move()
{
    OBJ_OBA_MODEL_WORK* w = &wk;

    if (w->em) {
        if (!w->em->isAlive()) {
            ObjMgr.destroy(this);
            return;
        }
        if (type == 0) {
            PSMTXMultVec(w->em->getPartsPtr(w->parts_no)->mat, &w->offset, &pos);
            if (pos.y < w->em->pos.y + 2000.0f) {
                pos.y = w->em->pos.y;
            }
        }
        if (type == 1) {
            PSMTXMultVec(w->em->mat, &w->offset, &pos);
        }
        if (w->em->atari_info.flag & 0x200) {
            atari_info.flag |= 0x200;
        } else {
            atari_info.flag &= ~0x200;
        }
    }
    RotMatrix(mat, ang);
    TransMatrix(mat, pos);
    ScaleMatrix(mat, sca);
    matUpdate();
    atari_info.move();
}
