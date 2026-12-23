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
    s32 work0;                        /* 0x08: by r_no[1], a second timer */
    s32 work1;                        /* 0x0C: by r_no[1]: the foot it began with, or how often the button was pressed */
    float field_0x10;                 /* 0x10 */
    u8 field_0x14[0xc];               /* 0x14 */
    Vec work_vec0;                    /* 0x20: r_no[1] = 0xD: where it was one frame before */
    YARARE_INFO yarare[10];           /* 0x30: the other parts of its body that can be hit; 9 = the parasite */
    float pl_ang_dir;                 /* 0x2B0: the same with its sign */
    float pl_ang;                     /* 0x2B4: angle to the player, without sign */
    u8 field_0x2b8[0x8];              /* 0x2B8 */
    float goal_ang_dir;               /* 0x2C0: angle to where it goes */
    float goal_ang;                   /* 0x2C4: angle to where it goes, without sign */
    float goal_dist;                  /* 0x2C8: square of the distance */
    float field_0x2cc;                /* 0x2CC */
    Vec pl_route;                     /* 0x2D0: where it must go to come to the player */
    u8 field_0x2e0[0x10];             /* 0x2E0 */
    Vec goal;                         /* 0x2F0: where it goes */
    cEm* goal_em;                     /* 0x300: the player, pSUB, the dog or the tree that it goes to */
    cEm* dog;                         /* 0x304: the dog that helps the player */
    u8 field_0x308[0x8];              /* 0x308 */
    Vec move_rest;                    /* 0x310: the way that is left to the place where it tears out the tree */
    cCtrl* ctrl12;                    /* 0x320: waiting times that all enemies share */
    cModelInfo* add_model;            /* 0x324: its second model */
    TexRenderMng* tex_render;         /* 0x328 */
    TEXBLEND_TBL tex_blend;           /* 0x32C */
    float aim_rate;                   /* 0x34C: Em2bWalkMotionSet(): -255 to 255, how much of the second motion is mixed in */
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
    CLOTH_INFO chain_cloth;           /* 0x4D0: of chain */
    CLOTH_INFO chain_cloth2;          /* 0x530: of chain2 and chain3, and of the rope that type 3 has as chain */
    cObjChain* chain;                 /* 0x590 */
    cObjChain* chain2;                /* 0x594 */
    cObjChain* chain3;                /* 0x598 */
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
    s32 dmg_sum;                      /* 0x730: all damage since it staggered last */
    s32 tree_wait;                    /* 0x734: until it looks for a tree again; nothing sets it */
    s32 rock_wait;                    /* 0x738: until it looks for a rock again */
    s32 wait_time;                    /* 0x73C: until it attacks again */
    s32 rush_wait;                    /* 0x740: until it runs at the player again */
    s32 field_0x744;                  /* 0x744 */
    s32 lost_tree_wait;               /* 0x748: until lost_tree falls to pieces */
    s32 sub_wait;                     /* 0x74C: until it goes for pSUB again */
    s32 release_dmg;                  /* 0x750: so much damage until it lets go of pSUB */
    s32 parasite_dmg;                 /* 0x754: damage while the parasite is out: above 400 it falls */
    u32 stop_count;                   /* 0x758: frames in which something held it up */
    s32 dog_time;                     /* 0x75C: how long it looks at the dog */
    s32 dog_wait;                     /* 0x760: until it does that again */
    s32 hold_time;                    /* 0x764: em_flag 0x10: it has a tree or a rock, or had one a moment ago */
    float sca_y;                      /* 0x768: it sinks together when it is dead */
    u8 eff_kind;                      /* 0x76C: EspPullCoreKind: of the effects on the parasite */
    u8 catch_eff_kind;                /* 0x76D: of the effects while it holds the player */
    u8 atk_hit;                       /* 0x76E: 1 = this attack has hit */
    u8 foot;                          /* 0x76F: 0, 1 = which foot is in front */
    u8 climb_btn;                     /* 0x770: which of two buttons the player must press on its back */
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

/* The flags of room 224 that the giants set or read as well; they hold until the player leaves. */
enum R224_GIANT_FLAG {
    RMF_LID_OPEN = 0,                /* the trapdoor: who stands on it falls into the melted iron */
    RMF_AT_WIRE = 2,                 /* the player falls from the tower and can catch the wire now */
    RMF_ONE_GIANT_LEFT = 3
};

#endif
