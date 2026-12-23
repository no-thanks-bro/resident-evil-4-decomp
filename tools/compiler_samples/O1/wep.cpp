//@ setDispAllow__10cObjAdaBowb func_00002108@wep09:0x2108
#include "sample.h"
class cParts { public: u8 pad[0xe0]; f32 x, y, z; };
class cModel { public: u32 p0, p4; virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void set(cModel *); cParts *getPartsPtr(int) const; };
class cObjAdaBow : public cModel { public: void setDispAllow(bool); };
void cObjAdaBow::setDispAllow(bool on)
{
    cParts *p = getPartsPtr(3);
    if (on == true) {
        p->x = 1.0f; p->y = 1.0f; p->z = 1.0f;
    } else {
        p->x = 0.0f; p->y = 0.0f; p->z = 0.0f;
    }
}
class cObj : public cModel {};
template <class T> class cManager { public: T *createBack(u32); };
class cObjMgr : public cManager<cObj> {};
extern cObjMgr ObjMgr;
extern "C" cObj *func_00002108(cModel *m)
{
    cObj *o = ObjMgr.createBack(40);
    o->set(m);
    return o;
}
