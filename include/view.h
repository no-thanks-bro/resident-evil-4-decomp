#ifndef VIEW_H
#define VIEW_H

#include "types.h"
#include "vec.h"

struct CAMERA;

class VIEW {
public:
    u8 field_0x00[0x4];              /* 0x00 */
    CAMERA* field_0x04;              /* 0x04 ? */
    float field_0x08;                /* 0x08 ? */
    float field_0x0c;                /* 0x0C ? */
    float field_0x10;                /* 0x10 */
    float field_0x14;                /* 0x14 ? */
    float field_0x18;                /* 0x18 */
    float field_0x1c;                /* 0x1C */
    u8 field_0x20[0x50];             /* 0x20 */
    Vec field_0x70;                  /* 0x70 ? */
    Vec field_0x80;                  /* 0x80 ? */
    Vec field_0x90;                  /* 0x90 ? */
    Vec field_0xa0;                  /* 0xA0 ? */
    Vec field_0xb0;                  /* 0xB0 ? */
    Vec field_0xc0;                  /* 0xC0 ? */
    float field_0xd0;                /* 0xD0 ? */
    float field_0xd4;                /* 0xD4 ? */
    u8 field_0xd8[0x8];              /* 0xD8 */
    float field_0xe0;                /* 0xE0 ? */
    float field_0xe4;                /* 0xE4 ? */
    u8 field_0xe8[0x8];              /* 0xE8 */
    Vec field_0xf0;                  /* 0xF0 ? */
    Vec field_0x100;                 /* 0x100 ? */
    Vec field_0x110;                 /* 0x110 ? */
    Vec field_0x120;                 /* 0x120 ? */
    Vec field_0x130;                 /* 0x130 ? */
    Vec field_0x140;                 /* 0x140 ? */
    u8 field_0x150[0x120];           /* 0x150 */
    Vec field_0x270;                 /* 0x270 ? */
    Vec field_0x280;                 /* 0x280 ? */
    Vec field_0x290;                 /* 0x290 ? */
    Vec field_0x2a0;                 /* 0x2A0 ? */
    Vec field_0x2b0;                 /* 0x2B0 ? */
    Vec field_0x2c0;                 /* 0x2C0 ? */
    Vec field_0x2d0;                 /* 0x2D0 ? */
    Vec field_0x2e0;                 /* 0x2E0 ? */
    Vec field_0x2f0;                 /* 0x2F0 ? */
    Vec field_0x300;                 /* 0x300 ? */
    Vec field_0x310;                 /* 0x310 ? */
    Vec field_0x320;                 /* 0x320 ? */
    Vec field_0x330;                 /* 0x330 ? */
    Vec field_0x340;                 /* 0x340 ? */
    u8 field_0x350[0x160];           /* 0x350 */
    Vec field_0x4b0;                 /* 0x4B0 ? */
    float field_0x4c0;               /* 0x4C0 */
    u8 field_0x4c4[0xc];             /* 0x4C4 */
    Vec field_0x4d0;                 /* 0x4D0 ? */
    Vec field_0x4e0;                 /* 0x4E0 ? */
    /* size 0x4F0 or more */

    void gameInit(CAMERA*);
    void roomInit();
    void init();
    void move();
    void setFarPlane(float);
    void initPerspective(float, float, float, float);
    void orientation();
};

#endif
