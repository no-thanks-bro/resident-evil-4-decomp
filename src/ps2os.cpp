#include "ps2os.h"
#include "CseApi.h"
#include "cri_adx.h"
#include "eekernel.h"
#include "libc.h"
#include "libcdvd.h"
#include "libsn.h"
#include "main_mem.h"
#include "mc.h"
#include "ps2dvd.h"
#include "ps2init.h"
#include "sif.h"
#include "include_asm.h"

enum {
    HEAP_NUM = 13,
    HEAP_BLOCK_NUM = 600,
    HEAP_NONE = 14
};

/* The end of the memory that the game may use */
#define ARENA_END 0x1F7FFFF
#define HEAP_END 0x1FB0000

/* The clock of the timer, and the one the game counts in */
#define TIMER_CLOCK 147456000.0f

struct HEAP_HANDLE {
    void* p;
    u32 size;
};

struct ALIGN_LIST {
    void* p;       /* what the heap has given */
    void* aligned; /* what the game got */
};

/* A heap, as main_mem has it */
struct HEAP {
    int handle;
    void* start;
    void* end;
    u8 signal;
};

extern HEAP Heap[HEAP_NUM];
extern u8 CurrentHeap;
extern u8 _end[];

void* os_arena_hi = NULL;
void* os_arena_lo = NULL;
int heap_set_up = 0;
u32 highheap = 0;

static ADXPS2_SPRM_DVD DvdParam;
static HEAP_HANDLE HeapHandle[HEAP_NUM][HEAP_BLOCK_NUM];
static ALIGN_LIST AlignList[HEAP_NUM * HEAP_BLOCK_NUM];

void* OSGetArenaHi()
{
    return os_arena_hi != NULL ? os_arena_hi : (void*)ARENA_END;
}

void* OSGetArenaLo()
{
    void* lo = os_arena_lo;

    if (lo == NULL) {
        lo = _end;
        lo = (void*)(((u32)lo + 0x7F) & 0xFFFFFF80);
    }
    return lo;
}

void OSSetArenaHi(void* hi)
{
    os_arena_hi = hi;
}

void OSSetArenaLo(void* lo)
{
    os_arena_lo = lo;
}

void OSInit()
{
    sceSifInitRpc(0);
    while (sceCdInit(SCECdINIT) == 0) {
    }
    sceCdMmode(SCECdDVD);
    sceCdDiskReady(0);
    while (sceSifRebootIop("cdrom0:\\IOPRP.IMG;1") == 0) {
    }
    while (sceSifSyncIop() == 0) {
    }
    sceSifInitRpc(0);
    sceFsReset();
    while (sceCdInit(SCECdINIT) == 0) {
    }
    sceCdMmode(SCECdDVD);
    if (sceSifInitIopHeap() != 0) {
        exit(-1);
    }
    DVDLoadModules();
    InitSystem();
    InitGraphics();
    DmaInit();
    mcInitialize();
    ADXPS2_SetupMemFs(NULL);
    memset(&DvdParam, 0, sizeof(DvdParam));
    DvdParam.rtdir = "\\DATA";
    DvdParam.field_0x04 = 0;
    DvdParam.field_0x08 = 0;
    DvdParam.field_0x0c = 0;
    DvdParam.field_0x10 = 0;
    ADXPS2_SetupDvdFs(&DvdParam);
    ADXPS2_FCACHE cache;
    memset(&cache, 0, sizeof(cache));
    cache.fname = "\\0flist.dir";
    cache.maxfile = 32;
    cache.size = 123;
    cache.work = mem_alloc(cache.size, NULL, 0, true, HEAP_NUM, 0x10);
    ADXPS2_LoadFcacheDvd(&cache);
    ADXM_SetupThrd(NULL);
    CseSetupThrd(10);
    CseInit();
    ADXT_Init();
    snInitDllSystem(NULL);
}

u32 OSGetTick()
{
    return (u32)((f32)GetTimerSystemTime() * 525.0f * 30.0f / TIMER_CLOCK);
}

u64 OSGetTime()
{
    u32 sec;
    u32 usec;

    TimerBusClock2USec(GetTimerSystemTime(), &sec, &usec);
    return sec;
}

void OSReport(const char*, ...)
{
}

void OSInitAlarm()
{
}

void* pop_align_list(void* p)
{
    void* original = NULL;

    for (int i = 0; i < HEAP_NUM * HEAP_BLOCK_NUM; i++) {
        if (AlignList[i].aligned == p) {
            original = AlignList[i].p;
            AlignList[i].aligned = NULL;
            AlignList[i].p = NULL;
            break;
        }
    }
    return original != NULL ? original : p;
}

