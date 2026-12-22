#ifndef ESP17_H
#define ESP17_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp17 : public cEsp {
public:
    Vec field_0x150;                 /* 0x150 */
    u8 field_0x160[0x10];            /* 0x160 */
    /* size 0x170 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp17_Create();

#endif
