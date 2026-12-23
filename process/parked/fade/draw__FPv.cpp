/* draw (static, 0x20a000): best 48.66%, 181 of 187 instructions. All packets are the right ones.
   The game keeps the counter of the loop in s0, its start of the packet in s1 and six constants in s2-s7
   (ours: t1, t2, t7 and s0-s3, t8, t9), so more is alive at the same time there.
   Settled: the bits of the GIF tag come from an inline function (each its own register), (u64)0x10000000 in the DMA tag.
   The end (from the size on) is right since the pointer p and `num` are there. What is left comes from the first block: in the game all twelve
   constants of the first six packets lie in registers of their own (none is used twice) before the first packet is written, so nothing below
   $t8 is free for the counter. The first packet uses its pointer without a copy.
   Also tried: 11 ways to set the pointers, do/while around the packets, the loop or the packets as inline functions.
   Tried: gif pointer before / in / after the loop, three ways to skip the two tags, inline functions for scissor and points.
   New (62.57%, one frame quadword short): when the first packet LOADS its pointer from the member again (tested with a volatile read) nearly all
   registers fall into place. So in the game the compiler did not know the member's value there (`otw.vif1_ptr = tag + 4` in front of it), and the
   load `lw v0, 0xC(sp)` behind `sw v0, 0xC(sp)` was deleted after the registers were given. Tried for it: do-while around packets, an `if` that
   disappears, a pointer to the OTW, BeginTag (3 forms), WriteQuad. Next idea: what else makes the compiler forget a member (its type, a label, an asm). */
#include "fade.h"
#include "gx.h"
#include "libc.h"
#include "main_sub.h"
#include "ps2otw.h"
#include "vu0packet.h"

enum {
    FADE_ON = 0x1,
    FADE_HOLD = 0x2,   /* stays at its last colour */
    FADE_BEHIND = 0x4  /* drawn before the menus */
};

/* A colour over the whole picture that turns into another one */
struct FADE_WORK {
    _GXColor from;
    _GXColor to;   /* 0x04 */
    _GXColor now;  /* 0x08 */
    u8 field_0x0c[0xC];
    float z;       /* 0x18 */
    u32 field_0x1c;
    u16 flag;      /* 0x20 */
    u16 field_0x22;
    u32 time;      /* 0x24 */
    u32 count;     /* 0x28 */
    int wait;      /* 0x2C: frames before it starts */
};

FADE_WORK Fade[4];

static void draw(void* data);
static int readDebugAlloc(const char* name, void** buff, int mode, bool wait);

static inline u64 makeGifTag(u64 num, u64 last, u64 regs)
{
    return num | last << 15 | regs << 60;
}

static void draw(void* data)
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
    otw.vif1_ptr = (u128*)(tag + 4);
    PutQuad(otw.vif1_ptr, 0xFF00000000080070, 0x4D);
    PutQuad(otw.vif1_ptr, 0x1310000E0, 0x4F);
    PutQuad(otw.vif1_ptr, 0x8000000044, 0x43);
    PutQuad(otw.vif1_ptr, 0x3001D, 0x48);
    PutQuad(otw.vif1_ptr, (u64)color.r | (u64)color.g << 8 | (u64)color.b << 16 | (u64)color.a << 24 | (u64)0x3F800000 << 32, 1);
    PutQuad(otw.vif1_ptr, 0x346, 0);
    for (u32 i = 0; i < 8; i++) {
        PutQuad(otw.vif1_ptr, (u64)(i * 64) | (u64)(i * 64 + 63) << 16 | (u64)0 << 32 | (u64)447 << 48, 0x41);
        PutQuad(otw.vif1_ptr, 0xFFFFFF72007000, 0xD);
        PutQuad(otw.vif1_ptr, 0xFFFFFF8E009000, 0x5);
    }

    u64* gif = tag + 2;
    u32 size = ((u32)otw.vif1_ptr - (u32)gif) >> 4;
    u64 num = size;
    u64* p = gif;
    AddQuad(p, makeGifTag(size - 1, 1, 1), 0xE);
    p = tag;
    AddTag(p, num | 0x10000000, 0x10000000, size | 0x50000000);
    otw.Close();
    SetScissorState();
}

