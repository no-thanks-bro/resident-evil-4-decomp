//@ Rnd__Fv fRand0_1__Fv fRand1_1__Fv
#include "sample.h"
extern u16 Random;
u8 Rnd()
{
    u16 old = Random;
    u32 a = old;
    u16 r = (((a >> 1) + (a >> 8)) & 0xff) << 8 | ((a >> 1) & 0xff);
    if (r == old)
        r += 0x101;
    Random = r;
    return r >> 8;
}
f32 fRand0_1()
{
    u32 r = 0x3f800000;
    r += Rnd() + (Rnd() << 8) + ((Rnd() & 0x7f) << 16);
    return *(f32 *)&r - 1.0f;
}
f32 fRand1_1()
{
    u32 r = 0x3f800000;
    r += Rnd() + (Rnd() << 8) + ((Rnd() & 0x7f) << 16);
    return *(f32 *)&r * 2.0f - 3.0f;
}
