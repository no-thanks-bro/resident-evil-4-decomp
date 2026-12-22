#ifndef OBJ_ROBO_H
#define OBJ_ROBO_H

#include "types.h"
#include "obj.h"

class cModel;
struct tagVec;

class cObjRobo : public cObj {
public:
    virtual void move();

    void SetBeginEvent(u32);
    void SetEndEvent(u32);
    void R0Init(cObjRobo*);
    void R0WaitGondola(cObjRobo*);
    void R0WalkPassage(cObjRobo*);
    void R0WaitDoor(cObjRobo*);
    void R0WalkBridge(cObjRobo*);
    void R0WaitBreak(cObjRobo*);
    void R0WaitDie(cObjRobo*);
    void R0Event(cObjRobo*);
    void WalkSequence(cObjRobo*, bool);
    void TaskSwitchFront(cObjRobo*);
    void TaskSwitchBack(cObjRobo*);
    int WalkHitCk(cObjRobo*);
    void SatMove(cObjRobo*, tagVec*, u32);
    int SatMoveSub(cModel*, tagVec*, tagVec*);
};

int SetObjRobo(u32, u32, tagVec*, tagVec*);

#endif
