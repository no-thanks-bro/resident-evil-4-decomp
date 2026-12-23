#include "noname.h"
#include "flag_rsf.h"
#include "TexRender.h"
#include "event.h"
#include "global.h"
#include "main_mem.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_sys.h"

/* What the game remembers of this room. */
enum R325_SAVE_FLAG {
    RSF_EVENT_DONE = 0,
};

struct R325_WORK {
    TexRenderMng* tex_render[2];     /* 0x00 */
    u8 field_0x08[0x104];            /* 0x08 */
};

static R325_WORK* pWork;

void R325EventS00();
void Evt_R325S00_Func(Event* evt, u32 arg);

void R325Init()
{
    pWork = (R325_WORK*)mem_calloc(sizeof(R325_WORK), NULL, 0, true, 13, 16);
    EvtMgr.SetFunc("evt_r325s00_func", (u32)Evt_R325S00_Func);
    EvtMgr.SetFunc("evt_r325s99_func", (u32)Evt_R325S00_Func);
    if (!RSF_CK(pG->room_no, RSF_EVENT_DONE)) {
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)R325EventS00, NULL, 1);
    }
    TexRenderInit(&pWork->tex_render[0], 0xE0, (RTX_REPTYPE)2);
    TexRenderInit(&pWork->tex_render[1], 0xE0, (RTX_REPTYPE)2);
}

void R325Main()
{
}

void R325EventS00()
{
    if (RSF_CK(pG->room_no, RSF_EVENT_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_EVENT_DONE);
    SceAtSetEnable(3, false);
    EvtMgr.EvtReadExec("event/evd/r325s00.evd", 0, 0);
    EvtMgr.EvtPosSet(12050.1f, 2541.71f, 2553.46f, -1.52009f);
    SceExit();
}

void Evt_R325S00_Func(Event* evt, u32 arg)
{
}
