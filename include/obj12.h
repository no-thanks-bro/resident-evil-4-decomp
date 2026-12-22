#ifndef OBJ12_H
#define OBJ12_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cModel;
class cEm;
struct tagVec;

class cObj12 : public cObj {
public:
    s32 field_0x3f0;                 /* 0x3F0 */
    u8 field_0x3f4[0x4];             /* 0x3F4 */
    s32 field_0x3f8;                 /* 0x3F8 ? */
    u8 field_0x3fc[0x4];             /* 0x3FC */
    cModel* field_0x400;             /* 0x400 */
    s32 field_0x404;                 /* 0x404 */
    float field_0x408;               /* 0x408 ? */
    float field_0x40c;               /* 0x40C ? */
    s16 field_0x410;                 /* 0x410 */
    s16 field_0x412;                 /* 0x412 ? */
    u8 field_0x414[12][0x6];         /* 0x414 ?: s16 first in each */
    u8 field_0x45c[0x4];             /* 0x45C */
    Vec field_0x460;                 /* 0x460 ? */
    s32 field_0x470;                 /* 0x470 */
    u8 field_0x474;                  /* 0x474 */
    u8 field_0x475;                  /* 0x475 */
    u8 field_0x476;                  /* 0x476 */
    u8 field_0x477;                  /* 0x477 */
    u8 field_0x478;                  /* 0x478 */
    /* size 0x480 or more */

    virtual void move();

    void setParent(cEm*, u32, u32);
    void chainMove();
    void setFall(tagVec*, u8);
    void setFallSe(u8, u8, u8);
    void fallMove();
    void throwMove();
    void setBurn();
};

cObj12* SetObj12(u32, u32, tagVec*, tagVec*);

#endif
