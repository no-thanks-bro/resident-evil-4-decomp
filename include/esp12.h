#ifndef ESP12_H
#define ESP12_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp12 : public cEsp {
public:
    s32 field_0x150;                 /* 0x150 */
    cEsp* field_0x154;               /* 0x154 */
    u8 field_0x158[0x8];             /* 0x158 */
    /* size 0x160 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
    virtual void Destruct();
};

cEsp* Esp12_Create();
void Esp12_Trans(cEsp*);

#endif
