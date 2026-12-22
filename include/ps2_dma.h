#ifndef PS2_DMA_H
#define PS2_DMA_H

#include "types.h"

class PS2DMA {
public:
    static void ExecVIF1(u32, bool);
    static void SyncPath();
    static void GSWait();
};


extern "C" {
void AIReset();
void ARQPostRequest();
void ARQFlushQueue();
void AXQuit();
void AXARTQuit();
}

#endif
