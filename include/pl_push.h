#ifndef PL_PUSH_H
#define PL_PUSH_H

#include "types.h"

class cEmRack;
class cEm;
struct tagVec;

class cPlPush {
public:
    cEm* pl;                         /* 0x00 */
    cEmRack* target;                 /* 0x04: what he pushes */
    u8 field_0x08;                   /* 0x08 ? */
    u8 flag;                         /* 0x09: 1 = he pulls it */
    u8 field_0x0a[0x2];              /* 0x0A */
    s32 dir;                         /* 0x0C: the side of the target where he stands, 4 = none */
    /* size 0x10 or more */

    int catchCheck();
    void pushTargetInit(u8);
    int pushTarget();
    void stopTarget();
    void getWHY(float&, float&, float&);
    int scrHitCheck();
    int scrHitCheckSub(float, float, float, tagVec&, float);
    int emSandCheck(float, float, float, tagVec&);
    int objHitCheck();
    int objHitCheckSub(float, float, float, tagVec&, float);
    int plAdjust();
};

#endif
