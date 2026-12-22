#ifndef UNIT_H
#define UNIT_H

#include "types.h"

/* The base of everything that a manager keeps in a list. */
class cUnit {
public:
    u32 be_flag; /* 0x00: 0x1 = in use */
    cUnit* next; /* 0x04 */

    virtual ~cUnit() { be_flag &= ~0x601; }
    virtual void beginEvent(u32) {}
    virtual void endEvent(u32) {}

    cUnit* getNext() { return next; }
    void setNext(cUnit* unit) { next = unit; }

    void operator delete(void*, u32) {}
};

#endif
