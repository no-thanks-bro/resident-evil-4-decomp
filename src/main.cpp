#include "main.h"
#include "CseApi.h"
#include "EtcModel.h"
#include "TexRender.h"
#include "camera.h"
#include "card.h"
#include "cinesco.h"
#include "cloth.h"
#include "cockpit.h"
#include "cri_adx.h"
#include "cri_mw.h"
#include "ctrl.h"
#include "datactrl.h"
#include "debug.h"
#include "dvd.h"
#include "eectrl.h"
#include "eekernel.h"
#include "eeregs.h"
#include "eff_sys.h"
#include "em.h"
#include "espgen.h"
#include "event.h"
#include "fade.h"
#include "filter.h"
#include "geometry.h"
#include "global.h"
#include "id_sys.h"
#include "id_tex.h"
#include "include_asm.h"
#include "item_model.h"
#include "libc.h"
#include "libdma.h"
#include "libgpu.h"
#include "libgraph.h"
#include "light.h"
#include "main_mem.h"
#include "main_sub.h"
#include "mes.h"
#include "obj.h"
#include "pad.h"
#include "ps2_dealtim2.h"
#include "ps2global.h"
#include "ps2gx.h"
#include "ps2os.h"
#include "ps2otw.h"
#include "ps2pad.h"
#include "ps2scheduler.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "ps2vi.h"
#include "ps2vif1.h"
#include "read.h"
#include "rnd.h"
#include "roomdata.h"
#include "sscrn.h"
#include "title.h"
#include "trans.h"
#include "trans_light.h"
#include "view.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/main.cpp"

enum { MAIN_OT_NUM = 5 };

extern int DISP_ID;       /* the picture that is shown, 0 or 1 */
extern int DISP_SWAP_REQ; /* the other one is ready */
extern u32 ps2_normal_math_vu0_func[];

GLOBAL_WORK Global;
SYSTEM_SAVE SystemSave;
JOY Joy[4];
KEY_WORK Key;

GLOBAL_WORK* pG = &Global;
SYSTEM_SAVE* pSys = &SystemSave;
volatile int vsync_cnt = 0;
char RK_head_check[16] = { 0 };
int palger = 0;
static int timer_handler = -1;
static u8 reset_button = 0;
static u8 reset_count = 0;

u32 MainOt[MAIN_OT_NUM];
u8* pFrame_buff[2];
u8* pCurrent_buff;
float ZNEAR;
float ZFAR;
float ORTHO_T;
float ORTHO_B;
float ORTHO_L;
float ORTHO_R;
SCREEN Screen;
RESET_KEEP* pRK;
char* pUser_name;
static s8 system_vcnt;

static int vsyncCallback(int);
static int vsyncSwapCallback(int);
static int timerCallback(int);
void systemInit();
void systemStart();
static void screenInit();
static void globalInit();
static void resetPrepare();
static void systemReset();
static void languageInit();

INCLUDE_ASM(main);

void systemVSyncPost()
{
    mwPlySwitchToIdle();
    if (GetSystemVcnt() > vsync_cnt) {
        mwPlySwitchToIdle();
    }
    vsync_cnt = 0;
}

static int vsyncCallback(int)
{
    ps2gl.put_disp_env(&ps2gl.disp[0]);
    ps2gl.start_vif1_dma();
    vsync_cnt++;
    ADXM_ExecVint(0);
    CseExecServer();
    ExitHandler();
    return 1;
}

static int vsyncSwapCallback(int)
{
    if (DISP_SWAP_REQ) {
        DISP_SWAP_REQ = 0;
        DISP_ID ^= 1;
    }
    ps2gl.put_disp_env_no(DISP_ID & 1);
    ExitHandler();
    return 1;
}

static int timerCallback(int)
{
    *T0_MODE = (*T0_MODE & 0xFFFF) | 0xC00;
    ps2gl.start_vif1_dma();
    vsync_cnt++;
    ADXM_ExecVint(0);
    CseExecServer();
    ExitHandler();
    return 1;
}

