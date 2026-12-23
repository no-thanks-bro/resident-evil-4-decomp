#ifndef EM2F_H
#define EM2F_H

#include "types.h"
#include "em.h"

struct EM2F_WORK {
    u8 field_0x00[0x680];            /* 0x00 */
    cEm* boat;                       /* 0x680 */
    u8 field_0x684[0x90];            /* 0x684 */
    u8 eff_kind;                     /* 0x714: of the effects on it */
};

/* The monster of the lake */
class cEm2f : public cEm {
public:
    EM2F_WORK wk;                    /* 0x4D0 */
};

#endif
