#ifndef OBJ_SUBWEP_H
#define OBJ_SUBWEP_H

#include "types.h"
#include "obj.h"

class cSubWep;
struct tagVec;

class cSubWep : public cObj {
public:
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
