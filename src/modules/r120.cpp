/* Room 120: no place: plays the opening films and goes on to r100 */
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "TexRender.h"
#include "event.h"
#include "ps2sofdec.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "main_sub.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "sscrn.h"

struct R120_WORK {
    TexRenderMng* tex_render;        /* 0x00 */
    u8 field_0x04[0x46C];            /* 0x04 */
};

static R120_WORK* pWork;

void R120Event();
void Evt_R120S00_Func(Event* evt, u32);
void Evt_R120S01_Func(Event* evt, u32);
void Evt_R120S99_Func(Event* evt, u32);

void R120Init()
{
    pWork = (R120_WORK*)mem_calloc(sizeof(R120_WORK), NULL, 0, true, 13, 16);
    EvtMgr.SetFunc("evt_r120s00_func", (u32)Evt_R120S00_Func);
    EvtMgr.SetFunc("evt_r120s01_func", (u32)Evt_R120S01_Func);
    EvtMgr.SetFunc("evt_r120s99_func", (u32)Evt_R120S99_Func);
    SceExec(SCE_TASK_ANY, (void*)R120Event, NULL, 0, SCE_PRIORITY_2, NULL);
    TexRenderInit(&pWork->tex_render, 0x100, (RTX_REPTYPE)1);
}

void R120Main()
{
}

void R120Event()
{
    SceEventStart(false);
    DPF_ON(DISP_FLAG_01);
    SceSleep(1);
    if (pG->clear_cnt != 0) {
        FadeOut(1, 0);
        SubScreenOpen((SS_OPEN_FLAG)0x10, (SS_ATTR_FLAG)0);
        SceSleep(1);
    }
    SceEventEnd(0);
    SceEventStart(false);
    SCF_OFF(SCENARIO_FLAG_3B);
    systemVISetBlack(1);
    EvtMgr.EvtReadExec("event/evd/r120s99.evd", 0, 0);
    FadeOut(2, 0);
    SceSleep(1);
    if (Sofdec.isCancel() == true) {
        SCF_ON(SCENARIO_FLAG_3B);
    }
    if (!SCF_CK(SCENARIO_FLAG_3B)) {
        EvtMgr.EvtReadExec("event/evd/r120s00.evd", 0, 0);
    }
    if (!SCF_CK(SCENARIO_FLAG_3B)) {
        EvtMgr.EvtReadExec("event/evd/r120s01.evd", 0, 0);
    }
    FadeOut(2, 0);
    SceSleep(1);
    SceEventEnd(0);
    DPF_OFF(DISP_FLAG_01);
    SYS_ON(SYSTEM_FLAG_15);
    Vec pos = { -109450.0f, -515.0f, 820.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    SceAtExecRoomJump(0x100, pos, ang, 0, (DOOR_EFF_TYPE)0);
    SceExit();
}

void Evt_R120S00_Func(Event* evt, u32)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        switch (evt->cut) {
        case 0:
            if (evt->frame == 120) {
                FadeIn(2, 60);
            }
            break;
        case 8:
            if (evt->frame == 50) {
                FadeOut(2, 60);
            }
            break;
        }
        break;
    case EVT_FUNC_END:
        break;
    case EVT_FUNC_CANCEL:
        SCF_ON(SCENARIO_FLAG_3B);
        break;
    }
}

void Evt_R120S01_Func(Event* evt, u32)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        switch (evt->cut) {
        case 0:
            if (evt->frame == 0) {
                FadeIn(2, 150);
            }
            break;
        case 14:
            if (evt->frame == 370) {
                FadeOut(2, 215);
            }
            break;
        }
        break;
    case EVT_FUNC_END:
        SYS_ON(SYSTEM_FLAG_15);
        break;
    case EVT_FUNC_CANCEL:
        SCF_ON(SCENARIO_FLAG_3B);
        break;
    }
}

void Evt_R120S99_Func(Event* evt, u32)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_END:
        FadeOut(2, 0);
        break;
    case EVT_FUNC_CANCEL:
        SCF_ON(SCENARIO_FLAG_3B);
        break;
    }
}
