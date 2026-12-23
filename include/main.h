#ifndef MAIN_H
#define MAIN_H

#include "types.h"
#include "vec.h"

struct RESET_KEEP;

/* The part of the picture that is shown */
struct SCREEN {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float w; /* 0x08 */
    float h; /* 0x0C */
    u8 field_0x10[8]; /* GUESS: nothing uses these bytes; known is only that 8 of them stand behind the four */
};

enum { MAIN_OT_NUM = 5 };

void setVSyncCallback(u32);
void SetSystemVcnt(int);
int GetSystemVcnt();
int checkHardReset();
int systemResetCheck();
void systemResetCommon();

extern volatile int vsync_cnt; /* pictures of the screen since the last one of the game */
extern int palger;
extern u32 MainOt[MAIN_OT_NUM];
extern u8* pFrame_buff[2];
extern u8* pCurrent_buff;
extern float ZNEAR; /* the distances between which the picture is drawn */
extern float ZFAR;
extern float ORTHO_T; /* the edges of the flat picture */
extern float ORTHO_B;
extern float ORTHO_L;
extern float ORTHO_R;

extern SCREEN Screen;
extern RESET_KEEP* pRK;
extern char* pUser_name;

extern "C" {
int main();
void systemVSyncPost();
}

extern const Vec vecZero;

#endif
