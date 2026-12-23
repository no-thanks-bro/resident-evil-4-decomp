/* The state of the picture for a frame, the screen mode, and the time that was played. */
#include "main_sub.h"
#include "camera.h"
#include "eekernel.h"
#include "examine.h"
#include "filter09.h"
#include "filter0c.h"
#include "global.h"
#include "libgraph.h"
#include "light.h"
#include "main.h"
#include "new.h"
#include "ps2_dealtim2.h"
#include "ps2global.h"
#include "ps2gx.h"
#include "ps2mtx.h"
#include "ps2os.h"
#include "ps2otw.h"
#include "ps2trans.h"
#include "ps2vi.h"
#include "vu0packet.h"

enum {
    FRAME_BUFF_SIZE = 0x8C000,
    GAME_TIME_MAX = 359999 /* 99:59:59 */
};

RENDER_MODE Rmode;

static u32 startSec;
static u32 startUsec;

void Render_init()
{
}

void Render_before()
{
    ps2gl.watch_dog();
}

void Render_done()
{
    CAMERA camera;

    CameraCurrentProjection();
    OTW::ExecOt((OT_TYPE)0x0);
    OTW::ExecOt((OT_TYPE)0x1);
    OTW::ExecOt((OT_TYPE)0x2);
    OTW::ExecOt((OT_TYPE)0x3);
    OTW::ExecOt((OT_TYPE)0x4);
    OTW::ExecOt((OT_TYPE)0x5);
    OTW::ExecOt((OT_TYPE)0x6);
    OTW::ExecOt((OT_TYPE)0x7);
    OTW::ExecOt((OT_TYPE)0x8);
    OTW::ExecOt((OT_TYPE)0x9);
    OTW::ExecOt((OT_TYPE)0xA);
    if (!DPF_CK(DISP_FLAG_0B)) {
        if (FogStatus() == 1) {
            FILTER0C::Render(NULL);
        }
    }
    OTW::ExecOt((OT_TYPE)0xB);
    OTW::ExecOt((OT_TYPE)0xC);
    STA_OFF(STATUS_FLAG_63);
    SetScissorState();
    OTW::ExecOt((OT_TYPE)0xD);
    camera = pG->camera;
    pG->camera = itemCamera;
    UpdateMtx();
    OTW::ExecOt((OT_TYPE)0xE);
    pG->camera = camera;
    UpdateMtx();
    OTW::ExecOt((OT_TYPE)0xF);
    if (Filter09GetbUse() == 1) {
        FILTER09::Render(NULL);
    }
}

void Render_swap()
{
    OTW::Render();
}

void UpdateNearClipDist()
{
    if (STA_CK(STATUS_FLAG_33)) {
        ZNEAR = ZNEAR; /* FAKE: some statement stood here that leaves no code; pG is loaded again because of it */
    } else {
        ZNEAR = 100.0f;
    }
    STA_OFF(STATUS_FLAG_33);
}

int Render_checkBlurPermission()
{
    if (pG->r_no == 3 || pG->r_no == 4 || pG->r_no == 6) {
        return 1;
    }
    return 0;
}

void systemVISetBlack(int black)
{
    if (black == 1) {
        VISetBlack(1);
        SYS_ON(SYSTEM_FLAG_0D);
    } else {
        VISetBlack(0);
        SYS_OFF(SYSTEM_FLAG_0D);
    }
}

void SetScissorState()
{
    SetNoScissor();
}

void SetNoScissor()
{
    GXSetScissor((u32)Screen.x, (u32)Screen.y, (u32)Screen.w, (u32)Screen.h);
}

void ScreenGXSet()
{
    GXSetViewport(Screen.x, Screen.y, Screen.w, Screen.h, 0.0f, 1.0f);
    SetScissorState();
}

void ScreenReSize(int w, int h)
{
    Mtx m;

    Rmode.fb_width = w;
    Rmode.efb_height = h;
    Screen.w = Rmode.fb_width;
    Screen.h = Rmode.efb_height;
    DCFlushRange(pFrame_buff[0], FRAME_BUFF_SIZE);
    DCFlushRange(pFrame_buff[1], FRAME_BUFF_SIZE);
    VIConfigure(&Rmode);
    VIFlush();
    ScreenGXSet();
    SetScreenMode();
    C_MTXOrtho(m, 0.0f, 448.0f, 0.0f, Rmode.fb_width, 0.0f, -10000.0f);
    GXSetProjection(m, 1);
}

void SetScreenMode()
{
    GXSetDispCopyYScale((float)Rmode.xfb_height / (float)Rmode.efb_height);
    GXSetDispCopySrc(0, 0, Rmode.fb_width, Rmode.efb_height);
    GXSetDispCopyDst(Rmode.fb_width, Rmode.xfb_height);
}

void SecToTime(u32 time, u32* hour, u32* min, u32* sec)
{
    u32 h = time / 3600;

    if (hour) {
        *hour = h;
    }
    if (min) {
        *min = (time - h * 3600) / 60;
    }
    if (sec) {
        *sec = time % 60;
    }
}

void InitGameTime()
{
    pG->start_time = (int)OSGetTime();
}

int GetGameTime(u32* hour, u32* min, u32* sec)
{
    u32 time = (int)OSGetTime() - pG->start_time + pG->game_time;

    if (time > GAME_TIME_MAX) {
        time = GAME_TIME_MAX;
    }
    SecToTime(time, hour, min, sec);
    return time;
}

