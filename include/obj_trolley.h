#ifndef OBJ_TROLLEY_H
#define OBJ_TROLLEY_H

#include "types.h"
#include "obj.h"
#include "vec.h"

class cSat;

struct TROLLEY_WORK {
    u32 flag;         /* 0x00: 0x1 = start, 0x2 = start again, 0x4 = it has stopped on its way */
    int timer;        /* 0x04 */
    void* motion[9];  /* 0x08: 0 to 3 its own, 4 to 8 those of the player */
    cSat* sat[3];     /* 0x2C: the hit models of its cars, for bodies */
    cSat* eat[5];     /* 0x38: and for shots; only three are used */
    u8 ride;          /* 0x4C: 1 = the player is on it */
};

/* The train of three cars that carries the player and the enemies. */
class cObjTrolley : public cObj {
public:
    TROLLEY_WORK wk; /* 0x3F0 */

    virtual void move();

    void setMotion(u32* motion);
    int ckTrolleyRide(tagVec* pos, u8* parts, tagVec* local);
    int ckTrolleyRideAdjust(tagVec* pos, tagVec* moved);
    void setStart();
    void set2ndStart();
    int ckStop();
};

cObjTrolley* SetTrolley(u32 model, u32 tpl, tagVec* pos, tagVec* ang);

#endif
