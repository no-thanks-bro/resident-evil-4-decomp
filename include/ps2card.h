#ifndef PS2CARD_H
#define PS2CARD_H

#include "types.h"

int CARDIsFormat();
void CARDIconAlloc();
void CARDIconFree();
int CARDGetGameIconSize();
void CARDSetComment(char*);
int CARDIsNew();
int CARDIsExist();

extern "C" {
void CARDInit();
void CARDProbeEx();
void CARDGetStatus();
void CARDSetStatusAsync();
void CARDGetResultCode();
void CARDMountAsync();
void CARDUnmount();
void CARDCheckAsync();
void CARDFreeBlocks();
void CARDOpen();
void CARDClose();
void CARDReadAsync();
void CARDWriteAsync();
}

#endif
