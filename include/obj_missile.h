#ifndef OBJ_MISSILE_H
#define OBJ_MISSILE_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cModel;
class cEmHit;
class cEm;
struct tagVec;

struct OBJ_MISSILE_WORK {
    u8 field_0x0[4];       /* 0x00 */
    s32 time;              /* 0x04: till it starts, then till it is gone */
    s32 wall_time;         /* 0x08: till it can hit a wall */
    cEm* parent;           /* 0x0C: what it hangs on */
    u32 parts_no;          /* 0x10 */
    u32 scale;             /* 0x14: takes the size of the parent too */
    u8 field_0x18[8];      /* 0x18 */
    Vec target;            /* 0x20 */
    cEmHit* hit;           /* 0x30: what the player can shoot at */
    u8 target_on;          /* 0x34 */
    u8 field_0x35[0xB];    /* 0x35 */
    Vec speed;             /* 0x40 */
};

/* The missile of a helicopter; type 1 can be shot down. */
class cObjMissile : public cObj {
public:
    OBJ_MISSILE_WORK wk; /* 0x3F0 */

    virtual void move();

    void setParent(cEm*, u32, u32);
    void setFire(tagVec*);
};

cObjMissile* SetHeliMissile(u32, u32, tagVec*, tagVec*, u8);

#endif
