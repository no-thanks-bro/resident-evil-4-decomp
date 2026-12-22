/* drawFrame__FPv, 0x2564a8 (static, no name in the game; the name is ours). Best 52.67%, [code], ours 274 instructions, the original 281.
   It cannot match before the sister form of AddQuad() is allowed (`sd, sw, sw, addiu 16`, the DMA tag; 17 functions of main, the others:
   func_00282C78 (cloth), create_screen_tex, create_screen_tex_sci (eff_sys), Esp03_Trans, Esp04_Trans, EspTransMesh, 0x20a000 (fade),
   dma_end__6FILTERP3OTW, 0x2206d8 (id_tex), 0x221808 0x221bc8 0x222230 0x222598 0x222958 (light), otw_copy_buffer, otw_draw_env).
   With it, as below, the code up to the loop is the same but for registers (TEX0 and CLAMP are Sony's macros, 9 = two int variables).
   Left:
   - `half` is a u16 the compiler does not know to be zero-extended: `andi` at each use, so (0x800 - half) << 4 and the end of the loop
     are calculated in the loop, not in front of it;
   - the count in endPacket(): `num + 1` is calculated from num, not folded back; the tag gets num as its own u32 -> u64 conversion:
     probably two more inline functions with a u32 parameter (setDmaTag(dma, num + 1), setGifTag(tag, num));
   - the first two quadwords: `q` moved on 16 at a time with a copy between, ours folds + 16 and + 32. */
#include "vu0packet.h"
inline void AddQuad(u64*& p, u64 lo, u32 z, u32 w)
{
    asm("sd %1, 0(%0)\n"
        "sw %2, 8(%0)\n"
        "sw %3, 12(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(p) : "r"(lo), "r"(z), "r"(w), "0"(p) : "memory");
}

#define SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u64)(tbp) | ((u64)(tbw) << 14) | ((u64)(psm) << 20) | ((u64)(tw) << 26) | ((u64)(th) << 30) | ((u64)(tcc) << 34) \
     | ((u64)(tfx) << 35) | ((u64)(cbp) << 37) | ((u64)(cpsm) << 51) | ((u64)(csm) << 55) | ((u64)(csa) << 56) | ((u64)(cld) << 61))
#define SET_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((u64)(wms) | ((u64)(wmt) << 2) | ((u64)(minu) << 4) | ((u64)(maxu) << 14) | ((u64)(minv) << 24) | ((u64)(maxv) << 34))
#define SET_SCISSOR(x0, x1, y0, y1) ((u64)(x0) | ((u64)(x1) << 16) | ((u64)(y0) << 32) | ((u64)(y1) << 48))
#define SET_XYZF(x, y, z, f) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32) | ((u64)(f) << 56))
#define SET_UV(u, v) ((u64)(u) | ((u64)(v) << 16))

inline void setTexture(OTW* otw, u32 tbp, u16 w, u16 h)
{
    int tw = 9;
    int th = 9;

    PutQuad(otw->vif1_ptr, 0, 0x3F);
    PutQuad(otw->vif1_ptr, 0x60, 0x15);
    PutQuad(otw->vif1_ptr, SET_TEX0(tbp, w >> 6, 0, tw, th, 1, 1, 0, 0, 0, 0, 1), 7);
    PutQuad(otw->vif1_ptr, SET_CLAMP(2, 2, 0, w - 1, 0, h - 1), 9);
}

inline void drawStripes(OTW* otw, u16 half, u16 w, u16 h)
{
    for (int x = (0x100 - half) & ~0x1F; x < ((half + 0x11F) & ~0x1F); x += 32) {
        PutQuad(otw->vif1_ptr, SET_SCISSOR(x, x + 31, 0, 447), 0x41);
        PutQuad(otw->vif1_ptr, SET_UV(8, 8), 3);
        PutQuad(otw->vif1_ptr, SET_XYZF((0x800 - half) << 4, (0x800 - h * 448 / 672) << 4, 0xFFFFFF, 0), 4);
        PutQuad(otw->vif1_ptr, SET_UV(w * 16 + 8, h * 16 + 8), 3);
        PutQuad(otw->vif1_ptr, SET_XYZF((half + 0x800) << 4, (h * 448 / 672 + 0x800) << 4, 0xFFFFFF, 0), 4);
    }
}

inline void endPacket(OTW* otw, u64* dma, u64* tag)
{
    PutQuad(otw->vif1_ptr, SET_SCISSOR(0, 511, 0, 447), 0x41);
    u32 num = ((u32)otw->vif1_ptr - (u32)tag) / 16 - 1;
    AddQuad(dma, (u64)(num + 1) | 0x10000000, 0, (num + 1) | 0x50000000);
    AddQuad(tag, (u64)num | 0x8000 | (u64)1 << 60, 0xE);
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
        u64* q = (u64*)o->vif1_ptr;
        u64* dma = q;
        q += 2;
        u64* tag = q;
        q += 2;
        o->vif1_ptr = (u128*)q;
        setTexture(o, 0x1C00, w, h);
        PutQuad(o->vif1_ptr, 0x31001, 0x48);
        PutQuad(o->vif1_ptr, 0x316, 0);
        PutQuad(o->vif1_ptr, 0x3F80000080808080, 1);
        drawStripes(o, w >> 1, w, h);
        endPacket(&otw, dma, tag);
        otw.Close();
    }
}
