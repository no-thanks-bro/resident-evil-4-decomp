#ifndef CTRL14_H
#define CTRL14_H

#include "types.h"
#include "ctrl.h"

struct tagVec;

class cCtrl14 : public cCtrl {
public:
    virtual void move();
    virtual void getPos(tagVec*);
    virtual void getBaseMtx(float (*)[3], u32);
    virtual float getDir();
    virtual float getDir2();
    virtual void addWidth(float);
    virtual void addHeight(float);
    virtual void addDir(float);
    virtual void setDir(float);
    virtual void resetDir();
    virtual void setFire();
    virtual int ckHitFire(tagVec*);
    virtual int ckHitFireBlocked();
};

int GetCtrlDragon(u32);

#endif
