#ifndef EM_MINE_H
#define EM_MINE_H

#include "types.h"
#include "em.h"

class cEm;
struct tagVec;

class cEmMine : public cEm {
public:
    virtual void beginEvent(u32);
    virtual void move();

    void setParent(cEm*, u32);
    void setLost();
    void setBomb();
    void setFall();
};

int SetMine(u32, u32, tagVec*, tagVec*, u8);

#endif
