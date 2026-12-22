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

#endif
