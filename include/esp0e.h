#ifndef ESP0E_H
#define ESP0E_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp0e : public cEsp {
public:
    Vec field_0x150;                 /* 0x150 */
    Vec field_0x160;                 /* 0x160 */
    float field_0x170;               /* 0x170 */
    float field_0x174;               /* 0x174 */
    float field_0x178;               /* 0x178 ? */
    float field_0x17c;               /* 0x17C */
    float field_0x180;               /* 0x180 ? */
    float field_0x184;               /* 0x184 ? */
    float field_0x188;               /* 0x188 ? */
    float field_0x18c;               /* 0x18C ? */
    float field_0x190;               /* 0x190 ? */
    float field_0x194;               /* 0x194 ? */
    s32 field_0x198;                 /* 0x198 ? */
    float field_0x19c;               /* 0x19C ? */
    float field_0x1a0;               /* 0x1A0 ? */
    u16 field_0x1a4;                 /* 0x1A4 */
    u16 field_0x1a6;                 /* 0x1A6 ? */
    s32 field_0x1a8;                 /* 0x1A8 ? */
    cEspSeqTbl* field_0x1ac;         /* 0x1AC ? */
    /* size 0x1B0 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp0e_Create();
void Esp0e_Trans(cEsp*);

#endif
