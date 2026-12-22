#ifndef ESP01_H
#define ESP01_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

struct _GXColor;
class cEsp;
struct cEspSeqTbl;
struct tagVec;

class cEsp01 : public cEsp {
public:
    u16 field_0x150;                 /* 0x150 ? */
    u16 field_0x152;                 /* 0x152 ? */
    u8 field_0x154[0xc];             /* 0x154 */
    Vec field_0x160;                 /* 0x160 */
    u8 field_0x170[0x10];            /* 0x170 */
    /* size 0x180 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp01_Create();
void Esp01_Trans(cEsp*);
int EspStrip_draw_poly(cEsp*, int, tagVec*, u8, u32, float ((*)[4])[4], _GXColor, u16);

#endif
