#ifndef EM2D_H
#define EM2D_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"
#include "motion.h"

class cCtrl;
class cPlayer;

/* What the flying insects has in addition to every enemy. */
struct EM2D_WORK {
    u32 flag;                         /* 0x0 */
    s32 field_0x4;                    /* 0x4 */
    s32 field_0x8;                    /* 0x8 */
    s32 field_0xc;                    /* 0xC */
    float field_0x10;                 /* 0x10 */
    u8 field_0x14[0xc];               /* 0x14 */
    Vec field_0x20;                   /* 0x20 */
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
    u8 field_0x470[0x20];             /* 0x470 */
    u8 field_0x490;                   /* 0x490 */
    u8 field_0x491[0x3];              /* 0x491 */
    s32 field_0x494;                  /* 0x494 */
    float field_0x498;                /* 0x498 */
    float field_0x49c;                /* 0x49C */
    u8 field_0x4a0[0x140];            /* 0x4A0 */
    s32 field_0x5e0;                  /* 0x5E0 */
    float field_0x5e4;                /* 0x5E4 */
    float field_0x5e8;                /* 0x5E8 */
    u8 field_0x5ec[0x14];             /* 0x5EC */
    float field_0x600;                /* 0x600 */
    float field_0x604;                /* 0x604 */
    float field_0x608;                /* 0x608 */
    s32 field_0x60c;                  /* 0x60C */
    s32 field_0x610;                  /* 0x610 */
    s32 field_0x614;                  /* 0x614 */
    s32 field_0x618;                  /* 0x618 */
    s32 field_0x61c;                  /* 0x61C */
    s32 field_0x620;                  /* 0x620 */
    s32 field_0x624;                  /* 0x624 */
    s32 field_0x628;                  /* 0x628 */
    s32 field_0x62c;                  /* 0x62C */
    s32 field_0x630;                  /* 0x630 */
    s32 field_0x634;                  /* 0x634 */
    float field_0x638;                /* 0x638 */
    u8 field_0x63c[0x4];              /* 0x63C */
    Vec field_0x640;                  /* 0x640 */
    s32 field_0x650;                  /* 0x650 */
    s32 field_0x654;                  /* 0x654 */
    s32 field_0x658;                  /* 0x658 */
    float field_0x65c;                /* 0x65C */
    cCtrl* field_0x660;               /* 0x660 */
    cCtrl* field_0x664;               /* 0x664 */
    u8 field_0x668[0x8];              /* 0x668 */
    Vec field_0x670;                  /* 0x670 */
    u8 field_0x680;                   /* 0x680 */
    u8 field_0x681;                   /* 0x681 */
    u8 field_0x682;                   /* 0x682 */
    u8 field_0x683;                   /* 0x683 */
    u8 field_0x684;                   /* 0x684 */
    u8 field_0x685;                   /* 0x685 */
    s8 field_0x686;                   /* 0x686 */
    u8 field_0x687[0x1];              /* 0x687 */
    s8 field_0x688;                   /* 0x688 */
    u8 field_0x689;                   /* 0x689 */
    u8 field_0x68a;                   /* 0x68A */
};

class cEm2d : public cEm {
public:
    EM2D_WORK wk;                     /* 0x4D0 */

    virtual ~cEm2d();
    virtual void move();
    virtual int ckFindPL();
    virtual int ckReset();
    virtual void setReset(tagVec*, tagVec*);
};

/* Sets r_no[0] and r_no[1] and clears the other two at once. */
#define Em2dSetState(em, no0, no1) (*(u32*)(em)->r_no = (no0) | (no1) << 8)

#endif
