#ifndef EM10_H
#define EM10_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "camera.h"
#include "em.h"
#include "em_cloth.h"
#include "global_data.h"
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
    Vec work_vec0;                    /* 0x00: what it is depends on r_no[1]: a place, a way or a scale */
    Vec set_pos;                      /* 0x10: where it was set, for setReset() */
    Vec guard_pos;                    /* 0x20: the place it guards: guard_r counts from here */
    Vec dest_pos;                     /* 0x30: where it goes instead of to the player */
    Vec field_0x40;                   /* 0x40 */
    Vec pl_route;                     /* 0x50: where it must go to come to the player */
    Vec sub_route;                    /* 0x60: the same for pSUB */
    Vec target_route;                 /* 0x70: the same for the one it goes for, or for dest_pos */
    Vec slope;                        /* 0x80: how the ground lies under it */
    Vec speed;                        /* 0x90: of a jump or a fall */
    Vec work_vec1;                    /* 0xA0: by r_no[1]: a place to go to, or the way that is left */
    Vec goto_pos;                     /* 0xB0: of setGoto(), or where it has seen or heard the player last */
    Vec dest_sca;                     /* 0xC0: the scale it takes on slowly */
    Vec camera_pos;                   /* 0xD0: where the camera moves to */
    u32 flag;                         /* 0xE0 */
    s32 timer;                        /* 0xE4: counts down */
    s32 work0;                        /* 0xE8: by r_no[1], mostly a second timer */
    s32 work1;                        /* 0xEC */
    s32 work2;                        /* 0xF0 ? */
    s32 work3;                        /* 0xF4 */
    float work_f0;                    /* 0xF8: by r_no[1], mostly an angle */
    float work_f1;                    /* 0xFC */
    u32 work4;                        /* 0x100: by r_no[1]: a sound, or 1 = has been done */
    u32 model_tpl;                    /* 0x104: its files: _bin = model, _tpl = textures, _mot = motion, 0 = it has none */
    u32 model_bin;                    /* 0x108 */
    u32 face_bin;                     /* 0x10C: Em10SetFaceModel() */
    u32 face_break_bin;               /* 0x110: with the head broken */
    u32 face_break_bin2;              /* 0x114: another one of these */
    u32 face_tpl;                     /* 0x118 */
    u32 hand_r_bin0;                  /* 0x11C: the number is the type for setHand() */
    u32 hand_r_bin1;                  /* 0x120 */
    u32 hand_r_bin2;                  /* 0x124 */
    u32 hand_r_bin3;                  /* 0x128: holds a weapon */
    u32 hand_r_bin3_6;                /* 0x12C: holds one of wep_type 6 */
    u32 hand_l_bin0;                  /* 0x130 */
    u32 hand_l_bin1;                  /* 0x134 */
    u32 hand_l_bin2;                  /* 0x138 */
    u32 hand_l_bin3;                  /* 0x13C */
    u32 hand_l_bin3_6;                /* 0x140 */
    u32 field_0x144;                  /* 0x144 */
    u32 body_tpl;                     /* 0x148: Em10SetBodyModel(), only type 6 */
    u32 body_bin1;                    /* 0x14C */
    u32 body_bin0;                    /* 0x150 */
    u32 sub_bin;                      /* 0x154: Em10DispSubModel(), only type 6 */
    u32 head_bin;                     /* 0x158: Em10HeadModelInit(): over the head of one with a torch */
    u32 head_tpl;                     /* 0x15C */
    u32 parts1_bin;                   /* 0x160: Em10PartsInit(): what it wears, by em_flag; the number is that of parts_model */
    u32 parts1_tpl;                   /* 0x164 */
    u32 parts1_tpl2;                  /* 0x168: the same with other textures */
    u32 parts0_bin;                   /* 0x16C */
    u32 parts0_bin2;                  /* 0x170 */
    u32 parts2_bin;                   /* 0x174 */
    u32 parts2_tpl;                   /* 0x178 */
    u32 parts3_bin;                   /* 0x17C */
    u32 parts3_tpl;                   /* 0x180 */
    u32 parts4_bin;                   /* 0x184 */
    u32 parts4_tpl;                   /* 0x188 */
    u32 parts5_bin;                   /* 0x18C */
    u32 parts5_tpl;                   /* 0x190 */
    u32 parts6_bin;                   /* 0x194 */
    u32 parts6_tpl;                   /* 0x198 */
    u32 parts7_bin;                   /* 0x19C */
    u32 parts7_tpl;                   /* 0x1A0 */
    u32 parts7_tpl2;                  /* 0x1A4 */
    s32 wep_type1_bin;                /* 0x1A8: for Em10CreateWeapon(), by wep_type */
    s32 wep_type1_tpl;                /* 0x1AC */
    s32 wep_type5_bin;                /* 0x1B0: something it carries from one place to another */
    s32 wep_type5_tpl;                /* 0x1B4 */
    s32 wep_type5_take_mot;           /* 0x1B8 */
    s32 wep_type5_carry_mot;          /* 0x1BC */
    s32 wep_type5_put_mot;            /* 0x1C0 */
    s32 push_obj_bin;                 /* 0x1C4 */
    s32 push_obj_tpl;                 /* 0x1C8 */
    s32 push_obj_mot;                 /* 0x1CC */
    s32 push_obj_stop_mot;            /* 0x1D0 */
    s32 head_obj1_bin;                /* 0x1D4: for head_obj, one of three kinds */
    s32 head_obj1_tpl;                /* 0x1D8 */
    s32 head_obj1_tpl2;               /* 0x1DC */
    s32 head_obj2_bin;                /* 0x1E0 */
    s32 head_obj2_tpl;                /* 0x1E4 */
    s32 head_obj2_tpl2;               /* 0x1E8 */
    s32 head_obj3_bin;                /* 0x1EC */
    s32 head_obj3_tpl;                /* 0x1F0 */
    s32 head_obj3_tpl2;               /* 0x1F4 */
    s32 face_obj_bin;                 /* 0x1F8 */
    s32 face_obj_tpl;                 /* 0x1FC */
    s32 wep_type3_bin;                /* 0x200 */
    s32 wep_type3_tpl;                /* 0x204 */
    s32 wep_type2_bin;                /* 0x208: and of type 11 */
    s32 wep_type2_tpl;                /* 0x20C */
    s32 torch_bin;                    /* 0x210: wep_type 4 */
    s32 torch_tpl;                    /* 0x214 */
    s32 wep_type6_bin;                /* 0x218: and of type 15 */
    s32 wep_type6_tpl;                /* 0x21C */
    s32 wep_type7_bin;                /* 0x220: and of type 16 */
    s32 wep_type7_tpl;                /* 0x224 */
    s32 bowgun_bin;                   /* 0x228: wep_type 8 */
    s32 bowgun_tpl;                   /* 0x22C */
    s32 arrow_bin;                    /* 0x230: what the bowgun shoots */
    s32 arrow_tpl;                    /* 0x234 */
    s32 wep_type10_bin;               /* 0x238 */
    s32 wep_type10_tpl;               /* 0x23C */
    cEmWep* wep;                      /* 0x240: the weapon in the hand */
    cEmWep* wep2;                     /* 0x244: the second weapon */
    cEmShield* shield;                /* 0x248 */
    cObj12* head_obj;                 /* 0x24C: on its head, falls off when the head breaks */
    cObj12* face_obj;                 /* 0x250: in front of its face */
    cModel* push_obj;                 /* 0x254: what it pushes along, r_no[1] = 9 */
    cModelInfo* hand_r_model;         /* 0x258 */
    cModelInfo* hand_l_model;         /* 0x25C */
    cModelInfo* face_model;           /* 0x260 */
    cModelInfo* field_0x264;          /* 0x264 */
    cModelInfo* body_model;           /* 0x268 ? */
    cModelInfo* sub_model;            /* 0x26C */
    cModelInfo* head_model;           /* 0x270 */
    cModelInfo* parts_model0;         /* 0x274: what it wears; all but number 4 go with the head */
    cModelInfo* parts_model1;         /* 0x278 */
    cModelInfo* parts_model2;         /* 0x27C */
    cModelInfo* parts_model3;         /* 0x280 */
    cModelInfo* parts_model4;         /* 0x284 */
    cModelInfo* parts_model5;         /* 0x288 */
    cModelInfo* parts_model6;         /* 0x28C */
    cModelInfo* parts_model7;         /* 0x290 */
    cModelInfo* field_0x294;          /* 0x294 */
    float set_ang;                    /* 0x298: with set_pos */
    cObjLadder* ladder;               /* 0x29C */
    cEmSwitch* goto_switch;           /* 0x2A0 */
    float pl_ang_dir;                 /* 0x2A4: the same as pl_ang, with its sign */
    float pl_ang;                     /* 0x2A8: angle to the player, without sign */
    float sub_ang_dir;                /* 0x2AC: the same for pSUB */
    float sub_ang;                    /* 0x2B0 */
    float sub_dist;                   /* 0x2B4: square of the distance to pSUB */
    float target_ang_dir;             /* 0x2B8: the same for target_route */
    float target_ang;                 /* 0x2BC */
    float target_dist;                /* 0x2C0: square of the distance */
    float pl_route_dist;              /* 0x2C4: how long the way to the player is */
    float sub_route_dist;             /* 0x2C8: and to pSUB */
    float guard_pl_dist;              /* 0x2CC: how long the way from guard_pos to the player is */
    float guard_dist;                 /* 0x2D0: and to itself */
    cEmWindow* window;                /* 0x2D4 */
    cModel* robot;                    /* 0x2D8: Em10RobotCk(): the one it rides on */
    cObjGondola* gondola;             /* 0x2DC */
    cModel* drill;                    /* 0x2E0: setDrill() */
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

/* Sets r_no[0] and r_no[1] and clears the other two at once. */
#define Em10SetState(em, no0, no1) (*(u32*)(em)->r_no = (no0) | (no1) << 8)

/* Gives an enemy of this kind its models and weapons: each module sets its own. */
extern void (*Em10_set_func)(cEm*);

void Em10SetSeTbl(cEm*, u32);
void Em1fClothSet(cEm*, CLOTH_INFO*);
void Em1fClothMove(cEm*, CLOTH_INFO*);

#endif
