#ifndef EM_DOOR_H
#define EM_DOOR_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"

class cSat;
class cObj12;
class cModel;
class cEm;
class cEmDoor;
struct tagVec;

enum KEY_FLAG { KEY_FLAG_NONE = 0x99 };

struct EM_DOOR_WORK {
    u32 flag;                        /* 0x00: 1 = does not open or close by itself, 2 = its locks are strong */
    s32 timer;                       /* 0x04 */
    s32 hit_timer;                   /* 0x08: how long it still hits who stands behind it */
    float speed;                     /* 0x0C: how fast it falls down */
    u8 field_0x10[0x14];             /* 0x10 */
    float height;                    /* 0x24 */
    float width;                     /* 0x28: half of it */
    u8 field_0x2c[0x4];              /* 0x2C */
    YARARE_INFO yarare[16];          /* 0x30: 0 = its frame, 3 = the eight boards, 11 = the locks, 13 = the chains */
    u8 field_0x430[0x4];             /* 0x430 */
    u32 field_0x434;                 /* 0x434 */
    u8 field_0x438[0x4];             /* 0x438 */
    float board_hp;                  /* 0x43C: of the next board */
    s32 chain_hp[3];                 /* 0x440 */
    s32 lock_hp;                     /* 0x44C: of the lock on the front */
    s32 lock_back_hp;                /* 0x450 */
    float lock_ang;                  /* 0x454: how far the lock swings */
    float lock_back_ang;             /* 0x458 */
    float chain_ang;                 /* 0x45C */
    float base_ang;                  /* 0x460: its angle when it is shut */
    u8 field_0x464[0xc];             /* 0x464 */
    Mtx mat;                         /* 0x470: of the shut door, its origin is the middle */
    Mtx inv_mat;                     /* 0x4B0 */
    u32 key;                         /* 0x4F0: KEY_FLAG */
    u32 field_0x4f4;                 /* 0x4F4 */
    u8 field_0x4f8[0x8];             /* 0x4F8 */
    Vec open_pos;                    /* 0x500: from where it was opened */
    cSat* sat;                       /* 0x510 */
    cSat* eat[5];                    /* 0x514 */
    cObj12* lock;                    /* 0x528 */
    cObj12* lock_back;               /* 0x52C */
    cObj12* chain;                   /* 0x530 */
    cEmDoor* pair;                   /* 0x534: the other wing */
    u32 se_id;                       /* 0x538 */
    u8 eff;                          /* 0x53C: 0xFF = none */
    u8 dir;                          /* 0x53D: 1 = it opens backwards */
    u8 se_cancel;                    /* 0x53E */
    u8 etc;                          /* 0x53F */
    /* size 0x540 */
};

class cEmDoor : public cEm {
public:
    EM_DOOR_WORK wk;                 /* 0x4D0 */
    /* size 0xA10 */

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
