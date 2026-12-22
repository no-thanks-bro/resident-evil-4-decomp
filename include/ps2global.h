#ifndef PS2GLOBAL_H
#define PS2GLOBAL_H

#include "types.h"
#include "ps2_dealtim2.h"

/* A picture of a texture file */
struct PS2TEXIMAGE {
    u8 field_0x00[0x30];
};

struct PS2TEXFILE {
    u32 field_0x00;
    u32 field_0x04;
    PS2TEXIMAGE* image; /* 0x8 */
};

/* The state of the graphics hardware */
class PS2GLOBAL : public PS2SET {
public:
    PS2GLOBAL();
    ~PS2GLOBAL();

    u8 field_0x1b0[0xF8];
    /* size 0x2A8 */
};

extern PS2GLOBAL ps2gl;

extern "C" {
PS2TEXIMAGE* PS2TEXGet(PS2TEXFILE* file, u32 no);
void MIXQuit();
void SEQQuit();
void SYNQuit();
}

#endif
