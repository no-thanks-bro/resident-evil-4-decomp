#ifndef EM36_H
#define EM36_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"

class cObj;
class cObj16;
class cModelInfo;

/* A parasite in its body; only the infrared sight shows it. */
struct EM36_PARASITE {
    cObj* obj;                        /* 0x00: its model */
    s16 hp;                           /* 0x04 */
    u8 field_0x6[0x2];                /* 0x06 */
    u32 yarare;                       /* 0x08: its number in EM36_WORK::yarare */
    /* size 0xC */
};

/* What a Regenerador has in addition to every enemy. */
struct EM36_WORK {
    u32 flag;                         /* 0x00 */
    s32 timer;                        /* 0x04: counts down */
    s32 timer2;                       /* 0x08: another one; also how far ahead GetPlPos() looks */
    s32 timer3;                       /* 0x0C: when it dies: a sound every 30 frames */
    float turn_ang;                   /* 0x10: where it looks at the end of a motion that turns it */
    s32 field_0x14;                   /* 0x14 */
    s32 field_0x18;                   /* 0x18 */
    u8 field_0x1c[0xc];               /* 0x1C */
    float field_0x28;                 /* 0x28 */
    u8 field_0x2c[0x4];               /* 0x2C */
    YARARE_INFO yarare[30];           /* 0x30 */
    float pl_ang;                     /* 0x7B0: to the player, on the way there */
    float pl_ang_abs;                 /* 0x7B4 */
    float sub_ang;                    /* 0x7B8: the same for his partner */
    float sub_ang_abs;                /* 0x7BC */
    float sub_dist;                   /* 0x7C0: square of the distance to the partner */
    float target_ang;                 /* 0x7C4: the same for the one it goes for */
    float target_ang_abs;             /* 0x7C8 */
    float target_dist;                /* 0x7CC */
    float pl_route;                   /* 0x7D0: how long the way to the player is */
    float sub_route;                  /* 0x7D4 */
    u8 field_0x7d8[0x8];              /* 0x7D8 */
    Vec pl_pos;                       /* 0x7E0: the next point of the way to the player */
    Vec sub_pos;                      /* 0x7F0 */
    Vec target_pos;                   /* 0x800 */
    cEm* target;                      /* 0x810 */
    EM36_PARASITE parasite[5];        /* 0x814 */
    cObj16* tentacle[7][3];           /* 0x850: by the number of the part, as Em36SetPartsModel takes it */
    cModelInfo* parts_info[7];        /* 0x8A4 */
    u32 lost;                         /* 0x8C0: the parts that are shot off, one bit for each */
    s32 lost_time[7];                 /* 0x8C4: frames until a part has grown again */
    Vec slope_ang;                    /* 0x8E0: how the ground lies under it when it crawls */
    s16 slope_wait;                   /* 0x8F0: until it begins to slide */
    u8 field_0x8f2[0x2];              /* 0x8F2 */
    float slope_move;                 /* 0x8F4: how far it slides in a frame */
    float wall_ang;                   /* 0x8F8: Em36WallCk(): the angle it turns to */
    u8 field_0x8fc[0x4];              /* 0x8FC */
    Vec work_vec;                     /* 0x900: the place it steps to, then the way that is left; or where a flash was */
    s32 field_0x910;                  /* 0x910 */
    float sca_y;                      /* 0x914: it sinks together when it is dead */
    float needle[14];                 /* 0x918: how far each needle is out, 0 to 1 */
    s32 wait_time;                    /* 0x950: until it does something again */
    s32 reach_wait;                   /* 0x954: until it may reach for the player from 1.5 to 3.5 m again */
    s32 approach_wait;                /* 0x958: until it may come in the other way of walking again, r_no[1] = 2 */
    s32 area_dmg_wait;                /* 0x95C: until DmgMgr can hurt it again */
    u32 stop_count;                   /* 0x960: frames in which something was in its way */
    u32 voice_id;                     /* 0x964 */
    s16 voice_wait;                   /* 0x968: frames until it breathes again */
    s16 grow_se_wait;                 /* 0x96A: until the next sound of a part that grows */
    s16 lost_se_time;                 /* 0x96C: after the loss of a part: a sound every 30 frames */
    s8 catch_time;                    /* 0x96E: holds somebody: atari flag 4 goes when it is over */
    u8 eff_count;                     /* 0x96F: counts the frames, for effects every third one */
    u8 eff_kind_catch;                /* 0x970: its effects: while it holds the player */
    u8 eff_kind_head;                 /* 0x971: go with the head */
    u8 eff_kind;                      /* 0x972: what it always has */
    u8 eff_kind_hit;                  /* 0x973: Em36HitEffSet() */
    u8 eff_kind_lost;                 /* 0x974: of the parts that are off or grow */
    u8 atk_hit;                       /* 0x975: 1 = this attack has hit */
    /* size 0x980 */
};

class cEm36 : public cEm {
public:
    EM36_WORK wk;                     /* 0x4D0 */
    /* size 0xE50 */

    virtual void move();
    virtual void setR307Appear();
    virtual int ckFindPL();
    virtual void setFindPL();
};

/* Sets r_no[0] and r_no[1] and clears the other two at once. */
#define Em36SetState(em, no0, no1) (*(u32*)(em)->r_no = (no0) | (no1) << 8)

#endif
