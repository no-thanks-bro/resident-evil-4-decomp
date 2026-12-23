#ifndef CTRL_H
#define CTRL_H

#include "types.h"
#include "libc.h"
#include "main_mem.h"
#include "manager.h"
#include "unit.h"

/* Something that runs in the background and that several models share. */
class cCtrl : public cUnit {
public:
    u8 id;             /* 0x0C */
    u8 field_0x0d[7];  /* 0x0D */
    u8 work[0x200];    /* 0x14: for the functions of this kind */

    void* operator new(u32, void* p)
    {
        ((cCtrl*)p)->be_flag = BE_ALIVE;
        return p;
    }
    virtual void move();
    virtual void trans();
};

/* All of them. */
class cCtrlMgr : public cManager<cCtrl> {
public:
    cCtrlMgr();
    virtual void* memAlloc(u32 bytes) { return mem_alloc(bytes, NULL, 0, true, 13, 16); }
    virtual void memFree(void* p) { Mem_free(p); }
    virtual void memClear(void* p, u32 bytes) { memset(p, 0, bytes); }
    virtual int construct(cCtrl*, u32);

    void move();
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
