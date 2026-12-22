#ifndef CTRL_H
#define CTRL_H

#include "types.h"
#include "manager.h"
#include "unit.h"

class cCtrl;

class cCtrlMgr : public cManager<cCtrl> {
public:
    cCtrlMgr();
    virtual void* memAlloc(u32);    // inline
    virtual void memFree(void*);    // inline
    virtual void memClear(void*, u32);    // inline
    virtual int construct(cCtrl*, u32);

    void move();
};

class cCtrl : public cUnit {
public:
    u8 id;             /* 0x0C */
    u8 field_0x0d[7];  /* 0x0D */
    u8 work[0x200];    /* 0x14: for the functions of this kind */

    virtual void move();
    virtual void trans();
};

class cCtrl00 : public cCtrl {
public:
};

class cCtrl01 : public cCtrl {
public:
};

class cCtrl10 : public cCtrl {
public:
};

extern cCtrlMgr CtrlMgr;

#endif
