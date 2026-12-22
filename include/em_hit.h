#ifndef EM_HIT_H
#define EM_HIT_H

#include "types.h"
#include "em.h"

class cEm;
struct tagVec;

class cEmHit : public cEm {
public:
    virtual void move();

    int ckStatus();
    int ckDmgWeapon();
    void clearDmgWeapon();
    void setParent(cEm*, u32, u32);
    void setBeetle(u32, u32, u32);
};

int SetEmHit(u32, u32, tagVec*, tagVec*, u8);

#endif
