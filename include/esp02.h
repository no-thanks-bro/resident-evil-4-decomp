#ifndef ESP02_H
#define ESP02_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp02 : public cEsp {
public:
    Vec field_0x150;                 /* 0x150 ? */
    Vec field_0x160;                 /* 0x160 ? */
    Vec field_0x170;                 /* 0x170 ? */
    Vec field_0x180;                 /* 0x180 ? */
    Vec field_0x190;                 /* 0x190 */
    u8 field_0x1a0[0x10];            /* 0x1A0 */
    /* size 0x1B0 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp02_Create();
void Esp02_Trans(cEsp*);

#endif
