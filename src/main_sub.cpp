#include "main_sub.h"
#include "camera.h"
#include "eekernel.h"
#include "examine.h"
#include "filter09.h"
#include "filter0c.h"
#include "global.h"
#include "include_asm.h"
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

INCLUDE_ASM(UpdateNearClipDist__Fv);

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

INCLUDE_ASM(DrawTexture__FPP9TEXHeadersssss);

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
