#ifndef OBJ_BULL_H
#define OBJ_BULL_H

#include "types.h"
#include "obj.h"

class cSat;
struct tagVec;

class cObjBull : public cObj {
public:
    s32 field_0x3f0;                 /* 0x3F0 */
    s32 field_0x3f4;                 /* 0x3F4 ? */
    u8 field_0x3f8[0x4];             /* 0x3F8 */
    s32 field_0x3fc;                 /* 0x3FC */
    s32 field_0x400;                 /* 0x400 */
    s32 field_0x404;                 /* 0x404 */
    void* field_0x408;               /* 0x408 ? */
    s32 field_0x40c;                 /* 0x40C */
    s32 field_0x410;                 /* 0x410 */
    s32 field_0x414;                 /* 0x414 */
    s32 field_0x418;                 /* 0x418 */
    s32 field_0x41c;                 /* 0x41C */
    s32 field_0x420;                 /* 0x420 */
    s32 field_0x424;                 /* 0x424 */
    s32 field_0x428;                 /* 0x428 */
    cSat* field_0x42c;               /* 0x42C */
    cSat* field_0x430;               /* 0x430 */
    cSat* field_0x434;               /* 0x434 */
    s32 field_0x438;                 /* 0x438 */
    s32 field_0x43c;                 /* 0x43C */
    u8 field_0x440[0x4];             /* 0x440 */
    s32 field_0x444;                 /* 0x444 ? */
    u8 field_0x448;                  /* 0x448 ? */
    u8 field_0x449;                  /* 0x449 ? */
    u8 field_0x44a;                  /* 0x44A ? */
    u8 field_0x44b;                  /* 0x44B ? */
    s32 field_0x44c;                 /* 0x44C */
    u8 field_0x450;                  /* 0x450 */
    u8 field_0x451;                  /* 0x451 */
    u8 field_0x452;                  /* 0x452 ? */
    u8 field_0x453;                  /* 0x453 */
    u8 field_0x454[0xc];             /* 0x454 */
    /* size 0x460 or more */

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

int SetBull(u32, u32, tagVec*, tagVec*, u32);

#endif
