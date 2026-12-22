#ifndef ESP45_H
#define ESP45_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp45 : public cEsp {
public:
    u8 field_0x150[0x18];            /* 0x150 */
    u8 field_0x168;                  /* 0x168 ? */
    u8 field_0x169;                  /* 0x169 ? */
    u8 field_0x16a;                  /* 0x16A ? */
    u8 field_0x16b[0x1];             /* 0x16B */
    float field_0x16c;               /* 0x16C */
    float field_0x170;               /* 0x170 ? */
    u8 field_0x174[0x10];            /* 0x174 */
    float field_0x184;               /* 0x184 ? */
    u8 field_0x188[0x4];             /* 0x188 */
    u16 field_0x18c;                 /* 0x18C ? */
    u8 field_0x18e[0x2];             /* 0x18E */
    float field_0x190;               /* 0x190 ? */
    float field_0x194;               /* 0x194 ? */
    u8 field_0x198[0x8];             /* 0x198 */
    /* size 0x1A0 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp45_Create();
void Esp45_Trans(cEsp*);

#endif
