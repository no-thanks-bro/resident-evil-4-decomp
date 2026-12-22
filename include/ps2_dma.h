#ifndef PS2_DMA_H
#define PS2_DMA_H

#include "types.h"

class PS2DMA {
public:
    void ExecVIF1(u32, bool);
    void SyncPath();
    void GSWait();
};


extern "C" {
void AIReset();
void ARQPostRequest();
void ARQFlushQueue();
void AXQuit();
void AXARTQuit();
}

#endif
