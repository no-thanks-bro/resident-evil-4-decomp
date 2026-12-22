#ifndef MAIN_H
#define MAIN_H

#include "types.h"

void setVSyncCallback(u32);
void SetSystemVcnt(int);
int GetSystemVcnt();
int checkHardReset();
int systemResetCheck();
void systemResetCommon();

extern "C" {
void main();
void systemVSyncPost();
}

#endif
