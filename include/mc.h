#ifndef MC_H
#define MC_H

#include "types.h"

void mcInitialize();
void mcExecute();
int mcGetStatus();
int mcGetFolderCluster(int);
int mcGetFreeSize(int);
void mcInitSystem();
void mcSetCurrentFolder(int, char*);
int mcSetFileInfo(int, int, char*, int, int);
int mcSetFileWorkArea(int, int, u8*);
int mcIsExistCard(int);
int mcIsExistFreeSpace(int);
int mcIsExistSaveFile(int);
int mcIsInvalidSaveData(int);
int mcIsNewCard(int);
int mcIsFormat(int);
int mcIsExistFile(int, int);
int mcIsInvalidFile(int, int);
int mcRequestFirstCheck();
int mcRequestSave(int, int, u8*, int);
int mcRequestLoad(int, int, u8*, int);
int mcGetSaveTime(int, int);
void mcSetSaveMode(int);
void mcSetSaveBuff(int, u8*);
int mcCardCheck(int);

#endif
