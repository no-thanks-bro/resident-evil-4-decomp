#ifndef ESP08_H
#define ESP08_H

#include "types.h"
#include "esp_array.h"

struct _GXColor;
class cEsp;
struct cEspSeqTbl;
struct tagVec;

class cEsp08 : public cEsp {
public:
    float field_0x150;               /* 0x150 ? */
    float field_0x154;               /* 0x154 ? */
    float field_0x158;               /* 0x158 */
    float field_0x15c;               /* 0x15C */
    float field_0x160;               /* 0x160 */
    float field_0x164;               /* 0x164 */
    u8 field_0x168;                  /* 0x168 ? */
    u8 field_0x169[0x3];             /* 0x169 */
    float field_0x16c;               /* 0x16C */
    u8 field_0x170;                  /* 0x170 */
    u8 field_0x171;                  /* 0x171 ? */
    u8 field_0x172[0xe];             /* 0x172 */
    /* size 0x180 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp08_Create();
void Esp08_Trans(cEsp*);
void Esp08_ShimmerTransPoly(cEsp*, tagVec*, tagVec*, _GXColor, float, int&);

#endif
