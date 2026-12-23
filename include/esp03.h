#ifndef ESP03_H
#define ESP03_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

struct ESP03_WORK {
    s8 num;             /* 0x00: corners, 10 = only a square at the last place */
    u8 check;           /* 0x01: bit 0: ends where it hits something */
    u8 field_0x02[7];   /* 0x02 */
    u8 no;              /* 0x09: the next place in the list */
    u16 width;          /* 0x0A */
    Vec* last;          /* 0x0C */
    Vec trace[6];       /* 0x10: where it was */
};

/* A line along the way the effect has gone. */
class cEsp03 : public cEsp {
public:
    ESP03_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp03_Create();
void Esp03_Trans(cEsp*);

#endif
