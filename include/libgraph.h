/* The graphics synthesizer (Sony's libgraph). */
#ifndef LIBGRAPH_H
#define LIBGRAPH_H

#include "types.h"

struct sceGifTag {
    u64 NLOOP : 15;
    u64 EOP : 1;
    u64 pad16 : 16;
    u64 id : 14;
    u64 PRE : 1;
    u64 PRIM : 11;
    u64 FLG : 2;
    u64 NREG : 4;
    u64 REGS0 : 4; /* 0x8 */
    u64 REGS1 : 4;
    u64 REGS2 : 4;
    u64 REGS3 : 4;
    u64 REGS4 : 4;
    u64 REGS5 : 4;
    u64 REGS6 : 4;
    u64 REGS7 : 4;
    u64 REGS8 : 4;
    u64 REGS9 : 4;
    u64 REGS10 : 4;
    u64 REGS11 : 4;
    u64 REGS12 : 4;
    u64 REGS13 : 4;
    u64 REGS14 : 4;
    u64 REGS15 : 4;
} __attribute__((aligned(16)));

struct sceGsRgbaq {
    u32 R : 8;
    u32 G : 8;
    u32 B : 8;
    u32 A : 8;
    f32 Q; /* 0x4 */
} __attribute__((aligned(8)));

/* The registers of a drawing environment, each with its number */
struct sceGsDrawEnv1 {
    u64 frame1;
    u64 frame1addr;
    u64 zbuf1; /* 0x10 */
    u64 zbuf1addr;
    u64 xyoffset1; /* 0x20 */
    u64 xyoffset1addr;
    u64 scissor1; /* 0x30 */
    u64 scissor1addr;
    u64 prmodecont; /* 0x40 */
    u64 prmodecontaddr;
    u64 colclamp; /* 0x50 */
    u64 colclampaddr;
    u64 dthe; /* 0x60 */
    u64 dtheaddr;
    u64 test1; /* 0x70 */
    u64 test1addr;
};

/* The registers that draw a rectangle over the screen */
struct sceGsClear {
    u64 testa;
    u64 testaaddr;
    u64 prim; /* 0x10 */
    u64 primaddr;
    sceGsRgbaq rgbaq; /* 0x20 */
    u64 rgbaqaddr;
    u64 xyz2a; /* 0x30 */
    u64 xyz2aaddr;
    u64 xyz2b; /* 0x40 */
    u64 xyz2baddr;
    u64 testb; /* 0x50 */
    u64 testbaddr;
};

#define SCE_GS_SET_RGBAQ(r, g, b, a, q) \
    ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))

#define SCE_GS_SET_PRIM(prim, iip, tme, fge, abe, aa1, fst, ctxt, fix)                                          \
    ((u64)(prim) | ((u64)(iip) << 3) | ((u64)(tme) << 4) | ((u64)(fge) << 5) | ((u64)(abe) << 6) |                  \
     ((u64)(aa1) << 7) | ((u64)(fst) << 8) | ((u64)(ctxt) << 9) | ((u64)(fix) << 10))
#define SCE_GS_SET_UV(u, v) ((u64)(u) | ((u64)(v) << 16))
#define SCE_GS_SET_XYZ(x, y, z) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32))
#define SCE_GS_SET_XYZF(x, y, z, f) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32) | ((u64)(f) << 56))
#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld)                              \
    ((u64)(tbp) | ((u64)(tbw) << 14) | ((u64)(psm) << 20) | ((u64)(tw) << 26) | ((u64)(th) << 30) |                 \
     ((u64)(tcc) << 34) | ((u64)(tfx) << 35) | ((u64)(cbp) << 37) | ((u64)(cpsm) << 51) | ((u64)(csm) << 55) |      \
     ((u64)(csa) << 56) | ((u64)(cld) << 61))
#define SCE_GS_SET_TEX1(lcm, mxl, mmag, mmin, mtba, l, k)                                                       \
    ((u64)(lcm) | ((u64)(mxl) << 2) | ((u64)(mmag) << 5) | ((u64)(mmin) << 6) | ((u64)(mtba) << 9) |                \
     ((u64)(l) << 19) | ((u64)(k) << 32))
#define SCE_GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv)                                                      \
    ((u64)(wms) | ((u64)(wmt) << 2) | ((u64)(minu) << 4) | ((u64)(maxu) << 14) | ((u64)(minv) << 24) |              \
     ((u64)(maxv) << 34))
#define SCE_GS_SET_TEXA(ta0, aem, ta1) ((u64)(ta0) | ((u64)(aem) << 15) | ((u64)(ta1) << 32))
#define SCE_GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm)                                                    \
    ((u64)(sbp) | ((u64)(sbw) << 16) | ((u64)(spsm) << 24) | ((u64)(dbp) << 32) | ((u64)(dbw) << 48) |              \
     ((u64)(dpsm) << 56))
#define SCE_GS_SET_TRXPOS(ssax, ssay, dsax, dsay, dir)                                                          \
    ((u64)(ssax) | ((u64)(ssay) << 16) | ((u64)(dsax) << 32) | ((u64)(dsay) << 48) | ((u64)(dir) << 59))
#define SCE_GS_SET_TRXREG(rrw, rrh) ((u64)(rrw) | ((u64)(rrh) << 32))
#define SCE_GS_SET_TRXDIR(xdr) ((u64)(xdr))
#define SCE_GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg)                                                       \
    ((u64)(nloop) | ((u64)(eop) << 15) | ((u64)(pre) << 46) | ((u64)(prim) << 47) | ((u64)(flg) << 58) |            \
     ((u64)(nreg) << 60))
