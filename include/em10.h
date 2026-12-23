#ifndef EM10_H
#define EM10_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "camera.h"
#include "em.h"
#include "em_cloth.h"
#include "global.h"
#include "motion.h"

class cCtrl;
class cCtrl14;
class cEm25;
class cEmShield;
class cEmSwitch;
class cEmWep;
class cEmWindow;
class cObj;
class cObj12;
class cObj16;
class cObjChain;
class cObjGatling;
class cObjGondola;
class cObjLadder;
class cSat;

/* What the villagers, cultists and soldiers have in addition to every enemy. */
struct EM10_WORK {
    Vec field_0x0;                    /* 0x00 */
    Vec field_0x10;                   /* 0x10 */
    Vec field_0x20;                   /* 0x20 */
    Vec field_0x30;                   /* 0x30 */
    Vec field_0x40;                   /* 0x40 */
    Vec field_0x50;                   /* 0x50 */
    Vec field_0x60;                   /* 0x60 */
    Vec field_0x70;                   /* 0x70 */
    Vec field_0x80;                   /* 0x80 */
    Vec field_0x90;                   /* 0x90 */
    Vec field_0xa0;                   /* 0xA0 */
    Vec field_0xb0;                   /* 0xB0 */
    Vec field_0xc0;                   /* 0xC0 */
    Vec field_0xd0;                   /* 0xD0 */
    u32 flag;                         /* 0xE0 */
    s32 timer;                        /* 0xE4: counts down */
    s32 field_0xe8;                   /* 0xE8 */
    s32 field_0xec;                   /* 0xEC */
    s32 field_0xf0;                   /* 0xF0 ? */
    s32 field_0xf4;                   /* 0xF4 */
    float field_0xf8;                 /* 0xF8 */
    float field_0xfc;                 /* 0xFC */
    u32 field_0x100;                  /* 0x100 */
    u32 field_0x104;                  /* 0x104 */
    u32 field_0x108;                  /* 0x108 */
    u32 field_0x10c;                  /* 0x10C */
    u32 field_0x110;                  /* 0x110 */
    u32 field_0x114;                  /* 0x114 */
    u32 field_0x118;                  /* 0x118 */
    u32 field_0x11c;                  /* 0x11C */
    u32 field_0x120;                  /* 0x120 */
    u32 field_0x124;                  /* 0x124 */
    u32 field_0x128;                  /* 0x128 */
    u32 field_0x12c;                  /* 0x12C */
    u32 field_0x130;                  /* 0x130 */
    u32 field_0x134;                  /* 0x134 */
    u32 field_0x138;                  /* 0x138 */
    u32 field_0x13c;                  /* 0x13C */
    u32 field_0x140;                  /* 0x140 */
    u32 field_0x144;                  /* 0x144 */
    u32 field_0x148;                  /* 0x148 */
    u32 field_0x14c;                  /* 0x14C */
    u32 field_0x150;                  /* 0x150 */
    u32 field_0x154;                  /* 0x154 */
    u32 field_0x158;                  /* 0x158 */
    u32 field_0x15c;                  /* 0x15C */
    u32 field_0x160;                  /* 0x160 */
    u32 field_0x164;                  /* 0x164 */
    u32 field_0x168;                  /* 0x168 */
    u32 field_0x16c;                  /* 0x16C */
    u32 field_0x170;                  /* 0x170 */
    u32 field_0x174;                  /* 0x174 */
    u32 field_0x178;                  /* 0x178 */
    u32 field_0x17c;                  /* 0x17C */
    u32 field_0x180;                  /* 0x180 */
    u32 field_0x184;                  /* 0x184 */
    u32 field_0x188;                  /* 0x188 */
    u32 field_0x18c;                  /* 0x18C */
    u32 field_0x190;                  /* 0x190 */
    u32 field_0x194;                  /* 0x194 */
    u32 field_0x198;                  /* 0x198 */
    u32 field_0x19c;                  /* 0x19C */
    u32 field_0x1a0;                  /* 0x1A0 */
    u32 field_0x1a4;                  /* 0x1A4 */
    s32 field_0x1a8;                  /* 0x1A8 */
    s32 field_0x1ac;                  /* 0x1AC */
    s32 field_0x1b0;                  /* 0x1B0 */
    s32 field_0x1b4;                  /* 0x1B4 */
    s32 field_0x1b8;                  /* 0x1B8 */
    s32 field_0x1bc;                  /* 0x1BC */
    s32 field_0x1c0;                  /* 0x1C0 */
    s32 field_0x1c4;                  /* 0x1C4 */
    s32 field_0x1c8;                  /* 0x1C8 */
    s32 field_0x1cc;                  /* 0x1CC */
    s32 field_0x1d0;                  /* 0x1D0 */
    s32 field_0x1d4;                  /* 0x1D4 */
    s32 field_0x1d8;                  /* 0x1D8 */
    s32 field_0x1dc;                  /* 0x1DC */
    s32 field_0x1e0;                  /* 0x1E0 */
    s32 field_0x1e4;                  /* 0x1E4 */
    s32 field_0x1e8;                  /* 0x1E8 */
    s32 field_0x1ec;                  /* 0x1EC */
    s32 field_0x1f0;                  /* 0x1F0 */
    s32 field_0x1f4;                  /* 0x1F4 */
    s32 field_0x1f8;                  /* 0x1F8 */
    s32 field_0x1fc;                  /* 0x1FC */
    s32 field_0x200;                  /* 0x200 */
    s32 field_0x204;                  /* 0x204 */
    s32 field_0x208;                  /* 0x208 */
    s32 field_0x20c;                  /* 0x20C */
    s32 field_0x210;                  /* 0x210 */
    s32 field_0x214;                  /* 0x214 */
    s32 field_0x218;                  /* 0x218 */
    s32 field_0x21c;                  /* 0x21C */
    s32 field_0x220;                  /* 0x220 */
    s32 field_0x224;                  /* 0x224 */
    s32 field_0x228;                  /* 0x228 */
    s32 field_0x22c;                  /* 0x22C */
    s32 field_0x230;                  /* 0x230 */
    s32 field_0x234;                  /* 0x234 */
    s32 field_0x238;                  /* 0x238 */
    s32 field_0x23c;                  /* 0x23C */
    cEmWep* wep;                      /* 0x240: the weapon in the hand */
    cEmWep* wep2;                     /* 0x244: the second weapon */
    cEmShield* shield;                /* 0x248 */
    cObj12* field_0x24c;              /* 0x24C */
    cObj12* field_0x250;              /* 0x250 */
    cModel* field_0x254;              /* 0x254 */
    cModelInfo* field_0x258;          /* 0x258 */
    cModelInfo* field_0x25c;          /* 0x25C */
    cModelInfo* field_0x260;          /* 0x260 */
    cModelInfo* field_0x264;          /* 0x264 */
    cModelInfo* field_0x268;          /* 0x268 ? */
    cModelInfo* field_0x26c;          /* 0x26C */
    cModelInfo* field_0x270;          /* 0x270 */
    cModelInfo* field_0x274;          /* 0x274 */
    cModelInfo* field_0x278;          /* 0x278 */
    cModelInfo* field_0x27c;          /* 0x27C */
    cModelInfo* field_0x280;          /* 0x280 */
    cModelInfo* field_0x284;          /* 0x284 */
    cModelInfo* field_0x288;          /* 0x288 */
    cModelInfo* field_0x28c;          /* 0x28C */
    cModelInfo* field_0x290;          /* 0x290 */
    cModelInfo* field_0x294;          /* 0x294 */
    float field_0x298;                /* 0x298 */
    cObjLadder* ladder;               /* 0x29C */
    cEmSwitch* goto_switch;           /* 0x2A0 */
    float field_0x2a4;                /* 0x2A4 */
    float pl_ang;                     /* 0x2A8: angle to the player, without sign */
    float field_0x2ac;                /* 0x2AC */
    float field_0x2b0;                /* 0x2B0 */
    float field_0x2b4;                /* 0x2B4 */
    float field_0x2b8;                /* 0x2B8 */
    float field_0x2bc;                /* 0x2BC */
    float field_0x2c0;                /* 0x2C0 */
    float field_0x2c4;                /* 0x2C4 */
    float field_0x2c8;                /* 0x2C8 */
    float field_0x2cc;                /* 0x2CC */
    float field_0x2d0;                /* 0x2D0 */
    cEmWindow* window;                /* 0x2D4 */
    cModel* field_0x2d8;              /* 0x2D8 */
    cObjGondola* gondola;             /* 0x2DC */
    cModel* field_0x2e0;              /* 0x2E0 */
    cObjGatling* gatling;             /* 0x2E4 */
    cCtrl14* ctrl14;                  /* 0x2E8 */
    cObj16* parasite;                 /* 0x2EC */
    cObj16* parasite_parts[5];        /* 0x2F0 */
    cEm25* parasite_em;               /* 0x304: the parasite that is an enemy of its own */
    cObjChain* chain;                 /* 0x308 */
    cObjChain* chain2;                /* 0x30C */
    cCtrl* ctrl12;                    /* 0x310: waiting times that all enemies share */
    cCtrl* ctrl11;                    /* 0x314: voices */
    s32 field_0x318;                  /* 0x318 */
    s32 field_0x31c;                  /* 0x31C */
    s32 field_0x320;                  /* 0x320 */
    s32 field_0x324;                  /* 0x324 */
    float field_0x328;                /* 0x328 */
    float field_0x32c;                /* 0x32C */
    float field_0x330;                /* 0x330 */
    float field_0x334;                /* 0x334 */
    float field_0x338;                /* 0x338 */
    float field_0x33c;                /* 0x33C */
    u32 field_0x340;                  /* 0x340 */
    union {
        s32 evt_mot[4];               /* 0x344: motions that an event has given */
        struct {
            s32 field_0x344;          /* 0x344 */
            s32 field_0x348;          /* 0x348 */
            s32 field_0x34c;          /* 0x34C */
            s32 field_0x350;          /* 0x350 */
        };
    };
    union {
        s32 evt_seq[4];               /* 0x354: and what belongs to them */
        s32 field_0x354;              /* 0x354 */
    };
    u32 field_0x364;                  /* 0x364 */
    s32 field_0x368;                  /* 0x368 */
    s32 field_0x36c;                  /* 0x36C */
    s32 field_0x370;                  /* 0x370 */
    float field_0x374;                /* 0x374 */
    float field_0x378;                /* 0x378 */
    s32 field_0x37c;                  /* 0x37C */
    s32 field_0x380;                  /* 0x380 */
    float field_0x384;                /* 0x384 */
    s32 field_0x388;                  /* 0x388 */
    s32 field_0x38c;                  /* 0x38C */
    s32 field_0x390;                  /* 0x390 */
    u8 field_0x394[0x4];              /* 0x394 */
    s32 field_0x398;                  /* 0x398 */
    float field_0x39c;                /* 0x39C */
    s32 field_0x3a0;                  /* 0x3A0 ? */
    u32 field_0x3a4;                  /* 0x3A4 */
    s16 field_0x3a8;                  /* 0x3A8 ? */
    s16 field_0x3aa;                  /* 0x3AA ? */
    s16 field_0x3ac;                  /* 0x3AC ? */
    s16 field_0x3ae;                  /* 0x3AE ? */
    s16 field_0x3b0;                  /* 0x3B0 ? */
    s16 field_0x3b2;                  /* 0x3B2 ? */
    s16 field_0x3b4;                  /* 0x3B4 ? */
    s16 field_0x3b6;                  /* 0x3B6 ? */
    s16 field_0x3b8;                  /* 0x3B8 ? */
    s16 field_0x3ba;                  /* 0x3BA ? */
    u8 field_0x3bc[0x2];              /* 0x3BC */
    s16 field_0x3be;                  /* 0x3BE ? */
    s16 field_0x3c0;                  /* 0x3C0 */
    s16 field_0x3c2;                  /* 0x3C2 ? */
    s16 field_0x3c4;                  /* 0x3C4 ? */
    s16 field_0x3c6;                  /* 0x3C6 ? */
    s16 field_0x3c8;                  /* 0x3C8 ? */
    s16 field_0x3ca;                  /* 0x3CA ? */
    u8 field_0x3cc;                   /* 0x3CC */
    u8 field_0x3cd;                   /* 0x3CD */
    u8 field_0x3ce;                   /* 0x3CE */
    u8 field_0x3cf[0x1];              /* 0x3CF */
    s8 field_0x3d0;                   /* 0x3D0 ? */
    u8 field_0x3d1;                   /* 0x3D1 */
    u8 field_0x3d2;                   /* 0x3D2 */
    u8 field_0x3d3[0x1];              /* 0x3D3 */
    u8 field_0x3d4;                   /* 0x3D4 */
    u8 field_0x3d5;                   /* 0x3D5 ? */
    u8 field_0x3d6;                   /* 0x3D6 */
    u8 field_0x3d7;                   /* 0x3D7 */
    u8 field_0x3d8;                   /* 0x3D8 */
    u8 field_0x3d9;                   /* 0x3D9 */
    u8 field_0x3da;                   /* 0x3DA */
    s8 field_0x3db;                   /* 0x3DB ? */
    s8 field_0x3dc;                   /* 0x3DC ? */
    s8 field_0x3dd;                   /* 0x3DD ? */
    u8 field_0x3de;                   /* 0x3DE */
    u8 field_0x3df;                   /* 0x3DF */
    u8 field_0x3e0;                   /* 0x3E0 */
    u8 field_0x3e1;                   /* 0x3E1 */
    u8 field_0x3e2;                   /* 0x3E2 */
    u8 field_0x3e3;                   /* 0x3E3 */
    u8 field_0x3e4;                   /* 0x3E4 ? */
    u8 field_0x3e5;                   /* 0x3E5 */
    u8 field_0x3e6;                   /* 0x3E6 */
    u8 wep_type;                      /* 0x3E7: kind of the weapon in the hand */
    u8 wep2_type;                     /* 0x3E8 */
    u8 field_0x3e9;                   /* 0x3E9 */
    u8 field_0x3ea;                   /* 0x3EA */
    u8 field_0x3eb;                   /* 0x3EB ? */
    u8 field_0x3ec;                   /* 0x3EC */
    u8 field_0x3ed;                   /* 0x3ED ? */
    u8 field_0x3ee;                   /* 0x3EE */
    u8 field_0x3ef;                   /* 0x3EF */
    s8 field_0x3f0;                   /* 0x3F0 ? */
    s8 field_0x3f1;                   /* 0x3F1 ? */
    u8 field_0x3f2;                   /* 0x3F2 */
    u8 field_0x3f3;                   /* 0x3F3 */
    u8 field_0x3f4;                   /* 0x3F4 */
    u8 field_0x3f5;                   /* 0x3F5 */
    u8 field_0x3f6;                   /* 0x3F6 */
    u8 field_0x3f7;                   /* 0x3F7 */
    u8 field_0x3f8;                   /* 0x3F8 */
    u8 point_set;                     /* 0x3F9: 1 = its points are counted */
    s8 field_0x3fa;                   /* 0x3FA ? */
    u8 field_0x3fb;                   /* 0x3FB */
    u8 field_0x3fc;                   /* 0x3FC */
    u8 field_0x3fd;                   /* 0x3FD */
    u8 field_0x3fe;                   /* 0x3FE */
    u8 field_0x3ff;                   /* 0x3FF */
    u8 field_0x400;                   /* 0x400 */
    u8 field_0x401;                   /* 0x401 */
    u8 field_0x402;                   /* 0x402 ? */
    u8 field_0x403;                   /* 0x403 */
    u8 field_0x404;                   /* 0x404 */
    u8 field_0x405;                   /* 0x405 ? */
    u8 field_0x406;                   /* 0x406 */
    u8 field_0x407;                   /* 0x407 */
    u8 field_0x408;                   /* 0x408 */
    u8 field_0x409;                   /* 0x409 */
    u8 field_0x40a;                   /* 0x40A */
    u8 field_0x40b;                   /* 0x40B */
    u8 field_0x40c;                   /* 0x40C */
    u8 field_0x40d;                   /* 0x40D */
    u8 field_0x40e;                   /* 0x40E */
    u8 field_0x40f;                   /* 0x40F */
    YARARE_INFO field_0x410;          /* 0x410 */
    YARARE_INFO field_0x450;          /* 0x450 */
    YARARE_INFO field_0x490;          /* 0x490 */
    YARARE_INFO field_0x4d0;          /* 0x4D0 */
    YARARE_INFO field_0x510;          /* 0x510 */
    YARARE_INFO field_0x550;          /* 0x550 */
    YARARE_INFO field_0x590;          /* 0x590 */
    YARARE_INFO field_0x5d0;          /* 0x5D0 */
    YARARE_INFO field_0x610;          /* 0x610 */
    YARARE_INFO field_0x650;          /* 0x650 */
    CAMERA camera;                    /* 0x690 */
    CLOTH_INFO cloth;                 /* 0x7D0 */
    MOTION_INFO motion2;              /* 0x830 */
    u8 field_0x920[0xe0];             /* 0x920 */
    /* size 0xA00 */
};

