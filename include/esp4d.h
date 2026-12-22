#ifndef ESP4D_H
#define ESP4D_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp4d : public cEsp {
public:
    u8 field_0x150;                  /* 0x150 */
    u8 field_0x151[0xf];             /* 0x151 */
    /* size 0x160 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp4d_Create();
void Esp4d_Trans(cEsp*);

#endif
