#ifndef CINESCO_H
#define CINESCO_H

#include "types.h"

/* The black bars above and below the picture */
struct CINE_WORK {
    u8 r_no;    /* 0x0: 0 = nothing changes, 1 = they come, 2 = they go */
    u8 alpha;   /* 0x1 */
    s8 on;      /* 0x2 */
    float time; /* 0x4 */
};

extern CINE_WORK cine_work;

void CinescoMove();
void Draw_cinesco();
void CinescoInit();

#endif
