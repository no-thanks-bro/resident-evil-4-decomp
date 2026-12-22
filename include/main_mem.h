#ifndef MAIN_MEM_H
#define MAIN_MEM_H

#include "types.h"

void SystemMemInit();
void MemSignalHeap(u32);
int MemSetCurrentHeap(u32);
int MemSetCurrentDbgHeap(u32);
int MemGetCurrentHeap();
int MemGetCurrentDbgHeap();
int MemGetHeapStartAddr(u32);
int MemCheckHeapEnd(u32);
int MemCreateHeap(u32, void*, void*);
int MemDestroyHeap(u32);
int MemReplaceHeap(u32, u32);
void MemClearAllHeap();
void* mem_alloc(u32, const char*, int, bool, u32, u32);
void* mem_calloc(u32, const char*, int, bool, u32, u32);
void* temp_mem_alloc(u32, const char*, int);
void temp_mem_free(void*);
int temp_mem_using();
void temp_mem_reset();
void mem_copy(void*, void*, u32);
void Mem_free(void*);
void Mem_free_h(void*, u32);
void ResetDebugAlloc();
void* Debug_alloc(u32, bool);
void Debug_free(void*);
void Debug_free_h(void*, u32);

#endif
