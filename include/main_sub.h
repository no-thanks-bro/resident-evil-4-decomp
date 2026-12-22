#ifndef MAIN_SUB_H
#define MAIN_SUB_H

#include "types.h"

struct OSModuleHeader;
struct TEXHeader;

void Render_init();
void Render_before();
void Render_done();
void Render_swap();
void UpdateNearClipDist();
int Render_checkBlurPermission();
void systemVISetBlack(int);
void SetScissorState();
void SetNoScissor();
/* The part of the picture that is shown */
struct SCREEN {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float w; /* 0x08 */
    float h; /* 0x0C */
};

extern SCREEN Screen;

void ScreenGXSet();
void ScreenReSize(int, int);
void SetScreenMode();
void SecToTime(u32, u32*, u32*, u32*);
void InitGameTime();
int GetGameTime(u32*, u32*, u32*);
void SetGameTime();
void StopwatchStart();
int StopwatchStop(const char*);
void DrawTpl(u32, int, int, int, int);
void DrawTexture(TEXHeader**, short, short, short, short, short);
void DLL_Unlink(OSModuleHeader*);
void DLL_Link(OSModuleHeader*, void*);

#endif
