#ifndef OBJ20_H
#define OBJ20_H

#include "types.h"
#include "obj.h"

class cEm;
struct tagVec;

class cObjObaModel : public cObj {
public:
    virtual void move();
};

int SetObaModel(cEm*, u32, tagVec*, float, float, u8);

#endif
