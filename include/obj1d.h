#ifndef OBJ1D_H
#define OBJ1D_H

#include "types.h"
#include "obj.h"

class cEm;
struct CLOTH_INFO;
struct tagVec;

struct OBJ_CHAIN_WORK {
    u32 flag;             /* 0x00: 0x2 = the parts it hangs on have no scale */
    int time;             /* 0x04 */
    u8 field_0x08[4];     /* 0x08 */
    cEm* em;              /* 0x0C: who it hangs on */
    u32 parts_no;         /* 0x10: between these two parts */
    u32 parts_no2;        /* 0x14 */
    u8 field_0x18[8];     /* 0x18 */
    Vec offset;           /* 0x20 */
    Vec offset2;          /* 0x30 */
    CLOTH_INFO* cloth;    /* 0x40 */
};

class cObjChain : public cObj {
public:
    OBJ_CHAIN_WORK wk; /* 0x3F0 */

    virtual void move();

    void setParent(cEm*, u32, tagVec*, u32);
    void setParent2(cEm*, u32, tagVec*, u32, tagVec*, u32);
    void setChain(CLOTH_INFO*);
    void chainMove();
};

cObjChain* SetChain(u32, u32, tagVec*, tagVec*);

#endif
