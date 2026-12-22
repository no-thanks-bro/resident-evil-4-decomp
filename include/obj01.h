#ifndef OBJ01_H
#define OBJ01_H

#include "types.h"
#include "obj.h"

class cObj;
struct tagVec;

class cObj01 : public cObj {
public:
    virtual void move();

    void move00();
    void move01();
    void dmgSet(u32);
};

int SetObj01(u32, u32, tagVec*, tagVec*, tagVec*, float, float, int, u32);
void Obj01SetEst(cObj*, u32, u32, u32, u32, u32, u32, u32, u32, u32);

#endif
