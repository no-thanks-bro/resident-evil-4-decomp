/* The registers of the PS2's hardware that the game uses itself. */
#ifndef EEREGS_H
#define EEREGS_H

#include "types.h"

/* The start of the 16 KB of fast memory on the chip */
#define SCRATCH_PAD 0x70000000

/* The first timer */
#define T0_COUNT ((volatile u32*)0x10000000)
#define T0_MODE ((volatile u32*)0x10000010)
#define T0_COMP ((volatile u32*)0x10000020)

/* The interface to the vector unit 1 */
#define VIF1_STAT ((volatile u32*)0x10003C00)

/* The channels of the DMA controller: 0 = to the vector unit 0, 1 = to the vector unit 1, 2 = to the graphics synthesizer */
#define D0_CHCR ((volatile u32*)0x10008000)
#define D1_CHCR ((volatile u32*)0x10009000)
#define D1_QWC ((volatile u32*)0x10009020)
#define D1_TADR ((volatile u32*)0x10009030)
#define D2_CHCR ((volatile u32*)0x1000A000)
#define D2_MADR ((volatile u32*)0x1000A010)
#define D2_QWC ((volatile u32*)0x1000A020)
#define CHCR_STR 0x100 /* the transfer runs */

#define D_STAT ((volatile u32*)0x1000E010)
#define D_PCR ((volatile u32*)0x1000E020)

/* The graphics synthesizer */
#define GS_CSR ((volatile u64*)0x12001000)
#define CSR_FINISH 2

/* An address past the cache */
#define UNCACHED(p) ((u32)(p) | 0x20000000)

#endif
