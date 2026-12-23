#ifndef UNIT_H
#define UNIT_H

#include "types.h"

/* The base of everything that a manager keeps in a list. */
class cUnit {
public:
    u32 be_flag; /* 0x00: 0x1 = in use */
    cUnit* next; /* 0x04 */

    cUnit() { be_flag = 1; }
    cUnit* getNext() { return next; }
    void setNext(cUnit* unit) { next = unit; }

    virtual ~cUnit() { be_flag &= ~0x601; }
    virtual void beginEvent(u32) {}
    virtual void endEvent(u32) {}

    void* operator new(u32, void* p) { return p; }
    void operator delete(void*, u32) {}

    bool isAlive() { return (be_flag & 0x201) == 0x1; }
    bool isEmpty() { return (be_flag & 0x601) == 0; }
};

#endif
