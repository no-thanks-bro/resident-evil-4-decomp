#ifndef FOOT_SHADOW_H
#define FOOT_SHADOW_H

#include "types.h"

class cModel;

/* Where a model has feet; the shadows between two of them are filled up with more. */
struct FOOT_SHADOW {
    u8 parts_no; /* 0x00 */
    u8 num;      /* 0x01: shadows between this one and the next */
    u8 flag;     /* 0x02: 0x1 = joined with the next one */
    u8 alpha;    /* 0x03 */
    f32 size;    /* 0x04 */
};

/* The shadows under the feet of a kind of model. */
struct FOOT_SHADOW_TBL {
    u32 num;                         /* 0x00 */
    FOOT_SHADOW* foot;               /* 0x04 */
};

extern FOOT_SHADOW_TBL Em10_fs_tbl;
extern FOOT_SHADOW_TBL Em2c_fs_tbl;
extern FOOT_SHADOW_TBL pl_fs_tbl;

void DrawFootShadow(cModel*);

#endif
