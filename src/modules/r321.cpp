/* Room 321: an event, and what it leaves behind */
#include "new.h"
#include "flag_rsf.h"
#include "noname.h"
#include "eff_sys.h"
#include "em.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "model.h"
#include "player.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R321_SAVE_FLAG {
    RSF_EVENT_DONE = 0,
};

struct R321_WORK {
    u32 dummy;
};

static R321_WORK* pWork;

static void eventS00();
void Evt_R321S00_Func(Event* evt, u32 arg);
static void setObj();

void R321Init()
{
    DBG_ON(DEBUG_FLAG_2A);
    pWork = (R321_WORK*)mem_calloc(sizeof(R321_WORK), NULL, 0, true, 13, 16);
    if (!RSF_CK(pG->room_no, RSF_EVENT_DONE)) {
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)eventS00, NULL, 1);
        EvtMgr.EvtReadMram("event/evd/r321s00.evd", 0, NULL, (EventMgr::EvtReadBlockType)0, 0);
    } else {
        SmdSetTrans(15, 0);
        setObj();
    }
    EvtMgr.SetFunc("evt_r321s00_func", (u32)Evt_R321S00_Func);
}

void R321Main()
{
}

static void eventS00()
{
    RSF_ON(pG->room_no, RSF_EVENT_DONE);
    SCF_ON(SCENARIO_FLAG_40);
    EvtMgr.EvtReadExec("event/evd/r321s00.evd", 0, 0);
    EvtMgr.EvtPosSet(70385.5f, 13687.6f, -53508.5f, -2.25515f);
    pPL->setPos(38020.0f, 13688.0f, -39718.0f);
    pPL->setAng(0.0f, 1.663f, 0.0f);
    OpeSetOpenTerm((OpeMdtNo)0x16, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    setObj();
    setEm(0x67, -1, true, true, true);
    setEm(0x68, -1, true, true, true);
    setEm(0x69, -1, true, true, true);
    setEm(0x6A, -1, true, true, true);
    SceExit();
}

void Evt_R321S00_Func(Event* evt, u32 arg)
{
    Vec pos;
    Vec ang;

    pos.x = 0.0f;
    pos.y = 80.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    if (evt->func_no == EVT_FUNC_END) {
        SmdSetTrans(15, 0);
    }
}

/* What the event leaves behind: a moving object and its effect. */
static void setObj()
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };

    cObj* obj = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), pos, ang, 0x10, true);
    obj->light_info.flag |= 0x2;
    obj->motionSet(DataAdr(pG->room_data, 33), 10, 0, 1, 0);
    obj->motion.seq_speed = 0.0f;
    obj->be_flag |= BE_NO_CLIP;
    obj->setNoSuspend(1);
    EstSet(NULL, -1, NULL, NULL, 1, 1, 1, 0, NULL, NULL);
    EspGenSetMoveLoop(200);
}
