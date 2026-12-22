#ifndef EM_SWITCH_H
#define EM_SWITCH_H

#include "types.h"
#include "em.h"

class cEmBarred;
struct tagVec;

class cEmSwitch;

struct EM_SWITCH_WORK {
    u8 field_0x00[0x290];            /* 0x00 */
    s32 status;                      /* 0x290: 0 = it moves, 1 = open, 2 = closed */
    s32 open;                        /* 0x294 */
    u8 field_0x298[0x4];             /* 0x298 */
    cEmBarred* barred;               /* 0x29C: what it opens */
    cEmBarred* barred2;              /* 0x2A0 */
    cEmSwitch* connect;              /* 0x2A4: moves with it */
    u8 mode;                         /* 0x2A8: 1 = opens only, 2 = closes by itself, 3 = opens by itself */
    u8 shoot;                        /* 0x2A9: 1 = a hit moves it */
    u8 barrel;                       /* 0x2AA: 1 = a barrel comes when it is closed */
    s32 barrel_time;                 /* 0x2AC: until the next barrel can come */
    float dist;                      /* 0x2B0: how near the player must be */
    u8 no;                           /* 0x2B4: number of its flag */
    s32 act_button;                  /* 0x2B8 */
};

/* A lever that opens and closes a door of bars. */
class cEmSwitch : public cEm {
public:
    EM_SWITCH_WORK wk;               /* 0x4D0 */

    virtual void move();

    int ckSwitch();
    bool ckOpen();
    void setOpen();
    void setClose();
    void setOpened();
    void setClosed();
    void setBarred(cEmBarred* barred);
    void setBarred2nd(cEmBarred* barred);
    void setConnectSwitch(cEmSwitch* connect);
    void setActButton(bool on);
    void setOpenOnly();
    void setAutoOpen();
    void setBarrel();
    void setLongCk();
};

cEmSwitch* SetEmSwitch(u32, u32, tagVec*, tagVec*, u8);

#endif
