#ifndef PL_PUSH_H
#define PL_PUSH_H

#include "types.h"

struct tagVec;

class cPlPush {
public:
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