/* The common class of the villagers, cultists and soldiers. */
class cEm10 : public cEm {
public:
    EM10_WORK wk;                    /* 0x4D0 */
    /* size 0xED0 */

    virtual ~cEm10();
    virtual void move();
    virtual void setNoSuspend(int);
    virtual int checkThrow();
    virtual void setHand(u32, u32);
    virtual void setWeaponFall();
    virtual int ckFindPL();
    virtual void setFindPL();
    virtual void clearFindPL();
    virtual int ckParasite();
    virtual int ckGoto();
    virtual void setGoto(tagVec*, u32);
    virtual void setGotoSwitch(cEmSwitch*, u32, tagVec*);
    virtual int ckResetEnable();
    virtual void setReset();
    virtual void chgSet(u8);
    virtual void setEvtMotion(u32, u32, u32, u32);
    virtual void setGondolaMotion(u32, u32, u32, u32);
    virtual void setR11DMotion(u32);
    virtual void setDrill(u32, u32, cObj*, u32);
    virtual void setGatling(cObjGatling*, u32, u32, u32, u32);
    virtual void setGatlingMode(u8);
    virtual int ckBombFire();
    virtual int ckShiled();
    virtual int ckBowgunFire();
    virtual void setSwitch(cEmSwitch*);
    virtual void setLost();
    virtual void setWeapon(u32, u32, u32);
    virtual int ckWeapon();
    virtual int ckTakeAway();
    virtual void setUFOCatch(u32, u32);
    virtual int ckR305BomberEnable();
};

