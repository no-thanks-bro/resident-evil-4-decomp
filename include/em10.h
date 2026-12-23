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
    s32 voice_id;                     /* 0x318: the sound of its voice */
    s32 voice_id2;                    /* 0x31C: the same, of voice_rnd */
    s32 push_se_id;                   /* 0x320: the sound of r_no[1] = 0x28 */
    s32 wep_se_id;                    /* 0x324: the sound of its weapon: wep_type 4 or the drill */
    float neck_ang_x;                 /* 0x328: Em10NeckMove(): looks at the player */
    float neck_ang_y;                 /* 0x32C */
    float arm_ang;                    /* 0x330: the arm that points at the player, against neck_ang_x */
    float waist_ang;                  /* 0x334: Em10WaistMove() */
    float die_sca_y;                  /* 0x338: Em10ScaleMove(): sinks together when it dies */
    float dest_ang;                   /* 0x33C: the direction it turns to: at a wall, on a ladder */
    u32 goto_type;                    /* 0x340: of setGoto(), 0 = goes nowhere */
    union {
        s32 evt_mot[4];               /* 0x344: motions that an event has given */
        struct {
            s32 evt_mot0;             /* 0x344 */
            s32 evt_mot1;             /* 0x348 */
            s32 evt_mot2;             /* 0x34C */
            s32 evt_mot3;             /* 0x350 */
        };
    };
    union {
        s32 evt_seq[4];               /* 0x354: and what belongs to them */
        s32 evt_seq0;                 /* 0x354 */
    };
    u32 stuck_time;                   /* 0x364: frames in which it did not get on */
    s32 lost_time;                    /* 0x368: frames since it has seen the player */
    s32 point_no;                     /* 0x36C: the point of the room it goes to while it searches */
    s32 bomb_time;                    /* 0x370: until the dynamite in its hand goes off, 9999 = it does not count yet, 0 = not lit */
    float breath_ang;                 /* 0x374: Em10BreathMove() */
    float route_height;               /* 0x378: of RouteCkToPos() */
    s32 parasite_wait;                /* 0x37C: until the parasite comes out of the neck */
    s32 catch_wait;                   /* 0x380: until it may grab from behind again, r_no[1] = 0x39 */
    float slide_speed;                /* 0x384: down a slope */
    s32 run_wait;                     /* 0x388: until it may run again, shorter with a high rank */
    s32 wep_se_id2;                   /* 0x38C: the sound of wep_type 4 that comes again and again */
    s32 area_dmg_wait;                /* 0x390: until a place of DmgMgr can hurt it again */
    u8 field_0x394[0x4];              /* 0x394 */
    s32 saw_se_id;                    /* 0x398: Em10SawMove() */
    float aim_side;                   /* 0x39C: Em10AimMotionSet(): how far to the side it aims, by its sign to the left or to the right */
    s32 aim_hokan;                    /* 0x3A0 ? */
    u32 aim_frame;                    /* 0x3A4 */
    s16 esc_time;                     /* 0x3A8: so long it runs away from the player to shoot */
    s16 chainsaw_atk_wait;            /* 0x3AA: Em10ChainsawAtkCk2() */
    s16 poison_wait;                  /* 0x3AC: until parasite_em may spit again */
    s16 chainsaw_wait;                /* 0x3AE: Em10ChainsawWaitCk(): without a noise it gives up when this is over */
    s16 point_time;                   /* 0x3B0: so long it goes from point to point */
    s16 wep_se_far_wait;              /* 0x3B2: Em10CallVoiceRnd(): far from the player */
    s16 wep_se_near_wait;             /* 0x3B4: and near him */
    s16 round_wait;                   /* 0x3B6: until it goes round the player again, 300 after a hit */
    s16 slide_time;                   /* 0x3B8: so long it slides down a slope after it has fallen */
    s16 throw_time;                   /* 0x3BA: not 0 = it aims or throws, checkThrow() */
    u8 field_0x3bc[0x2];              /* 0x3BC */
    s16 down_time;                    /* 0x3BE: so long it lies on the ground */
    s16 atk_wait;                     /* 0x3C0: until it may attack again */
    s16 voice_wait;                   /* 0x3C2: until voice_rnd */
    s16 round_time;                   /* 0x3C4: so long it has gone round to where the player does not look */
    s16 push_time;                    /* 0x3C6: a hit in this time gives it its own shock, r_no[1] = 0x28 */
    s16 wep_se_wait;                  /* 0x3C8: until wep_se_id2 comes again */
    s16 field_0x3ca;                  /* 0x3CA ? */
    u8 reset_set_no;                  /* 0x3CC: set_no for setReset() */
    u8 gatling_mode;                  /* 0x3CD: setGatlingMode() */
    u8 parasite_eff_wait;             /* 0x3CE */
    u8 field_0x3cf[0x1];              /* 0x3CF */
    s8 atk_enable;                    /* 0x3D0: 1 = may attack although the others have just done it */
    u8 atk_hit;                       /* 0x3D1: 1 = this attack has hit */
    u8 sub_atk_hit;                   /* 0x3D2: the same for pSUB, Em10RushPLCk() */
    u8 field_0x3d3[0x1];              /* 0x3D3 */
    u8 walk_type;                     /* 0x3D4: Em10SetWalkMotion() */
    u8 field_0x3d5;                   /* 0x3D5 ? */
    u8 wep_eff_kind;                  /* 0x3D6: the numbers under which its effects are deleted: of wep_type 4 */
    u8 eye_eff_kind;                  /* 0x3D7 */
    u8 act_eff_kind;                  /* 0x3D8: of what it does: r_no[1] = 7, 8, 0x28 */
    u8 bowgun_eff_kind;               /* 0x3D9 */
    u8 parasite_eff_kind;             /* 0x3DA */
    s8 water_eff_wait;                /* 0x3DB ? */
    s8 water_eff_wait2;               /* 0x3DC: while it walks */
    s8 down_eff_wait;                 /* 0x3DD: Em10DownEffSet() */
    u8 bomb_se_cnt;                   /* 0x3DE: the burning dynamite sounds every 6 frames */
    u8 see_cnt;                       /* 0x3DF: looks for the player past its left and its right side in turn */
    u8 saw_on;                        /* 0x3E0: 1 = the saw turns in this frame */
    u8 route_type;                    /* 0x3E1: to which side of the player it goes */
    u8 hand_type;                     /* 0x3E2: of setHand() */
    u8 parasite_cnt;                  /* 0x3E3: 1 = counted in CTRL12_ID_CNT_4 */
    u8 dest_on;                       /* 0x3E4: 1 = goes to dest_pos and not to the player */
    u8 shop_greet;                    /* 0x3E5: 1 = the merchant has greeted */
    u8 voice_no;                      /* 0x3E6: the voice for this hit */
    u8 wep_type;                      /* 0x3E7: kind of the weapon in the hand */
    u8 wep2_type;                     /* 0x3E8 */
    u8 head_obj_type;                 /* 0x3E9: which kind head_obj is */
    u8 arrow_num;                     /* 0x3EA: arrows on the bowgun */
    u8 appear_wait;                   /* 0x3EB: 1 = is not there until em_flag & 1 */
    u8 reset_enable;                  /* 0x3EC: ckResetEnable(): 1 = is gone */
    u8 guard_off;                     /* 0x3ED: 1 = has found the player, guard_r holds it no more */
    u8 dest_fix1;                     /* 0x3EE: 1 = goes to a fixed place first, set_no 0x1D */
    u8 dest_fix2;                     /* 0x3EF: another one, set_no 0x21 */
    s8 endure_cnt;                    /* 0x3F0: so many hits it takes without a reaction */
    s8 atari_flag4_time;              /* 0x3F1: until flag 4 of atari_info is taken off */
    u8 landed;                        /* 0x3F2: 1 = has come down on the floor after it was thrown over */
    u8 chain_step0;                   /* 0x3F3: Em10ChainMove(), part 0x23: 1, 2 = out, 3, 4 = in */
    u8 chain_step1;                   /* 0x3F4: the same for part 0x22 */
    u8 foot_se_wait;                  /* 0x3F5: until the second sound of a step */
    u8 die_wait;                      /* 0x3F6: it still walks without its head, then falls */
    u8 bowgun_fire;                   /* 0x3F7: ckBowgunFire(): 1 = shoots in this frame */
    u8 gatling_dmg_wait;              /* 0x3F8: until a hit shows again at the gatling gun */
    u8 point_set;                     /* 0x3F9: 1 = its points are counted */
    s8 turn_wait;                     /* 0x3FA: until it turns round again, r_no[1] = 0x15 */
    u8 em_kind;                       /* 0x3FB: 0, 1 or 2 by the enemy: weapons, strength and parasite go by it */
    u8 voice_die;                     /* 0x3FC: the voices, Em10SetSeTbl() */
    u8 voice_damage2;                 /* 0x3FD: with a longer motion */
    u8 voice_damage3;                 /* 0x3FE: a hit on the head, or it is knocked over */
    u8 voice_damage4;                 /* 0x3FF: another one, seldom */
    u8 voice_find;                    /* 0x400: has found the player */
    u8 voice_catch;                   /* 0x401: grabs at him */
    u8 field_0x402;                   /* 0x402 ? */
    u8 voice_rnd;                     /* 0x403: now and then */
    u8 voice_damage;                  /* 0x404 */
    u8 field_0x405;                   /* 0x405 ? */
    u8 voice_down;                    /* 0x406: falls and stays on the ground */
    u8 voice_getup;                   /* 0x407 */
    u8 voice_atk;                     /* 0x408 */
    u8 voice_catch_end;               /* 0x409: throws the player down */
    u8 voice_fall;                    /* 0x40A: from a height */
    u8 voice_walk;                    /* 0x40B: on the way to the player */
    u8 voice_battle;                  /* 0x40C: Em10BattleVoice() */
    u8 voice_jump2;                   /* 0x40D: up a ladder */
    u8 voice_jump;                    /* 0x40E */
    u8 jump_room_mot;                 /* 0x40F: 1 = jumps with the motion of the room */
    YARARE_INFO yarare_body;          /* 0x410: part 2 */
    YARARE_INFO yarare_leg0;          /* 0x450: part 0x14 */
    YARARE_INFO yarare_leg1;          /* 0x490: part 0x18 */
    YARARE_INFO yarare_arm0;          /* 0x4D0: part 9, the arm of the hand that is part 10 */
    YARARE_INFO yarare_arm1;          /* 0x510: part 0xF */
    YARARE_INFO yarare_leg0_up;       /* 0x550: part 0x13 */
    YARARE_INFO yarare_leg1_up;       /* 0x590: part 0x17 */
    YARARE_INFO yarare_arm0_up;       /* 0x5D0: part 8 */
    YARARE_INFO yarare_arm1_up;       /* 0x610: part 0xE */
    YARARE_INFO yarare_parasite;      /* 0x650: where the parasite is */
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
