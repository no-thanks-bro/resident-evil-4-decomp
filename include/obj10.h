#ifndef OBJ10_H
#define OBJ10_H

#include "types.h"
#include "obj.h"

class cObj;
struct tagVec;

class cWepItem : public cObj {
public:
    virtual void beginEvent(u32);
    virtual void move();

    void move00();
    void move01();
    void dmgSet(u32);
    void hitCkPl();
};

int SetObj10(u32, u32, tagVec*, tagVec*, tagVec*, float, float, int, u32);
void Obj10SetEst(cObj*, u32, u32, u32, u32, u32, u32, u32, u32, u32);

#endif
