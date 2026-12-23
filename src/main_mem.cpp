#include "main.h"
#include "main_mem.h"
#include "debug.h"
#include "libc.h"
#include "ps2os.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/main_mem.cpp"

#define ALIGN32(x) (((u32)(x) + 0x1F) & 0xFFFFFFE0)

enum {
    HEAP_NUM = 13,
    HEAP_CURRENT = 13, /* as a heap number: the current one */
    TEMP_NUM = 8
};

/* The room for temp_mem_alloc() */
enum { TEMP_START = 0xBE0800, TEMP_END = 0xDF0800 };

/* The memory map */
struct SYS_MEM {
    u32 field_0x00;
    u32 field_0x04;
    u32 field_0x08;
    u32 field_0x0c;
    u32 field_0x10;
    u32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u32 heap_start; /* 0x24 */
    u32 heap_end;   /* 0x28 */
    u32 elf_end;    /* 0x2C */
    u32 field_0x30;
    u32 field_0x34;
};

struct HEAP {
    int handle; /* 0x0: -1 = none */
    void* start;
    void* end;
    u8 signal; /* 0xC */
};

struct TEMP_MEM {
    u32 addr;
    u32 size;
};

/* The first bytes of a heap, as OSAlloc has them */
struct HEAP_HEAD {
    u64 field_0x0;
    u64 field_0x8;
};

HEAP Heap[HEAP_NUM];
SYS_MEM SysMem;
u8* ArenaLo;
u8* ArenaStart;
u8* ArenaHi;
TEMP_MEM tempMemList[TEMP_NUM];
HEAP_HEAD HeapHead[HEAP_NUM];
u8 CurrentHeap;
u8 CurrentDbgHeap;
void* pMemTile;
u8 Dalloc_flg = 0;
extern int heap_set_up;

static void clearHeapList();
static u8 getSignal(int no);

void SystemMemInit()
{
    if (heap_set_up == 0) {
        heap_set_up = 1;
        SysMem.heap_end = 0x1FF4000;
        SysMem.field_0x04 = 0x500800;
        SysMem.field_0x08 = 0x520800;
        SysMem.field_0x0c = 0x550800;
        SysMem.field_0x10 = 0x550800;
        SysMem.field_0x14 = 0x550800;
        SysMem.field_0x18 = 0x6CC800;
        SysMem.field_0x1c = 0x710800;
        SysMem.field_0x20 = 0x870800;
        SysMem.heap_start = 0xF98800;
        SysMem.field_0x30 = 0x1E00000;
        SysMem.field_0x34 = 0x1E1FB00;
        SysMem.elf_end = (u32)OSGetArenaLo();
        if (SysMem.elf_end >= 0x500000) {
            OSReport("ELF size overflow\n");
            HALT(126);
        }
        ArenaStart = (u8*)SysMem.heap_start;
        ArenaHi = (u8*)OSGetArenaHi();
        ArenaLo = ArenaStart = (u8*)ALIGN32(ArenaStart);
        ArenaHi = (u8*)((u32)ArenaHi & 0xFFFFFFE0);
        ArenaStart = (u8*)OSInitAlloc(ArenaStart, ArenaHi, HEAP_NUM);
        OSSetArenaLo(ArenaStart);
        OSSetArenaHi(ArenaHi);
        clearHeapList();
        MemCreateHeap(0, ArenaStart, (void*)SysMem.heap_end);
        MemSetCurrentHeap(0);
        pMemTile = NULL;
        pRK = (RESET_KEEP*)mem_alloc(0x40, NULL, 0, true, HEAP_CURRENT, 0x10);
        OSSetSaveRegion(pRK, pRK + 1);
        if (strcmp((char*)pRK, "_reset_keep_") != 0) {
            memset(pRK, 0, sizeof(RESET_KEEP));
            strcpy((char*)pRK, "_reset_keep_");
        }
        memset(tempMemList, 0, sizeof(TEMP_MEM) * TEMP_NUM);
    }
}

