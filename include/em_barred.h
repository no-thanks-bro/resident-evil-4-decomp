#ifndef EM_BARRED_H
#define EM_BARRED_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"

class cSat;
class cEmBarred;
struct tagVec;

struct EM_BARRED_WORK {
    u32 flag;                        /* 0x00: 0x1 = stays open, 0x2 = stops above somebody who is under it */
    s32 timer;                       /* 0x04 */
    float speed;                     /* 0x08: when it falls */
    YARARE_INFO yarare[10];          /* 0x10 */
    Vec base;                        /* 0x290: its place when it is closed */
    float height;                    /* 0x2A0: how far it goes up */
    float width;                     /* 0x2A4: half of it */
    cSat* eat;                       /* 0x2A8 */
    cSat* frame_eat[4];              /* 0x2AC: left, right, below, above of the one with a frame */
    s32 status;                      /* 0x2BC: 0 = it moves, 1 = open, 2 = closed */
    s32 open;                        /* 0x2C0 */
    u32 se;                          /* 0x2C4 */
    cEmBarred* pair;                 /* 0x2C8: opens and closes with it */
    u8 lock;                         /* 0x2CC: does not move by itself */
    u8 eff;                          /* 0x2CD: number of the effects, 0xFF = none */
    u8 no;                           /* 0x2CE: number of its flag */
};

/* A grating: it goes up, or to the side when somebody is near. */
class cEmBarred : public cEm {
public:
    EM_BARRED_WORK wk;               /* 0x4D0 */

    virtual void move();

    void setOpen(u8);
    void setClose(u8);
    void setOpened();
    void setClosed();
    void setLockMode(u8);
    int ckStatus();
    bool ckOpen();
    void setEff(u8);
    void setBreak(tagVec*);
    void setNoClose();
    void setDouble(cEmBarred*);
    void setUnderCk();
};

cEmBarred* SetEmBarred(u32, u32, tagVec*, tagVec*, u8, u8);

#endif
