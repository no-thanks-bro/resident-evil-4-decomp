#ifndef ESP40_H
#define ESP40_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp40 : public cEsp {
public:
    Vec field_0x150;                 /* 0x150 */
    float field_0x160;               /* 0x160 */
    float field_0x164;               /* 0x164 ? */
    float field_0x168;               /* 0x168 */
    float field_0x16c;               /* 0x16C */
    /* size 0x170 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp40_Create();

#endif
