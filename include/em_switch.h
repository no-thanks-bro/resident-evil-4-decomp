#ifndef EM_SWITCH_H
#define EM_SWITCH_H

#include "types.h"
#include "em.h"

class cEmBarred;
struct tagVec;

class cEmSwitch : public cEm {
public:
    u8 field_0x4d0[0x290];           /* 0x4D0 */
    s32 field_0x760;                 /* 0x760 */
    s32 field_0x764;                 /* 0x764 */
    u8 field_0x768[0x4];             /* 0x768 */
    cEmBarred* field_0x76c;          /* 0x76C */
    cEmBarred* field_0x770;          /* 0x770 */
    cEmSwitch* field_0x774;          /* 0x774 */
    u8 field_0x778;                  /* 0x778 */
    u8 field_0x779;                  /* 0x779 ? */
    u8 field_0x77a;                  /* 0x77A */
    u8 field_0x77b[0x1];             /* 0x77B */
    s32 field_0x77c;                 /* 0x77C */
    float field_0x780;               /* 0x780 */
    u8 field_0x784[0x4];             /* 0x784 */
    s32 field_0x788;                 /* 0x788 */
    u8 field_0x78c[0x4];             /* 0x78C */
    /* size 0x790 or more */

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
