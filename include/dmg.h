#ifndef DMG_H
#define DMG_H

#include "types.h"
#include "libc.h"
#include "main_mem.h"
#include "manager.h"
#include "unit.h"
#include "vec.h"

enum DMG_TYPE {
    DMG_TYPE_0,
    DMG_TYPE_FIRE,                   /* the fire that a weapon leaves */
    DMG_TYPE_2,
    DMG_TYPE_FALL,                   /* throws the villagers down */
    DMG_TYPE_FIRE_4,                 /* 4, 5, 7: burn as DMG_TYPE_FIRE does */
    DMG_TYPE_FIRE_5,
    DMG_TYPE_6,
    DMG_TYPE_FIRE_7,
    DMG_TYPE_8
};

/* A place that hurts who stands in it, for some frames. */
class cDmg : public cUnit {
public:
    u32 id;        /* 0x0C: cDmgMgr::ID, the shape */
    DMG_TYPE type; /* 0x10 */
    u32 time;      /* 0x14: frames left */

    virtual void beginEvent(u32);
    virtual int hitCheck(tagVec* p, tagVec* center) = 0;
};

/* a cylinder */
class cDmgCyl : public cDmg {
public:
    Vec pos;      /* 0x20 */
    float radius; /* 0x30 */
    float height; /* 0x34: up and down from pos */

    virtual int hitCheck(tagVec* p, tagVec* center);
};

/* an area with four corners */
class cDmgP4 : public cDmg {
public:
    Vec point[4]; /* 0x20 */
    float height; /* 0x60 */

    virtual int hitCheck(tagVec* p, tagVec* center);
};

class cDmgMgr : public cManager<cDmg> {
public:
    enum ID { ID_CYL, ID_P4 };

    cDmgMgr();
    virtual void* memAlloc(u32 bytes) { return mem_alloc(bytes, NULL, 0, true, 13, 16); }
    virtual void memFree(void* p) { Mem_free(p); }
    virtual void memClear(void* p, u32 bytes) { memset(p, 0, bytes); }
    virtual int construct(cDmg* dmg, u32 id);

    int construct(cDmg* dmg, ID id);
    void move();
    int set(DMG_TYPE type, u32 time, tagVec* pos, float radius, float height);
    int set(DMG_TYPE type, u32 time, tagVec* point, float height);
    int hitCheck(tagVec* p, tagVec* center);
};

extern cDmgMgr DmgMgr;

#endif
