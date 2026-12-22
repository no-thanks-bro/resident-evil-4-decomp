#ifndef READ_H
#define READ_H

#include "types.h"

struct EMD_READ_SET {
};

struct MODULE_DAT {
};

void ReadAreaData();
void CoreDataRead();
void OptionDataRead();
void InitModule(MODULE_DAT*);
int readEm(u32, void*, u32);
void EmReadInit();
int EmReadSearch(u8, void*, u32);
int SearchEmModule(u8);
void ReadPlayerData(u8, u8);
void ReleasePlData();
void ReleaseWepData();
void ClearOldWepId();
void ReadWepData(u32, u32);
int GetDataExt(u32*, char*, u32);
int GetFnoLowCheck(EMD_READ_SET*);
void ReadMemcardData(u32, u32*);
int GetOPDataHeaderSize();
void ReadOPData(u32, u32*);

#endif
