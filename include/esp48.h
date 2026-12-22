#ifndef ESP48_H
#define ESP48_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp48 : public cEsp {
public:
    float field_0x150;               /* 0x150 */
    float field_0x154;               /* 0x154 */
    float field_0x158;               /* 0x158 */
    float field_0x15c;               /* 0x15C */
    Vec field_0x160;                 /* 0x160 ? */
    Vec field_0x170;                 /* 0x170 ? */
    /* size 0x180 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp48_Create();

#endif
