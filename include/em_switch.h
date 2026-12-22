#ifndef EM_SWITCH_H
#define EM_SWITCH_H

#include "types.h"
#include "em.h"

class cEmBarred;
struct tagVec;

class cEmSwitch : public cEm {
public:
    virtual void move();

    int ckSwitch();
    int ckOpen();
    void setOpen();
    void setClose();
    void setOpened();
    void setClosed();
    void setBarred(cEmBarred*);
    void setBarred2nd(cEmBarred*);
    void setConnectSwitch(cEmSwitch*);
    void setActButton(bool);
    void setOpenOnly();
    void setAutoOpen();
    void setBarrel();
    void setLongCk();
};

int SetEmSwitch(u32, u32, tagVec*, tagVec*, u8);

#endif
