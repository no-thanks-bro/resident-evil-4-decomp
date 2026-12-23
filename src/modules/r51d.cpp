/* Room 51d: the fight against the boss (em3f), then an event and the way on to r51e */
#include "fade_white.h"
#include "noname.h"
#include "flag_rsf.h"
#include "cam_ctrl.h"
#include "em3f.h"
#include "em_set.h"
#include "em_wrap.h"
#include "event.h"
#include "fade.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "model.h"
#include "motion.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "se_at.h"

/* What the game remembers of this room. */
enum R51D_SAVE_FLAG {
    RSF_START_DONE = 0,
};

/* What holds until the player leaves. */
enum R51D_ROOM_FLAG {
    RMF_CANCEL_EVENT = 0,
};

struct R51D_WORK {
    cEmWrap em;                      /* 0x00 */
    u8 field_0x0c[4];                /* 0x0C */
    Vec pl_pos;                      /* 0x10: before the scene */
    Vec pl_ang;                      /* 0x20 */
    Vec em_pos;                      /* 0x30 */
    Vec em_ang;                      /* 0x40 */
};

static R51D_WORK* pWork;

static void startTask();
static void startCancel();
static void startEnd();
static void endTask();
void Evt_R329S00_Func(Event* evt, u32 arg);

void R51dInit()
{
    pWork = (R51D_WORK*)mem_calloc(sizeof(R51D_WORK), NULL, 0, true, 13, 16);
    EvtMgr.SetFunc("evt_r329s00_func", (u32)Evt_R329S00_Func);
    CamCtrl.AreaOnOff(1, 0, 0);
    CamCtrl.AreaOnOff(1, 1, 0);
    CamCtrl.AreaOnOff(1, 2, 0);
    CamCtrl.AreaOnOff(1, 3, 0);
    EmReadSearch(GetEmIdFromList(0), NULL, 0);
    SceAtSetActColor(6, SCEAT_ACT_COL_GREEN);
    SceAtSetActColor(7, SCEAT_ACT_COL_GREEN);
    SceExec(SCE_TASK_ANY, (void*)startTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

void R51dMain()
{
    if (pPL->pos.x >= -3200.0f && pPL->pos.x <= -450.0f && pPL->pos.z >= -9287.0f && pPL->pos.z <= -4500.0f && pPL->pos.y <= -300.0f) {
        if (pPL->pos.y <= -323.0f) {
            Vec pos = pPL->pos;
            pos.y = -323.0f;
            pPL->setPos(pos);
        }
    }
}

static void startTask()
{
    SeAtSetOnOff(1, 0);
    SceSleep(1);
    EmSetSub((EM_WRAP_NO)0, (EM_LIST_NO)0, 0, &pWork->em);
    RSF_ON(pG->room_no, RSF_START_DONE);
    pWork->em.getPos(pWork->em_pos);
    pWork->em.getAng(pWork->em_ang);
    pWork->pl_pos = pPL->pos;
    pWork->pl_ang = pPL->ang;
    if (!SYS_CK(SYSTEM_FLAG_19)) {
        EvtMgr.EvtReadExec("event/evd/r329s00.evd", 0, 0);
    }
    SeAtSetOnOff(1, 1);
    SceEventStart(false);
    SndStrReq(1, 0x117, 0x80000003, 0, 0, 0.0f);
    SceSetEventCancel(true, (void*)startCancel, NULL, -1, true);

    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    pPL->beginEvent(0);
    pPL->setNoSuspend(1);
    pPL->setPos(pos);
    pPL->setAng(ang);
    pPL->atari_info.off();
    MotionSetCore(pPL, &pPL->motion, (void*)DataAdr(pG->room_data, 31), NULL, 0, 1, 0);
    pWork->em.setNoSuspend(true);
    pWork->em.setPos(pos);
    pWork->em.setAng(ang);
    cEm* em = pWork->em.getPtr();
    if (em) {
        em->atari_info.off();
        em->em_flag |= 1;
    }
    while (MotionGetState(pPL) == 0) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    startEnd();
}

static void startCancel()
{
    startEnd();
}

static void startEnd()
{
    pPL->setNoSuspend(0);
    pPL->setPos(pWork->pl_pos);
    pPL->setAng(pWork->pl_ang);
    pPL->atari_info.on();
    pWork->em.setNoSuspend(false);
    pWork->em.setPos(pWork->em_pos);
    pWork->em.setAng(pWork->em_ang);
    cEm* em = pWork->em.getPtr();
    if (em) {
        em->em_flag |= 3;
        em->atari_info.on();
    }
    SceExec(SCE_TASK_ANY, (void*)endTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceEventEnd(0);
    SceExit();
}

static void endTask()
{
    cEm3f* em;
    EM3F_WORK* wk;

    SceSleep(1);
    SndRoomStrStart(1, 0, true);
    for (;;) {
        em = (cEm3f*)pWork->em.getPtr();
        if (em) {
            wk = &em->wk;
            if (wk && wk->die_wait == 1) {
                break;
            }
        }
        SceSleep(1);
    }
    SceEventStart(true);
    pWork->em.setNoSuspend(true);
    em = (cEm3f*)pWork->em.getPtr();
    if (em) {
        wk = &em->wk;
        if (wk) {
            wk->die_start = 1;
        }
    }
    SndRoomStrStop(2);
    for (;;) {
        em = (cEm3f*)pWork->em.getPtr();
        if (em) {
            wk = &em->wk;
            if (wk && wk->die_end) {
                break;
            }
        }
        SceSleep(1);
    }
    pWork->em.setNoSuspend(false);
    SceEventEnd(0);
    SndBlkStop(6);
    EvtMgr.EvtReadExec("event/evd/r51ds00.evd", 0, 0);
    FadeOut(2, 0);

    Vec pos = { -18576.0f, 23311.0f, 41248.0f };
    Vec ang = { 0.0f, -0.93f, 0.0f };
    SceAtExecRoomJump(0x51E, pos, ang, 0, DOOR_EFF_FADE);
    SceExit();
}

void Evt_R329S00_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        switch (evt->cut) {
        }
        break;
    case EVT_FUNC_END:
        break;
    case EVT_FUNC_CANCEL:
        RMF_ON(RMF_CANCEL_EVENT);
        break;
    }
}
