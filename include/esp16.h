#ifndef ESP16_H
#define ESP16_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

class cCoord;
class cEsp;
struct cEspSeqTbl;

class cEsp16 : public cEsp {
public:
    s32 field_0x150;                 /* 0x150 */
    cEsp* field_0x154;               /* 0x154 */
    cEsp* field_0x158;               /* 0x158 */
    u8 field_0x15c[0x4];             /* 0x15C */
    Vec field_0x160;                 /* 0x160 ? */
    Vec field_0x170;                 /* 0x170 ? */
    float field_0x180;               /* 0x180 */
    float field_0x184;               /* 0x184 */
    float field_0x188;               /* 0x188 */
    cCoord* field_0x18c;             /* 0x18C ? */
    /* size 0x190 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
    virtual void Destruct();
};

cEsp* Esp16_Create();
void Esp16_Trans(cEsp*);

#endif
