#ifndef OBJ_TROLLEY_H
#define OBJ_TROLLEY_H

#include "types.h"
#include "obj.h"

struct tagVec;

class cObjTrolley : public cObj {
public:
    s32 field_0x3f0;                 /* 0x3F0 */
    u8 field_0x3f4[0x4];             /* 0x3F4 */
    s32 field_0x3f8;                 /* 0x3F8 ? */
    u8 field_0x3fc[0x4];             /* 0x3FC */
    /* size 0x400 or more */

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
