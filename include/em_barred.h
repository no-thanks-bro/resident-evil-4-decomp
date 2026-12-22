#ifndef EM_BARRED_H
#define EM_BARRED_H

#include "types.h"
#include "em.h"

struct tagVec;

class cEmBarred : public cEm {
public:
    virtual void move();

    void setOpen(u8);
    void setClose(u8);
    void setOpened();
    void setClosed();
    void setLockMode(u8);
    int ckStatus();
    int ckOpen();
    void setEff(u8);
    void setBreak(tagVec*);
    void setNoClose();
    void setDouble(cEmBarred*);
    void setUnderCk();
};

int SetEmBarred(u32, u32, tagVec*, tagVec*, u8, u8);

#endif
