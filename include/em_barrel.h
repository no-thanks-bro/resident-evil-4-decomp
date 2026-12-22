#ifndef EM_BARREL_H
#define EM_BARREL_H

#include "types.h"
#include "em.h"

struct tagVec;

class cEmBarrel : public cEm {
public:
    virtual void move();

    void setEff(u8);
};

int SetBarrel(u32, u32, tagVec*, tagVec*, u8, u8);
int SetR227Barrel(tagVec*, tagVec*);

#endif
