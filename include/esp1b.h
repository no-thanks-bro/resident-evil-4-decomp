#ifndef ESP1B_H
#define ESP1B_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp1b : public cEsp {
public:
    s32 field_0x150;                 /* 0x150 ? */
    u8 field_0x154[0xc];             /* 0x154 */
    Vec field_0x160;                 /* 0x160 ? */
    Vec field_0x170;                 /* 0x170 ? */
    Vec field_0x180;                 /* 0x180 ? */
    /* size 0x190 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp1b_Create();

#endif