#define SCE_GS_SET_SCISSOR(scax0, scax1, scay0, scay1)                                                          \
    ((u64)(scax0) | ((u64)(scax1) << 16) | ((u64)(scay0) << 32) | ((u64)(scay1) << 48))
#define SCE_GS_SET_ALPHA(a, b, c, d, fix)                                                                       \
    ((u64)(a) | ((u64)(b) << 2) | ((u64)(c) << 4) | ((u64)(d) << 6) | ((u64)(fix) << 32))
#define SCE_GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst)                                          \
    ((u64)(ate) | ((u64)(atst) << 1) | ((u64)(aref) << 4) | ((u64)(afail) << 12) | ((u64)(date) << 14) |            \
     ((u64)(datm) << 15) | ((u64)(zte) << 16) | ((u64)(ztst) << 17))
#define SCE_GS_SET_FRAME(fbp, fbw, psm, fbmask)                                                                 \
    ((u64)(fbp) | ((u64)(fbw) << 16) | ((u64)(psm) << 24) | ((u64)(fbmask) << 32))
#define SCE_GS_SET_XYOFFSET(ofx, ofy) ((u64)(ofx) | ((u64)(ofy) << 32))
#define SCE_GS_SET_ZBUF(zbp, psm, zmsk) ((u64)(zbp) | ((u64)(psm) << 24) | ((u64)(zmsk) << 32))
#define SCE_GS_SET_DISPFB(fbp, fbw, psm, dbx, dby)                                                              \
    ((u64)(fbp) | ((u64)(fbw) << 9) | ((u64)(psm) << 15) | ((u64)(dbx) << 32) | ((u64)(dby) << 43))
#define SCE_GS_SET_DISPLAY(dx, dy, magh, magv, dw, dh)                                                          \
    ((u64)(dx) | ((u64)(dy) << 12) | ((u64)(magh) << 23) | ((u64)(magv) << 27) | ((u64)(dw) << 32) | ((u64)(dh) << 44))

/* The registers of the graphics synthesizer; _1 and _2 are its two contexts */
#define SCE_GS_PRIM 0x00
#define SCE_GS_RGBAQ 0x01
#define SCE_GS_ST 0x02
#define SCE_GS_UV 0x03
#define SCE_GS_XYZF2 0x04
#define SCE_GS_XYZ2 0x05
#define SCE_GS_TEX0_1 0x06
#define SCE_GS_TEX0_2 0x07
#define SCE_GS_CLAMP_1 0x08
#define SCE_GS_CLAMP_2 0x09
#define SCE_GS_XYZ3 0x0D
#define SCE_GS_TEX1_1 0x14
#define SCE_GS_TEX1_2 0x15
#define SCE_GS_XYOFFSET_1 0x18
#define SCE_GS_XYOFFSET_2 0x19
#define SCE_GS_MIPTBP1_1 0x34
#define SCE_GS_TEXA 0x3B
#define SCE_GS_TEXFLUSH 0x3F
#define SCE_GS_SCISSOR_1 0x40
#define SCE_GS_SCISSOR_2 0x41
#define SCE_GS_ALPHA_1 0x42
#define SCE_GS_ALPHA_2 0x43
#define SCE_GS_COLCLAMP 0x46
#define SCE_GS_TEST_1 0x47
#define SCE_GS_TEST_2 0x48
#define SCE_GS_FRAME_1 0x4C
#define SCE_GS_FRAME_2 0x4D
#define SCE_GS_ZBUF_1 0x4E
#define SCE_GS_ZBUF_2 0x4F
#define SCE_GS_BITBLTBUF 0x50
#define SCE_GS_TRXPOS 0x51
#define SCE_GS_TRXREG 0x52
#define SCE_GS_TRXDIR 0x53
#define SCE_GS_NOP 0x7F

/* Formats of a pixel */
#define SCE_GS_PSMCT16 0x02
#define SCE_GS_PSMCT16S 0x0A
#define SCE_GS_PSMT8H 0x1B
#define SCE_GS_PSMZ24 0x31

/* All fields of a GIF tag */
inline u64 GifTag(u32 nloop, u32 eop, u32 pre, u32 prim, u32 flg, u32 nreg)
{
    return SCE_GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg);
}

struct sceGsTex0 {
    u64 TBP0 : 14;
    u64 TBW : 6;
    u64 PSM : 6;
    u64 TW : 4;
    u64 TH : 4;
    u64 TCC : 1;
    u64 TFX : 2;
    u64 CBP : 14;
    u64 CPSM : 4;
    u64 CSM : 1;
    u64 CSA : 5;
    u64 CLD : 3;
};

struct sceGsMiptbp1 {
    u64 TBP1 : 14;
    u64 TBW1 : 6;
    u64 TBP2 : 14;
    u64 TBW2 : 6;
    u64 TBP3 : 14;
    u64 TBW3 : 6;
    u64 pad60 : 4;
};

extern "C" {
void sceGsResetPath();
void sceGsResetGraph(int mode, int interlace, int omode, int ffmode);
int sceGsSyncV(int mode);
int* sceGsSyncVCallback(int (*func)(int));
int sceGsSyncPath(int mode, u32 timeout);
int sceGsSetDefDrawEnv(sceGsDrawEnv1* env, int psm, int w, int h, int ztest, int zpsm);
int sceGsSetDefClear(sceGsClear* clear, int ztest, int x, int y, int w, int h, int r, int g, int b, int a, u32 z);
}

#endif
