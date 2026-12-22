#ifndef DMG_H
#define DMG_H

#include "types.h"
#include "vec.h"
#include "manager.h"
#include "unit.h"

class cDmg;
struct tagVec;

enum DMG_TYPE { DMG_TYPE_0 };

class cDmgMgr : public cManager<cDmg> {
public:
    enum ID { ID_0 };

    cDmgMgr();
    virtual void* memAlloc(u32);    // inline
    virtual void memFree(void*);    // inline
    virtual void memClear(void*, u32);    // inline
    virtual int construct(cDmg*, u32);

    int construct(cDmg*, ID);
    void move();
    int set(DMG_TYPE, u32, tagVec*, float, float);
    int set(DMG_TYPE, u32, tagVec*, float);
    int hitCheck(tagVec*, tagVec*);
};

class cDmg : public cUnit {
public:
    s32 field_0x0c;                  /* 0x0C ? */
    /* size 0x10 or more */

    virtual void beginEvent(u32);
};

class cDmgCyl : public cDmg {
public:
    s32 field_0x10;                  /* 0x10 ? */
    u8 field_0x14[0xc];              /* 0x14 */
    Vec field_0x20;                  /* 0x20 */
    float field_0x30;                /* 0x30 ? */
    float field_0x34;                /* 0x34 ? */
    /* size 0x40 or more */

    virtual int hitCheck(tagVec*, tagVec*);
};

class cDmgP4 : public cDmg {
public:
    s32 field_0x10;                  /* 0x10 ? */
    u8 field_0x14[0xc];              /* 0x14 */
    Vec field_0x20;                  /* 0x20 */
    Vec field_0x30;                  /* 0x30 ? */
    /* size 0x40 or more */

    virtual int hitCheck(tagVec*, tagVec*);
};

#endif
