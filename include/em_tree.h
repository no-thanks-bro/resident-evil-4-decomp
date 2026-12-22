#ifndef EM_TREE_H
#define EM_TREE_H

#include "types.h"
#include "vec.h"
#include "em.h"

class cModel;
struct ATK_INFO;
class cEm;
struct tagVec;

class cEmTree : public cEm {
public:
    s32 field_0x4d0;                 /* 0x4D0 */
    s32 field_0x4d4;                 /* 0x4D4 */
    s32 field_0x4d8;                 /* 0x4D8 ? */
    u8 field_0x4dc[0xc];             /* 0x4DC */
    s32 field_0x4e8;                 /* 0x4E8 */
    cModel* field_0x4ec;             /* 0x4EC */
    s32 field_0x4f0;                 /* 0x4F0 ? */
    s32 field_0x4f4;                 /* 0x4F4 */
    s32 field_0x4f8;                 /* 0x4F8 */
    u8 field_0x4fc[0x4];             /* 0x4FC */
    Vec field_0x500;                 /* 0x500 ? */
    Vec field_0x510[2];              /* 0x510 ? */
    Vec field_0x530;                 /* 0x530 */
    u8 field_0x540[0x5];             /* 0x540 */
    u8 field_0x545;                  /* 0x545 */
    u8 field_0x546;                  /* 0x546 */
    u8 field_0x547;                  /* 0x547 */
    u8 field_0x548[0x3];             /* 0x548 */
    u8 field_0x54b;                  /* 0x54B */
    u8 field_0x54c;                  /* 0x54C */
    u8 field_0x54d;                  /* 0x54D */
    u8 field_0x54e;                  /* 0x54E */
    u8 field_0x54f;                  /* 0x54F */
    u8 field_0x550;                  /* 0x550 */
    u8 field_0x551;                  /* 0x551 */
    u8 field_0x552[0x2];             /* 0x552 */
    u8 field_0x554;                  /* 0x554 */
    u8 field_0x555;                  /* 0x555 */
    u8 field_0x556[0x3];             /* 0x556 */
    u8 field_0x559;                  /* 0x559 */
    u8 field_0x55a[0x2];             /* 0x55A */
    ATK_INFO* field_0x55c;           /* 0x55C */
    /* size 0x560 or more */

    virtual void beginEvent(u32);
    virtual void move();

    void setParent(cEm*, u32, u32);
    void clearParent();
    void setFall();
    int ckCatch();
    void setCatch();
    void setLost();
};

int SetTree(u32, u32, tagVec*, tagVec*);

#endif
