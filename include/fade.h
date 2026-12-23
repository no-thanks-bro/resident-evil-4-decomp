#ifndef FADE_H
#define FADE_H

#include "types.h"
#include "gx.h"

enum FADE_NO { FADE_NO_0 };

void FadeSet(u32, _GXColor, _GXColor, u32, u32, u32);
void FadeKillAll();
void FadeKill(FADE_NO);
void FadeInit();
void FadeControl(u32);
int HDReadDebugAlloc(const char*, void**, bool);

/* The picture goes to black. */
inline void FadeOut(u32 no, u32 time)
{
    FadeSet(no, (_GXColor){ 0, 0, 0, 0 }, (_GXColor){ 0, 0, 0, 0xFF }, time, 0, 0);
}

/* The picture comes out of the black. */
inline void FadeIn(u32 no, u32 time)
{
    FadeSet(no, (_GXColor){ 0, 0, 0, 0xFF }, (_GXColor){ 0, 0, 0, 0 }, time, 0, 0x80000000);
}

#endif
