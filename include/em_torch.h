#ifndef EM_TORCH_H
#define EM_TORCH_H

#include "types.h"
#include "em.h"

class cEm;
struct tagVec;

class cEmTorch : public cEm {
public:
    virtual void move();

    void setBreak();
    void setDelete();
    void setEff(u8);
    void setParent(cEm*, u32, u32);
};

int SetTorch(u32, u32, tagVec*, tagVec*, u8, u8);

#endif
