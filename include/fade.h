#ifndef FADE_H
#define FADE_H

#include "types.h"
#include "gx.h"

enum FADE_NO { FADE_NO_0, FADE_NO_1, FADE_NO_2 };

enum {
    FADE_ON = 0x1,
    FADE_HOLD = 0x2,   /* stays at its last colour */
    FADE_BEHIND = 0x4  /* drawn before the menus */
};

/* A colour over the whole picture that turns into another one */
struct FADE_WORK {
    _GXColor from;
    _GXColor to;   /* 0x04 */
    _GXColor now;  /* 0x08 */
    u8 field_0x0c[0xC];
    float z;       /* 0x18 */
    u32 field_0x1c;
    u16 flag;      /* 0x20 */
    u16 field_0x22;
    u32 time;      /* 0x24 */
    u32 count;     /* 0x28 */
    int wait;      /* 0x2C: frames before it starts */
};

extern FADE_WORK Fade[4];

void FadeSet(u32, _GXColor, _GXColor, u32, u32, u32);
void FadeKillAll();
void FadeKill(FADE_NO);
void FadeInit();
void FadeControl(u32);
int HDReadDebugAlloc(const char*, void**, bool);

/* 1 while a fade runs. */
inline int FadeCheck(u32 no) { return Fade[no].flag & 1; }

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
