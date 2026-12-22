#ifndef EM_RACK_H
#define EM_RACK_H

#include "types.h"
#include "em.h"

struct tagVec;

class cEmRack : public cEm {
public:
    virtual void move();

    void setBreak(tagVec*);
    void setDown(tagVec*);
    void setShock();
    void setEff(u8);
    void setRange(float, float, float, float);
    int adjustRange(u8);
};

int SetRack(u32, u32, tagVec*, tagVec*, u8, u8);

#endif
