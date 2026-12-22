#ifndef FILTER0C_H
#define FILTER0C_H

#include "types.h"
#include "filter.h"
#include "gx.h"

struct _GXColor;

class FILTER0C : public FILTER {
public:
    struct FIL0CFREE;

    u32 clut[256]; /* 0xB0: the colours by depth, in the order of the hardware */

    virtual ~FILTER0C() {}
    virtual void Trans();
    virtual void Init();
    virtual void Draw();

    static void Render(void*);
    void set_parameter(_GXFogType, float, float, float, float, _GXColor, _GXFogType, _GXColor);
};

void PS2FogSet(_GXFogType, float, float, float, float, _GXColor);
void PS2SkyFogSet(_GXFogType, _GXColor);
int FogStatus();

#endif
