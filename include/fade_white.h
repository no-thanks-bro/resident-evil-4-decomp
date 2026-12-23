#ifndef FADE_WHITE_H
#define FADE_WHITE_H

#include "fade.h"

/* The picture goes to white. */
inline void FadeOutWhite(u32 no, u32 time)
{
    FadeSet(no, (_GXColor){ 0, 0, 0, 0 }, (_GXColor){ 0xFF, 0xFF, 0xFF, 0xFF }, time, 0, 0);
}

#endif
