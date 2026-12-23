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

extern volatile int vsync_cnt; /* pictures of the screen since the last one of the game */
extern int palger;
extern u8* pFrame_buff[2];
extern u8* pCurrent_buff;
extern float ZNEAR; /* the distances between which the picture is drawn */
extern float ZFAR;

extern "C" {
int main();
void systemVSyncPost();
}

extern const Vec vecZero;

#endif
