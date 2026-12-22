#ifndef OBJ_H
#define OBJ_H

#include "types.h"
#include "manager.h"
#include "model.h"

class cObj;

class cObjMgr : public cManager<cObj> {
public:
    s32 field_0x1c;                  /* 0x1C */
    /* size 0x20 or more */

    enum ID { ID_0, ID_ADA_ALLOW = 0x10, ID_ADA_BOW = 0x11 };

    cObjMgr();
    virtual void* memAlloc(u32);    // inline
    virtual void memFree(void*);    // inline
    virtual void memClear(void*, u32);    // inline
    virtual void log(char*, ...);
    virtual void destroy(cObj*);
    virtual int construct(cObj*, u32);

    int construct(cObj*, ID);
    void move();
};

class cObj : public cModel {
public:
    u8 field_0x3e0[0x10];            /* 0x3E0 */
    /* size 0x3F0 or more */

    cObj();
};

extern cObjMgr ObjMgr;
extern void (*ObjInitFunc[])(cObj*);    // by cObjMgr::ID

#endif
