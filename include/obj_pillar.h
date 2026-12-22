#ifndef OBJ_PILLAR_H
#define OBJ_PILLAR_H

#include "types.h"
#include "obj.h"

struct tagVec;

class cObjPillar : public cObj {
public:
    virtual void move();

    void setMotion(u32);
    int ckSet();
    void setBreak(tagVec*, u32, u32);
    void setThrow(u32, u32, u32, u32, u32);
    void setFall(u32, u32);
};

int SetPillar(u32, u32, tagVec*, tagVec*);

#endif
