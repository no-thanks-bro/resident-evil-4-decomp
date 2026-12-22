#ifndef OBJ1C_H
#define OBJ1C_H

#include "types.h"
#include "obj.h"

struct tagVec;

class cObj1c : public cObj {
public:
    virtual void move();

    void setMotion(u32, u32, u32, u32);
    void setCrash();
    void setCrashBig(tagVec*);
    int ckCrash();
};

int SetFloatIsland(u32, u32, tagVec*, tagVec*);

#endif
