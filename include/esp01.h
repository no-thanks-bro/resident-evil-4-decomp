#ifndef ESP01_H
#define ESP01_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

struct _GXColor;
class cEsp;
struct cEspSeqTbl;
struct tagVec;

struct ESP01_WORK {
    u16 num;  /* 0x00: parts of the strip */
    u16 step; /* 0x02: frames between two of its points */
    Vec pos;  /* 0x10: where it began */
};

/* A strip along the way of something that was thrown. */
class cEsp01 : public cEsp {
public:
    ESP01_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp01_Create();
void Esp01_Trans(cEsp*);
int EspStrip_draw_poly(cEsp*, int, tagVec*, u8, u32, float ((*)[4])[4], _GXColor, u16);

#endif
