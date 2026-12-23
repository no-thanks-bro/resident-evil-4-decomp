#ifndef EM35_H
#define EM35_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "camera.h"
#include "em.h"
#include "em_cloth.h"
#include "motion.h"

class cObj;
class cPlayer;

/* What Mendez has in addition to every enemy. */
struct EM35_WORK {
    u32 flag;                         /* 0x0 */
    s32 field_0x4;                    /* 0x4 */
    s32 field_0x8;                    /* 0x8 */
    s32 field_0xc;                    /* 0xC */
    s32 field_0x10;                   /* 0x10 */
    float field_0x14;                 /* 0x14 */
    u8 field_0x18[0x8];               /* 0x18 */
    float field_0x20;                 /* 0x20 */
    s32 field_0x24;                   /* 0x24 */
    s32 field_0x28;                   /* 0x28 */
    u8 field_0x2c[0x4];               /* 0x2C */
    YARARE_INFO field_0x30;           /* 0x30 */
    YARARE_INFO field_0x70;           /* 0x70 */
    YARARE_INFO field_0xb0;           /* 0xB0 */
    YARARE_INFO field_0xf0;           /* 0xF0 */
    YARARE_INFO field_0x130;          /* 0x130 */
    YARARE_INFO field_0x170;          /* 0x170 */
    YARARE_INFO field_0x1b0;          /* 0x1B0 */
    YARARE_INFO field_0x1f0;          /* 0x1F0 */
    YARARE_INFO field_0x230;          /* 0x230 */
    YARARE_INFO field_0x270;          /* 0x270 */
    YARARE_INFO field_0x2b0;          /* 0x2B0 */
    YARARE_INFO field_0x2f0;          /* 0x2F0 */
    YARARE_INFO field_0x330;          /* 0x330 */
    YARARE_INFO field_0x370;          /* 0x370 */
    YARARE_INFO field_0x3b0;          /* 0x3B0 */
    YARARE_INFO field_0x3f0;          /* 0x3F0 */
    YARARE_INFO field_0x430;          /* 0x430 */
    YARARE_INFO field_0x470;          /* 0x470 */
    YARARE_INFO field_0x4b0;          /* 0x4B0 */
    YARARE_INFO field_0x4f0;          /* 0x4F0 */
    YARARE_INFO field_0x530;          /* 0x530 */
    YARARE_INFO field_0x570;          /* 0x570 */
    YARARE_INFO field_0x5b0;          /* 0x5B0 */
    YARARE_INFO field_0x5f0;          /* 0x5F0 */
    YARARE_INFO field_0x630;          /* 0x630 */
    YARARE_INFO field_0x670;          /* 0x670 */
    u8 field_0x6b0[0x100];            /* 0x6B0 */
    float field_0x7b0;                /* 0x7B0 */
    float field_0x7b4;                /* 0x7B4 */
    u8 field_0x7b8[0x8];              /* 0x7B8 */
    float field_0x7c0;                /* 0x7C0 */
    float field_0x7c4;                /* 0x7C4 */
    float field_0x7c8;                /* 0x7C8 */
    u8 field_0x7cc[0x4];              /* 0x7CC */
    Vec field_0x7d0;                  /* 0x7D0 */
    u8 field_0x7e0[0x10];             /* 0x7E0 */
    Vec field_0x7f0;                  /* 0x7F0 */
    cPlayer* field_0x800;             /* 0x800 */
    u8 field_0x804[0xc];              /* 0x804 */
    CAMERA camera;                    /* 0x810 */
    float field_0x950;                /* 0x950 */
    CLOTH_INFO cloth;                 /* 0x954 */
    CLOTH_INFO cloth2;                /* 0x9B4 */
    float field_0xa14;                /* 0xA14 */
    cModelInfo* field_0xa18;          /* 0xA18 */
    cObj* field_0xa1c[4];             /* 0xA1C */
    s32 field_0xa2c;                  /* 0xA2C */
    s32 field_0xa30;                  /* 0xA30 */
    s32 field_0xa34;                  /* 0xA34 */
    s32 field_0xa38;                  /* 0xA38 */
    s32 field_0xa3c;                  /* 0xA3C */
    s32 field_0xa40;                  /* 0xA40 */
    float field_0xa44;                /* 0xA44 */
    u32 field_0xa48;                  /* 0xA48 */
    u32 field_0xa4c;                  /* 0xA4C */
    MOTION_INFO motion2;              /* 0xA50 */
    s16 field_0xb40;                  /* 0xB40 */
    s16 field_0xb42;                  /* 0xB42 */
    u8 field_0xb44;                   /* 0xB44 */
    u8 field_0xb45;                   /* 0xB45 */
    u8 way_no;                        /* 0xB46: the beam he stands on, 0xFF = none */
    u8 field_0xb47;                   /* 0xB47 */
    u8 field_0xb48;                   /* 0xB48 */
    /* size 0xB50 */
};

class cEm35 : public cEm {
public:
    EM35_WORK wk;                     /* 0x4D0 */
    /* size 0x1020 */

    virtual void move();
    virtual void setDiePose();
    virtual void setUpperStart();
};

/* Sets r_no[0] and r_no[1] and clears the other two at once. */
#define Em35SetState(em, no0, no1) (*(u32*)(em)->r_no = (no0) | (no1) << 8)

#endif
