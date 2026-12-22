#ifndef DMG_H
#define DMG_H

#include "types.h"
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
    virtual void beginEvent(u32);
};

class cDmgCyl : public cDmg {
public:
    virtual int hitCheck(tagVec*, tagVec*);
};

class cDmgP4 : public cDmg {
public:
    virtual int hitCheck(tagVec*, tagVec*);
};

#endif
