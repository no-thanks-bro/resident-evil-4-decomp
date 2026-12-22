#ifndef ESP0E_H
#define ESP0E_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

struct ESP0E_WORK {
    Vec pos;           /* 0x00: in the world */
    Vec dir;           /* 0x10: where it shines */
    float ang;         /* 0x20: how wide */
    float range;       /* 0x24: part of the picture in which it is seen */
    float size_rate;   /* 0x28: how much smaller it gets when it is weak */
    float dist;        /* 0x2C: farther away it is not seen */
    float x;           /* 0x30: on the screen */
    float y;           /* 0x34 */
    float z;           /* 0x38 */
    float old_x;       /* 0x3C: the same three of the frame before */
    float old_y;       /* 0x40 */
    float old_z;       /* 0x44 */
    int field_0x48;    /* 0x48 */
    float field_0x4c;  /* 0x4C */
    float alpha;       /* 0x50: 0 to 0.5 */
    u16 flag;          /* 0x54: 1 = shines in one direction, 2 = things can be in front of it */
    u16 count;         /* 0x56 */
    u32 seed;          /* 0x58 */
    cEspSeqTbl* tbl;   /* 0x5C */
};

/* The flare of a lamp. */
class cEsp0e : public cEsp {
public:
    ESP0E_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp0e_Create();
void Esp0e_Trans(cEsp*);

#endif
