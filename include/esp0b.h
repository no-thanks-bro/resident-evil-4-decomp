#ifndef ESP0B_H
#define ESP0B_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp0b : public cEsp {
public:
    Vec field_0x150;                 /* 0x150 ? */
    Vec field_0x160;                 /* 0x160 ? */
    Vec field_0x170;                 /* 0x170 */
    u16 field_0x180;                 /* 0x180 */
    /* size 0x190 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp0b_Create();
void Esp0b_Trans(cEsp*);

#endif
