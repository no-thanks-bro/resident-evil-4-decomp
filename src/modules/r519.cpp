#include "new.h"
#include "flag_rsf.h"
#include "noname.h"
#include "eff_sys.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "model.h"
#include "read.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R519_SAVE_FLAG {
    RSF_EM_SET = 0,
};

struct R519_WORK {
};

static R519_WORK* pWork;

static void setEffect();
static void enemyTask();

void R519Init()
{
    DBG_ON(DEBUG_FLAG_2A);
    pWork = (R519_WORK*)mem_calloc(sizeof(R519_WORK), NULL, 0, true, 13, 16);
    if (!RSF_CK(pG->room_no, RSF_EM_SET)) {
        SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)enemyTask, NULL, 1);
    }
    EmReadSearch(0x1F, NULL, 0);
    SceAtSetEnable(2, false);
    SmdSetTrans(15, 0);
    setEffect();
}

void R519Main()
{
}

static void setEffect()
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    cObj* obj;

    obj = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), pos, ang, 0x10, true);
    obj->light_info.flag |= 2;
    obj->motionSet(DataAdr(pG->room_data, 33), 10, 0, 1, 0);
    obj->motion.seq_speed = 0.0f;
    obj->be_flag |= BE_NO_CLIP;
    obj->setNoSuspend(1);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 1, 1, 0, NULL, NULL);
    EspGenSetMoveLoop(200);
}

static void enemyTask()
{
    RSF_ON(pG->room_no, RSF_EM_SET);
    setEm(0x79, -1, true, true, true);
    SceSleep(1);
    setEm(0x7A, -1, true, true, true);
    SceSleep(1);
    setEm(0x7B, -1, true, true, true);
    SceExit();
}
