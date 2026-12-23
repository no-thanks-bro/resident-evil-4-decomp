#ifndef OBJ41_H
#define OBJ41_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cEmHit;
class cEm;
class cObj41;

struct OBJ41_WORK {
    u8 field_0x00[4];      /* 0x00 */
    cEm* em;               /* 0x04: whose arm it is */
    s32 parts_no;          /* 0x08: where it is fixed, -1 = none */
    u32 motion_no;         /* 0x0C */
    float time;            /* 0x10: since the motion began */
    float atk_start;       /* 0x14: from here to atk_end it hits */
    float atk_end;         /* 0x18 */
    s32 atk_no;            /* 0x1C */
    Vec pos;               /* 0x20: of its end */
    void* se_motion[4];    /* 0x30: sounds: the motion they belong to */
    float se_frame[4];     /* 0x40 */
    u8 se_no[4];           /* 0x50 */
    u8 se_done[4];         /* 0x54 */
    u8 se_flag[4];         /* 0x58: 1 = sounds here, else at its owner */
    s16 se_num;            /* 0x5C */
    cEmHit* hit[5];        /* 0x60 */
    u8 motion_set;         /* 0x74: the motion is new */
    u8 est_on;             /* 0x75 */
};

/* An arm of em3f (type 0) or what it throws with it (type 1). */
class cObj41 : public cObj {
public:
    OBJ41_WORK wk; /* 0x3F0 */

    virtual void move();
};

cObj41* SetObj41(cEm*, u32);
void MotSetObj41(u32, cObj*, u32, u8);
int Obj41CatchCk(cObj41*);
void em3fPlSEReset();
int em3fPlSECtrl(u16*);

#endif
