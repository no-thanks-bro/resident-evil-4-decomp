#ifndef OBJ1C_H
#define OBJ1C_H

#include "types.h"
#include "vec.h"
#include "obj.h"

struct tagVec;

struct OBJ1C_WORK {
    int field_0x00;       /* 0x00 */
    u8 field_0x04[8];     /* 0x04 */
    int crash_time;       /* 0x0C: how long ckCrash() tells it */
    int wave_time;        /* 0x10: until the next waves around it */
    int splash_time;      /* 0x14: until a crash can splash again */
    u8 field_0x18[8];     /* 0x18 */
    Vec speed;            /* 0x20 */
    Vec base;             /* 0x30: its place */
    u8 core;              /* 0x40: its effects */
    u32 motion[4];        /* 0x44: normal, crash, the same for a big one */
};

/* An island that floats on the water. */
class cObj1c : public cObj {
public:
    OBJ1C_WORK wk; /* 0x3F0 */

    virtual void move();

    void setMotion(u32, u32, u32, u32);
    void setCrash();
    void setCrashBig(tagVec*);
    int ckCrash();
};

cObj1c* SetFloatIsland(u32, u32, tagVec*, tagVec*);

#endif
