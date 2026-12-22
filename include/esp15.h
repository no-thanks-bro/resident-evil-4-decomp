#ifndef ESP15_H
#define ESP15_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp15 : public cEsp {
public:
    float field_0x150;               /* 0x150 */
    float field_0x154;               /* 0x154 */
    float field_0x158;               /* 0x158 */
    float field_0x15c;               /* 0x15C */
    u8 field_0x160;                  /* 0x160 */
    u8 field_0x161;                  /* 0x161 */
    u8 field_0x162[0xe];             /* 0x162 */
    /* size 0x170 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp15_Create();

#endif
