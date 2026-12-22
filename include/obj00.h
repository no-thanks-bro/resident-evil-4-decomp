#ifndef OBJ00_H
#define OBJ00_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cModel;
class cEm;
class cObj;
struct tagVec;

class cObj00 : public cObj {
public:
    s32 field_0x3f0;                 /* 0x3F0 */
    u8 field_0x3f4[0xc];             /* 0x3F4 */
    cModel* field_0x400;             /* 0x400 */
    s32 field_0x404;                 /* 0x404 ? */
    float field_0x408;               /* 0x408 ? */
    float field_0x40c;               /* 0x40C ? */
    s16 field_0x410;                 /* 0x410 ? */
    s16 field_0x412;                 /* 0x412 ? */
    u8 field_0x414[12][0x6];         /* 0x414 ?: s16 first in each */
    u8 field_0x45c[0x4];             /* 0x45C */
    Vec field_0x460;                 /* 0x460 ? */
    u8 field_0x470;                  /* 0x470 ? */
    u8 field_0x471;                  /* 0x471 ? */
    u8 field_0x472;                  /* 0x472 ? */
    u8 field_0x473;                  /* 0x473 ? */
    /* size 0x480 or more */

    virtual void move();

    void setScrAtari(float);
};

cObj* SetObj00(u32, u32, tagVec*, tagVec*);
void MotSetObj00(cObj*, u32, u32, u32);
void OyaSetObj00(cObj*, cEm*, u32);

#endif
