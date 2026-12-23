#include "flag_rsf.h"
#include "noname.h"
#include "event.h"
#include "main_mem.h"
#include "ps2snd.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

struct R509_WORK {
};

static R509_WORK* pWork;

static void missionEnd();

void R509Init()
{
    cObj* obj;

    pWork = (R509_WORK*)mem_calloc(sizeof(R509_WORK), NULL, 0, true, 13, 16);
    obj = SmdGetObjPtr(52);
    obj->pos.y += 3600.0f;
    obj->be_flag |= BE_MOVE;
    SceAtSetEnable(5, false);
    SceAtSetEnable(10, false);
    SceAtSetEnable(11, false);
    SceAtDataSet_exec(13, SCE_LEVEL_ANY, 0, (void*)missionEnd, NULL, 1);
}

void R509Main()
{
}

static void missionEnd()
{
    SceSleep(1);
    SndSeStopDoor();
    SndBlkStop(0);
    SndBlkStop(1);
    EvtMgr.EvtReadExec("event/evd/r509s00.evd", 0, 0x10);
    SceSetMissionEnd((CHAPTER_NO)21, 14);
    SceExit();
}
