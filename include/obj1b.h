#ifndef OBJ1B_H
#define OBJ1B_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cEm;
struct tagVec;

struct OBJ1B_WORK {
    u32 flag;              /* 0x00: 1 = with the size of its parent */
    s32 time;              /* 0x04 */
    s32 life;              /* 0x08: of a thrown one */
    u8 field_0x0c[0xC];    /* 0x0C */
    cEm* em;               /* 0x18: who holds it, or in whom it sticks */
    s32 parts_no;          /* 0x1C */
    Vec speed[3];          /* 0x20: of the corners of the triangle that falls */
    Vec throw_speed;       /* 0x50 */
    s32 field_0x60;        /* 0x60 */
    s32 fall_time;         /* 0x64: till it falls off, 0 = never */
    s32 blood_time;        /* 0x68 */
    u8 se_bank;            /* 0x6C: the sound on the ground, 0xFF = none */
    u8 se_no;              /* 0x6D */
    u8 se_id;              /* 0x6E */
    u8 se_done;            /* 0x6F */
    u8 type;               /* 0x70: the triangle it falls as */
    u8 field_0x71;         /* 0x71 */
    u8 field_0x72;         /* 0x72 */
    u8 field_0x73;         /* 0x73 */
    u8 field_0x74;         /* 0x74 */
    u8 field_0x75;         /* 0x75 */
    u8 field_0x76;         /* 0x76 */
    u8 fly_se_bank;        /* 0x77: the sound while it flies, 0xFF = none */
    u8 fly_se_no;          /* 0x78 */
    u8 fly_se_id;          /* 0x79 */
    u8 est_id;             /* 0x7A: the effect on the ground, 0xFF = none */
    u8 est_no;             /* 0x7B */
    u8 field_0x7c;         /* 0x7C */
    u8 field_0x7d;         /* 0x7D */
    u8 field_0x7e;         /* 0x7E */
    u8 field_0x7f;         /* 0x7F */
    u8 est_del_id;         /* 0x80: the effects that end on the ground */
};

/* A spear: held, thrown, in a body, or on the ground. */
class cObjSpear : public cObj {
public:
    OBJ1B_WORK wk; /* 0x3F0 */

    virtual void beginEvent(u32);
    virtual void move();

    void setParent(cEm*, u32, u32);
    void setFall(u8, tagVec*);
    void setThrow(tagVec*);
    void setLost();
};

cObjSpear* SetSpear(u32, u32, tagVec*, tagVec*);

#endif
