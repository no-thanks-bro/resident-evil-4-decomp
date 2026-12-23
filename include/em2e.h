#ifndef EM2E_H
#define EM2E_H

#include "types.h"
#include "vec.h"
#include "em.h"

/* What em2e, a small winged insect, has in addition to every enemy. */
struct EM2E_WORK {
    u32 flag;                        /* 0x0: 1 = the wings go down, 2 = it sits on a wall */
    s32 timer;                       /* 0x4 */
    s32 turn;                        /* 0x8: which way it turns */
    Vec normal;                      /* 0x10: of the wall that it sits on */
    float wing_ang;                  /* 0x20 */
};

class cEm2e : public cEm {
public:
    EM2E_WORK wk;                    /* 0x4D0 */

    virtual void move();
};

#endif
