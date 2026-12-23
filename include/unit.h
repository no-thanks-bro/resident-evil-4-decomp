#ifndef UNIT_H
#define UNIT_H

#include "types.h"

/* cUnit::be_flag, the bits of every unit. cModel, cModelInfo and cLight have more of their own. */
enum {
    BE_ALIVE = 0x1,                  /* in use */
    BE_DIE = 0x200,                  /* cManager::destroy() has marked it */
    BE_DIE_NOW = 0x400               /* the next cManager::dieCheck() removes it */
};

/* The base of everything that a manager keeps in a list. */
class cUnit {
public:
    u32 be_flag; /* 0x00: BE_... */
    cUnit* next; /* 0x04 */

    cUnit() { be_flag = BE_ALIVE; }
    cUnit* getNext() { return next; }
    void setNext(cUnit* unit) { next = unit; }

    virtual ~cUnit() { be_flag &= ~(BE_ALIVE | BE_DIE | BE_DIE_NOW); }
    virtual void beginEvent(u32) {}
    virtual void endEvent(u32) {}

    void* operator new(u32, void* p) { return p; }
    void operator delete(void*, u32) {}

    bool isAlive() { return (be_flag & (BE_ALIVE | BE_DIE)) == BE_ALIVE; }
    bool isEmpty() { return (be_flag & (BE_ALIVE | BE_DIE | BE_DIE_NOW)) == 0; }
};

#endif
