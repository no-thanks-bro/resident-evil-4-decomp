#ifndef OBJ05_H
#define OBJ05_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cObj;

class cObj05 : public cObj {
public:
    u8 field_0x3f0[0x10];            /* 0x3F0 */
    Vec field_0x400;                 /* 0x400 ? */
    float field_0x410;               /* 0x410 ? */
    float field_0x414;               /* 0x414 ? */
    float field_0x418;               /* 0x418 ? */
    float field_0x41c;               /* 0x41C ? */
    float field_0x420;               /* 0x420 ? */
    u8 field_0x424[0x3];             /* 0x424 */
    u8 field_0x427;                  /* 0x427 ? */
    float field_0x428;               /* 0x428 ? */
    float field_0x42c;               /* 0x42C ? */
    float field_0x430;               /* 0x430 ? */
    float field_0x434;               /* 0x434 ? */
    float field_0x438;               /* 0x438 ? */
    float field_0x43c;               /* 0x43C ? */
    float field_0x440;               /* 0x440 ? */
    float field_0x444;               /* 0x444 ? */
    u16 field_0x448;                 /* 0x448 ? */
    u16 field_0x44a;                 /* 0x44A ? */
    u8 field_0x44c[0x2];             /* 0x44C */
    u16 field_0x44e;                 /* 0x44E ? */
    u16 field_0x450;                 /* 0x450 ? */
    u16 field_0x452;                 /* 0x452 ? */
    s32 field_0x454;                 /* 0x454 ? */
    u8 field_0x458[0x8];             /* 0x458 */
    Vec field_0x460;                 /* 0x460 ? */
    u8 field_0x470;                  /* 0x470 ? */
    u8 field_0x471;                  /* 0x471 ? */
    u8 field_0x472;                  /* 0x472 ? */
    u8 field_0x473;                  /* 0x473 ? */
    float field_0x474;               /* 0x474 ? */
    float field_0x478;               /* 0x478 ? */
    s32 field_0x47c;                 /* 0x47C ? */
    float field_0x480;               /* 0x480 ? */
    float field_0x484;               /* 0x484 ? */
    u8 field_0x488[0x8];             /* 0x488 */
    u32 field_0x490;                 /* 0x490 */
    /* size 0x4A0 or more */

    virtual void move();
};

void Efm05RotMatrix(cObj*, float ((*)[4])[4]);

#endif
