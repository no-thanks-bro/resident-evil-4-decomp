#ifndef EM2A_H
#define EM2A_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "camera.h"
#include "em.h"

class cCtrl;

/* What em2a, a bear trap or a mine with a wire, has in addition to every enemy. */
struct EM2A_WORK {
    u32 flag;                        /* 0x0 */
    s32 timer;                       /* 0x4 */
    s32 catch_timer;                 /* 0x8: as long as this runs it pulls who is caught to it */
    u8 field_0xc[0x64];              /* 0xC */
    YARARE_INFO field_0x70;          /* 0x70 */
    YARARE_INFO field_0xb0;          /* 0xB0: five parts of the wire */
    YARARE_INFO field_0xf0;          /* 0xF0 */
    YARARE_INFO field_0x130;         /* 0x130 */
    YARARE_INFO field_0x170;         /* 0x170 */
    YARARE_INFO field_0x1b0;         /* 0x1B0 */
    u8 field_0x1f0[0x100];           /* 0x1F0 */
    cCtrl* ctrl11;                   /* 0x2F0 */
    cCtrl* ctrl12;                   /* 0x2F4 */
    u8 field_0x2f8[0x4];             /* 0x2F8 */
    u32 core_kind;                   /* 0x2FC: of the effects of the wire */
    CAMERA camera;                   /* 0x300 */
};

/* What the player has while he opens the trap. */
struct EM2A_PL_WORK {
    s32 field_0x0;                   /* 0x0 */
    s32 timer;                       /* 0x4 */
};

class cEm2a : public cEm {
public:
    EM2A_WORK wk;                    /* 0x4D0 */

    virtual void move();
};

#endif
