#ifndef FILTER06_H
#define FILTER06_H

#include "types.h"
#include "vec.h"
#include "filter.h"

class OTW;
struct tagVEC;

class cParticle06 {
public:
    Vec field_0x00;                  /* 0x00 */
    Vec field_0x10;                  /* 0x10 ? */
    u8 field_0x20[0x4];              /* 0x20 */
    u8 field_0x24;                   /* 0x24 */
    u8 field_0x25;                   /* 0x25 ? */
    /* size 0x30 or more */

    void init(u32);
    void move();
};

class FILTER06 : public FILTER {
public:
    struct FIL06FREE;

    virtual void Trans();
    virtual void Init();
    virtual void Draw();

    void Render(void*);
    int rain_render(OTW*, FIL06FREE*);
};

void Filter06SetParam(int, u8, u8, u8, u8, float, float, tagVEC&, tagVEC&, float, u8);

#endif
