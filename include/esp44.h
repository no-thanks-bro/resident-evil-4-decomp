#ifndef ESP44_H
#define ESP44_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

/* Calls a sound of the room. */
class cEsp44 : public cEsp {
public:
    u8 work[0x10]; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp44_Create();

#endif
