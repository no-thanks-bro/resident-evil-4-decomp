#ifndef EM2C_H
#define EM2C_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"
#include "em_cloth.h"
#include "motion.h"

class cCtrl;
class cPlayer;
class TexRenderMng;

/* What em2c has in addition to every enemy. */
struct EM2C_WORK {
    u32 flag;                         /* 0x00 */
    s32 field_0x4;                    /* 0x04 */
    s32 field_0x8;                    /* 0x08 */
    s32 field_0xc;                    /* 0x0C */
    s32 field_0x10;                   /* 0x10 */
    float field_0x14;                 /* 0x14 */
    u8 field_0x18[0x10];              /* 0x18 */
    float field_0x28;                 /* 0x28 */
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
    u8 field_0x370[0x80];             /* 0x370 */
    float field_0x3f0;                /* 0x3F0 */
    float field_0x3f4;                /* 0x3F4 */
    u8 field_0x3f8[0x8];              /* 0x3F8 */
    float field_0x400;                /* 0x400 */
    float field_0x404;                /* 0x404 */
    float field_0x408;                /* 0x408 */
    float field_0x40c;                /* 0x40C */
    float field_0x410;                /* 0x410 */
    u8 field_0x414[0xc];              /* 0x414 */
    Vec field_0x420;                  /* 0x420 */
    u8 field_0x430[0x10];             /* 0x430 */
    Vec field_0x440;                  /* 0x440 */
    cPlayer* field_0x450;             /* 0x450 */
    float field_0x454;                /* 0x454 */
    u8 field_0x458[0x8];              /* 0x458 */
    Vec field_0x460;                  /* 0x460 */
    Vec field_0x470;                  /* 0x470 */
    Vec field_0x480;                  /* 0x480 */
    u8 field_0x490[0x8];              /* 0x490 */
    CLOTH_INFO cloth;                 /* 0x498 */
    float field_0x4f8;                /* 0x4F8 */
    float field_0x4fc;                /* 0x4FC */
    u8 field_0x500[0x140];            /* 0x500 */
    s32 field_0x640;                  /* 0x640 */
    float field_0x644;                /* 0x644 */
    float field_0x648;                /* 0x648 */
    u8 field_0x64c[0x20];             /* 0x64C */
    s32 field_0x66c;                  /* 0x66C */
    s32 field_0x670;                  /* 0x670 */
    s32 field_0x674;                  /* 0x674 */
    s32 field_0x678;                  /* 0x678 */
    s32 field_0x67c;                  /* 0x67C */
    s32 field_0x680;                  /* 0x680 */
    u8 field_0x684[0x4];              /* 0x684 */
    s32 field_0x688;                  /* 0x688 */
    s32 field_0x68c;                  /* 0x68C */
    s32 field_0x690;                  /* 0x690 */
    float field_0x694;                /* 0x694 */
    u8 field_0x698[0x8];              /* 0x698 */
    Vec field_0x6a0;                  /* 0x6A0 */
    s32 field_0x6b0;                  /* 0x6B0 */
    s32 field_0x6b4;                  /* 0x6B4 */
    s32 field_0x6b8;                  /* 0x6B8 */
    s32 field_0x6bc;                  /* 0x6BC */
    u8 field_0x6c0[0x10];             /* 0x6C0 */
    float field_0x6d0;                /* 0x6D0 */
    s32 field_0x6d4;                  /* 0x6D4 */
    cEm* field_0x6d8;                 /* 0x6D8 */
    cCtrl* ctrl12;                    /* 0x6DC */
    TexRenderMng* tex_render;         /* 0x6E0 */
    TEXBLEND_TBL tex_blend;           /* 0x6E4 */
    u8 field_0x6ec[0x18];             /* 0x6EC */
    float field_0x704;                /* 0x704 */
    s32 field_0x708;                  /* 0x708 */
    u32 field_0x70c;                  /* 0x70C */
    MOTION_INFO motion2;               /* 0x710 */
    s32 field_0x800;                  /* 0x800 */
    s32 field_0x804;                  /* 0x804 */
    s32 field_0x808;                  /* 0x808 */
    s32 field_0x80c;                  /* 0x80C */
    s32 field_0x810;                  /* 0x810 */
    s32 field_0x814;                  /* 0x814 */
    s32 field_0x818;                  /* 0x818 */
    u32 field_0x81c;                  /* 0x81C */
    s16 field_0x820;                  /* 0x820 */
    u8 field_0x822[0x1];              /* 0x822 */
    u8 field_0x823;                   /* 0x823 */
    u8 field_0x824;                   /* 0x824 */
    u8 field_0x825[0x1];              /* 0x825 */
    u8 field_0x826;                   /* 0x826 */
    u8 field_0x827;                   /* 0x827 */
    u8 field_0x828;                   /* 0x828 */
};

class cEm2c : public cEm {
public:
    EM2C_WORK wk;                     /* 0x4D0 */

    virtual ~cEm2c();
    virtual void move();
};

/* Sets r_no[0] and r_no[1] and clears the other two at once. */
#define Em2cSetState(em, no0, no1) (*(u32*)(em)->r_no = (no0) | (no1) << 8)

#endif
