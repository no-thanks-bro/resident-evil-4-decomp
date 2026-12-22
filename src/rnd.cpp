#include "rnd.h"
#include "include_asm.h"

u16 Random;

void RndInit(u16 seed)
{
    Random = seed;
}

INCLUDE_ASM(Rnd__Fv);

/* 0 <= x < 1 */
f32 fRand0_1()
{
    u32 r = 0x3f800000;

    r += Rnd() + (Rnd() << 8) + ((Rnd() & 0x7f) << 16);
    return *(f32*)&r - 1.0f;
}

/* -1 <= x < 1 */
f32 fRand1_1()
{
    u32 r = 0x3f800000;

    r += Rnd() + (Rnd() << 8) + ((Rnd() & 0x7f) << 16);
    return *(f32*)&r * 2.0f - 3.0f;
}

f32 fRandSeed0_1(u32* seed)
{
    u32 r;

    *seed = *seed * 1664525L + 1013904223L;
    r = (*seed & 0x7FFFFF) | 0x3F800000;
    return *(f32*)&r - 1.0f;
}

f32 fRandSeed1_1(u32* seed)
{
    u32 r;

    *seed = *seed * 1664525L + 1013904223L;
    r = (*seed & 0x7FFFFF) | 0x3F800000;
    return *(f32*)&r * 2.0f - 2.0f - 1.0f;
}
