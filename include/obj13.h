#ifndef OBJ13_H
#define OBJ13_H

#include "types.h"
#include "obj.h"

class cEm;
struct tagVec;

class cObjLadder : public cObj {
public:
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

int SetLadder(u32, u32, tagVec*, tagVec*, u8);
int SubLadderClimbCk(cEm*);
int SubLadderClimbCk2(cEm*);
int LadderNearCk(tagVec*);
void LadderEventTrans(bool);

#endif