/* A motion of an enemy's data file. */
#define EmMotion(em, no) ((void*)DataAdr((em)->field_0x480, no))

/* How far a motion is, 0 to 255: the next one goes on from there. */
#define MotionRate(mot) ((u8)((mot)->field_0xd4 * 255.0f / (mot)->field_0xdc))

/* Sets r_no[0] and r_no[1] and clears the other two at once. */
#define Em10SetState(em, no0, no1) (*(u32*)(em)->r_no = (no0) | (no1) << 8)

/* Square of the distance of two points, with and without the height. */
#define SQ_DIST(a, b)                                                                                                  \
    (((a)->x - (b)->x) * ((a)->x - (b)->x) + ((a)->y - (b)->y) * ((a)->y - (b)->y) + ((a)->z - (b)->z) * ((a)->z - (b)->z))
#define SQ_DIST_XZ(a, b) (((a)->x - (b)->x) * ((a)->x - (b)->x) + ((a)->z - (b)->z) * ((a)->z - (b)->z))

/* Gives an enemy of this kind its models and weapons: each module sets its own. */
extern void (*Em10_set_func)(cEm*);

void Em10SetSeTbl(cEm*, u32);
void Em1fClothSet(cEm*, CLOTH_INFO*);
void Em1fClothMove(cEm*, CLOTH_INFO*);

#endif
