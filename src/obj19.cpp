/* An item that lies in the room. */
#include "obj19.h"

/* An item that lies in the room. */
cItemObj::cItemObj()
{
    atari_info.off();
    light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 4);
}

void cItemObj::move()
{
    matUpdate();
}

cItemObj* setItemObj(u32 model, u32 tpl, const tagVec& pos, const tagVec& ang)
{
    cObj* obj = ObjMgr.create(cObjMgr::ID_ITEM);

    if (obj && obj->modelInit(model, tpl)) {
        obj->be_flag |= 0x4000;
        obj->pos = pos;
        obj->ang = ang;
        obj->setNoSuspend(1);
        obj->light_info.init2(1, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 500.0f, 0.0f }, 0x20);
        return (cItemObj*)obj;
    }
    return NULL;
}
