#ifndef FOOT_SHADOW_H
#define FOOT_SHADOW_H

#include "types.h"

class cModel;

/* The shadows under the feet of a kind of model. */
struct FOOT_SHADOW_TBL {
    s32 num;                         /* 0x00 */
    void* data;                      /* 0x04 */
};

extern FOOT_SHADOW_TBL Em10_fs_tbl;
extern FOOT_SHADOW_TBL Em2c_fs_tbl;
extern FOOT_SHADOW_TBL pl_fs_tbl;

void DrawFootShadow(cModel*);

#endif
