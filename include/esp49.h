#ifndef ESP49_H
#define ESP49_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp49 : public cEsp {
public:
    float field_0x150;               /* 0x150 */
    float field_0x154;               /* 0x154 */
    float field_0x158;               /* 0x158 */
    u8 field_0x15c;                  /* 0x15C */
    u8 field_0x15d;                  /* 0x15D */
    u8 field_0x15e;                  /* 0x15E */
    u8 field_0x15f[0x1];             /* 0x15F */
    /* size 0x160 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp49_Create();

#endif