/* mode 0: the work of a picture is done at its end; else a little later, called by a timer */
void setVSyncCallback(u32 mode)
{
    if (mode == 0) {
        DIntr();
        *T0_MODE = 0;
        DisableIntc(INTC_TIM0);
        EIntr();
        if (timer_handler != -1) {
            timer_handler = RemoveIntcHandler(INTC_TIM0, timer_handler);
        }
        sceGsSyncVCallback(vsyncCallback);
    } else {
        sceGsSyncVCallback(vsyncSwapCallback);
        timer_handler = AddIntcHandler(INTC_TIM0, timerCallback, 0);
        DIntr();
        *T0_COUNT = 0;
        *T0_COMP = 0x258A;
        *T0_MODE = 0xDC2;
        EnableIntc(INTC_TIM0);
        EIntr();
    }
}

void systemInit()
{
    memset(pG, 0, sizeof(GLOBAL_WORK));
    SYS_OFF(SYSTEM_FLAG_1E);
    OSInit();
    OTW::Init();
    languageInit();
    RomFontSetting();
    pG->field_0x00 = 0;
    OSInitAlarm();
    VIInit();
    systemVISetBlack(1);
    LCEnable();
    VIWaitForRetrace();
    setVSyncCallback(0);
    Dvd.Init();
    CardInit();
    SystemMemInit();
    SYS_OFF(SYSTEM_FLAG_1E);
    pRK->wide_off = 1;
    TaskSchedulerInit();
    screenInit();
    Render_init();
    TaskExec(1, (void*)CardFirstCheck, NULL);
    LightSetInit();
    RndInit(0xD37);
    OTW::OtReset();
    SndInit();
    SofdecInit();
    IdSys.gameInit(160);
    IdTexGameInit();
    SndCseInit();
    cMes.init();
}

/* What is done at the start and after each reset */
void systemStart()
{
    PadInit();
    memset(&pG->r_no, 0, sizeof(GLOBAL_WORK) - 0x18);
    MemReplaceHeap(0, 1);
    MemSetCurrentHeap(1);
    globalInit();
    OTW::OtReset();
    FadeInit();
    CinescoInit();
    IdSys.roomInit();
    Bg_color_setting(true);
    cMes.DeleteAll();
    DC.init();
    EmMgr.roomInit();
    ObjMgr.roomInit();
    ScrMgr.roomInit();
    LightMgr.init(NULL);
    EspInit();
    EspgenInit();
    CtrlMgr.roomInit();
    FilterInit();
    ClothInit();
    Cckpt.gameInit();
    RoomData.init();
    TexRenderMgrInit();
    ItemModelInit();
    EtcModelInit();
    EvtMgr.init();
    CameraGameInit();
    View.gameInit(&pG->camera);
    SndInit2();
    if (PS2VIF1::pre == MPGSETTING_KEEP) {
        PS2VIF1::VIF1Vu1SetMpg((MPGTYPE)13, MPGSETTING_BACK);
    }
    bio4_GXSetCopyClear(g_sysBgColor, 0xFFFFFF);
    GXCopyDisp(pCurrent_buff, true);
}

static void screenInit()
{
    RENDER_MODE* mode = &Rmode;

    ZNEAR = 100.0f;
    ZFAR = 1000000.0f;
    ORTHO_T = 240.0f;
    ORTHO_B = -240.0f;
    ORTHO_L = -320.0f;
    ORTHO_R = 320.0f;
    SetSystemVcnt(2);
    Screen.x = 0.0f;
    Screen.y = 0.0f;
    Screen.w = mode->fb_width;
    Screen.h = mode->efb_height;
    pSys->field_0x0a = 0x40;
}

static void globalInit()
{
    screenInit();
    pG->field_0xb3b8 = 1;
    pG->field_0xb3b8 = 0;
    pG->field_0xb3b9 = -1;
    pG->room_no = 0x120;
    pG->next_room_no = pG->room_no;
    pG->field_0x7eea = 0;
    pG->field_0x7ec5 = 5;
    pSys->field_0x0a = 0x40;
    pG->field_0x7eed = 0;
    pG->field_0x7eeb = 0;
    pUser_name = (char*)mem_calloc(0x40, NULL, 0, true, 13, 16);
    pG->field_0x7ec9 = pSys->field_0x08;
    pSys->field_0x00 |= 0x8000000;
}

/* The game runs at 60 / no pictures a second. */
void SetSystemVcnt(int no)
{
    if (no > 0) {
        system_vcnt = no;
    } else {
        system_vcnt = 1;
    }
}

