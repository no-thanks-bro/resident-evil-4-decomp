#ifndef ESP14_H
#define ESP14_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp14 : public cEsp {
public:
    float field_0x150;               /* 0x150 */
    float field_0x154;               /* 0x154 */
    u8 field_0x158[0x8];             /* 0x158 */
    Vec field_0x160;                 /* 0x160 ? */
    Vec field_0x170;                 /* 0x170 ? */
    /* size 0x180 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp14_Create();

#endif
