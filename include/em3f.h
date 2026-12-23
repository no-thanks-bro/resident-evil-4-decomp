#ifndef EM3F_H
#define EM3F_H

#include "types.h"
#include "vec.h"
#include "em.h"
#include "em_cloth.h"
#include "motion.h"

class cObj41;

/* What the boss of room 51d has in addition to every enemy. */
struct EM3F_WORK {
    u32 flag;                        /* 0x00 */
    float route_len;                 /* 0x04: the same along the way it has to go */
    float pl_len;                    /* 0x08: distance to the player, without the height */
    float pl_height;                 /* 0x0C: how much higher it is than the player */
    Vec route_pos;                   /* 0x10: where it goes next */
    float route_ang;                 /* 0x20: angle to route_pos */
    float route_ang_abs;             /* 0x24 */
    float pl_ang;                    /* 0x28: angle to the player */
    float pl_ang_abs;                /* 0x2C */
    cModelInfo* add_model;           /* 0x30: the second model of his body */
    float neck_ang_x;                /* 0x34 */
    float neck_ang_y;                /* 0x38 */
    float waist_ang;                 /* 0x3C */
    float aim_ang;                   /* 0x40: -255 .. 255, how much of the motions for up and down is mixed in */
    s32 aim_hokan;                   /* 0x44 */
    u32 aim_frame;                   /* 0x48 */
    s32 str_id;                      /* 0x4C: the stream that plays while he dies */
    float atk_start;                 /* 0x50: from here to atk_end the player can get out of the way */
    float atk_end;                   /* 0x54 */
    cObj41* arm[2];                  /* 0x58: its two arms */
    Vec turn_pos;                    /* 0x60: where it turns to */
    float turn_ang;                  /* 0x70: at most this angle in a frame */
    float turn_time;                 /* 0x74 */
    float time;                      /* 0x78: frames since the motion began */
    float atk_gauge;                 /* 0x7C: it attacks when this is 100 */
    float atk_wait;                  /* 0x80 */
    float shot_time;                 /* 0x84: frames until the next shot */
    float jump_time;                 /* 0x88 */
    float head_damage;               /* 0x8C */
    float damage;                    /* 0x90: what it has taken lately */
    float hp_rate;                   /* 0x94: hp / max_hp */
    float speed;                     /* 0x98 */
    s32 stop_count;                  /* 0x9C: frames in which he did not get on */
    s16 mode;                        /* 0xA0: what it does */
    s16 mode_old;                    /* 0xA2: the one before */
    s16 mode_old2;                   /* 0xA4: the one before that */
    s16 dist_kind;                   /* 0xA6: 0 near .. 5 far */
    s16 route_kind;                  /* 0xA8: the same for route_len */
    s16 gun_hit;                     /* 0xAA: counts hits of small weapons */
    s16 shot_num;                    /* 0xAC: shots that are left */
    u8 side;                         /* 0xAE: which of two motions */
    u8 range;                        /* 0xAF: how near it goes to the player: 1 middle, 0 near, 2 far */
    u8 est_id;                       /* 0xB0: its effects */
    u8 est_del_id;                   /* 0xB1: the effects that are deleted again */
    u8 blood_count;                  /* 0xB2 */
    u8 blend_step;                   /* 0xB3 */
    u8 avoid;                        /* 0xB4: the player got out of the way */
    u8 obj_damage;                   /* 0xB5: a cObj41 was hit */
    u8 pl_hit;                       /* 0xB6: the player was hit in this blow */
    u8 arm_ground;                   /* 0xB7: 1 = arm[0] is not at his body but comes out of the ground at the player, mode 13 */
    float wait;                      /* 0xB8: frames until the next step of an attack */
    s32 count;                       /* 0xBC: how often it repeats a step */
    void* se_motion[8];              /* 0xC0: sounds: the motion they belong to */
    float se_frame[8];               /* 0xE0 */
    u8 se_no[8];                     /* 0x100 */
    u8 se_done[8];                   /* 0x108 */
    u8 se_flag[8];                   /* 0x110: 1 = again when the motion begins anew */
    s16 se_num;                      /* 0x118 */
    s16 light_time;                  /* 0x11A */
    u8 combo;                        /* 0x11C: attacks one after the other */
    u8 gun_hit_pl;                   /* 0x11D: a shot has hit the player */
    u8 die_end;                      /* 0x11E: 1 = the motion of his death is over, room 51d goes on */
    u8 movie_init;                   /* 0x11F: the movie is prepared */
    YARARE_INFO yarare[10];          /* 0x120: the other parts of its body that can be hit */
    CLOTH_INFO cloth;                /* 0x3A0 */
    CLOTH_INFO cloth2;               /* 0x400 */
    MOTION_INFO motion2;             /* 0x460 */
    u8 field_0x550[0x4];             /* 0x550 */
    u32 se_handle;                   /* 0x554: the sound that ends with the mode */
    u8 se_kind[8];                   /* 0x558: 1 = its number goes into se_handle */
    u8 die_wait;                     /* 0x560: 1 = he is dead and waits for room 51d */
    u8 die_start;                    /* 0x561: 1 = room 51d is ready for his death */
    u8 field_0x562[0xE];             /* 0x562 */
    /* size 0x570 */
};

class cEm3f : public cEm {
public:
    EM3F_WORK wk;                    /* 0x4D0 */
    /* size 0xA40 */

    virtual void move();
};

void Em3fInit(cEm*);

#endif
