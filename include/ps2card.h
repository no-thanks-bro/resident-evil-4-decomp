#ifndef PS2CARD_H
#define PS2CARD_H

#include "types.h"

/* What the functions return, as in the GameCube's library */
#define CARD_RESULT_READY 0
#define CARD_RESULT_BUSY -1
#define CARD_RESULT_WRONGDEVICE -2
#define CARD_RESULT_NOCARD -3
#define CARD_RESULT_NOFILE -4
#define CARD_RESULT_IOERROR -5
#define CARD_RESULT_BROKEN -6
#define CARD_RESULT_NOPERM -10
#define CARD_RESULT_ENCODING -13
#define CARD_RESULT_FATAL_ERROR -128

/* An open file */
struct CARDFileInfo {
    s32 chan;
    s32 fileNo; /* 0x4 */
    s32 offset; /* 0x8 */
    s32 length; /* 0xC */
    u16 iBlock; /* 0x10 */
};

/* The entry of a file in the directory */
struct CARDStat {
    char fileName[32];
    u32 length;      /* 0x20 */
    u32 time;        /* 0x24 */
    u8 gameName[4];  /* 0x28 */
    u8 company[2];   /* 0x2C */
    u8 bannerFormat; /* 0x2E */
    u32 iconAddr;    /* 0x30 */
    u16 iconFormat;  /* 0x34 */
    u16 iconSpeed;   /* 0x36 */
    u32 commentAddr; /* 0x38 */
};

int CARDIsFormat();
void CARDIconAlloc();
void CARDIconFree();
int CARDGetGameIconSize();
void CARDSetComment(char* comment);
int CARDIsNew();
int CARDIsExist();

extern "C" {
void CARDInit();
s32 CARDProbeEx(s32 chan, s32* memSize, s32* sectorSize);
s32 CARDGetStatus(s32 chan, s32 fileNo, CARDStat* stat);
s32 CARDSetStatusAsync(s32 chan, s32 fileNo, CARDStat* stat, void* callback);
s32 CARDGetResultCode(s32 chan);
s32 CARDMountAsync(s32 chan, void* workArea, void* detachCallback, void* attachCallback);
s32 CARDUnmount(s32 chan);
s32 CARDCheckAsync(s32 chan, void* callback);
s32 CARDFreeBlocks(s32 chan, s32* byteNotUsed, s32* filesNotUsed);
s32 CARDOpen(s32 chan, const char* fileName, CARDFileInfo* info);
s32 CARDClose(CARDFileInfo* info);
s32 CARDReadAsync(CARDFileInfo* info, void* buf, s32 length, s32 offset, void* callback);
s32 CARDWriteAsync(CARDFileInfo* info, void* buf, s32 length, s32 offset, void* callback);
}

#endif
