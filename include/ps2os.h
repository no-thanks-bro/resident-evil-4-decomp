/* The functions of the GameCube's operating system that the game calls, for the PS2. */
#ifndef PS2OS_H
#define PS2OS_H

#include "types.h"

/* A loadable code module, as far as the game reads it */
struct OSModuleHeader {
    u8 field_0x00[0x20];
    int bssSize; /* 0x20 */
    u8 field_0x24[0x10];
    u32 prolog; /* 0x34 */
    u32 epilog; /* 0x38 */
};

void* pop_align_list(void* p);
void ps2_destroy_HeapHandle(int heap);
void ps2_destroy_HeapHandle2(int heap);
int ps2_set_HeapHandle(int heap, void* p, u32 size);
int ps2_free_HeapHandle(int heap, void* p);
void ps2_change_HeapHandle(int from, void* p, int to);
void ps2_ResetDebugAlloc(u8 heap);
void* ps2MemCheckHeapEnd(int heap);
void OSDestroyHeap2(int heap);

extern "C" {
void* OSGetArenaHi();
void* OSGetArenaLo();
void OSSetArenaHi(void* hi);
void OSSetArenaLo(void* lo);
void OSInit();
u32 OSGetTick();
u64 OSGetTime();
void OSReport(const char* format, ...);
void OSPanic(const char* file, int line, const char* message, ...);
void OSInitAlarm();
void* OSInitAlloc(void* lo, void* hi, int heaps);
int OSSetCurrentHeap(int heap);
void OSDestroyHeap(int heap);
void* OSAllocFromHeap(int heap, u32 size, int align);
void OSFreeToHeap(int heap, void* p);
void DCFlushRange(void* p, u32 size);
void DCInvalidateRange(void* p, u32 size);
void LCEnable();
int OSGetFontEncode();
int OSInitFont(void* font);
char* OSGetFontTexture(char* string, void** image, int* x, int* y, int* width);
bool OSLink(OSModuleHeader* module, void* bss);
bool OSUnlink(OSModuleHeader* module);
void OSResetSystem(int reset, u32 code, bool forceMenu);
void OSSetSaveRegion(void* start, void* end);
bool OSGetResetButtonState();
}

#endif