int GetSystemVcnt()
{
    return system_vcnt;
}

int checkHardReset()
{
    if (reset_button == 0) {
        if (OSGetResetButtonState() == true) {
            reset_button = 1;
        }
    } else {
        if (!OSGetResetButtonState()) {
            reset_button = 0;
            SYS_ON(SYSTEM_FLAG_10);
        }
    }
    if (SYS_CK(SYSTEM_FLAG_10) && !SYS_CK(SYSTEM_FLAG_16)) {
        resetPrepare();
        PADRecalibrate(0xF0000000);
        OSResetSystem(0, 0, false);
        SYS_OFF(SYSTEM_FLAG_10);
        SYS_ON(SYSTEM_FLAG_05);
        return 1;
    }
    return 0;
}

/* Returns 1 when everything begins again from the title. */
int systemResetCheck()
{
    if (!CheckMainThread()) {
        return 0;
    }
    if (!CardCheckDone()) {
        return 0;
    }
    if (STA_CK(STATUS_FLAG_50) && pRK->field_0x17 == 0) {
        return 0;
    }
    if ((Joy[0].on & 0x1070) == 0x1070) {
        reset_count += GetSystemVcnt();
        if (reset_count > 30) {
            if (pG->field_0x00 == 1) {
                SYS_ON(SYSTEM_FLAG_05);
            } else {
                SYS_ON(SYSTEM_FLAG_05);
            }
        }
    } else {
        reset_count = 0;
    }
    checkHardReset();
    if (SYS_CK(SYSTEM_FLAG_10)) {
        return 0;
    }
    if (SYS_CK(SYSTEM_FLAG_05) && !SYS_CK(SYSTEM_FLAG_16)) {
        reset_count = 0;
        Joy[0].on = 0;
        systemReset();
        return 1;
    }
    return 0;
}

void systemResetCommon()
{
    if (strcmp(RK_head_check, "_reset_keep_") != 0) {
        return;
    }
    pRK->field_0x18 = pSys->field_0x00;
    pRK->field_0x14 = pSys->field_0x08;
    pRK->field_0x15 = pSys->field_0x09;
    pRK->field_0x16 = pG->field_0x7ec9;
    pRK->field_0x20 = pSys->field_0x04[0];
    pRK->system_flag[0] = pG->system_flag[0];
    pRK->field_0x13 = pSys->field_0x0a;
    for (int i = 0; i < 4; i++) {
        pRK->merc_point[i] = pSys->merc_point[i];
    }
    for (int i = 0; i < 2; i++) {
        pRK->merc_flag[i] = pSys->merc_flag[i];
    }
    pRK->field_0x3d = pSys->field_0x0c;
    pRK->valid = 1;
}

static void resetPrepare()
{
    systemVISetBlack(1);
    VIFlush();
    VIWaitForRetrace();
    systemResetCommon();
}

static void systemReset()
{
    MemSetCurrentHeap(0);
    systemVISetBlack(1);
    VIFlush();
    VIWaitForRetrace();
    GXDrawDone();
    pG->disp_flag[0] = 0xFFFFFFFF;
    SYS_ON(SYSTEM_FLAG_0B);
    OTW::OtReset();
    Render_before();
    Render_done();
    Render_swap();
    Render_before();
    Render_done();
    Render_swap();
    SubScreenExitCore(&SubScreenWk);
    MemSetCurrentHeap(0);
    Dvd.ReadCancelAll();
    Aram.DmaCancelAll();
    Sofdec.ResetPlayCancel();
    TaskAllClear();
    EmReadInit();
    ReleasePlData();
    ReleaseWepData();
    RoomData.stopRelData();
    SubScreenReleaseDll();
    ResetDebugAlloc();
    g_filter.free();
    for (int i = 0; i < 13; i++) {
        OSDestroyHeap2(i);
    }
    MemClearAllHeap();
    SndSystemReset();
    systemResetCommon();
    RomFontSetting();
    pG->field_0x10 = 0;
    temp_mem_reset();
    CardReset();
}

static void languageInit()
{
    pSys->field_0x08 = 1;
    pSys->field_0x09 = pSys->field_0x08;
    pG->field_0x7ec9 = pSys->field_0x08;
}
