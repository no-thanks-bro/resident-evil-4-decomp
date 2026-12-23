#ifndef OBJ_BULL_H
#define OBJ_BULL_H

#include "types.h"
#include "obj.h"

class cSat;
struct tagVec;

/* What its two rooms (r30f, r334) tell it; the other flags are in the rooms. */
enum BULL_ROOM_FLAG {
    RMF_LIFT_GOES = 4,               /* it goes up with the lift */
    RMF_LIFT_LEAVE = 9,              /* it goes on from the lift */
};

struct BULL_WORK {
    u32 flag;                 /* 0x00: 0x1 = at the goal, 0x2 to 0x10 = the gates 1 to 4 are broken, 0x20 = on the lift,
                                 0x40 = the truck may go, 0x80 = the last motion, 0x100 = the lift waits */
    int lift_frame;           /* 0x04 */
    int field_0x08;           /* 0x08 */
    void* motion[12];         /* 0x0C */
    cSat* sat;                /* 0x3C: its hit models, for bodies */
    cSat* sat_front;          /* 0x40: only while it drives */
    cSat* eat;                /* 0x44: and for shots */
    int timer;                /* 0x48 */
    int move_frame;           /* 0x4C: how long it has been driving */
    u32 field_0x50;           /* 0x50 */
    u32 start;                /* 0x54: where the ride begins, 0 to 4 */
    u8 break_num[4];          /* 0x58: how often it must still hit a gate */
    void (*adjust_func)();    /* 0x5C: called before the player is moved */
    u8 adjust;                /* 0x60: 1 = moves who stands on it */
    u8 ride;                  /* 0x61: 1 = the player is on it */
    u8 field_0x62;            /* 0x62 */
    u8 break_truck;           /* 0x63 */
};

/* The bulldozer that the partner drives. */
class cObjBull : public cObj {
public:
    BULL_WORK wk; /* 0x3F0 */

    virtual void move();

    void setMotion(u32*);
    int ckBullRide(tagVec*, u8*, tagVec*);
    int ckBullRideAdjust(tagVec*, tagVec*);
    int ckGoal();
    void setRide(u32);
    int ckBreak1st();
    int ckBreak2nd();
    int ckBreak3rd();
    int ckBreak4th();
    int ckLift();
    int ckTruckGo();
    int ckLiftWait();
    void setSubBullDrive();
    void setSubBullFinger();
    void setSubBullLookBack();
    int getMoveFrameToLift();
    int getMoveFrameRtn();
    void setAdjustMode(u32, void (*)());
    void setBreakTruck();
};

cObjBull* SetBull(u32, u32, tagVec*, tagVec*, u32);

#endif
