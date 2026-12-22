#ifndef EM_TREE_H
#define EM_TREE_H

#include "types.h"
#include "em.h"

class cEm;
struct tagVec;

class cEmTree : public cEm {
public:
    virtual void beginEvent(u32);
    virtual void move();

    void setParent(cEm*, u32, u32);
    void clearParent();
    void setFall();
    int ckCatch();
    void setCatch();
    void setLost();
};

int SetTree(u32, u32, tagVec*, tagVec*);

#endif
