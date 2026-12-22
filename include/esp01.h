#ifndef ESP01_H
#define ESP01_H

#include "types.h"
#include "esp_array.h"

struct _GXColor;
class cEsp;
struct cEspSeqTbl;
struct tagVec;

class cEsp01 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp01_Create();
void Esp01_Trans(cEsp*);
int EspStrip_draw_poly(cEsp*, int, tagVec*, u8, u32, float ((*)[3])[3], _GXColor, u16);

#endif
