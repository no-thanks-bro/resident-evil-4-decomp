#ifndef OBJ_BULL_H
#define OBJ_BULL_H

#include "types.h"
#include "obj.h"

struct tagVec;

class cObjBull : public cObj {
public:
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
