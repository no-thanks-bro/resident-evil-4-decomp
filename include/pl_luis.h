#ifndef PL_LUIS_H
#define PL_LUIS_H

#include "types.h"
#include "em.h"

/* Luis as the partner */
class cSubLuis : public cEm {
public:
    u8 field_0x4d0[0x204];            /* 0x4D0 */
    void (*field_0x6d4)();            /* 0x6D4: moves him while an enemy holds him */
    u8 field_0x6d8[0x4];              /* 0x6D8 */
    u8 field_0x6dc;                   /* 0x6DC: 0x40 = an enemy holds him */

    virtual ~cSubLuis();
    virtual void move();
    virtual void endDamage();
    virtual void setEmFunc(void (*)());
};

#endif
