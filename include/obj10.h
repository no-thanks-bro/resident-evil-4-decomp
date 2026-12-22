#ifndef OBJ10_H
#define OBJ10_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cModel;
class cObj;
struct tagVec;

/* An effect set and a number in it; -1 = none */
struct OBJ10_EST {
    u32 id;                /* 0x0 */
    u32 no;                /* 0x4 */
};

struct OBJ10_WORK {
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
    OBJ10_EST est;         /* 0x70 */
    OBJ10_EST est2;        /* 0x78 */
    OBJ10_EST est3;        /* 0x80 */
    OBJ10_EST water_est;   /* 0x88 */
    u32 kind;              /* 0x90: 1 = explosive, 2 = incendiary */
    s32 release_time;      /* 0x94: till it leaves its parent */
    u8 se_num;             /* 0x98 */
    u8 hit_num;            /* 0x99 */
    u8 field_0x9a[2];      /* 0x9A */
    u32 state;             /* 0x9C: 8 = has touched the water */
};

/* What a weapon throws off: grenades, magazines, cartridges. */
class cWepItem : public cObj {
public:
    OBJ10_WORK wk; /* 0x3F0 */

    virtual void beginEvent(u32);
    virtual void move();

    void move00();
    void move01();
    void dmgSet(u32);
    void hitCkPl();
};

cObj* SetObj10(u32, u32, tagVec*, tagVec*, tagVec*, float, float, int, u32);
void Obj10SetEst(cObj*, u32, u32, u32, u32, u32, u32, u32, u32, u32);

#endif
