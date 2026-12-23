#ifndef EM3B_H
#define EM3B_H

#include "em.h"

class cEm10;

struct EM3B_WORK {
    u8 field_0x0[0x2F8];             /* 0x00 */
    cEm10* rider;                    /* 0x2F8: who sits on it */
    /* size 0x2FC or more */
};

/* The walking statue. */
class cEm3b : public cEm {
public:
    EM3B_WORK wk;                    /* 0x4D0 */

    virtual void move();
};

#endif
