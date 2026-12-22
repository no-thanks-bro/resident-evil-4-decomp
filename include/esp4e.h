#ifndef ESP4E_H
#define ESP4E_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

struct TEXHeader;
class Cloth;
class cEsp;
struct cEspSeqTbl;

class cEsp4e : public cEsp {
public:
    Cloth* field_0x150;              /* 0x150 */
    TEXHeader* field_0x154;          /* 0x154 */
    u8 field_0x158[0xc];             /* 0x158 */
    float field_0x164;               /* 0x164 ? */
    float field_0x168;               /* 0x168 ? */
    s8 field_0x16c;                  /* 0x16C */
    s8 field_0x16d;                  /* 0x16D */
    s8 field_0x16e;                  /* 0x16E */
    s8 field_0x16f;                  /* 0x16F */
    float field_0x170;               /* 0x170 */
    float field_0x174;               /* 0x174 */
    float field_0x178;               /* 0x178 */
    float field_0x17c;               /* 0x17C ? */
    Vec field_0x180;                 /* 0x180 ? */
    /* size 0x190 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
    virtual void Destruct();
};

cEsp* Esp4e_Create();
void Esp4e_Trans(cEsp*);

#endif
