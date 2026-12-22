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

extern "C" {
void sceGsResetPath();
void sceGsResetGraph(int mode, int interlace, int omode, int ffmode);
int sceGsSyncV(int mode);
int sceGsSyncPath(int mode, u32 timeout);
int sceGsSetDefDrawEnv(sceGsDrawEnv1* env, int psm, int w, int h, int ztest, int zpsm);
int sceGsSetDefClear(sceGsClear* clear, int ztest, int x, int y, int w, int h, int r, int g, int b, int a, u32 z);
}

#endif
