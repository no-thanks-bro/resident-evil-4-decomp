#include "new.h"
#include "ps2_dma.h"
#include "eectrl.h"
#include "eekernel.h"
#include "eeregs.h"
#include "vu0packet.h"

static u64 finishPacket[8] __attribute__((aligned(64)));

extern "C" {

void AIReset()
{
}

void ARQPostRequest(ARQRequest* request, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length, void (*callback)(u32))
{
    request->owner = owner;
    request->type = type;
    request->priority = priority;
    request->source = source;
    request->dest = dest;
    request->length = length;
    request->callback = callback;
}

void ARQFlushQueue()
{
}

void AXQuit()
{
}

void AXARTQuit()
{
}

}

void PS2DMA::ExecVIF1(u32 packet, bool wait)
{
    FlushCache(0);
    *D_PCR = 2;
    *D_STAT = 2;
    *D1_QWC = 0;
    *D1_TADR = packet;
    *D1_CHCR = 0x145;
    SyncL();
    if (wait) {
        D1Sync();
    }
}

/* Waits for the vector unit 1 and all that is on the way to it. */
void PS2DMA::SyncPath()
{
    D1Sync();
    while (*VIF1_STAT & 0x1F000003) {
    }
    WaitVu1();
}

/* Waits until everything sent to the graphics synthesizer is drawn. */
void PS2DMA::GSWait()
{
    u64* packet = (u64*)UNCACHED(finishPacket);
    u64* p = packet;
    int i;

    AddQuad(p, 0x1000000000008002, 0xE);
    AddQuad(p, 0, 0x3F);
    AddQuad(p, 0, 0x61);
    for (i = 0; *D2_CHCR & CHCR_STR; i++) {
    }
    *GS_CSR = CSR_FINISH;
    *D2_QWC = 3;
    *D2_MADR = (u32)packet & 0xFFFFFFF;
    *D2_CHCR = 0x101;
    SyncL();
    SyncP();
    for (i = 0; *D2_CHCR & CHCR_STR; i++) {
    }
    while (!(*GS_CSR & CSR_FINISH)) {
    }
}

/* Waits for the end of the transfer to the vector unit 1. */
inline void D1Sync()
{
    u32 pcr = *D_PCR;

    *D_PCR &= 2;
    WaitDma();
    *D_PCR |= pcr;
}