static void clearHeapList()
{
    for (u32 i = 0; i < HEAP_NUM; i++) {
        Heap[i].handle = -1;
        Heap[i].start = NULL;
        Heap[i].end = NULL;
        Heap[i].signal = 0;
    }
    memset(HeapHead, 0, sizeof(HEAP_HEAD) * HEAP_NUM);
}

void MemSignalHeap(u32 no)
{
    int handle = Heap[no].handle;

    if (getSignal(no) == 1 && handle >= 0) {
        ((HEAP_HEAD*)ArenaLo)[handle] = HeapHead[handle];
        Heap[no].signal = 0;
    }
}

static u8 getSignal(int no)
{
    return Heap[no].signal;
}

static bool isHeapReady(int no)
{
    return getSignal(no) == 0;
}

bool MemSetCurrentHeap(u32 no)
{
    if (isHeapReady(no) && Heap[no].handle >= 0) {
        CurrentHeap = no;
        OSSetCurrentHeap(Heap[CurrentHeap].handle);
        CurrentDbgHeap = CurrentHeap;
        return true;
    }
    return false;
}

bool MemSetCurrentDbgHeap(u32 no)
{
    if (isHeapReady(no) && Heap[no].handle >= 0) {
        CurrentDbgHeap = CurrentHeap;
        return true;
    }
    return false;
}

u8 MemGetCurrentHeap()
{
    return CurrentHeap;
}

u8 MemGetCurrentDbgHeap()
{
    return CurrentDbgHeap;
}

void* MemGetHeapStartAddr(u32 no)
{
    return Heap[no].start;
}

void* MemCheckHeapEnd(u32 no)
{
    return ps2MemCheckHeapEnd(Heap[no].handle);
}

bool MemCreateHeap(u32 no, void* start, void* end)
{
    if (!isHeapReady(no)) {
        return false;
    }
    if (Heap[no].handle >= 0) {
        MemDestroyHeap(no);
    }
    Heap[no].handle = no;
    if (Heap[no].handle >= 0) {
        Heap[no].start = start;
        Heap[no].end = end;
        return true;
    }
    return false;
}

bool MemDestroyHeap(u32 no)
{
    if (!isHeapReady(no)) {
        MemSignalHeap(no);
    }
    if (Heap[no].handle >= 0) {
        OSDestroyHeap(Heap[no].handle);
        return true;
    }
    return false;
}

bool MemReplaceHeap(u32 from, u32 to)
{
    if (isHeapReady(from) && isHeapReady(to)) {
        void* start;
        void* end;

        if (Heap[from].handle >= 0) {
            start = MemCheckHeapEnd(from);
            end = Heap[from].end;
            MemDestroyHeap(from);
        } else {
            start = Heap[to].start;
            end = Heap[to].end;
        }
        if (start != NULL) {
            return MemCreateHeap(to, start, end);
        }
    }
    return false;
}

void MemClearAllHeap()
{
    for (u32 i = 0; i < HEAP_NUM; i++) {
        if (Heap[i].handle >= 0) {
            MemDestroyHeap(i);
        }
    }
}

void* mem_alloc(u32 size, const char* name, int, bool, u32 no, u32 align)
{
    void* p;

    if (size == 0) {
        return NULL;
    }
    if (no == HEAP_CURRENT) {
        no = CurrentHeap;
    }
    if (!isHeapReady(no)) {
        return NULL;
    }
    size = ALIGN32(size);
    if (name == NULL) {
        p = OSAllocFromHeap(Heap[no].handle, size, align);
    } else {
        p = OSAllocFromHeap(Heap[no].handle, size, align);
    }
    return p;
}

void* mem_calloc(u32 size, const char* name, int line, bool flag, u32 no, u32 align)
{
    void* p = mem_alloc(size, name, line, flag, no, align);

    if (p != NULL) {
        memset(p, 0, size);
    }
    return p;
}

/* GUESS: the game removed this function; known is only its two texts, the size of its stack frame and that
   its number of instructions is odd. */
