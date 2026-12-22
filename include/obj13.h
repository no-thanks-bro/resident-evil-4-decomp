#ifndef OBJ13_H
#define OBJ13_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cEm;
struct tagVec;

class cObjLadder : public cObj {
public:
    s32 field_0x3f0;                 /* 0x3F0 */
    s32 field_0x3f4;                 /* 0x3F4 */
    u8 field_0x3f8[0x4];             /* 0x3F8 */
    s32 field_0x3fc;                 /* 0x3FC */
    u8 field_0x400[0x10];            /* 0x400 */
    Vec field_0x410;                 /* 0x410 */
    float field_0x420;               /* 0x420 ? */
    s32 field_0x424;                 /* 0x424 */
    s32 field_0x428;                 /* 0x428 */
    s32 field_0x42c;                 /* 0x42C */
    void* field_0x430;               /* 0x430 */
    s32 field_0x434;                 /* 0x434 ? */
    s32 field_0x438;                 /* 0x438 ? */
    s32 field_0x43c;                 /* 0x43C ? */
    s32 field_0x440;                 /* 0x440 ? */
    s32 field_0x444;                 /* 0x444 ? */
    s32 field_0x448;                 /* 0x448 ? */
    s32 field_0x44c;                 /* 0x44C ? */
    s32 field_0x450;                 /* 0x450 */
    s32 field_0x454;                 /* 0x454 ? */
    s32 field_0x458;                 /* 0x458 */
    s32 field_0x45c;                 /* 0x45C ? */
    s32 field_0x460;                 /* 0x460 */
    s32 field_0x464;                 /* 0x464 */
    s32 field_0x468;                 /* 0x468 ? */
    s32 field_0x46c;                 /* 0x46C */
    s32 field_0x470;                 /* 0x470 ? */
    s32 field_0x474;                 /* 0x474 */
    s32 field_0x478;                 /* 0x478 ? */
    s32 field_0x47c;                 /* 0x47C ? */
    s32 field_0x480;                 /* 0x480 ? */
    s32 field_0x484;                 /* 0x484 ? */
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
