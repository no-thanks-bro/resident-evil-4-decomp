/* drawFrame__FPv, 0x2564a8 (static, no name in the game; the name is ours). Best 99.64%; this text 99.29%, 281 of 281 instructions, [order]:
   everything is the same but the place of `daddu a3, v0; andi v0, v0, 0xFFFF`, which ours has 4 instructions later.
   What brought it from 75.8%: `half` is 64 bits wide (`long`) and every use is `(u16)half` (so the `andi` stays in the loop and -0x20 is loaded there); the
   stripes and the end stand in the function itself, not in inline functions (stack places 0x30, no copy of the tag); `e` is an address of its own.
   Left, the game: `srl v0, s1, 1; daddu a3, v0; andi v0, v0, 0xFFFF; li v1, 0x100; subu`. combine makes the last two out of `half = hw` and the first
   use of (u16)half, so that use is the one in the start value of x. But as soon as the start value uses `half`, `hw` has no other use, combine joins
   the shift with the widening and the first instruction is `dsrl` (98.9%), with `u32 hw` one `andi` too many (99.3%).
     long half = w >> 1:                                     98.93%, dsrl for srl, one andi more
     union { u64 l; u16 h; } half; half.l = w >> 1:          99.29%, only dsrl for srl
     the same from `u32 hw = w >> 1`:                        99.64%, `srl; andi; daddu` in place of `srl; daddu; andi`
     inline u16 Half(s16 v) { return (u32)v >> 1; }, long:   98.93%, only sra for srl
   Tried: all chains of int, u32, u16, s16, long, u64 over two variables, casts, inline functions (value, reference, both types), one-member structs (430
   forms); unions; the shift, the stripes or the end twice in an if with equal arms; 22,000 and 21,000 forms of tools/permute.py from the two best.
   Next idea: what stops combine from joining the shift with the widening and leaves no trace: a shift of a value whose upper bits combine does not know,
   but with srl (see the s16 parameter: only the sign is wrong), or a second use of `hw` that vanishes later. */
#include "libgraph.h"
#include "vu0packet.h"

#define SET_XYZF(x, y, z, f) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32) | ((u64)(f) << 56))

inline u64 DmaTag(u32 qwc, u32 id)
{
    return (u64)qwc | (u64)id << 28;
}

void drawFrame(void* p)
{
    MwsfdFrmObj* frame = &((cSofdec*)p)->wk.frame;

    if (frame->bufadr != NULL) {
        u16 w = frame->width;
        u16 h = frame->height;
        u32 image = (u32)frame->bufadr;
        OTW otw;
        int i;

        otw.Open();
        for (i = 0; i < w >> 4; i++) {
            int y = i * 16;
            otw.InsIMG(image + y * h * 4, 0x1C00, w >> 6, 0, y, 0, 16, h);
        }
        OTW* o = &otw;
        u64* dma;
        u64* tag;
        BeginTag(o, dma);
        BeginTag(o, tag);
        StoreQuad(o, 0, 0x3F);
        int tw = 9;
        int th = 9;
        int tbp = 0x1C00;
        StoreQuad(o, 0x60, 0x15);
        StoreQuad(o, SCE_GS_SET_TEX0(tbp, w >> 6, 0, tw, th, 1, 1, 0, 0, 0, 0, 1), 7);
        StoreQuad(o, SCE_GS_SET_CLAMP(2, 2, 0, w - 1, 0, h - 1), 9);
        StoreQuad(o, 0x31001, 0x48);
        StoreQuad(o, 0x316, 0);
        StoreQuad(o, 0x3F80000080808080, 1);
        u16 hw = w >> 1;
        long half = hw;
        for (int x = (0x100 - (u16)hw) & ~0x1F; x < (((u16)half + 0x11F) & ~0x1F); x += 32) {
            StoreQuad(&otw, SCE_GS_SET_SCISSOR(x, x + 31, 0, 447), 0x41);
            StoreQuad(&otw, SCE_GS_SET_UV(8, 8), 3);
            StoreQuad(&otw, SET_XYZF((u64)(0x800 - (u16)half) << 4, (u64)(0x800 - h * 448 / 672) << 4, 0xFFFFFF, 0), 4);
            StoreQuad(&otw, SCE_GS_SET_UV(w * 16 + 8, h * 16 + 8), 3);
            StoreQuad(&otw, SET_XYZF((u64)((u16)half + 0x800) << 4, (u64)(h * 448 / 672 + 0x800) << 4, 0xFFFFFF, 0), 4);
        }

        StoreQuad(&otw, SCE_GS_SET_SCISSOR(0, 511, 0, 447), 0x41);
        OTW* e = &otw;
        u32 num = ((u32)e->vif1_ptr - (u32)tag) >> 4;
        num -= 1;
        u32 qwc = num + 1;
        u32 z = 0;
        AddTag(dma, DmaTag(qwc, 1), z, qwc | 0x50000000);
        AddQuad(tag, GifTag(num, 1, 0, 0, 0, 1), 0xE);
        otw.Close();
    }
}
