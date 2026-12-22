#ifndef OBJ1D_H
#define OBJ1D_H

#include "types.h"
#include "obj.h"

class cModel;
struct CLOTH_INFO;
class cEm;
struct tagVec;

class cObjChain : public cObj {
public:
    s32 field_0x3f0;                 /* 0x3F0 */
    s32 field_0x3f4;                 /* 0x3F4 ? */
    u8 field_0x3f8[0x4];             /* 0x3F8 */
    cModel* field_0x3fc;             /* 0x3FC */
    s32 field_0x400;                 /* 0x400 */
    s32 field_0x404;                 /* 0x404 */
    u8 field_0x408[0x28];            /* 0x408 */
    CLOTH_INFO* field_0x430;         /* 0x430 */
    u8 field_0x434[0xc];             /* 0x434 */
    /* size 0x440 or more */

    virtual void move();

    void setParent(cEm*, u32, tagVec*, u32);
    void setParent2(cEm*, u32, tagVec*, u32, tagVec*, u32);
    void setChain(CLOTH_INFO*);
    void chainMove();
};

cObjChain* SetChain(u32, u32, tagVec*, tagVec*);

#endif
