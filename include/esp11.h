#ifndef ESP11_H
#define ESP11_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

struct ESP11_WORK {
    u8 field_0x00;    /* 0x00 */
    u8 field_0x01;    /* 0x01 */
    u8 field_0x02;    /* 0x02 */
    u8 field_0x03;    /* 0x03: 0 or 1 */
    u8 field_0x04[8]; /* 0x04 */
    u8 field_0x0c;    /* 0x0C */
};

class cEsp11 : public cEsp {
public:
    ESP11_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
    virtual void Destruct();
};

cEsp* Esp11_Create();
void Esp11_Trans(cEsp*);

#endif