void ps2_destroy_HeapHandle(int heap)
{
    for (int i = 0; i < HEAP_BLOCK_NUM; i++) {
        if (HeapHandle[heap][i].p != NULL && heap >= 3 && heap != 5) {
            HeapHandle[heap][i].p = pop_align_list(HeapHandle[heap][i].p);
            sceHiMemFree(HeapHandle[heap][i].p);
            HeapHandle[heap][i].p = NULL;
        }
    }
}

void ps2_destroy_HeapHandle2(int heap)
{
    for (int i = 0; i < HEAP_BLOCK_NUM; i++) {
        if (HeapHandle[heap][i].p != NULL) {
            HeapHandle[heap][i].p = pop_align_list(HeapHandle[heap][i].p);
            sceHiMemFree(HeapHandle[heap][i].p);
            HeapHandle[heap][i].p = NULL;
        }
    }
}

int ps2_set_HeapHandle(int heap, void* p, u32 size)
{
    for (int i = 0; i < HEAP_BLOCK_NUM; i++) {
        if (HeapHandle[heap][i].p == NULL) {
            HeapHandle[heap][i].p = p;
            HeapHandle[heap][i].size = size;
            return 1;
        }
    }
    return 0;
}

int ps2_free_HeapHandle(int heap, void* p)
{
    for (int i = 0; i < HEAP_BLOCK_NUM; i++) {
        if (HeapHandle[heap][i].p == p) {
            HeapHandle[heap][i].p = NULL;
            return heap;
        }
    }
    return HEAP_NONE;
}

void ps2_change_HeapHandle(int from, void* p, int to)
{
    for (int i = 0; i < HEAP_BLOCK_NUM; i++) {
        if (HeapHandle[from][i].p == p) {
            HeapHandle[from][i].p = NULL;
            ps2_set_HeapHandle(to, p, HeapHandle[from][i].size);
            return;
        }
    }
}

/* Frees the blocks that Debug_alloc() has marked. */
void ps2_ResetDebugAlloc(u8 heap)
{
    for (int i = 0; i < HEAP_BLOCK_NUM; i++) {
        if (HeapHandle[heap][i].p != NULL) {
            if (strcmp((char*)HeapHandle[heap][i].p + HeapHandle[heap][i].size - 8, "toolmem") == 0) {
                sceHiMemFree(HeapHandle[heap][i].p);
                HeapHandle[heap][i].p = NULL;
            }
        }
    }
}

void* ps2MemCheckHeapEnd(int)
{
    return (void*)1;
}

void* OSInitAlloc(void* lo, void*, int)
{
    u32 size = HEAP_END - (u32)lo;

    memset(lo, 0, size);
    sceHiMemInit(lo, size);
    return lo;
}

int OSSetCurrentHeap(int)
{
    return 1;
}

void OSDestroyHeap(int heap)
{
    ps2_destroy_HeapHandle(heap);
}

void OSDestroyHeap2(int heap)
{
    if (heap != 0 && heap != 5) {
        ps2_destroy_HeapHandle2(heap);
    }
}

void* OSAllocFromHeap(int heap, u32 size, int align)
{
    if (heap_set_up == 0) {
        SystemMemInit();
    }
    void* p = sceHiMemAlign(align, size);
    ps2_set_HeapHandle(heap, p, size);
    if (highheap < (u32)p + size) {
        highheap = (u32)p + size;
    }
    return p;
}

void OSFreeToHeap(int heap, void* p)
{
    p = pop_align_list(p);
    sceHiMemFree(p);
    if (heap == 0xFFFF) {
        ps2_free_HeapHandle(Heap[CurrentHeap].handle, p);
    } else {
        ps2_free_HeapHandle(heap, p);
    }
}

void DCFlushRange(void*, u32)
{
}

void DCInvalidateRange(void*, u32)
{
}

void LCEnable()
{
}

int OSGetFontEncode()
{
    return 1;
}

int OSInitFont(void*)
{
    return 1;
}

char* OSGetFontTexture(char*, void**, int*, int*, int*)
{
    return NULL;
}

bool OSLink(OSModuleHeader* module, void*)
{
    u32* p;

    ps2_change_HeapHandle(MemGetCurrentHeap(), module, 0);
    if (snDllLoaded(module, &p) != 0) {
        return false;
    }
    p++;
    module->prolog = *p;
    p++;
    module->epilog = *p;
    return true;
}

bool OSUnlink(OSModuleHeader* module)
{
    return snDllUnload(module) == 0;
}

void OSResetSystem(int, u32, bool)
{
}

void OSSetSaveRegion(void*, void*)
{
}

bool OSGetResetButtonState()
{
    return true;
}
