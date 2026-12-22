#include "ps2_dma.h"
#include "include_asm.h"

INCLUDE_ASM(AIReset);

INCLUDE_ASM(ARQPostRequest);

INCLUDE_ASM(ARQFlushQueue);

INCLUDE_ASM(AXQuit);

INCLUDE_ASM(AXARTQuit);

INCLUDE_ASM(ExecVIF1__6PS2DMAUib);

INCLUDE_ASM(SyncPath__6PS2DMA);

INCLUDE_ASM(GSWait__6PS2DMA);

/* inline functions */
INCLUDE_ASM(D1Sync__Fv);
