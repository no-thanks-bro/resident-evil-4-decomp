#ifndef EM_DOOR_H
#define EM_DOOR_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"

class cSat;
class cModel;
class cEm;
class cEmDoor;
struct tagVec;

enum KEY_FLAG { KEY_FLAG_0 };

struct EM_DOOR_WORK {
    s32 field_0x00;                  /* 0x00 */
    s32 field_0x04;                  /* 0x04 ? */
    u8 field_0x08[0x1c];             /* 0x08 */
    float field_0x24;                /* 0x24 ? */
    float width;                     /* 0x28 */
    u8 field_0x2c[0xc4];             /* 0x2C */
    YARARE_INFO field_0xf0;          /* 0xF0 */
    YARARE_INFO field_0x130;         /* 0x130 */
    YARARE_INFO field_0x170;         /* 0x170 */
    YARARE_INFO field_0x1b0;         /* 0x1B0 */
    YARARE_INFO field_0x1f0;         /* 0x1F0 */
    YARARE_INFO field_0x230;         /* 0x230 */
    YARARE_INFO field_0x270;         /* 0x270 */
    YARARE_INFO field_0x2b0;         /* 0x2B0 */
    YARARE_INFO field_0x2f0;         /* 0x2F0 */
    YARARE_INFO field_0x330;         /* 0x330 */
    YARARE_INFO field_0x370;         /* 0x370 */
    YARARE_INFO field_0x3b0;         /* 0x3B0 */
    YARARE_INFO field_0x3f0;         /* 0x3F0 */
    u8 field_0x430[0xc];             /* 0x430 */
    float field_0x43c;               /* 0x43C */
    s32 field_0x440;                 /* 0x440 */
    s32 field_0x444;                 /* 0x444 */
    s32 field_0x448;                 /* 0x448 */
    s32 field_0x44c;                 /* 0x44C */
    s32 field_0x450;                 /* 0x450 */
    float field_0x454;               /* 0x454 */
    float field_0x458;               /* 0x458 */
    float field_0x45c;               /* 0x45C */
    float field_0x460;               /* 0x460 */
    u8 field_0x464[0xc];             /* 0x464 */
    Mtx field_0x470;                 /* 0x470 */
    Mtx field_0x4b0;                 /* 0x4B0: inverse */
    s32 field_0x4f0;                 /* 0x4F0 */
    u8 field_0x4f4[0xc];             /* 0x4F4 */
    Vec field_0x500;                 /* 0x500 */
    cSat* field_0x510;               /* 0x510 ? */
    cSat* field_0x514;               /* 0x514 ? */
    cSat* field_0x518;               /* 0x518 ? */
    cSat* field_0x51c;               /* 0x51C ? */
    cSat* field_0x520;               /* 0x520 ? */
    cSat* field_0x524;               /* 0x524 ? */
    cModel* field_0x528;             /* 0x528 */
    cModel* field_0x52c;             /* 0x52C */
    cModel* field_0x530;             /* 0x530 */
    cEmDoor* field_0x534;            /* 0x534 */
    u8 field_0x538[0x4];             /* 0x538 */
    u8 field_0x53c;                  /* 0x53C */
    u8 field_0x53d;                  /* 0x53D ? */
    u8 field_0x53e;                  /* 0x53E ? */
    u8 field_0x53f;                  /* 0x53F */
    /* size 0x540 or more */
};

class cEmDoor : public cEm {
public:
    EM_DOOR_WORK wk;                 /* 0x4D0 */
    /* size 0xA10 or more */

    virtual void move();

    void setLock(u32, u32, u32, u32);
    int ckLock();
    void setChain(u32, u32);
    void setEff(u8);
    void setYarare();
    u32 ckOpen();
    int ckKick(tagVec*);
    void setOpen(tagVec*, u32, u32, u32);
    void setOpen2(u32);
    void setShock(u32, tagVec*, u32);
    void setBreak(tagVec*);
    int ckObj();
    void setOpenLock(u8);
    void setCloseLock();
    void setClose();
    void setDowned(u8);
    void setNormal();
    void setKey(KEY_FLAG);
    void setDoor(cEmDoor*);
    void setSeCancel();
};

cEmDoor* SetDoor(u32, u32, tagVec*, tagVec*, u8, u8);
cEmDoor* DoorOpenCk(cEm*);
void SubOpenDoorSet(cEmDoor*);

#endif
