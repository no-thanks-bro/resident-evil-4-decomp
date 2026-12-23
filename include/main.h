#ifndef MAIN_H
#define MAIN_H

#include "types.h"
#include "vec.h"

void setVSyncCallback(u32);
void SetSystemVcnt(int);
int GetSystemVcnt();
int checkHardReset();
int systemResetCheck();
void systemResetCommon();

extern u8* pFrame_buff[2];
extern float ZNEAR; /* the distances between which the picture is drawn */
extern float ZFAR;

extern "C" {
void main();
void systemVSyncPost();
}

extern const Vec vecZero;

#endif
