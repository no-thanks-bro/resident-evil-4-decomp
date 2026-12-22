#ifndef OBJ_MISSILE_H
#define OBJ_MISSILE_H

#include "types.h"
#include "obj.h"

class cEm;
struct tagVec;

class cObjMissile : public cObj {
public:
    virtual void move();

    void setParent(cEm*, u32, u32);
    void setFire(tagVec*);
};

int SetHeliMissile(u32, u32, tagVec*, tagVec*, u8);

#endif
