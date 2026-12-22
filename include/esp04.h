#ifndef ESP04_H
#define ESP04_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp04 : public cEsp {
public:
    Vec field_0x150;                 /* 0x150 */
    u8 field_0x160;                  /* 0x160 ? */
    s8 field_0x161;                  /* 0x161 */
    s8 field_0x162;                  /* 0x162 */
    s8 field_0x163;                  /* 0x163 */
    u8 field_0x164;                  /* 0x164 */
    /* size 0x170 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp04_Create();
void Esp04_Trans(cEsp*);

#endif
