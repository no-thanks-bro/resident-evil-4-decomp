#ifndef EM32_H
#define EM32_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "em.h"
#include "em_cloth.h"
#include "motion.h"
#include "roomdata.h"

class cCtrl;
class cObj00;
class cObjWep;
class cPlayer;

/* What em32 has in addition to every enemy. */
struct EM32_WORK {
    u32 flag;                         /* 0x00 */
    s32 field_0x4;                    /* 0x04 */
    s32 field_0x8;                    /* 0x08 */
    s32 field_0xc;                    /* 0x0C */
    s32 field_0x10;                   /* 0x10 */
    s32 field_0x14;                   /* 0x14 */
    u8 field_0x18[0x8];               /* 0x18 */
    Vec field_0x20;                   /* 0x20 */
    float field_0x30;                 /* 0x30 */
    u8 field_0x34[0xc];               /* 0x34 */
    YARARE_INFO yarare[30];           /* 0x40 */
    float pl_ang;                     /* 0x7C0: angle to the player, without sign */
    float field_0x7c4;                /* 0x7C4 */
    u8 field_0x7c8[0x8];              /* 0x7C8 */
    Vec field_0x7d0;                  /* 0x7D0 */
    Vec field_0x7e0;                  /* 0x7E0 */
    u8 field_0x7f0[0x10];             /* 0x7F0 */
    Vec field_0x800;                  /* 0x800 */
    cPlayer* field_0x810;             /* 0x810 */
    EMI_POINT* point;                 /* 0x814 */
    u8 field_0x818;                   /* 0x818 */
    u8 field_0x819;                   /* 0x819 */
    u8 field_0x81a[0x6];              /* 0x81A */
    Vec field_0x820;                  /* 0x820 */
    float field_0x830;                /* 0x830 */
    float field_0x834;                /* 0x834 */
    float field_0x838;                /* 0x838 */
    u8 field_0x83c[0x4];              /* 0x83C */
    CAMERA camera;                    /* 0x840 */
    Vec field_0x980;                  /* 0x980 */
    u8 field_0x990[0x10];             /* 0x990 */
    Vec field_0x9a0;                  /* 0x9A0 */
    float field_0x9b0;                /* 0x9B0 */
    u32 field_0x9b4;                  /* 0x9B4: what setNext was last called with */
    float field_0x9b8;                /* 0x9B8 */
    u32 field_0x9bc;                  /* 0x9BC */
    u32 field_0x9c0;                  /* 0x9C0 */
    u8 field_0x9c4[0xc];              /* 0x9C4 */
    MOTION_INFO motion2;              /* 0x9D0 */
    void* field_0xac0;                 /* 0xAC0 */
    void* field_0xac4;                 /* 0xAC4 */
    void* field_0xac8;                 /* 0xAC8 */
    void* field_0xacc;                 /* 0xACC */
    u8 field_0xad0[0x8];              /* 0xAD0 */
    u32 field_0xad8;                  /* 0xAD8 */
    CLOTH_INFO cloth;                 /* 0xADC */
    MOTION_INFO* field_0xb3c;         /* 0xB3C */
    s32 field_0xb40;                  /* 0xB40 */
    u8 field_0xb44[0x4];              /* 0xB44 */
    cObj00* field_0xb48;              /* 0xB48: the player in two parts */
    cObj00* field_0xb4c;              /* 0xB4C */
    cObjWep* field_0xb50;             /* 0xB50 */
    float field_0xb54;                /* 0xB54 */
    float field_0xb58;                /* 0xB58 */
    cCtrl* field_0xb5c;               /* 0xB5C */
    u8 field_0xb60[0x24];             /* 0xB60 */
    s32 field_0xb84;                  /* 0xB84 */
    s32 field_0xb88;                  /* 0xB88 */
    s32 field_0xb8c;                  /* 0xB8C */
    s32 field_0xb90;                  /* 0xB90 */
    s32 field_0xb94;                  /* 0xB94 */
    s32 field_0xb98;                  /* 0xB98 */
    u32 field_0xb9c;                  /* 0xB9C */
    u8 field_0xba0[0x2];              /* 0xBA0 */
    s16 field_0xba2;                  /* 0xBA2 */
    u32 voice_id;                     /* 0xBA4 */
    s16 field_0xba8;                  /* 0xBA8 */
    u8 field_0xbaa;                   /* 0xBAA */
    u8 field_0xbab;                   /* 0xBAB */
    u8 field_0xbac;                   /* 0xBAC */
    u8 field_0xbad;                   /* 0xBAD */
    u8 field_0xbae;                   /* 0xBAE */
    u8 field_0xbaf;                   /* 0xBAF */
    ATTACH_CAMERA attach_camera;      /* 0xBB0 */
    /* size 0xC80 */
};

class cEm32 : public cEm {
public:
    EM32_WORK wk;                     /* 0x4D0 */
    /* size 0x1150 */

    virtual void move();
    virtual void setNext(u32 no);
    virtual int getBreakNo();
    virtual int getBreakNo2();
    virtual int ckDie();
};

/* Sets r_no[0] and r_no[1] and clears the other two at once. */
#define Em32SetState(em, no0, no1) (*(u32*)(em)->r_no = (no0) | (no1) << 8)

#endif
