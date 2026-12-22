#ifndef FILTER0C_H
#define FILTER0C_H

#include "types.h"
#include "filter.h"
#include "gx.h"

struct _GXColor;

class FILTER0C : public FILTER {
public:
    u8 field_0xa8[0x8];              /* 0xA8 */
    u32 field_0xb0;                  /* 0xB0 */
    u8 field_0xb4[0x4];              /* 0xB4 */
    /* size 0xB8 or more */

    virtual void Trans();
    virtual void Init();
    virtual void Draw();

    void Render(void*);
    void set_parameter(_GXFogType, float, float, float, float, _GXColor, _GXFogType, _GXColor);
};

void PS2FogSet(_GXFogType, float, float, float, float, _GXColor);
void PS2SkyFogSet(_GXFogType, _GXColor);
int FogStatus();

#endif
