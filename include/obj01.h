#ifndef OBJ01_H
#define OBJ01_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cModel;
class cObj;
struct tagVec;

/* An effect set and a number in it; -1 = none */
struct OBJ01_EST {
    u32 id;                /* 0x0 */
    u32 no;                /* 0x4 */
};

struct OBJ01_WORK {
    u32 flag;              /* 0x00: 1 = start the motion, 2 = it runs, 4 = stops at walls and water, 8 = turns */
    void* mot;             /* 0x04 */
    u16 mot_flag;          /* 0x08 */
    u8 field_0xa[6];       /* 0x0A */
    Vec rot;               /* 0x10: how it turns */
    Vec speed;             /* 0x20 */
    float gravity;         /* 0x30 */
    float radius;          /* 0x34 */
    s32 time;              /* 0x38: till it goes off or fades out */
    cModel* oya;           /* 0x3C: the model it hangs on */
    s32 parts_no;          /* 0x40 */
    u8 field_0x44[0xC];    /* 0x44 */
    Vec offset;            /* 0x50 */
    Vec ang;               /* 0x60 */
    OBJ01_EST est;         /* 0x70 */
    OBJ01_EST est2;        /* 0x78 */
    OBJ01_EST fall_est;    /* 0x80: when it falls into water */
    OBJ01_EST water_est;   /* 0x88: when it goes off in water */
    u32 kind;              /* 0x90: 1 = goes off after its time, 2 and 3 = where they land */
    s32 release_time;      /* 0x94: till it leaves its parent */
    u8 se;                 /* 0x98: its sound on the ground was there */
    u8 field_0x99[3];      /* 0x99 */
    u32 state;             /* 0x9C: 8 = has touched the water */
};

/* What an enemy throws or lets fall. */
class cObj01 : public cObj {
public:
    OBJ01_WORK wk; /* 0x3F0 */

    virtual void move();

    void move00();
    void move01();
    void dmgSet(u32);
};

cObj* SetObj01(u32, u32, tagVec*, tagVec*, tagVec*, float, float, int, u32);
void Obj01SetEst(cObj*, u32, u32, u32, u32, u32, u32, u32, u32, u32);

#endif
