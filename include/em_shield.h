#ifndef EM_SHIELD_H
#define EM_SHIELD_H

#include "types.h"
#include "vec.h"
#include "em.h"

struct tagVec;

struct EM_SHIELD_WORK {
    u32 flag;                        /* 0x00: 0x1 = keeps the size of its parent, 0x2 = not to be seen */
    s32 timer;                       /* 0x04 */
    u8 field_0x08[0x14];             /* 0x08 */
    s32 life;                        /* 0x1C: hits until the next board breaks */
    s32 break_num;                   /* 0x20: boards that are gone, the shield breaks with the 4th */
    s32 fall_timer;                  /* 0x24: until it falls from its parent */
    cEm* parent;                     /* 0x28: who holds it */
    cEm* old_parent;                 /* 0x2C: who held it before it fell */
    u32 parent_parts;                /* 0x30 */
    s32 fly_snd;                     /* 0x34: set like that of a thrown weapon, but nothing reads it; so are at_no and most of the sounds and effects */
    s32 at_no;                       /* 0x38: its event on the map, -1 = none */
    u8 field_0x3c[0x4];              /* 0x3C */
    Vec est_pos;                     /* 0x40: where its effect comes from */
    u8 est_parts;                    /* 0x50 */
    u8 field_0x51;                   /* 0x51 */
    s16 est_time;                    /* 0x52: from one to the next */
    s16 est_timer;                   /* 0x54 */
    u8 field_0x56[0x2];              /* 0x56 */
    float gravity;                   /* 0x58 */
    u8 field_0x5c[0x4];              /* 0x5C */
    Vec speed[3];                    /* 0x60: of its three points when it falls */
    u8 field_0x90[0x10];             /* 0x90 */
    u8 ground_se_bank;               /* 0xA0: sounds and effects, 0xFF = none */
    u8 ground_se_no;                 /* 0xA1 */
    u8 ground_se_id;                 /* 0xA2 */
    u8 se_done;                      /* 0xA3 */
    u8 hit_se_bank;                  /* 0xA4 */
    u8 hit_se_no;                    /* 0xA5 */
    u8 hit_se_id;                    /* 0xA6 */
    u8 damage_se_bank;               /* 0xA7 */
    u8 damage_se_no;                 /* 0xA8 */
    u8 damage_se_id;                 /* 0xA9 */
    u8 fly_se_bank;                  /* 0xAA */
    u8 fly_se_no;                    /* 0xAB */
    u8 fly_se_id;                    /* 0xAC */
    u8 fly_se_time;                  /* 0xAD: from one to the next */
    u8 wall_se_bank;                 /* 0xAE */
    u8 wall_se_no;                   /* 0xAF */
    u8 wall_se_id;                   /* 0xB0 */
    u8 ground_est_id;                /* 0xB1 */
    u8 ground_est_no;                /* 0xB2 */
    u8 hit_est_id;                   /* 0xB3 */
    u8 hit_est_no;                   /* 0xB4 */
    u8 damage_est_id;                /* 0xB5 */
    u8 damage_est_no;                /* 0xB6 */
    u8 water_est_id;                 /* 0xB7 */
    u8 water_est_no;                 /* 0xB8 */
    u8 est_id;                       /* 0xB9: the effect that comes again and again */
    u8 est_no;                       /* 0xBA */
    u8 esp_no;                       /* 0xBB: the effects that end on the ground */
    u8 in_water;                     /* 0xBC */
    u8 field_0xbd[0x3];              /* 0xBD */
    s32 field_0xc0;                  /* 0xC0 */
    u8 field_0xc4[0xc];              /* 0xC4 */
    YARARE_INFO yarare[9];           /* 0xD0: its boards */
};

/* The wooden shield of an enemy: it breaks board by board. */
class cEmShield : public cEm {
public:
    EM_SHIELD_WORK wk;               /* 0x4D0 */

    virtual void beginEvent(u32);
    virtual void move();

    void setParent(cEm*, u32, u32);
    void setFall(tagVec*, float);
};

cEmShield* SetShield(u32, u32, tagVec*, tagVec*);

#endif
