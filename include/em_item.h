#ifndef EM_ITEM_H
#define EM_ITEM_H

#include "types.h"
#include "em.h"

class cEm;
struct tagVec;

class cEmItem : public cEm {
public:
    virtual void move();

    void setEff(u8);
    int ckStatus();
    void setParent(cEm*, u32, u32);
    void setRotType(u8);
};

int SetEmItem(u32, u32, tagVec*, tagVec*, u8, u8);

#endif
