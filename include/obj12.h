#ifndef OBJ12_H
#define OBJ12_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cModel;
class cEm;
struct tagVec;

/* A speed in tenths */
struct OBJ12_SPEED {
    s16 x;
    s16 y;
    s16 z;
};

struct OBJ12_WORK {
    u32 flag;              /* 0x00: 4 = falls, 8 = goes over to its parent, 0x80 = with the size of its
                              parent, 0x100 = thrown, 0x200 = fades out after its time */
    u8 field_0x04[4];      /* 0x04 */
    int motion_end;        /* 0x08 */
    u8 field_0x0c[4];      /* 0x0C */
    cEm* oya;              /* 0x10: who holds it */
    s32 parts_no;          /* 0x14 */
    float ratio;           /* 0x18: 1 = quite at its parent */
    float ratio_add;       /* 0x1C */
    OBJ12_SPEED speed[3];  /* 0x20: of the corners of the triangle that falls */
    Mtx mat __attribute__((aligned(16))); /* 0x40: the last one, for ratio */
    s32 time;              /* 0x80: till it fades out */
    u8 se_bank;            /* 0x84: the sound on the ground, 0xFF = none */
    u8 se_no;              /* 0x85 */
    u8 se_id;              /* 0x86 */
    u8 se_done;            /* 0x87 */
    u8 type;               /* 0x88: the triangle it falls as */
};

/* What an enemy holds in its hand: it is thrown or falls when the enemy dies. */
class cObj12 : public cObj {
public:
    OBJ12_WORK wk; /* 0x3F0 */

    virtual void move();

    void setParent(cEm*, u32, u32);
    void chainMove();
    void setFall(tagVec*, u8);
    void setFallSe(u8, u8, u8);
    void fallMove();
    void throwMove();
    void setBurn();
};

cObj12* SetObj12(u32, u32, tagVec*, tagVec*);

#endif
