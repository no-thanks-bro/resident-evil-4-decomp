#ifndef EM_MINE_H
#define EM_MINE_H

#include "types.h"
#include "vec.h"
#include "em.h"

class cModel;
class cEm;
struct tagVec;

class cEmMine : public cEm {
public:
    u8 field_0x4d0[0x4];             /* 0x4D0 */
    s32 field_0x4d4;                 /* 0x4D4 */
    s32 field_0x4d8;                 /* 0x4D8 */
    cModel* field_0x4dc;             /* 0x4DC */
    s32 field_0x4e0;                 /* 0x4E0 ? */
    cModel* field_0x4e4;             /* 0x4E4 */
    s32 field_0x4e8;                 /* 0x4E8 */
    s32 field_0x4ec;                 /* 0x4EC */
    s32 field_0x4f0;                 /* 0x4F0 ? */
    u8 field_0x4f4[0xc];             /* 0x4F4 */
    Vec field_0x500;                 /* 0x500 ? */
    Vec field_0x510;                 /* 0x510 ? */
    Vec field_0x520[2];              /* 0x520 ? */
    float field_0x540;               /* 0x540 */
    u8 field_0x544[0xc];             /* 0x544 */
    Vec field_0x550;                 /* 0x550 */
    u8 field_0x560;                  /* 0x560 */
    u8 field_0x561;                  /* 0x561 */
    u8 field_0x562;                  /* 0x562 */
    u8 field_0x563;                  /* 0x563 */
    u8 field_0x564;                  /* 0x564 */
    u8 field_0x565;                  /* 0x565 */
    u8 field_0x566;                  /* 0x566 */
    u8 field_0x567;                  /* 0x567 */
    s32 field_0x568;                 /* 0x568 */
    /* size 0x570 or more */

    virtual void beginEvent(u32);
    virtual void move();

    void setParent(cEm*, u32);
    void setLost();
    void setBomb();
    void setFall();
};

int SetMine(u32, u32, tagVec*, tagVec*, u8);

#endif
