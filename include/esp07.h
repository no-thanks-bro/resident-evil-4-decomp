#ifndef ESP07_H
#define ESP07_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp07 : public cEsp {
public:
    Vec field_0x150;                 /* 0x150 ? */
    u8 field_0x160;                  /* 0x160 */
    u8 field_0x161;                  /* 0x161 */
    u8 field_0x162;                  /* 0x162 */
    u8 field_0x163;                  /* 0x163 */
    s32 field_0x164;                 /* 0x164 */
    s32 field_0x168;                 /* 0x168 */
    s32 field_0x16c;                 /* 0x16C */
    float field_0x170;               /* 0x170 ? */
    u8 field_0x174;                  /* 0x174 */
    /* size 0x180 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp07_Create();

#endif
