#ifndef OBJ_SUBWEP_H
#define OBJ_SUBWEP_H

#include "types.h"
#include "vec.h"
#include "obj.h"

struct tagVec;

/* Something that is thrown: the grenades and the eggs. Its kind is in field_0x11d: 0 grenade, 1 fire, 2 light, 3 to 5 the
   eggs. */
class cSubWep : public cObj {
public:
    struct {
        u32 id;                      /* the file, EST_... */
        u8 no;
    } est;                           /* 0x3F0: the effect of the ground it hit last */
    u32 est_flag;                    /* 0x3F8: that ground, AtEffInfo; 0x80000000 = there is one */
    u8 field_0x3fc[0x14];            /* 0x3FC */
    Vec rot;                         /* 0x410: how it turns */
    Vec speed;                       /* 0x420 */
    float gravity;                   /* 0x430 */
    float radius;                    /* 0x434 */
    s32 time;                        /* 0x438: until it explodes */
    u8 field_0x43c[0x58];            /* 0x43C */
    u8 field_0x494;                  /* 0x494 ? */
    u8 floor_se;                     /* 0x495: how often it was heard on the floor */
    u8 wall_se;                      /* 0x496: and on a wall */
    u8 flag;                         /* 0x497: 0x1 = explodes on the floor, 0x2 = on a wall, 0x10 = did so on a wall,
                                        0x20 = has hit somebody */
    /* size 0x4A0 or more */

    cSubWep();
    virtual void beginEvent(u32);
    virtual void move();
    virtual void explode() = 0;
    virtual void waterExplode() = 0;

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
