#ifndef EM_ROCK_H
#define EM_ROCK_H

#include "types.h"
#include "vec.h"
#include "em.h"

class cSat;
struct ATK_INFO;
struct EMI_POINT;
struct tagVec;

struct EM_ROCK_WORK {
    u32 flag;                        /* 0x00: 0x1 = keeps the size of its parent, 0x2 = not to be seen */
    s32 timer;                       /* 0x04 */
    s32 life;                        /* 0x08: how long it still flies */
    s32 button;                      /* 0x0C: which one the player must press */
    float radius;                    /* 0x10 */
    float gravity;                   /* 0x14 */
    u8 field_0x18[0xc];              /* 0x18 */
    s32 fall_timer;                  /* 0x24: as in EM_TREE_WORK, but nothing reads it */
    s32 air_timer;                   /* 0x28: so long it does not look for the ground */
    cEm* parent;                     /* 0x2C: who holds it */
    cEm* old_parent;                 /* 0x30: who has thrown it */
    s32 parent_parts;                /* 0x34 */
    s32 fly_snd;                     /* 0x38 */
    s32 start_timer;                 /* 0x3C: until it begins to roll */
    u32 wait_motion;                 /* 0x40 */
    u32 drop_motion;                 /* 0x44 */
    u32 pl_die_motion;               /* 0x48: the player under the rock */
    u32 sub_die_motion;              /* 0x4C: Ashley under the rock */
    u32 pl_avoid_motion;             /* 0x50 */
    u32 pl_look_motion;              /* 0x54 */
    u8 field_0x58[0x38];             /* 0x58 */
    Vec speed;                       /* 0x90 */
    u8 fall_se_bank;                 /* 0xA0: sounds and effects, 0xFF = none */
    u8 fall_se_no;                   /* 0xA1 */
    u8 fall_se_id;                   /* 0xA2 */
    u8 se_done;                      /* 0xA3 */
    u8 field_0xa4;                   /* 0xA4 */
    u8 hit_se_bank;                  /* 0xA5 */
    u8 hit_se_no;                    /* 0xA6 */
    u8 hit_se_id;                    /* 0xA7 */
    u8 damage_se_bank;               /* 0xA8 */
    u8 damage_se_no;                 /* 0xA9 */
    u8 damage_se_id;                 /* 0xAA */
    u8 fly_se_bank;                  /* 0xAB */
    u8 fly_se_no;                    /* 0xAC */
    u8 fly_se_id;                    /* 0xAD */
    u8 fly_se_time;                  /* 0xAE: from one to the next */
    u8 wall_se_bank;                 /* 0xAF */
    u8 wall_se_no;                   /* 0xB0 */
    u8 wall_se_id;                   /* 0xB1 */
    u8 ground_est_id;                /* 0xB2 */
    u8 ground_est_no;                /* 0xB3 */
    u8 blood_id;                     /* 0xB4 */
    u8 blood_no;                     /* 0xB5 */
    u8 damage_est_id;                /* 0xB6 */
    u8 damage_est_no;                /* 0xB7 */
    u8 esp_no;                       /* 0xB8: the effects that end with it */
    u8 field_0xb9;                   /* 0xB9 */
    u8 field_0xba[0x2];              /* 0xBA */
    s32 point_no;                    /* 0xBC: the point it rolls to */
    EMI_POINT* point;                /* 0xC0 */
    u8 started;                      /* 0xC4: it has begun to roll */
    u8 grounded;                     /* 0xC5: it has hit the ground */
    u8 pushed;                       /* 0xC6: the button was pressed in time */
    u8 field_0xc7;                   /* 0xC7 */
    s32 roll_snd;                    /* 0xC8 */
    u32 pl_find_motion;              /* 0xCC: the player looks at the rock */
    u32 pl_find_seq;                 /* 0xD0 */
    u32 pl_run_motion;               /* 0xD4: runs away from it */
    u32 pl_run_seq[8];               /* 0xD8: from slow to fast */
    u32 pl_jump_motion;              /* 0xF8: and jumps out of its way */
    u32 field_0xfc;                  /* 0xFC */
    u32 push_motion[3];              /* 0x100: of the enemies who push it */
    ATK_INFO* atk;                   /* 0x10C: what it does to the player */
    u8 field_0x110[0x140];           /* 0x110 */
    cSat* sat;                       /* 0x250 */
    cSat* eat;                       /* 0x254 */
};

/* A rock: it is thrown, falls down, or rolls after the player. */
class cEmRock : public cEm {
public:
    /* type */
    enum Type {
        TYPE_THROW,
        TYPE_ROLL,
        TYPE_2,
        TYPE_BIG
    };

    EM_ROCK_WORK wk;                 /* 0x4D0 */

    virtual void beginEvent(u32);
    virtual void move();

    void setParent(cEm*, u32, u32);
    void setFall(ATK_INFO*);
    void setThrow(tagVec*, ATK_INFO*);
    void setThrow2(tagVec*, ATK_INFO*);
    void setSeFall(u8, u8, u8);
    void setEffFall(u8, u8);
    void setEffAlways(u8, u8);
    void setYarareCube(float, float, float, tagVec*);
    void setTransMode(u32);
    void setPlMotion(u32*);
    void setScale(float);
    void setDropMot(u32, u32, u32, u32);
    void setDropMot2(u32, u32, u32, u32, u32, u32, u32);
    void setBreakR11E();
};

cEmRock* SetRock(u32, u32, tagVec*, tagVec*, u8);

#endif
