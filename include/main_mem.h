#ifndef MAIN_MEM_H
#define MAIN_MEM_H

#include "types.h"

/* What stays in memory over a reset. */
struct RESET_KEEP {
    char mark[0x10]; /* 0x00: "_reset_keep_" when the rest is valid */
    u8 valid;               /* 0x10: the rest was written */
    u8 progressive;         /* 0x11: the picture has all lines in each frame */
    u8 tv_mode_ck;          /* 0x12: the player was asked for the mode of the television */
    u8 bright;              /* 0x13: from here to merc_flag: copies out of SYSTEM_SAVE and GLOBAL_WORK */
    u8 language;            /* 0x14 */
    u8 version;             /* 0x15 */
    u8 not_easy;            /* 0x16 */
    u8 title_done;          /* 0x17: the title was reached once: the logos are left out */
    u32 option_flag;        /* 0x18 */
    u32 system_flag[1];     /* 0x1C */
    u32 extra_flag;         /* 0x20 */
    u32 merc_point[4];      /* 0x24 */
    u32 merc_flag[2];       /* 0x34 */
    u8 card_check_done;     /* 0x3C */
    u8 sound_mode;          /* 0x3D: how the sound is put out */
    u8 wide_off;            /* 0x3E: no wide picture */
    u8 field_0x3f;
};

extern RESET_KEEP* pRK;

void SystemMemInit();
void MemSignalHeap(u32);
bool MemSetCurrentHeap(u32);
bool MemSetCurrentDbgHeap(u32);
u8 MemGetCurrentHeap();
u8 MemGetCurrentDbgHeap();
void* MemGetHeapStartAddr(u32);
void* MemCheckHeapEnd(u32);
bool MemCreateHeap(u32, void*, void*);
bool MemDestroyHeap(u32);
bool MemReplaceHeap(u32, u32);
void MemClearAllHeap();
void* mem_alloc(u32, const char*, int, bool, u32, u32);
void* mem_calloc(u32, const char*, int, bool, u32, u32);
void* mem_realloc(void*, u32, const char*, int, bool, u32, u32);
void* temp_mem_alloc(u32, const char*, int);
void temp_mem_free(void*);
bool temp_mem_using();
void temp_mem_reset();
void mem_copy(void*, void*, u32);
void Mem_free(void*);
void Mem_free_h(void*, u32);
void ResetDebugAlloc();
void* Debug_alloc(u32, bool);
void Debug_free(void*);
void Debug_free_h(void*, u32);

#endif
