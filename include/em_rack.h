#ifndef EM_RACK_H
#define EM_RACK_H

#include "types.h"
#include "at_check.h"
#include "vec.h"
#include "em.h"

class cSat;
struct tagVec;

struct EM_RACK_WORK {
    u32 flag;                        /* 0x00 */
    s32 timer;                       /* 0x04 */
    float down_speed;                /* 0x08 */
    float w;                         /* 0x0C */
    float h;                         /* 0x10 */
    float d;                         /* 0x14 */
    YARARE_INFO yarare[4];           /* 0x20 */
    float glass;                     /* 0x120: 0 when its panes are broken */
    s32 field_0x124;                 /* 0x124 */
    cSat* eat[3];                    /* 0x128 */
    u8 eff;                          /* 0x134: number of the effects, 0xFF = none */
    u8 no;                           /* 0x135: number of its flag */
};

/* A cupboard or a shelf: it can be pushed, knocked over and broken. */
class cEmRack : public cEm {
public:
    EM_RACK_WORK wk;                 /* 0x4D0 */
    u8 field_0x610[0x820];           /* 0x610 */
    Mtx range_mat;                   /* 0xE30: where it stood when the range was set */
    Mtx range_inv;                   /* 0xE70 */
    float range[4];                  /* 0xEB0 */
    u8 range_flag;                   /* 0xEC0: 0x10 = a range is set */
    /* size 0xED0 */

    virtual void move();

    void setBreak(tagVec*);
    void setDown(tagVec*);
    void setShock();
    void setEff(u8);
    void setRange(float, float, float, float);
    int adjustRange(u8);

private:
    void setR1(u8 no1, u8 no2)
    {
        r_no[0] = 1;
        r_no[1] = no1;
        r_no[2] = no2;
    }
};

cEmRack* SetRack(u32, u32, tagVec*, tagVec*, u8, u8);

#endif
