#ifndef EM_BAR_H
#define EM_BAR_H

#include "types.h"
#include "em.h"

struct tagVec;

class cEmBar : public cEm {
public:
    virtual void move();

    void setEff(u8);
    void setMotion(u32);
};

int SetBar(u32, u32, tagVec*, tagVec*, u8);

#endif
