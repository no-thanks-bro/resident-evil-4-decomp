#include "rnd.h"

u16 Random;

void RndInit(u16 seed)
{
    Random = seed;
}

/* The number as a whole and by its bytes */
union RND_WORK {
    u16 all;
    struct {
        u8 lo;
        u8 hi;
    } part;
};

u8 Rnd()
{
    u16 old = Random;
    RND_WORK r;

    r.all = Random;
    r.all = (((r.all >> 1) + (r.all >> 8)) & 0xff) << 8 | ((r.all >> 1) & 0xff);
    if (r.all == old) {
        r.all += 0x101;
    }
    Random = r.all;
    return r.part.hi;
}

/* 0 <= x < 1 */
float fRand0_1()
{
    u32 r = 0x3f800000;

    r += Rnd() + (Rnd() << 8) + ((Rnd() & 0x7f) << 16);
    return *(float*)&r - 1.0f;
}

/* -1 <= x < 1 */
float fRand1_1()
{
    u32 r = 0x3f800000;

    r += Rnd() + (Rnd() << 8) + ((Rnd() & 0x7f) << 16);
    return *(float*)&r * 2.0f - 3.0f;
}

float fRandSeed0_1(u32* seed)
{
    u32 r;

    *seed = *seed * 1664525L + 1013904223L;
    r = (*seed & 0x7FFFFF) | 0x3F800000;
    return *(float*)&r - 1.0f;
}

float fRandSeed1_1(u32* seed)
{
    u32 r;

    *seed = *seed * 1664525L + 1013904223L;
    r = (*seed & 0x7FFFFF) | 0x3F800000;
    return *(float*)&r * 2.0f - 2.0f - 1.0f;
}
