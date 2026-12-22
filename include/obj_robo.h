#ifndef OBJ_ROBO_H
#define OBJ_ROBO_H

#include "types.h"
#include "obj.h"

class cSat;
class cEmHit;
class cModel;
struct tagVec;

class cObjRobo : public cObj {
public:
    s8 field_0x3f0;                  /* 0x3F0 */
    s8 field_0x3f1;                  /* 0x3F1 ? */
    u8 field_0x3f2[0xa];             /* 0x3F2 */
    cSat* field_0x3fc;               /* 0x3FC */
    cSat* field_0x400;               /* 0x400 ? */
    cSat* field_0x404;               /* 0x404 */
    cSat* field_0x408;               /* 0x408 ? */
    cEmHit* field_0x40c;             /* 0x40C */
    u8 field_0x410[0x2c];            /* 0x410 */
    cEmHit* field_0x43c;             /* 0x43C ? */
    cEmHit* field_0x440;             /* 0x440 ? */
    cSat* field_0x444;               /* 0x444 ? */
    cModel* field_0x448[2];          /* 0x448 */
    float field_0x450;               /* 0x450 ? */
    s32 field_0x454;                 /* 0x454 ? */
    s32 field_0x458;                 /* 0x458 ? */
    u8 field_0x45c[0x14];            /* 0x45C */
    float field_0x470;               /* 0x470 ? */
    s32 field_0x474;                 /* 0x474 ? */
    u8 field_0x478[0x8];             /* 0x478 */
    /* size 0x480 or more */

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