void SetGameTime()
{
    pG->game_time += (int)OSGetTime() - pG->start_time;
    pG->start_time = (int)OSGetTime();
    if (pG->game_time > GAME_TIME_MAX) {
        pG->game_time = GAME_TIME_MAX;
    }
}

void StopwatchStart()
{
    TimerBusClock2USec(GetTimerSystemTime(), &startSec, &startUsec);
}

int StopwatchStop(const char* name)
{
    u32 sec;
    u32 usec;

    TimerBusClock2USec(GetTimerSystemTime(), &sec, &usec);
    return (sec - startSec) * 1000000 + usec - startUsec;
}

/* GUESS: nothing that is left reads these numbers; known are only their values. */
static int warning_state[6] = { 0, 0, 8, 0, 8, 0 };

/* GUESS: the game removed this function; known are only its two texts, the size of a stack frame here and that
   its number of instructions is odd. */
void ReportWarning(int level, int no)
{
    OSReport("Level %d, Warning %03d\n", level, no);
    OSReport("");
    warning_state[0] = level;
    warning_state[1] = no;
}

/* GUESS: the game removed this function; known are only the values of the two tables. The first one looks like the
   weights of the lines when the picture is copied. */
int LineWeight(int no)
{
    static const u8 weight[7] = { 8, 8, 10, 12, 10, 8, 8 };
    static const u8 order[7] = { 5, 1, 3, 0, 4, 2, 6 };

    return weight[no] * order[no];
}

void DrawTpl(u32 tpl, int x, int y, int w, int h)
{
    TEXPalette* palette = (TEXPalette*)tpl;

    if (IsValidAdr(tpl)) {
        PS2TEX::Assign(palette);
        if (palette) {
            TEXHeader* header = palette->header;
            DrawTexture(&header, x, y, 1, w, h);
        }
    }
}

void DrawTexture(TEXHeader** header, short x, short y, short z, short w, short h)
{
    OTW otw;

    otw.Open();
    PS2TEX::BuildTex(*header, &otw, 1);
    u32 nop = 0;
    AppendQuadZero(&otw, ((u64)(PS2VIF1::gs_setting & 0x0FFFFFFF) << 32) | 0x50000000, 0);
    AppendQuad(&otw, DMA_CNT(3), nop, VIF_DIRECT(3));
    AppendGifTag(&otw, 2, 1, 0xE);
    AppendQuad(&otw, SCE_GS_SET_ZBUF(0xE0, 0x31, 0), SCE_GS_ZBUF_1);
    AppendQuad(&otw, (*header)->tex0, SCE_GS_TEX0_1);
    int sx = x + 0x700;
    int x0 = sx << 4;
    int y0 = (int)((y - 0xE0) * 16.0f * (4.0f / 3.0f)) + 0x8000;
    int x1 = (sx + w) << 4;
    int y1 = (int)((y - 0xE0 + h) * 16.0f * (4.0f / 3.0f)) + 0x8000;
    if ((*header)->flag & 1) {
        AppendQuad(&otw, DMA_CNT(14), nop, VIF_DIRECT(14));
        AppendGifTag(&otw, 13, 1, 0xE);
        AppendQuad(&otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
        AppendQuad(&otw, SCE_GS_SET_ALPHA(0, 1, 2, 1, 0x80), SCE_GS_ALPHA_1);
        AppendQuadZero(&otw, SCE_GS_SET_PRIM(5, 0, 1, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);
        AppendQuad(&otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
        AppendQuad(&otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);
        AppendST(&otw, 0.0f, 0.0f);
        AppendQuad(&otw, SCE_GS_SET_XYZ(x0, y0, 0xFFFFFF - z), SCE_GS_XYZ3);
        AppendST(&otw, 0.0f, 1.0f);
        AppendQuad(&otw, SCE_GS_SET_XYZ(x1, y0, 0xFFFFFF - z), SCE_GS_XYZ3);
        AppendST(&otw, 1.0f, 1.0f);
        AppendQuad(&otw, SCE_GS_SET_XYZ(x1, y1, 0xFFFFFF - z), SCE_GS_XYZ2);
        AppendST(&otw, 1.0f, 0.0f);
        AppendQuad(&otw, SCE_GS_SET_XYZ(x0, y1, 0xFFFFFF - z), SCE_GS_XYZ2);
    } else {
        AppendQuad(&otw, DMA_CNT(10), nop, VIF_DIRECT(10));
        AppendGifTag(&otw, 9, 1, 0xE);
        AppendQuad(&otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
        AppendQuad(&otw, SCE_GS_SET_ALPHA(0, 1, 2, 1, 0x80), SCE_GS_ALPHA_1);
        AppendQuadZero(&otw, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);
        AppendQuad(&otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
        AppendQuad(&otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);
        AppendST(&otw, 0.0f, 0.0f);
        AppendQuad(&otw, SCE_GS_SET_XYZ(x0, y0, 0xFFFFFF - z), SCE_GS_XYZ3);
        AppendST(&otw, 1.0f, 1.0f);
        AppendQuad(&otw, SCE_GS_SET_XYZ(x1, y1, 0xFFFFFF - z), SCE_GS_XYZ2);
    }
    otw.Close();
}

void DLL_Unlink(OSModuleHeader* module)
{
    if (module->epilog) {
        ((void (*)())module->epilog)();
    }
    OSUnlink(module);
}

void DLL_Link(OSModuleHeader* module, void* bss)
{
    OSLink(module, bss);
}
