#ifndef ESP4A_H
#define ESP4A_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp4a : public cEsp {
public:
    u8 field_0x150;                  /* 0x150 */
    u8 field_0x151[0x3];             /* 0x151 */
    float field_0x154;               /* 0x154 */
    u8 field_0x158[0x8];             /* 0x158 */
    /* size 0x160 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp4a_Create();
void Esp4a_Trans(cEsp*);

#endif
