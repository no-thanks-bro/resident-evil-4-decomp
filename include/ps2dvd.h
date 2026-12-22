#ifndef PS2DVD_H
#define PS2DVD_H

#include "types.h"

void DVDReadAsyncCallBack();
void DVDReadExec();
void DVDLoadPartition();
int DVDGetSndNo(int, int);
int DVDNameToIndex(int, const char*);
void DVDLoadModules();
int DVDOpenADXFileFromNo(int, int);
int DVDIndexToName(int, int);
int DVDIndexToName(int);
int DVDGetDataSize(int);
int DVDGetDataSize(const char*);
int DVDGetSize(int, int);
int DVDGetSize(int);
void DVDDispSerial();
int DVDNameToIDPlusNo(const char*);

extern "C" {
void DVDFastOpen();
void DVDConvertPathToEntrynum();
void DVDReadAsyncPrio();
void DVDClose();
void DVDGetDriveStatus();
void DVDOpenDir();
void DVDReadDir();
void DVDCloseDir();
void DVDCancelAsync();
}

#endif
