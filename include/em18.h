#ifndef EM18_H
#define EM18_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"
#include "em_cloth.h"

class cModelInfo;

/* What em18, the merchant, has in addition to every enemy. */
struct EM18_WORK {
    u32 flag;                        /* 0x0: 0x10 = the head turns to the player, 0x20 = he has shown his goods before */
    u8 field_0x4[0xc];               /* 0x4 */
    YARARE_INFO field_0x10;          /* 0x10 */
    YARARE_INFO field_0x50;          /* 0x50 */
    YARARE_INFO field_0x90;          /* 0x90 */
    YARARE_INFO field_0xd0;          /* 0xD0 */
    YARARE_INFO field_0x110;         /* 0x110 */
    YARARE_INFO field_0x150;         /* 0x150 */
    YARARE_INFO field_0x190;         /* 0x190 */
    YARARE_INFO field_0x1d0;         /* 0x1D0 */
    YARARE_INFO field_0x210;         /* 0x210 */
    u8 field_0x250[0x94];            /* 0x250 */
    float neck_ang;                  /* 0x2E4 */
    CLOTH_INFO cloth;                /* 0x2E8 */
    cModelInfo* body[2];             /* 0x348 */
    cModelInfo* coat;                /* 0x350: open or closed */
    cModelInfo* goods;               /* 0x354 */
    cModelInfo* field_0x358;         /* 0x358 */
    u32 voice;                       /* 0x35C */
};

class cEm18 : public cEm {
public:
    EM18_WORK wk;                    /* 0x4D0 */

    virtual void move();
};

#endif
