#ifndef MAIN_H
#define MAIN_H

#include "types.h"

/* The size of the picture that is drawn */
struct SCREEN {
    float field_0x00;
    float field_0x04;
    float width;  /* 0x8 */
    float height; /* 0xC */
    /* size 0x30 or less */
};

extern SCREEN Screen;

void setVSyncCallback(u32);
void SetSystemVcnt(int);
int GetSystemVcnt();
int checkHardReset();
int systemResetCheck();
void systemResetCommon();

extern float ZNEAR; /* the distances between which the picture is drawn */
extern float ZFAR;

extern "C" {
void main();
void systemVSyncPost();
}

#endif
