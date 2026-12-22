#ifndef EM_BARRED_H
#define EM_BARRED_H

#include "types.h"
#include "vec.h"
#include "em.h"

class cSat;
struct tagVec;

class cEmBarred : public cEm {
public:
    s32 field_0x4d0;                 /* 0x4D0 */
    s32 field_0x4d4;                 /* 0x4D4 */
    float field_0x4d8;               /* 0x4D8 ? */
    u8 field_0x4dc[0x284];           /* 0x4DC */
    Vec field_0x760;                 /* 0x760 */
    float field_0x770;               /* 0x770 ? */
    float field_0x774;               /* 0x774 ? */
    cSat* field_0x778;               /* 0x778 ? */
    cSat* field_0x77c;               /* 0x77C ? */
    cSat* field_0x780;               /* 0x780 ? */
    cSat* field_0x784;               /* 0x784 ? */
    cSat* field_0x788;               /* 0x788 ? */
    s32 field_0x78c;                 /* 0x78C */
    s32 field_0x790;                 /* 0x790 */
    s32 field_0x794;                 /* 0x794 */
    cEmBarred* field_0x798;          /* 0x798 */
    u8 field_0x79c;                  /* 0x79C */
    u8 field_0x79d;                  /* 0x79D */
    u8 field_0x79e;                  /* 0x79E */
    /* size 0x7A0 or more */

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

cEmBarred* SetEmBarred(u32, u32, tagVec*, tagVec*, u8, u8);

#endif
