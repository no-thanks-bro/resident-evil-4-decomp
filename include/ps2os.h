#ifndef PS2OS_H
#define PS2OS_H

#include "types.h"

int pop_align_list(void*);
void ps2_destroy_HeapHandle(int);
void ps2_destroy_HeapHandle2(int);
int ps2_set_HeapHandle(int, void*, u32);
int ps2_free_HeapHandle(int, void*);
void ps2_change_HeapHandle(int, void*, int);
void ps2_ResetDebugAlloc(u8);
int ps2MemCheckHeapEnd(int);
void OSDestroyHeap2(int);

extern "C" {
void OSGetArenaHi();
void OSGetArenaLo();
void OSSetArenaHi();
void OSSetArenaLo();
void OSInit();
void OSGetTick();
void OSGetTime();
void OSReport();
void OSInitAlarm();
void OSInitAlloc();
void OSSetCurrentHeap();
void OSDestroyHeap();
void OSAllocFromHeap();
void OSFreeToHeap();
void DCFlushRange();
void DCInvalidateRange();
void LCEnable();
void OSGetFontEncode();
void OSInitFont();
void OSGetFontTexture();
void OSLink();
void OSUnlink();
void OSResetSystem();
void OSSetSaveRegion();
void OSGetResetButtonState();
}

#endif
