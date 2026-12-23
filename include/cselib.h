/* Common to the sources of the sound library */
#ifndef CSELIB_H
#define CSELIB_H

#include "eekernel.h"
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif
int scePrintf(const char* format, ...);
int sceSnprintf(char* to, unsigned int size, const char* format, ...);
void __assert(const char* file, int line, const char* expression);
#ifdef __cplusplus
}
#endif

/* Messages: the processor, the kind, the text */
#define CSE_PRINT(kind, text) \
    {                         \
        scePrintf("[EE]");    \
        scePrintf(kind);      \
        scePrintf(text);      \
    }
#define CSE_ERROR(text) CSE_PRINT("(ERR)", text)
#define CSE_SYSTEM(text) CSE_PRINT("(SYS)", text)

/* SOURCE_FILE is the path that the file had, and the line is the one it had there. */
#define CSE_ASSERT(expression, line) ((expression) ? (void)0 : __assert(SOURCE_FILE, line, #expression))

/* What the functions return: 0 or more = no error */
#define CSE_ERR_BANK 0x80000001        /* no such bank */
#define CSE_ERR_SPUMAP 0x80000002      /* not a memory map */
#define CSE_ERR_PAGE 0x80000003        /* no such page */
#define CSE_ERR_SPU_ADDR 0x80000004    /* behind the end of the sound memory */
#define CSE_ERR_EFFECT_ADDR 0x80000005 /* end address of the effect area */
#define CSE_ERR_HEAD 0x80000006        /* chunks of a sound bank */
#define CSE_ERR_PROG 0x80000007
#define CSE_ERR_SMPL 0x80000008
#define CSE_ERR_VAGI 0x80000009
#define CSE_ERR_NO_PROG 0x8000000E   /* no such program */
#define CSE_ERR_NOTE 0x8000000F      /* the note does not belong to the split */
#define CSE_ERR_QUEUE_FULL 0x80000010

enum { BANK_MAX = 16 };

#ifndef __cplusplus
enum { false, true };
#endif

#endif
