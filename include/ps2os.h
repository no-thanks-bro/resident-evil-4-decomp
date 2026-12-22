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
void* ps2MemCheckHeapEnd(int);
void OSDestroyHeap2(int);

extern "C" {
void* OSGetArenaHi();
void* OSGetArenaLo();
void OSSetArenaHi(void* hi);
void OSSetArenaLo(void* lo);
void OSInit();
void OSGetTick();
void OSGetTime();
void OSReport(const char* format, ...);
void OSInitAlarm();
void* OSInitAlloc(void* lo, void* hi, int heaps);
int OSSetCurrentHeap(int heap);
void OSDestroyHeap(int heap);
void* OSAllocFromHeap(int heap, u32 size, int align);
void OSFreeToHeap(int heap, void* p);
void DCFlushRange();
void DCInvalidateRange();
void LCEnable();
void OSGetFontEncode();
void OSInitFont();
void OSGetFontTexture();
void OSLink();
void OSUnlink();
void OSResetSystem();
void OSSetSaveRegion(void* start, void* end);
void OSGetResetButtonState();
}

#endif
