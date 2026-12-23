#ifndef EM_TREE_H
#define EM_TREE_H

#include "types.h"
#include "vec.h"
#include "em.h"

struct ATK_INFO;
struct tagVec;

struct EM_TREE_WORK {
    u32 flag;                        /* 0x00: 0x1 = keeps the size of its parent, 0x2 = not to be seen */
    s32 timer;                       /* 0x04 */
    s32 life;                        /* 0x08: how long it still flies */
    u8 field_0x0c[0xc];              /* 0x0C */
    s32 fall_timer;                  /* 0x18: until it falls from its parent */
    cEm* parent;                     /* 0x1C: who holds it */
    cEm* old_parent;                 /* 0x20: as in EM_ROCK_WORK, but it is never set */
    s32 parent_parts;                /* 0x24 */
    s32 fly_snd;                     /* 0x28 */
    Vec speed[3];                    /* 0x30: of its three points when it falls */
    Vec move;                        /* 0x60: its way when it is thrown */
    u8 ground_se_bank;               /* 0x70: sounds and effects, 0xFF = none */
    u8 ground_se_no;                 /* 0x71 */
    u8 ground_se_id;                 /* 0x72 */
    u8 se_done;                      /* 0x73 */
    u8 field_0x74;                   /* 0x74 */
    u8 hit_se_bank;                  /* 0x75: it hits the player */
    u8 hit_se_no;                    /* 0x76 */
    u8 hit_se_id;                    /* 0x77 */
    u8 damage_se_bank;               /* 0x78 */
    u8 damage_se_no;                 /* 0x79 */
    u8 damage_se_id;                 /* 0x7A */
    u8 fly_se_bank;                  /* 0x7B */
    u8 fly_se_no;                    /* 0x7C */
    u8 fly_se_id;                    /* 0x7D */
    u8 fly_se_time;                  /* 0x7E: from one to the next */
    u8 wall_se_bank;                 /* 0x7F */
    u8 wall_se_no;                   /* 0x80 */
    u8 wall_se_id;                   /* 0x81 */
    u8 ground_est_id;                /* 0x82 */
    u8 ground_est_no;                /* 0x83 */
    u8 blood_id;                     /* 0x84 */
    u8 blood_no;                     /* 0x85 */
    u8 damage_est_id;                /* 0x86 */
    u8 damage_est_no;                /* 0x87 */
    u8 esp_no;                       /* 0x88: the effects that end on the ground */
    u8 caught;                       /* 0x89: somebody has it */
    u8 field_0x8a[0x2];              /* 0x8A */
    ATK_INFO* atk;                   /* 0x8C: its attack, NULL = it hits nobody */
};

/* A tree that the giant tears out and throws; other enemies throw their weapons with it. */
class cEmTree : public cEm {
public:
    EM_TREE_WORK wk;                 /* 0x4D0 */

    virtual void beginEvent(u32);
    virtual void move();

    void setParent(cEm*, u32, u32);
    void clearParent();
    void setFall();
    int ckCatch();
    void setCatch();
    void setLost();
};

int SetTree(u32, u32, tagVec*, tagVec*);

#endif