void* mem_realloc(void* p, u32 size, const char* name, int line, bool flag, u32 no, u32 align)
{
    void* q = mem_alloc(size, name, line, flag, no, align);

    if (p != NULL) {
        if (q == NULL) {
            if (name == NULL) {
                OSReport("Memory Realloc Failed.");
            } else {
                OSReport("Memory Realloc Failed. %s %d", name, line);
            }
            return NULL;
        }
        memcpy(q, p, size);
        Mem_free_h(p, no);
    }
    return q;
}

/* A block from the room for temporary data: behind the last one before the first gap that is large enough. */
void* temp_mem_alloc(u32 size, const char*, int)
{
    u32 addr = 0;
    int i;

    if (tempMemList[TEMP_NUM - 1].addr == 0) {
        addr = TEMP_START;
        size = (size + 0x3F) & 0xFFFFFFC0;
        for (i = 0; i < TEMP_NUM; i++) {
            if (addr + size > TEMP_END) {
                addr = 0;
                break;
            }
            if (tempMemList[i].addr == 0 || tempMemList[i].addr >= addr + size) {
                break;
            }
            addr = tempMemList[i].addr + tempMemList[i].size;
        }
    }
    if (addr != 0) {
        for (i = 0; i < TEMP_NUM; i++) {
            if (tempMemList[i].addr == 0) {
                tempMemList[i].addr = addr;
                tempMemList[i].size = size;
                break;
            }
            if (addr < tempMemList[i].addr) {
                for (int k = TEMP_NUM - 1; k > i; k--) {
                    tempMemList[k] = tempMemList[k - 1];
                }
                tempMemList[i].addr = addr;
                tempMemList[i].size = size;
                break;
            }
        }
    }
    return (void*)addr;
}

void temp_mem_free(void* p)
{
    int i;

    for (i = 0; i < TEMP_NUM; i++) {
        if (tempMemList[i].addr == (u32)p) {
            break;
        }
    }
    for (i++; i < TEMP_NUM; i++) {
        tempMemList[i - 1] = tempMemList[i];
    }
    tempMemList[TEMP_NUM - 1].addr = 0;
}

bool temp_mem_using()
{
    int i;

    for (i = 0; i < TEMP_NUM; i++) {
        if (tempMemList[i].addr != 0) {
            break;
        }
    }
    return i != TEMP_NUM;
}

void temp_mem_reset()
{
    memset(tempMemList, 0, sizeof(TEMP_MEM) * TEMP_NUM);
}

/* Copies past the cache. */
void mem_copy(void* to, void* from, u32 size)
{
    FlushCache(0);
    memcpy((void*)((u32)to | 0x20000000), from, size);
}

void Mem_free(void* p)
{
    if ((u32)p >= TEMP_START && (u32)p < TEMP_END) {
        temp_mem_free(p);
    } else {
        Mem_free_h(p, CurrentHeap);
    }
}

void Mem_free_h(void* p, u32 no)
{
    if (no == HEAP_CURRENT) {
        no = CurrentHeap;
    }
    if (isHeapReady(no)) {
        OSFreeToHeap(0xFFFF, p);
    }
}

void ResetDebugAlloc()
{
    ps2_ResetDebugAlloc(CurrentDbgHeap);
}

void* Debug_alloc(u32 size, bool mark)
{
    if (size == 0 || !isHeapReady(CurrentDbgHeap)) {
        return NULL;
    }
    if (Dalloc_flg == 1 && mark == true) {
        size += 8;
    }
    size = ALIGN32(size);
    u8* p = (u8*)OSAllocFromHeap(Heap[CurrentDbgHeap].handle, size, 0x10);
    if (p != NULL) {
        memset(p, 0, size);
        if (Dalloc_flg == 1 && mark == true) {
            strcpy((char*)p + size - 8, "toolmem");
        }
    }
    return p;
}

void Debug_free(void* p)
{
    Debug_free_h(p, CurrentDbgHeap);
}

void Debug_free_h(void* p, u32 no)
{
    if (no == HEAP_CURRENT) {
        no = CurrentDbgHeap;
    }
    if (isHeapReady(no)) {
        OSFreeToHeap(Heap[CurrentDbgHeap].handle, p);
    }
}
