#ifndef EM39_H
#define EM39_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"
#include "roomdata.h"
#include "motion.h"

class cEmDoor;
class cEmWep;
class cObj12;

/* What Krauser has in addition to every enemy. */
struct EM39_WORK {
    u32 flag;                         /* 0x00 */
    s32 field_0x4;                    /* 0x04 */
    s32 field_0x8;                    /* 0x08 */
    s32 field_0xc;                    /* 0x0C */
    s32 field_0x10;                   /* 0x10 */
    s32 field_0x14;                   /* 0x14 */
    float field_0x18;                 /* 0x18 */
    u8 field_0x1c[0x4];               /* 0x1C */
    Vec field_0x20;                   /* 0x20 */
    Vec field_0x30;                   /* 0x30 */
    YARARE_INFO field_0x40;           /* 0x40 */
    YARARE_INFO field_0x80;           /* 0x80 */
    YARARE_INFO field_0xc0;           /* 0xC0 */
    YARARE_INFO field_0x100;          /* 0x100 */
    YARARE_INFO field_0x140;          /* 0x140 */
    YARARE_INFO field_0x180;          /* 0x180 */
    YARARE_INFO field_0x1c0;          /* 0x1C0 */
    YARARE_INFO field_0x200;          /* 0x200 */
    YARARE_INFO field_0x240;          /* 0x240 */
    YARARE_INFO field_0x280;          /* 0x280 */
    YARARE_INFO field_0x2c0;          /* 0x2C0 */
    YARARE_INFO field_0x300;          /* 0x300 */
    YARARE_INFO field_0x340;          /* 0x340 */
    YARARE_INFO field_0x380;          /* 0x380 */
    YARARE_INFO field_0x3c0;          /* 0x3C0 */
    YARARE_INFO field_0x400;          /* 0x400 */
    YARARE_INFO field_0x440;          /* 0x440 */
    YARARE_INFO field_0x480;          /* 0x480 */
    YARARE_INFO field_0x4c0;          /* 0x4C0 */
    u8 field_0x500[0x40];             /* 0x500 */
    float field_0x540;                /* 0x540 */
    float field_0x544;                /* 0x544 */
    u8 field_0x548[0x8];              /* 0x548 */
    float field_0x550;                /* 0x550 */
    float pl_ang;                     /* 0x554: angle to the player, without sign */
    float field_0x558;                /* 0x558 */
    u8 field_0x55c[0x4];              /* 0x55C */
    Vec field_0x560;                  /* 0x560 */
    u8 field_0x570[0x10];             /* 0x570 */
    Vec field_0x580;                  /* 0x580 */
    cPlayer* field_0x590;             /* 0x590 */
    u8 field_0x594[0x14c];            /* 0x594 */
    cEmWep* wep;                      /* 0x6E0 */
    cEmWep* wep2;                     /* 0x6E4 */
    cEmWep* wep3;                     /* 0x6E8 */
    cEmWep* wep4;                     /* 0x6EC */
    cEmWep* field_0x6f0;              /* 0x6F0 */
    cEmWep* bomb;                     /* 0x6F4 */
    float neck_ang_x;                 /* 0x6F8 */
    float neck_ang_y;                 /* 0x6FC */
    u8 field_0x700[0xc4];             /* 0x700 */
    cModelInfo* field_0x7c4;          /* 0x7C4 */
    cModelInfo* field_0x7c8;          /* 0x7C8 */
    cModelInfo* field_0x7cc;          /* 0x7CC */
    u8 field_0x7d0;                   /* 0x7D0 */
    u8 field_0x7d1[0x3];              /* 0x7D1 */
    cObj12* field_0x7d4;              /* 0x7D4 */
    s32 field_0x7d8;                  /* 0x7D8 */
    u8 field_0x7dc[0x2];              /* 0x7DC */
    s16 field_0x7de;                  /* 0x7DE */
    s32 field_0x7e0;                  /* 0x7E0 */
    s32 field_0x7e4;                  /* 0x7E4 */
    s32 field_0x7e8;                  /* 0x7E8 */
    s32 field_0x7ec;                  /* 0x7EC */
    s32 field_0x7f0;                  /* 0x7F0 */
    s32 field_0x7f4;                  /* 0x7F4 */
    s32 field_0x7f8;                  /* 0x7F8 */
    s32 field_0x7fc;                  /* 0x7FC */
    s32 field_0x800;                  /* 0x800 */
    s8 field_0x804;                   /* 0x804 */
    u8 field_0x805[0xb];              /* 0x805 */
    Vec field_0x810;                  /* 0x810 */
    float field_0x820;                /* 0x820 */
    u8 field_0x824[0xc];              /* 0x824 */
    Vec field_0x830;                  /* 0x830 */
    u8 field_0x840;                   /* 0x840 */
    u8 field_0x841[0x3];              /* 0x841 */
    EMI_POINT* point;                 /* 0x844 */
    cEmDoor* field_0x848;             /* 0x848 */
    float field_0x84c;                /* 0x84C */
    s32 field_0x850;                  /* 0x850 */
    u32 field_0x854;                  /* 0x854 */
    u8 field_0x858[0x8];              /* 0x858 */
    MOTION_INFO motion2;              /* 0x860 */
    s32 field_0x950;                  /* 0x950 */
    s32 field_0x954;                  /* 0x954 */
    s32 field_0x958;                  /* 0x958 */
    s32 field_0x95c;                  /* 0x95C */
    u8 field_0x960[0x10];             /* 0x960 */
    MOTION_INFO field_0x970;          /* 0x970 */
    u32 field_0xa60;                  /* 0xA60 */
    s32 field_0xa64;                  /* 0xA64 */
    s32 field_0xa68;                  /* 0xA68 */
    s32 field_0xa6c;                  /* 0xA6C */
    s32 field_0xa70;                  /* 0xA70 */
    u16 field_0xa74;                  /* 0xA74 */
    u8 field_0xa76[0x2];              /* 0xA76 */
    u32 voice_id;                     /* 0xA78 */
    s32 field_0xa7c;                  /* 0xA7C */
    u8 wep_type;                      /* 0xA80: the weapon that is seen, 1 = wep, 3 = wep2, 4 = wep3 */
    u8 field_0xa81;                   /* 0xA81 */
    u8 field_0xa82;                   /* 0xA82 */
    u8 field_0xa83;                   /* 0xA83 */
    s16 voice_wait;                   /* 0xA84: frames until voice_no is called */
    u8 voice_no;                      /* 0xA86 */
    u8 field_0xa87;                   /* 0xA87 */
    u8 field_0xa88;                   /* 0xA88 */
    u8 field_0xa89[0x3];              /* 0xA89 */
    u32 field_0xa8c;                  /* 0xA8C */
    u8 field_0xa90;                   /* 0xA90 */
    u8 field_0xa91;                   /* 0xA91 */
    u8 field_0xa92;                   /* 0xA92 */
    u8 field_0xa93;                   /* 0xA93 */
    u8 field_0xa94[0xc];              /* 0xA94 */
    /* size 0xAA0 */
};

class cEm39 : public cEm {
public:
    EM39_WORK wk;                     /* 0x4D0 */
    /* size 0xF70 */

    virtual ~cEm39();
    virtual void move();
    virtual void setNoSuspend(int);
    virtual void set2ndBattle();
    virtual int ckHide();
    virtual void set1stDoorClear();
    virtual void set2ndDoorClear();
    virtual void setDie();
    virtual void setDieCancel();
    virtual int ckTalk1st();
    virtual void setTalk1st();
    virtual void setTalk1stCancel();
    virtual int ckTalk2nd();
    virtual void setTalk2nd();
    virtual void setTalk2ndCancel();
    virtual int ckBombCutEnable();
};

/* Sets r_no[0] and r_no[1] and clears the other two at once. */
#define Em39SetState(em, no0, no1) (*(u32*)(em)->r_no = (no0) | (no1) << 8)

#endif
