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

class cEmDoor : public cEm {
public:
    s32 field_0x4d0;                 /* 0x4D0 */
    s32 field_0x4d4;                 /* 0x4D4 ? */
    u8 field_0x4d8[0x1c];            /* 0x4D8 */
    float field_0x4f4;               /* 0x4F4 ? */
    float field_0x4f8;               /* 0x4F8 */
    u8 field_0x4fc[0xc4];            /* 0x4FC */
    YARARE_INFO field_0x5c0;         /* 0x5C0 */
    YARARE_INFO field_0x600;         /* 0x600 */
    YARARE_INFO field_0x640;         /* 0x640 */
    YARARE_INFO field_0x680;         /* 0x680 */
    YARARE_INFO field_0x6c0;         /* 0x6C0 */
    YARARE_INFO field_0x700;         /* 0x700 */
    YARARE_INFO field_0x740;         /* 0x740 */
    YARARE_INFO field_0x780;         /* 0x780 */
    YARARE_INFO field_0x7c0;         /* 0x7C0 */
    YARARE_INFO field_0x800;         /* 0x800 */
    YARARE_INFO field_0x840;         /* 0x840 */
    YARARE_INFO field_0x880;         /* 0x880 */
    YARARE_INFO field_0x8c0;         /* 0x8C0 */
    u8 field_0x900[0xc];             /* 0x900 */
    float field_0x90c;               /* 0x90C */
    s32 field_0x910;                 /* 0x910 */
    s32 field_0x914;                 /* 0x914 */
    s32 field_0x918;                 /* 0x918 */
    s32 field_0x91c;                 /* 0x91C */
    s32 field_0x920;                 /* 0x920 */
    float field_0x924;               /* 0x924 */
    float field_0x928;               /* 0x928 */
    float field_0x92c;               /* 0x92C */
    float field_0x930;               /* 0x930 */
    u8 field_0x934[0x8c];            /* 0x934 */
    s32 field_0x9c0;                 /* 0x9C0 */
    u8 field_0x9c4[0xc];             /* 0x9C4 */
    Vec field_0x9d0;                 /* 0x9D0 */
    cSat* field_0x9e0;               /* 0x9E0 ? */
    cSat* field_0x9e4;               /* 0x9E4 ? */
    cSat* field_0x9e8;               /* 0x9E8 ? */
    cSat* field_0x9ec;               /* 0x9EC ? */
    cSat* field_0x9f0;               /* 0x9F0 ? */
    cSat* field_0x9f4;               /* 0x9F4 ? */
    cModel* field_0x9f8;             /* 0x9F8 */
    cModel* field_0x9fc;             /* 0x9FC */
    cModel* field_0xa00;             /* 0xA00 */
    cEmDoor* field_0xa04;            /* 0xA04 */
    u8 field_0xa08[0x4];             /* 0xA08 */
    u8 field_0xa0c;                  /* 0xA0C */
    u8 field_0xa0d;                  /* 0xA0D ? */
    u8 field_0xa0e;                  /* 0xA0E ? */
    u8 field_0xa0f;                  /* 0xA0F */
    /* size 0xA10 or more */

    virtual void move();

    void setLock(u32, u32, u32, u32);
    int ckLock();
    void setChain(u32, u32);
    void setEff(u8);
    void setYarare();
    int ckOpen();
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
