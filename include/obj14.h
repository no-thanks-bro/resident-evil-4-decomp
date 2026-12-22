#ifndef OBJ14_H
#define OBJ14_H

#include "types.h"
#include "obj.h"

struct tagVec;

class cObjBell : public cObj {
public:
    virtual void move();

    void setBreak();
    int ckBreakEnable();
    int ckBreak();
};

int SetObjBell(u32, u32, tagVec*, tagVec*);

#endif
