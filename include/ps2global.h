#ifndef PS2GLOBAL_H
#define PS2GLOBAL_H

#include "types.h"

class PS2GLOBAL {
public:
    PS2GLOBAL();

    ~PS2GLOBAL();

    u8 field_0x00[0x110];
    f32 field_0x110; /* 0x110 */
    u8 field_0x114[0x194]; /* 0x114 */
};

extern PS2GLOBAL ps2gl;


extern "C" {
void PS2TEXGet();
void MIXQuit();
void SEQQuit();
void SYNQuit();
}

#endif
