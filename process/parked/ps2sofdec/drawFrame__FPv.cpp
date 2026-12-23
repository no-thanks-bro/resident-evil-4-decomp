/* drawFrame__FPv, 0x2564a8 (static, no name in the game; the name is ours). Best 75.80%, 277 of 281 instructions. Written new: every quadword is a
   StoreQuad() (vu0packet.h), the tags are made by BeginTag(o, tag) with the tag as a reference, the end is a function of its own that
   takes the OTW. All packets have the right operations now, the code up to the loop over the stripes is the same but for registers.
   Left:
   - `half` keeps its `andi 0xFFFF` in the game, once in front of the loop and once in it (`srl v0,s1,1; daddu a3,v0; andi v0,v0,0xFFFF`). Ours writes the
     two zero_extend as well, but combine takes them away, because it knows that w >> 1 fits into 16 bits. So in the game the value came from something
     whose bits are not known to it. This one instruction in the loop is probably also why -0x20 is moved out of the loop in ours only (s2),
     and with it all registers behind;
   - the stack places of the pointers: all at 0x30(sp) in the game, those of the loop at 0x40 in ours;
   - the last AddQuad: a copy of the tag too many (`daddu a2, t8`).
   Tried for `half`: parameter as u16, int, u32, s16, const u16& (goes to memory), u16*, a struct of one u16; a u16 variable in front of or in the loop;
   w / 2; (w >> 1) & 0xFFFF; w and h as int, u32, s16; `i` used again for it.
   Next idea: what hides the size of w >> 1 from combine (a variable that is set twice, with both sets alive). */
#include "libgraph.h"
#include "vu0packet.h"

#define SET_XYZF(x, y, z, f) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32) | ((u64)(f) << 56))

inline void drawStripes(OTW* otw, int half, u16 w, u16 h)
{
    for (int x = (0x100 - (u16)half) & ~0x1F; x < (((u16)half + 0x11F) & ~0x1F); x += 32) {
        StoreQuad(otw, SCE_GS_SET_SCISSOR(x, x + 31, 0, 447), 0x41);
        StoreQuad(otw, SCE_GS_SET_UV(8, 8), 3);
        StoreQuad(otw, SET_XYZF((u64)(0x800 - (u16)half) << 4, (u64)(0x800 - h * 448 / 672) << 4, 0xFFFFFF, 0), 4);
        StoreQuad(otw, SCE_GS_SET_UV(w * 16 + 8, h * 16 + 8), 3);
        StoreQuad(otw, SET_XYZF((u64)((u16)half + 0x800) << 4, (u64)(h * 448 / 672 + 0x800) << 4, 0xFFFFFF, 0), 4);
    }
}

inline u64 DmaTag(u32 qwc, u32 id)
{
    return (u64)qwc | (u64)id << 28;
}

inline void endPacket(OTW* otw, u64* dma, u64* tag)
{
    StoreQuad(otw, SCE_GS_SET_SCISSOR(0, 511, 0, 447), 0x41);
    u32 num = ((u32)otw->vif1_ptr - (u32)tag) >> 4;
    num -= 1;
    u32 qwc = num + 1;
    u32 z = 0;
    AddTag(dma, DmaTag(qwc, 1), z, qwc | 0x50000000);
    AddQuad(tag, GifTag(num, 1, 0, 0, 0, 1), 0xE);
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
        drawStripes(&otw, w >> 1, w, h);
        endPacket(&otw, dma, tag);
        otw.Close();
    }
}
