#ifndef EM_BOX_H
#define EM_BOX_H

#include "types.h"
#include "em.h"

struct tagVec;

class cEmBox : public cEm {
public:
    virtual void move();

    void setEff(u8);
    void setItem(u32, u32, u16, u16, s8);
    void setBreakModel(u32, u32);
};

int SetBox(u32, u32, tagVec*, tagVec*, u8, u8);

#endif
