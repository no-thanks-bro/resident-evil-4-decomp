#ifndef OBJ_TROLLEY_H
#define OBJ_TROLLEY_H

#include "types.h"
#include "obj.h"

struct tagVec;

class cObjTrolley : public cObj {
public:
    virtual void move();

    void setMotion(u32*);
    int ckTrolleyRide(tagVec*, u8*, tagVec*);
    int ckTrolleyRideAdjust(tagVec*, tagVec*);
    void setStart();
    void set2ndStart();
    int ckStop();
};

int SetTrolley(u32, u32, tagVec*, tagVec*);

#endif
