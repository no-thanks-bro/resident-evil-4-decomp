#ifndef OBJ04_H
#define OBJ04_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cObj;

class cObj04 : public cObj {
public:
    u8 field_0x3f0[0xc];             /* 0x3F0 */
    float field_0x3fc;               /* 0x3FC ? */
    Vec field_0x400;                 /* 0x400 ? */
    Vec field_0x410;                 /* 0x410 ? */
    float field_0x420;               /* 0x420 ? */
    float field_0x424;               /* 0x424 ? */
    float field_0x428;               /* 0x428 ? */
    float field_0x42c;               /* 0x42C ? */
    float field_0x430;               /* 0x430 ? */
    u8 field_0x434[0x3];             /* 0x434 */
    u8 field_0x437;                  /* 0x437 ? */
    float field_0x438;               /* 0x438 ? */
    float field_0x43c;               /* 0x43C ? */
    float field_0x440;               /* 0x440 ? */
    float field_0x444;               /* 0x444 ? */
    float field_0x448;               /* 0x448 ? */
    float field_0x44c;               /* 0x44C ? */
    float field_0x450;               /* 0x450 ? */
    float field_0x454;               /* 0x454 ? */
    u16 field_0x458;                 /* 0x458 ? */
    u16 field_0x45a;                 /* 0x45A ? */
    u16 field_0x45c;                 /* 0x45C ? */
    u16 field_0x45e;                 /* 0x45E ? */
    u16 field_0x460;                 /* 0x460 ? */
    u16 field_0x462;                 /* 0x462 ? */
    s32 field_0x464;                 /* 0x464 ? */
    s32 field_0x468;                 /* 0x468 ? */
    s32 field_0x46c;                 /* 0x46C ? */
    u8 field_0x470;                  /* 0x470 ? */
    u8 field_0x471[0x1];             /* 0x471 */
    u8 field_0x472;                  /* 0x472 ? */
    u8 field_0x473[0x1];             /* 0x473 */
    s32 field_0x474;                 /* 0x474 ? */
    float field_0x478;               /* 0x478 ? */
    u8 field_0x47c[0x4];             /* 0x47C */
    float field_0x480;               /* 0x480 ? */
    float field_0x484;               /* 0x484 ? */
    /* size 0x490 or more */

    virtual void move();
};

void Efm04RotMatrix(cObj*, float ((*)[4])[4]);

#endif
