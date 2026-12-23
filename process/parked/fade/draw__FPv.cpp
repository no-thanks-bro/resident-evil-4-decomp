/* draw (static, 0x20a000): best 70.05%, 186 of 187 instructions, [code] +lw -sq -lq, with the volatile store below; 47.6% without it.
   Each quadword is a StoreQuad() (its pointer is the member of a small struct: the stores to 0x30(sp)); the two tags at the end go through
   such a struct as well (TAG_PTR). With that everything from the second packet on has the right operations.
   What is left is the first packet. When the compiler has to LOAD the pointer again after `otw.vif1_ptr = tag + 4` (volatile store or read, a store
   as f32) nearly all registers and the order fall into place, but the `lw v0, 0xC(sp)` stays; in the game it is not there, so it was a load that
   was deleted after the registers were given (right behind `sw v0, 0xC(sp)`). Then also one register more is saved: tag in s1, the counter
   63 + i * 64 in t8.
   Does not hide the value from the compiler (47.6%): a pointer to the OTW or a reference to the member, set at the top, in front of or behind Open();
   BeginTag() in both forms; a local pointer; memcpy; PutQuad / WriteQuad for the first packet; do-while. An if with two equal arms: 36 to 40%.
   An empty asm that clobbers memory: 50%. The kind of the counter, the place of `gif`, the way to write i * 64 + 63: no difference (int: worse).
   Next idea: what makes `cse` forget one store to a member without making it volatile. */
#include "vu0packet.h"

struct TAG_PTR {
    u64* p;
};

static inline u64 makeGifTag(u64 num, u64 last, u64 regs)
{
    return num | last << 15 | regs << 60;
}

static inline void StoreGif(u64* tag, u64 lo, u64 hi)
{
    TAG_PTR next;
    next.p = tag;
    AddQuad(next.p, lo, hi);
}

static inline void StoreDma(u64* tag, u64 lo, u32 z, u32 w)
{
    TAG_PTR next;
    next.p = tag;
    AddTag(next.p, lo, z, w);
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
    StoreGif(gif, makeGifTag(size - 1, 1, 1), 0xE);
    StoreDma(tag, num | 0x10000000, 0x10000000, size | 0x50000000);
    otw.Close();
    SetScissorState();
}
