/* A colour that covers the whole picture and turns into another one. */
#include "fade_white.h"
#include "gx.h"
#include "libc.h"
#include "libdma.h"
#include "libgraph.h"
#include "main_sub.h"
#include "new.h"
#include "ps2os.h"
#include "ps2otw.h"
#include "vu0packet.h"

FADE_WORK Fade[4];

static void draw(void* data);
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

/* The place where the next tag goes. FAKE: a plain pointer gets another register. */
struct TAG_PTR {
    u64* p;
};

static inline void setFlag(u32& flag, u32 value)
{
    flag = value;
}

/* A square over the whole picture in the colour of the fade, in stripes of 64 pixels. */
static void draw(void* data)
{
    FADE_WORK* f = (FADE_WORK*)data;
    OTW otw;
    u32 alpha;
    u32 on;
    _GXColor color = f->now;

    color.a >>= 1;
    if (color.a > 0x80) {
        color.a = 0x80;
    }
    /* FAKE: the game has no code of a test, only the second packet. That one stood here is seen from the registers and the order;
       what it asked for and its first arm are made up after PUT_FRAME of the effects (esp_sub), which has these two packets. */
    setFlag(alpha, 0);
    setFlag(on, 0);
    otw.Open();

    u64* dma_tag = BeginTag(&otw);
    u64* gif_tag = BeginTag(&otw);
    if (alpha && on) {
        StoreQuad(&otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0), SCE_GS_FRAME_2);
    } else {
        StoreQuad(&otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_2);
    }
    StoreQuad(&otw, SCE_GS_SET_ZBUF(0xE0, 0x31, 1), SCE_GS_ZBUF_2);
    StoreQuad(&otw, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_2);
    StoreQuad(&otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
    StoreQuad(&otw, SCE_GS_SET_RGBAQ(color.r, color.g, color.b, color.a, 0x3F800000), SCE_GS_RGBAQ);
    StoreQuad(&otw, SCE_GS_SET_PRIM(6, 0, 0, 0, 1, 0, 1, 1, 0), SCE_GS_PRIM);
    for (u32 i = 0; i < 8; i++) {
        StoreQuad(&otw, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, 447), SCE_GS_SCISSOR_2);
        StoreQuad(&otw, SCE_GS_SET_XYZ(0x700 << 4, 0x720 << 4, 0xFFFFFF), SCE_GS_XYZ3);
        StoreQuad(&otw, SCE_GS_SET_XYZ(0x900 << 4, 0x8E0 << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }

    u32 num = ((u32)otw.vif1_ptr - (u32)gif_tag) >> 4;
    u32 eop = 1;
    TAG_PTR next;
    next.p = gif_tag;
    AddQuad(next.p, SCE_GIF_SET_TAG(num - 1, eop, 0, 0, 0, 1), 0xE);
    next.p = dma_tag;
    AddTag(next.p, DMA_TAG(num, 1), VIF_FLUSHE, VIF_DIRECT(num));
    otw.Close();
    SetScissorState();
}

int HDReadDebugAlloc(const char* name, void** buff, bool wait)
{
    return readDebugAlloc(name, buff, 1, wait);
}

/* The files of the developers' hard disk are not there any more. */
static int readDebugAlloc(const char*, void**, int, bool)
{
    return 0;
}

/* Writing to the hard disk is gone too. GUESS: the game removed this function; known are only its text, that its stack frame has 0x10 bytes and that its number of instructions is odd. */
int HDWriteDebug(const char*, void*, u32)
{
    OSReport("not write...\n");
    return 0;
}
