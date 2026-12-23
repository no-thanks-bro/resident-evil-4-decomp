#ifndef OBJ13_H
#define OBJ13_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cEm;
struct tagVec;

enum LADDER_STATUS {
    LADDER_STAND,
    LADDER_DOWN,              /* it lies on the ground */
    LADDER_FALL,              /* pushed over */
    LADDER_FALL2,
    LADDER_RESET              /* it is put up again, or still falls */
};

struct LADDER_WORK {
    u32 flag;                 /* 0x00: 0x1 = has its motions, 0x2 = off, 0x4 = the partner climbs, 0x8 = was off before an event */
    int status;               /* 0x04: LADDER_... */
    int field_0x08;           /* 0x08 */
    u32 num;                  /* 0x0C: how many pieces long it is */
    u8 field_0x10[0x10];      /* 0x10 */
    Vec pos;                  /* 0x20: where it stands */
    float ang;                /* 0x30 */
    int climb_wait;           /* 0x34 */
    int reset_wait;           /* 0x38 */
    int timer;                /* 0x3C */
    cObj* other;              /* 0x40: goes on and off with it */
    int camera;               /* 0x44: the cut while the player climbs, -1 = a camera of its own */
    void* motion[20];         /* 0x48 */
    u8 no;                    /* 0x98 */
};

class cObjLadder : public cObj {
public:
    LADDER_WORK wk;                  /* 0x3F0 */
    /* size 0x490 or more */

    virtual void move();

    int getStatus();
    int getType();
    int ckClimb();
    void setClimb();
    int getLadderNum();
    void setLadderInfo(u32, u8);
    void setStand();
    void setDowned();
    void setDown(u32, u32);
    void setDown2();
    int ckReset();
    void setReset(u32);
    void setTransOld();
    void getTransOld();
    void setOff();
    void setOn();
    int ckTrans();
    void setResetReserve();
    void setMotion(u32*);
    void breakWindow();
    void setCamera(int);
};

cObjLadder* SetLadder(u32, u32, tagVec*, tagVec*, u8);
int SubLadderClimbCk(cEm*);
int SubLadderClimbCk2(cEm*);
int LadderNearCk(tagVec*);
void LadderEventTrans(bool);

#endif
