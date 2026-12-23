#include "flag_rsf.h"
#include "EtcModel.h"
#include "TexRender.h"
#include "em_door.h"
#include "event.h"
#include "global.h"
#include "main_mem.h"
#include "ps2snd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_sys.h"

/* What the game remembers of this room. */
enum R51A_SAVE_FLAG {
    RSF_EVENT_DONE = 0,
};

struct R51A_WORK {
    TexRenderMng* tex_render[2];     /* 0x00 */
    u8 field_0x08[0x104];            /* 0x08 */
};

static R51A_WORK* pWork;

void R325EventS00();
void Evt_R325S00_Func(Event* evt, u32 arg);
static void closeDoor();

void R51aInit()
{
    pWork = (R51A_WORK*)mem_calloc(sizeof(R51A_WORK), NULL, 0, true, 13, 16);
    EvtMgr.SetFunc("evt_r325s00_func", (u32)Evt_R325S00_Func);
    EvtMgr.SetFunc("evt_r325s99_func", (u32)Evt_R325S00_Func);
    if (!RSF_CK(pG->room_no, RSF_EVENT_DONE)) {
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)R325EventS00, NULL, 1);
        SceAtSetEnable(4, false);
    } else {
        SceAtSetEnable(4, true);
        closeDoor();
    }
    TexRenderInit(&pWork->tex_render[0], 0xE0, (RTX_REPTYPE)2);
    TexRenderInit(&pWork->tex_render[1], 0xE0, (RTX_REPTYPE)2);
}

void R51aMain()
{
}

void R325EventS00()
{
    if (RSF_CK(pG->room_no, RSF_EVENT_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_EVENT_DONE);
    SceAtSetEnable(3, false);
    SndBlkStop(1);
    SndBlkStop(2);
    EvtMgr.EvtReadExec("event/evd/r325s00.evd", 0, 0);
    EvtMgr.EvtPosSet(5012.0f, 2627.0f, 3984.0f, -1.73f);
    SceAtSetEnable(4, true);
    closeDoor();
    SceExit();
}

void Evt_R325S00_Func(Event* evt, u32 arg)
{
}

static void closeDoor()
{
    cEmDoor* door;

    getRoomEtcDoor(0, &door, 1);
    if (door) {
        door->setCloseLock();
    }
}
