#ifndef OBJ_PILLAR_H
#define OBJ_PILLAR_H

#include "types.h"
#include "obj.h"
#include "vec.h"

class cSat;

struct PILLAR_WORK {
    u32 flag;          /* 0x00: 0x1 = it stands */
    int timer;         /* 0x04: until it fades out */
    int button;        /* 0x08: which of two buttons the player must press */
    void* motion;      /* 0x0C: it breaks; all motions are addresses of data */
    void* lift_motion; /* 0x10: an enemy picks it up, */
    void* fly_motion;  /* 0x14: it flies, */
    void* stop_motion; /* 0x18: and the player throws it back */
    void* fall_motion; /* 0x1C */
    void* land_motion; /* 0x20 */
    void* pl_motion;   /* 0x24: the player jumps aside or catches it */
    void* pl_seq;      /* 0x28 */
    Vec from;          /* 0x30: where a blow comes from */
    Vec em_pos;        /* 0x40: where the enemy stands that breaks it */
    Vec speed;         /* 0x50 */
    u32 snd_id;        /* 0x60 */
    cSat* eat;         /* 0x64: it stops shots while it stands */
    u8 hit;            /* 0x68: 1 = the player was hit, or is out of the way */
};

/* A stone pillar that a giant enemy breaks, or throws at the player. */
class cObjPillar : public cObj {
public:
    PILLAR_WORK wk; /* 0x3F0 */

    virtual void move();

    void setMotion(u32 motion);
    int ckSet();
    void setBreak(tagVec* em_pos, u32 pl_motion, u32 pl_seq);
    void setThrow(u32 lift, u32 fly, u32 stop, u32 pl_motion, u32 pl_seq);
    void setFall(u32 fall, u32 land);
};

cObjPillar* SetPillar(u32 model, u32 tpl, tagVec* pos, tagVec* ang);

#endif
