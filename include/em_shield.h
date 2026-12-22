#ifndef EM_SHIELD_H
#define EM_SHIELD_H

#include "types.h"
#include "em.h"

class cEm;
struct tagVec;

class cEmShield : public cEm {
public:
    virtual void beginEvent(u32);
    virtual void move();

    void setParent(cEm*, u32, u32);
    void setFall(tagVec*, float);
};

int SetShield(u32, u32, tagVec*, tagVec*);

#endif
