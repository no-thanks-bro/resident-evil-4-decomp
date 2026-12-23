#ifndef EM2B_H
#define EM2B_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "camera.h"
#include "em.h"
#include "em_cloth.h"
#include "motion.h"

class cCtrl;
class cEmRock;
class cEmTree;
class cObj;
class cObj16;
class cObjChain;
class cObjYagura;
class TexRenderMng;
struct EMI_POINT;

/* What the giant has in addition to every enemy. */
struct EM2B_WORK {
    u32 flag;                         /* 0x00 */
    s32 timer;                        /* 0x04: counts down */
    s32 field_0x8;                    /* 0x08 */
    s32 field_0xc;                    /* 0x0C */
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
    float pl_ang_dir;                 /* 0x2B0: the same with its sign */
    float pl_ang;                     /* 0x2B4: angle to the player, without sign */
    u8 field_0x2b8[0x8];              /* 0x2B8 */
    float goal_ang_dir;               /* 0x2C0: angle to where it goes */
    float goal_ang;                   /* 0x2C4: angle to where it goes, without sign */
    float goal_dist;                  /* 0x2C8: square of the distance */
    float field_0x2cc;                /* 0x2CC */
    Vec field_0x2d0;                  /* 0x2D0 */
    u8 field_0x2e0[0x10];             /* 0x2E0 */
    Vec goal;                         /* 0x2F0: where it goes */
    cEm* field_0x300;                 /* 0x300 */
    cEm* dog;                         /* 0x304: the dog that helps the player */
    u8 field_0x308[0x8];              /* 0x308 */
    Vec field_0x310;                  /* 0x310 */
    cCtrl* ctrl12;                    /* 0x320: waiting times that all enemies share */
    cModelInfo* field_0x324;          /* 0x324 */
    TexRenderMng* field_0x328;        /* 0x328 */
    TEXBLEND_TBL field_0x32c;         /* 0x32C */
    float aim_ang;                    /* 0x34C */
    s32 aim_hokan;                    /* 0x350 */
    u32 aim_frame;                    /* 0x354 */
    u8 field_0x358[0x8];              /* 0x358 */
    MOTION_INFO motion2;              /* 0x360 */
    void* walk_mot;                   /* 0x450 */
    void* walk_mot_l;                 /* 0x454 */
    void* walk_mot_r;                 /* 0x458 */
    void* walk_seq;                   /* 0x45C */
    void* walk_seq_l;                 /* 0x460 */
    void* walk_seq_r;                 /* 0x464 */
    u32 walk_flag;                    /* 0x468 */
    float neck_ang;                   /* 0x46C */
    CLOTH_INFO cloth;                 /* 0x470 */
    CLOTH_INFO field_0x4d0;           /* 0x4D0 */
    CLOTH_INFO field_0x530;           /* 0x530 */
    cObjChain* chain;                 /* 0x590 */
    cObjChain* field_0x594;           /* 0x594 */
    cObjChain* field_0x598;           /* 0x598 */
    cObj16* parasite;                 /* 0x59C */
    cObj* parasite_parts[10];         /* 0x5A0 */
    cObjYagura* yagura;               /* 0x5C8 */
    cEmTree* tree;                    /* 0x5CC: the tree it has in the hand */
    cEmTree* lost_tree;               /* 0x5D0: the one it has thrown away */
    cEmTree* near_tree;               /* 0x5D4: one that it could take */
    cEmRock* rock;                    /* 0x5D8 */
    EMI_POINT* house_point;           /* 0x5DC: a house that the player hides in */
    Vec* rock_point;                  /* 0x5E0: a place where it can take a rock */
    u8 field_0x5e4[0xc];              /* 0x5E4 */
    CAMERA camera;                    /* 0x5F0 */
    s32 field_0x730;                  /* 0x730 */
    s32 field_0x734;                  /* 0x734 */
    s32 field_0x738;                  /* 0x738 */
    s32 wait_time;                    /* 0x73C: until it attacks again */
    s32 rush_wait;                    /* 0x740: until it runs at the player again */
    s32 field_0x744;                  /* 0x744 */
    s32 field_0x748;                  /* 0x748 */
    s32 field_0x74c;                  /* 0x74C */
    s32 field_0x750;                  /* 0x750 */
    s32 field_0x754;                  /* 0x754 */
    u32 stop_count;                   /* 0x758: frames in which something held it up */
    s32 dog_time;                     /* 0x75C: how long it looks at the dog */
    s32 dog_wait;                     /* 0x760: until it does that again */
    s32 field_0x764;                  /* 0x764 */
    float field_0x768;                /* 0x768 */
    u8 eff_kind;                      /* 0x76C: EspPullCoreKind: of the effects on the parasite */
    u8 field_0x76d;                   /* 0x76D */
    u8 atk_hit;                       /* 0x76E: 1 = this attack has hit */
    u8 foot;                          /* 0x76F: 0, 1 = which foot is in front */
    u8 field_0x770;                   /* 0x770 */
    u8 eff_no;                        /* 0x771: file of its effects */
    /* size 0x780 */
};

/* The giant. */
class cEm2b : public cEm {
public:
    EM2B_WORK wk;                     /* 0x4D0 */
    /* size 0xC50 */

    virtual ~cEm2b();
    virtual void move();
    virtual void setNoSuspend(int);
    virtual void setPos(tagVec*, float);
    virtual void setEventDie();
    virtual int ckParasite();
    virtual int ckR224Drop();
    virtual int ckSit();
};

#endif
