#ifndef PS2_DMA_H
#define PS2_DMA_H

#include "types.h"

/* A transfer to the memory of the sound processor, as the GameCube's library has it */
struct ARQRequest {
    ARQRequest* next;
    u32 owner;    /* 0x4 */
    u32 type;     /* 0x8 */
    u32 priority; /* 0xC */
    u32 source;   /* 0x10 */
    u32 dest;     /* 0x14 */
    u32 length;   /* 0x18 */
    void (*callback)(u32); /* 0x1C */
};

class PS2DMA {
public:
    static void ExecVIF1(u32 packet, bool wait);
    static void SyncPath();
    static void GSWait();
};

inline void D1Sync();

extern "C" {
void AIReset();
void ARQPostRequest(ARQRequest* request, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length,
                    void (*callback)(u32));
void ARQFlushQueue();
void AXQuit();
void AXARTQuit();
}

#endif
