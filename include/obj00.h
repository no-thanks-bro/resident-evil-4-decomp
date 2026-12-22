#ifndef OBJ00_H
#define OBJ00_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cModel;
class cEm;
class cObj;
struct tagVec;

struct OBJ00_WORK {
    u32 flag;              /* 0x00: 0x4 = falls by itself, 0x8 = on the way to its parent, 0x20 = fades out */
    u32 mot;               /* 0x04 */
    u32 field_0x8;         /* 0x08 */
    u32 mot_flag;          /* 0x0C */
    cModel* oya;           /* 0x10: the model it hangs on */
    u32 parts_no;          /* 0x14 */
    float ratio;           /* 0x18: 1 = has arrived at its parent */
    float ratio_speed;     /* 0x1C */
    s16 speed[3][3];       /* 0x20: of three points of it, in tenths */
    u8 field_0x32[0xE];    /* 0x32 */
    Mtx mat;               /* 0x40: of the frame before */
    u8 se_bank;            /* 0x80: the sound when it hits the floor */
    u8 se_no;              /* 0x81 */
    u8 se_id;              /* 0x82 */
    u8 se_done;            /* 0x83 */
};

/* A thing in a hand or on a body. */
class cObj00 : public cObj {
public:
    OBJ00_WORK wk; /* 0x3F0 */

    virtual void move();

    void setScrAtari(float);
};

cObj* SetObj00(u32, u32, tagVec*, tagVec*);
void MotSetObj00(cObj*, u32, u32, u32);
void OyaSetObj00(cObj*, cEm*, u32);

#endif
