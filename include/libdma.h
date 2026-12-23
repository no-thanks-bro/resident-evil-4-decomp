/* The DMA controller (Sony's libdma). */
#ifndef LIBDMA_H
#define LIBDMA_H

#include "types.h"

/* The registers of a channel */
struct sceDmaChan {
    u32 chcr;
    u32 pad0[3];
    void* madr; /* 0x10 */
    u32 pad1[3];
    u32 qwc; /* 0x20 */
    u32 pad2[3];
    void* tadr; /* 0x30 */
    u32 pad3[3];
    void* as0; /* 0x40 */
    u32 pad4[3];
    void* as1; /* 0x50 */
    u32 pad5[11];
    void* sadr; /* 0x80 */
};

enum {
    SCE_DMA_VIF1 = 1,
    SCE_DMA_GIF = 2
};

extern "C" {
int sceDmaReset(int mode);
sceDmaChan* sceDmaGetChan(int id);
void sceDmaSend(sceDmaChan* chan, void* tag);
void sceDmaSendN(sceDmaChan* chan, void* data, int size);
int sceDmaSync(sceDmaChan* chan, int mode, int timeout);
}

/* Tags in front of a part of a packet: the data follow (CNT), or lie at adr (REF); qwc is their size in quadwords */
inline u64 DMA_CNT(u32 qwc) { return (u64)(0x10000000 | qwc); }
inline u64 DMA_REF(u32 qwc, u32 adr) { return (u64)(0x30000000 | qwc) | ((u64)(adr & 0x0FFFFFFF) << 32); }
/* Goes on with the packet at adr and comes back */
inline u64 DMA_CALL(u32 adr) { return (u64)0x50000000 | ((u64)(adr & 0x0FFFFFFF) << 32); }

/* The same for a kind of tag that is given by its number (1 = CNT, 3 = REF) */
inline u64 DMA_TAG(u32 qwc, u32 id) { return (u64)qwc | ((u64)id << 28); }

enum DMA_ID { ID_CNT = 1, ID_REF = 3, ID_CALL = 5, ID_END = 7 };

/* All fields of a DMA tag */
inline u64 DmaTag(u32 qwc, u32 pce, u32 id, u32 irq, u32 addr, u32 spr)
{
    return (u64)qwc | (u64)pce << 26 | (u64)id << 28 | (u64)irq << 31 | (u64)(addr & 0x0FFFFFFF) << 32 | (u64)spr << 63;
}

/* Codes for the interface to the vector unit: wait until it is ready, pass qwc quadwords on to the graphics synthesizer */
#define VIF_FLUSHE 0x10000000
#define VIF_FLUSH 0x11000000
#define VIF_FLUSHA 0x13000000
#define VIF_DIRECT(qwc) (0x50000000 | (qwc))
#define VIF_MSCAL(adr) (0x14000000 | (adr))
/* num quadwords go to the memory of the vector unit at adr */
#define VIF_UNPACK(num, adr) (0x6C000000 | ((num) << 16) | (adr))

#endif
