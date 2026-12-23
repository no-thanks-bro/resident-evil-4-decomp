#ifndef EM_BARREL_H
#define EM_BARREL_H

#include "types.h"
#include "at_check.h"
#include "vec.h"
#include "em.h"

class cSat;
struct EMI_POINT;
struct tagVec;

struct EM_BARREL_WORK {
    u32 flag;                        /* 0x00 */
    s32 timer;                       /* 0x04 */
    u8 field_0x08[0x48];             /* 0x08 */
    cSat* eat;                       /* 0x50 */
    u8 field_0x54[0xc];              /* 0x54 */
    s32 point_no;                    /* 0x60: the point it rolls to */
    EMI_POINT* point;                /* 0x64 */
    u8 field_0x68[0x8];              /* 0x68 */
    Vec speed;                       /* 0x70 */
    float radius;                    /* 0x80 */
    u8 field_0x84[0x4];              /* 0x84 */
    u8 burn;                         /* 0x88: 1 = it burns and will explode */
    u8 esp_no;                       /* 0x89: number of its effects */
    u8 field_0x8a[0x2];              /* 0x8A */
    u32 snd;                         /* 0x8C */
    s32 snd_timer;                   /* 0x90 */
    s32 hit_timer;                   /* 0x94: until the explosion hits */
    u8 field_0x98[0x8];              /* 0x98 */
    Vec hit_pos;                     /* 0xA0 */
    float hit_range;                 /* 0xB0 */
    u8 eff;                          /* 0xB4: number of the effects, 0xFF = none */
    u8 no;                           /* 0xB5: number of its flag */
};

/* A barrel that explodes */
class cEmBarrel : public cEm {
public:
    EM_BARREL_WORK wk;               /* 0x4D0 */

    virtual void move();

    void setEff(u8);
};

cEmBarrel* SetBarrel(u32, u32, tagVec*, tagVec*, u8, u8);
int SetR227Barrel(tagVec*, tagVec*);

#endif
