#ifndef OBJ15_H
#define OBJ15_H

#include "types.h"
#include "obj.h"

class cEm;
struct tagVec;

class cObjGatling : public cObj {
public:
    virtual void move();

    void setRide(cEm*);
    void setFire();
    void stopFire();
    int ckReload();
    void setReload();
    void setEat(u32, u32);
    void setMaxRot(float);
    int ckBreak();
    void setBreakMode(u8);
    void setBreak();
};

int SetObjGatling(u32, u32, tagVec*, tagVec*);

#endif
