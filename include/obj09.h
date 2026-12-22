#ifndef OBJ09_H
#define OBJ09_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cObj;

class cObj09 : public cObj {
public:
    u8 field_0x3f0[0xc];             /* 0x3F0 */
    float field_0x3fc;               /* 0x3FC */
    u8 field_0x400[0x20];            /* 0x400 */
    Vec field_0x420;                 /* 0x420 */
    Vec field_0x430;                 /* 0x430 */
    float field_0x440;               /* 0x440 ? */
    float field_0x444;               /* 0x444 ? */
    float field_0x448;               /* 0x448 ? */
    float field_0x44c;               /* 0x44C ? */
    float field_0x450;               /* 0x450 ? */
    float field_0x454;               /* 0x454 ? */
    float field_0x458;               /* 0x458 ? */
    float field_0x45c;               /* 0x45C ? */
    float field_0x460;               /* 0x460 ? */
    float field_0x464;               /* 0x464 ? */
    float field_0x468;               /* 0x468 ? */
    float field_0x46c;               /* 0x46C ? */
    u8 field_0x470[0x10];            /* 0x470 */
    Vec field_0x480;                 /* 0x480 */
    Vec field_0x490;                 /* 0x490 */
    Vec field_0x4a0;                 /* 0x4A0 ? */
    Vec field_0x4b0;                 /* 0x4B0 ? */
    Vec field_0x4c0;                 /* 0x4C0 ? */
    Vec field_0x4d0;                 /* 0x4D0 ? */
    /* size 0x4E0 or more */

    virtual void move();
};

void Obj09HitCheck(cObj*);
float LinerEquation3(float (*)[3], float*, float*);

#endif
