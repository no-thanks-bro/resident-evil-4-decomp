#include "ps2init.h"
#include "eekernel.h"
#include "libdma.h"
#include "libgraph.h"
#include "new.h"

struct CLEAR_PACKET {
    sceGifTag tag;
    sceGsDrawEnv1 draw; /* 0x10 */
    sceGsClear clear;   /* 0x90 */
};

static CLEAR_PACKET clearPacket;

void InitSystem()
{
    sceGsResetPath();
    sceDmaReset(1);
}

void DmaInit()
{
    sceDmaGetChan(SCE_DMA_VIF1)->chcr |= 0x40;
}

void InitGraphics()
{
    sceGsResetGraph(0, 1, 2, 0);
    sceGsSyncV(0);
    ClearVRAM(0, 0, 0, 0);
    FlushCache(0);
}

/* Fills the whole memory of the graphics synthesizer that is used as a picture. */
void ClearVRAM(u8 r, u8 g, u8 b, u8 a)
{
    sceGsSetDefDrawEnv(&clearPacket.draw, 0, 0x400, 0x400, 0, 0x30);
    sceGsSetDefClear(&clearPacket.clear, 0, 0x600, 0x600, 0x400, 0x400, 0, 0, 0, 0, 0);
    *(u64*)&clearPacket.clear.rgbaq = SCE_GS_SET_RGBAQ(r, g, b, a, 0x3F800000);
    *(u128*)&clearPacket.tag = 0;
    clearPacket.tag.NLOOP = 14;
    clearPacket.tag.EOP = 1;
    clearPacket.tag.NREG = 1;
    clearPacket.tag.REGS0 = 14;
    FlushCache(0);
    sceDmaSendN(sceDmaGetChan(SCE_DMA_GIF), &clearPacket, sizeof(CLEAR_PACKET) / 16);
    sceGsSyncPath(0, 0);
}
