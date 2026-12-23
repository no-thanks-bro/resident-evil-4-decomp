/* draw (static, 0x20a000): best 82.01%, 189 of 187 instructions, [code] +daddu +lw, with the volatile store below; 48.7% without it.
   New: the two tags at the end are written in the function itself, AddQuad(gif, ...) and AddTag(tag, ...), not in inline functions of their own (their stack
   place is 0x30 then). With that all saved registers (s1 to s7) and t1 to t9 are the game's. Left, both in the first packet:
   - `lw v0, 0xC(sp)`: in the game it is not there, but it was until the registers were given. The scheduling and the registers show it, and so does
     `sw v0, 0xC(sp)` behind `sw 0x30`;
   - `lw v0; daddu s1, v0`, in the game `lw s1`: goes when the tags are written through a struct (`{ TAG_PTR next; next.p = gif; AddQuad(next.p, ...); }`), but then
     one saved register less (62.6%).
   The registers of the first packet alone also come out with an asm that has "=r" in place of "=&r" (a0 v1 a2 a1, no copy of the pointer, no lw), but then all
   constants behind it get too few registers (55%): so it is the load, not the constraint.
   Does not keep the load (45 to 56%): "+r", "=rm", "g", "m" for the pointer; a pointer or reference to the OTW or to the member, set before the if, for the tags,
   for the first packet or for all; p as a local, with its asm straight in the function; the store or the first packet twice, in both arms of an if (tag, gif, f, a colour):
   all 7 saved registers go, because the block for the first scheduling must reach from Open() to the loop; the same with a flag that is known (`int on = 1`).
   cse and the second cse both must miss `sw 0xC; lw 0xC`, the clean-up after the registers finds it.
   Next idea: a label that is still there for the second cse but gone before the first scheduling. */
#include "vu0packet.h"

static inline u64 makeGifTag(u64 num, u64 last, u64 regs)
{
    return num | last << 15 | regs << 60;
}

void draw(void* data)
{
    FADE_WORK* f = (FADE_WORK*)data;
    OTW otw;
    _GXColor color = f->now;

    color.a >>= 1;
    if (color.a > 0x80) {
        color.a = 0x80;
    }
    otw.Open();

    u64* tag = (u64*)otw.vif1_ptr;
    u64* gif = tag + 2;
    *(u128* volatile*)&otw.vif1_ptr = (u128*)(tag + 4);
    StoreQuad(&otw, 0xFF00000000080070, 0x4D);
    StoreQuad(&otw, 0x1310000E0, 0x4F);
    StoreQuad(&otw, 0x8000000044, 0x43);
    StoreQuad(&otw, 0x3001D, 0x48);
    StoreQuad(&otw, (u64)color.r | (u64)color.g << 8 | (u64)color.b << 16 | (u64)color.a << 24 | (u64)0x3F800000 << 32, 1);
    StoreQuad(&otw, 0x346, 0);
    for (u32 i = 0; i < 8; i++) {
        StoreQuad(&otw, (u64)(i * 64) | (u64)(i * 64 + 63) << 16 | (u64)0 << 32 | (u64)447 << 48, 0x41);
        StoreQuad(&otw, 0xFFFFFF72007000, 0xD);
        StoreQuad(&otw, 0xFFFFFF8E009000, 0x5);
    }
    u32 size = ((u32)otw.vif1_ptr - (u32)gif) >> 4;
    u64 num = size;
    AddQuad(gif, makeGifTag(size - 1, 1, 1), 0xE);
    AddTag(tag, num | 0x10000000, 0x10000000, size | 0x50000000);
    otw.Close();
    SetScissorState();
}
