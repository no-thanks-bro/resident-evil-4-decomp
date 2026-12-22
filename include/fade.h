#ifndef FADE_H
#define FADE_H

#include "types.h"

struct _GXColor;

enum FADE_NO { FADE_NO_0 };

void FadeSet(u32, _GXColor, _GXColor, u32, u32, u32);
void FadeKillAll();
void FadeKill(FADE_NO);
void FadeInit();
void FadeControl(u32);
void HDReadDebugAlloc(const char*, void**, bool);

#endif
