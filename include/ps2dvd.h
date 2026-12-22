#ifndef PS2DVD_H
#define PS2DVD_H

#include "types.h"

struct DVDFileInfo;
typedef void (*DVDCallback)(s32 result, DVDFileInfo* info);

/* An open file, as the GameCube's library has it */
struct DVDFileInfo {
    u8 cb[0x2C];
    volatile u32* userData; /* 0x2C */
    u32 startAddr;          /* 0x30 */
    u32 length;             /* 0x34 */
    void* adxf;             /* 0x38, the file of the ADX library */
};

void DVDReadAsyncCallBack();
void DVDReadExec();
void DVDLoadPartition();
int DVDGetSndNo(int, int);
int DVDNameToIndex(int dir, const char* name);
void DVDLoadModules();
void* DVDOpenADXFileFromNo(int dir, int no);
const char* DVDIndexToName(int dir, int no);
const char* DVDIndexToName(int id);
int DVDGetDataSize(int id);
int DVDGetDataSize(const char* name);
int DVDGetSize(int dir, int no);
int DVDGetSize(int id);
void DVDDispSerial();
int DVDNameToIDPlusNo(const char* name);

extern "C" {
int DVDFastOpen(int id, DVDFileInfo* info);
int DVDConvertPathToEntrynum(const char* path);
int DVDReadAsyncPrio(DVDFileInfo* info, u8* addr, s32 length, s32 offset, DVDCallback callback, s32 prio);
int DVDClose(DVDFileInfo* info);
int DVDGetDriveStatus();
int DVDOpenDir();
int DVDReadDir();
int DVDCloseDir();
int DVDCancelAsync(DVDFileInfo* info, DVDCallback callback);
}

#endif
