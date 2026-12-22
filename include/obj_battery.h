#ifndef OBJ_BATTERY_H
#define OBJ_BATTERY_H

#include "types.h"
#include "obj.h"

struct tagVec;

class cObjBattery : public cObj {
public:
    virtual void move();

    void yarareOnOff(bool);
    void setBreak();
    int getBarrelMtx();
};

int SetObjBattery(u32, u32, tagVec*, tagVec*, u32);

#endif
