#ifndef PL_SUBLEON_H
#define PL_SUBLEON_H

#include "types.h"
#include "em.h"

/* Leon as the partner */
class cSubSubLeon : public cEm {
public:
    u8 field_0x4d0[0x1f4];            /* 0x4D0 */
    void (*field_0x6c4)();            /* 0x6C4: moves him while an enemy holds him */
    u8 field_0x6c8[0x4];              /* 0x6C8 */
    u8 field_0x6cc;                   /* 0x6CC: 0x40 = an enemy holds him */

    virtual ~cSubSubLeon();
    virtual void move();
    virtual void endDamage();
    virtual void setEmFunc(void (*)());
};

#endif
