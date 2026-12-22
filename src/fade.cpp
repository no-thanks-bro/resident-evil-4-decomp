#include "fade.h"
#include "gx.h"
#include "libc.h"
#include "main_sub.h"
#include "ps2otw.h"
#include "include_asm.h"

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

FADE_WORK Fade[4];

void draw(void* data);
static int readDebugAlloc(const char* name, void** buff, int mode, bool wait);

void FadeSet(u32 no, _GXColor from, _GXColor to, u32 time, u32 z, u32 mode)
{
    FADE_WORK* f = &Fade[no];

    f->flag = (int)mode < 0 ? FADE_ON : FADE_ON | FADE_HOLD;
    if (mode & 1) {
        f->flag |= FADE_BEHIND;
    }
    if (mode & 2) {
        f->wait = 2;
    } else {
        f->wait = 0;
    }
    f->field_0x22 = 0;
    f->from = from;
    f->to = to;
    f->time = time;
    f->count = 0;
    f->z = z;
    f->now = f->from;
}

void FadeKillAll()
{
    for (u32 i = 0; i < 4; i++) {
        FadeKill((FADE_NO)i);
    }
}

void FadeKill(FADE_NO no)
{
    Fade[no].flag = 0;
}

void FadeInit()
{
    FADE_WORK* f = Fade;

    memset(f, 0, sizeof(Fade));
    for (int i = 0; i < 4; i++, f++) {
        f->z = 0.0f;
    }
}

void FadeControl(u32 behind)
{
    for (int i = 0; i < 4; i++) {
        FADE_WORK* f = &Fade[i];

        if (!behind) {
            if (f->flag & FADE_BEHIND) {
                continue;
            }
        } else {
            if (!(f->flag & FADE_BEHIND)) {
                continue;
            }
        }
        if (f->flag & FADE_ON) {
            if (f->count < f->time) {
                f->now.r = (f->from.r * (f->time - f->count) + f->to.r * f->count) / f->time;
                f->now.g = (f->from.g * (f->time - f->count) + f->to.g * f->count) / f->time;
                f->now.b = (f->from.b * (f->time - f->count) + f->to.b * f->count) / f->time;
                f->now.a = (f->from.a * (f->time - f->count) + f->to.a * f->count) / f->time;
                if (f->wait > 0) {
                    f->wait--;
                } else {
                    f->count++;
                }
            } else {
                f->now = f->to;
                if (f->flag & FADE_HOLD) {
                    f->flag &= ~FADE_ON;
                } else {
                    f->flag = 0;
                }
            }
        }
        if (f->flag & (FADE_ON | FADE_HOLD)) {
            OTW otw;
            if (behind) {
                otw.Append(f, draw, (OT_TYPE)0xF, 3);
            } else {
                otw.Append(f, draw, (OT_TYPE)0xF, 1);
            }
        }
    }
}

INCLUDE_ASM(draw__FPv);

int HDReadDebugAlloc(const char* name, void** buff, bool wait)
{
    return readDebugAlloc(name, buff, 1, wait);
}

/* The files of the developers' hard disk are not there any more. */
static int readDebugAlloc(const char*, void**, int, bool)
{
    return 0;
}
