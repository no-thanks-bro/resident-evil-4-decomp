#ifndef OBJ_SUBWEP_H
#define OBJ_SUBWEP_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cSat;
class cSubWep;
struct tagVec;

class cSubWep : public cObj {
public:
    s32 field_0x3f0;                 /* 0x3F0 ? */
    u8 field_0x3f4;                  /* 0x3F4 */
    u8 field_0x3f5[0x3];             /* 0x3F5 */
    cSat* field_0x3f8;               /* 0x3F8 ? */
    u8 field_0x3fc[0x14];            /* 0x3FC */
    float field_0x410;               /* 0x410 */
    s32 field_0x414;                 /* 0x414 ? */
    float field_0x418;               /* 0x418 ? */
    u8 field_0x41c[0x4];             /* 0x41C */
    Vec field_0x420;                 /* 0x420 */
    float field_0x430;               /* 0x430 */
    float field_0x434;               /* 0x434 */
    s32 field_0x438;                 /* 0x438 */
    u8 field_0x43c[0x58];            /* 0x43C */
    u8 field_0x494;                  /* 0x494 ? */
    u8 field_0x495;                  /* 0x495 */
    u8 field_0x496;                  /* 0x496 */
    u8 field_0x497;                  /* 0x497 */
    /* size 0x4A0 or more */

    cSubWep();
    virtual void beginEvent(u32);
    virtual void move();

    void moveNormal();
    void moveWater();
    void scrAdjust();
    void dmgSet(u32);
    void addSpeed();
    void bounce(tagVec*);
    int getEffectType();
    int init(tagVec*, float);
};

class cObjGrenade : public cSubWep {
public:
    cObjGrenade();
    virtual void explode();
    virtual void waterExplode();
};

class cObjGreFire : public cSubWep {
public:
    cObjGreFire();
    virtual void explode();
    virtual void waterExplode();
};

class cObjGreLight : public cSubWep {
public:
    cObjGreLight();
    virtual void explode();
    virtual void waterExplode();
};

class cObjEgg : public cSubWep {
public:
    cObjEgg();
    virtual void explode();
    virtual void waterExplode();
};

#endif
