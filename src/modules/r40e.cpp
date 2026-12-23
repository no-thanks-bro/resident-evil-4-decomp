/* Room 40e: with Ada: the lift, the fight with the boss and the way out */
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "TexRender.h"
#include "cam_ctrl.h"
#include "card.h"
#include "cdataswap.h"
#include "dvd.h"
#include "em_set.h"
#include "em_wrap.h"
#include "event.h"
#include "global.h"
#include "id_sys.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "main_sub.h"
#include "mercenaries.h"
#include "mes.h"
#include "model.h"
#include "option.h"
#include "player.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "read.h"
#include "room_sub.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_obj.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R40E_SAVE_FLAG {
    RSF_ESCAPED = 0,
    RSF_BOSS_SEEN = 1,
    RSF_BOSS_DEAD = 2,
    RSF_START_DONE = 3,
};

/* What holds until the player leaves. */
enum R40E_ROOM_FLAG {
    RMF_CAMERA_END = 0,              /* the camera has shown the lift */
};

struct R40E_WORK {
    cSceObj lift;                    /* 0x00 */
    TexRenderMng* rnd;               /* 0x140 */
    u8 field_0x144[0x46C];           /* 0x144 */
    u32 str_id;                      /* 0x5B0 */
};

static R40E_WORK* pWork;

static void itemTask();
static void startEventEnd();
static void startEvent();
static void liftCamera(u32 no);
static void moveLift(u32 no);
static void liftTask(u32 no);
static void initLift();
static void bossEventEnd();
static void bossEvent();
static void bossTask();
static void escape();
static void endingTask();
void Evt_R40ES00_Func(Event* evt, u32 arg);

void R40eInit()
{
    pWork = (R40E_WORK*)mem_calloc(sizeof(R40E_WORK), NULL, 0, true, 13, 16);
    initLift();
    if (!RSF_CK(pG->room_no, RSF_BOSS_DEAD)) {
        EmReadSearch((u8)GetEmIdFromList(0xDD), NULL, 0);
        if (!RSF_CK(pG->room_no, RSF_BOSS_SEEN)) {
            SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)bossEvent, NULL, 1);
        } else {
            SceExec(SCE_TASK_ANY, (void*)bossTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        pWork->lift.setReverse(true);
        SceAtSetEnable(5, true);
    } else {
        SceAtSetEnable(5, false);
        if (!Flg_ck(pG->item_flag, 27)) {
            SceExec(SCE_TASK_ANY, (void*)itemTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
    }
    EvtMgr.SetFunc("evt_r40es00_func", (u32)Evt_R40ES00_Func);
    EvtMgr.SetFunc("evt_r40es99_func", (u32)Evt_R40ES00_Func);
    if (!RSF_CK(pG->room_no, RSF_ESCAPED)) {
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)escape, NULL, 1);
    }
    TexRenderInit(&pWork->rnd, 0, RTX_REPTYPE_1);
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        SceExec(SCE_TASK_ANY, (void*)startEvent, NULL, 0, SCE_PRIORITY_2, NULL);
    }
}

void R40eMain()
{
}

/* The item counts as taken when it is neither here nor among the things that were left. */
static void itemTask()
{
    for (;;) {
        if (!Flg_ck(pG->item_flag, 27) && SceAtItemFlgCk(0x83) == 1 && !SceAtCheckSaveItemId(ITEM_PLAGA_SAMPLE, pG->room_no)) {
            Flg_on(pG->item_flag, 27);
        }
        SceSleep(1);
    }
}

static void startEventEnd()
{
    SndStrReq(pWork->str_id, 4, 0x32, 0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void startEvent()
{
    RSF_ON(pG->room_no, RSF_START_DONE);
    pWork->str_id = SndStrReq(0, 0x33, 0x80000003, 0, 0, 0.0f);
    SceSetEventCancel(true, (void*)startEventEnd, NULL, -1, true);
    SceEventStart(false);
    CamCtrl.CutCall(11);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    startEventEnd();
}

/* What is seen while the lift goes: 0 = down, 1 = up, 2 = up after the fight. */
static void liftCamera(u32 no)
{
    RMF_OFF(RMF_CAMERA_END);
    switch (no) {
    case 0:
        CamCtrl.CutCall(4);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        break;
    case 1:
        CamCtrl.CutCall(6);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        CamCtrl.CutCall(7);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        break;
    case 2:
        CamCtrl.CutCall(10);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        break;
    }
    RMF_ON(RMF_CAMERA_END);
    SceExit();
}

static void moveLift(u32 no)
{
    cObj* belt = SmdGetObjPtr(10);

    if (no != 2) {
        SceEventStart(false);
    } else {
        SceEventStart(true);
    }
    RMF_OFF(RMF_CAMERA_END);
    switch (no) {
    case 0:
        pWork->lift.setReverse(false);
        break;
    case 1:
    case 2:
        pWork->lift.setReverse(true);
        break;
    }
    if (belt) {
        belt->model_info->blend_flag |= 1;
        if (no == 0) {
            belt->model_info->tex_speed_u = 0.05f;
        } else {
            belt->model_info->tex_speed_u = -0.05f;
        }
    }
    SceExec(SCE_TASK_ANY, (void*)liftCamera, (void*)no, 0, SCE_PRIORITY_2, NULL);
    switch (no) {
    case 0:
    case 1:
        pWork->lift.addChild(pPL);
        pPL->setNoSuspend(1);
        break;
    }
    SndCall(6, 0, NULL, 0, 0, NULL);
    switch (no) {
    case 0:
    case 1:
        while (pWork->lift.move() || !RMF_CK(RMF_CAMERA_END)) {
            SceSleep(1);
        }
        break;
    case 2:
        pWork->lift.move();
        SceSleep(1);
        pWork->lift.count = 90;
        while (pWork->lift.move() || !RMF_CK(RMF_CAMERA_END)) {
            SceSleep(1);
        }
        break;
    }
    SndCall(6, 1, NULL, 0, 0, NULL);
    if (belt) {
        belt->model_info->tex_speed_u = 0.0f;
    }
    pPL->setNoSuspend(0);
    pWork->lift.removeChild(pPL);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
}

static void liftTask(u32 no)
{
    moveLift(no);
    SceExit();
}

static void initLift()
{
    SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)liftTask, NULL, 1);
    SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)liftTask, (void*)1, 1);
    cObj* obj = SmdGetObjPtr(9);
    Vec move = { 0.0f, 11656.0f, 0.0f };
    pWork->lift.initMove1_pos(obj, 210, move, 20.0f, 20.0f);
    pWork->lift.setVibration(8, 8, 2.0f, 0.5f, 2.0f);
}

static void bossEventEnd()
{
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    CamCtrl.Comeback(0);
    cEmWrap em;
    em.setPtr(0xDD, -1, true);
    em.setNoSuspend(false);
    pPL->setNoSuspend(0);
    pG->em_list[0xDD] = pG->em_list[0xDE];
    EmListSetAlive(0xDD, true);
    SceExec(SCE_TASK_ANY, (void*)bossTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void bossEvent()
{
    RSF_ON(pG->room_no, RSF_BOSS_SEEN);
    while (SceCheckEventStart() != 1) {
        SceSleep(1);
    }
    SceSetEventCancel(true, (void*)bossEventEnd, NULL, -1, true);
    SceEventStart(false);
    STA_ON(STATUS_FLAG_46);
    cEmWrap em;
    em.setEm(0xDD, -1, true, true, true);
    em.setNoSuspend(true);
    pPL->setNoSuspend(1);
    pPL->setPos(22716.0f, -3970.0f, 28044.0f);
    SndRoomStrStart(1, 0, true);
    CamCtrl.CutCall(9);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    bossEventEnd();
}

/* Waits until the boss is dead; then the lift comes. */
static void bossTask()
{
    SceSleep(1);
    SndRoomStrStart(1, 0, true);
    cEmWrap em;
    em.setPtr(0xDD, -1, true);
    while (em.isActive()) {
        SceSleep(1);
    }
    SndRoomStrStop(3);
    SceExec(SCE_TASK_ANY, (void*)itemTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceSleep(60);
    RSF_ON(pG->room_no, RSF_BOSS_DEAD);
    moveLift(2);
    SceAtSetEnable(5, false);
    SceExit();
}

/* The way out: only with all five of the samples. */
static void escape()
{
    if (RSF_CK(pG->room_no, RSF_ESCAPED)) {
        SceExit();
    }
    SceEventStart(false);
    pPL->setNoSuspend(1);
    SceMesSet(0, 0, 1, 100, mesBottom());
    if (SceMesGetSelection() != 1) {
        CamCtrl.Comeback(0);
        SceEventEnd(0);
        SceExit();
    }
    SndCall(6, 2, NULL, 0, 0, NULL);
    if (ItemMgr.num(ITEM_PLAGA_SAMPLE) < 5) {
        SceMesSet(2, 0, 1, 100, mesBottom());
        CamCtrl.Comeback(0);
        SceEventEnd(0);
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_ESCAPED);
    SceDestroyEm(GetEmIdFromList(0xDD), -1);
    SceSleep(1);
    SndRoomBgmStop(0, 0);
    SndRoomBgmStop(1, 0);
    EvtMgr.EvtReadExec("event/evd/r40es00.evd", 0, 0);
    SceSleep(1);
    SceExec(SCE_TASK_ANY, (void*)endingTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceEventEnd(0);
    SceExit();
}

/* The last film and, the first time, the page that says what the player has got. */
static void endingTask()
{
    static u32 swap_margin = 0x20000;
    static char name[] = "SS/___/omk_r0.dat";
    static u32 stop_flag_back;
    static u32 disp_flag_back;
    cDataSwap swap;

    IdSys.roomInit();
    disp_flag_back = pG->disp_flag[0];
    pG->disp_flag[0] = 0xFFFFFFFF;
    DPF_OFF(DISP_FLAG_12);
    DPF_OFF(DISP_FLAG_14);
    DPF_OFF(DISP_FLAG_0F);
    stop_flag_back = pG->stop_flag[0];
    pG->stop_flag[0] = 0xFFFFFFFF;
    SPF_OFF(STOP_FLAG_08);
    SPF_OFF(STOP_FLAG_19);
    SceSleep(2);
    RMF_OFF(2);
    systemVISetBlack(1);
    FadeKill(FADE_NO_2);
    ScreenReSize(512, 448);
    Sofdec.Initialize("movie/adaend_m.sfd", 0);
    SceSleep(1);
    while (Sofdec.isPlay()) {
        SceSleep(1);
    }
    FadeOut(2, 0);
    SceSleep(1);
    systemVISetBlack(1);
    ScreenReSize(640, 448);
    systemVISetBlack(0);
    FadeOut(2, 0);
    SceSleep(1);
    if (!Flg_ck(pSys->extra_flag, 14)) {
        u32 size;

        Flg_on(pSys->extra_flag, 14);
        SceEventStart(false);
        setLangExt3(name + 3);
        Dvd.FileExistCheck(name, &size);
        size += sizeof(AdaResult);
        size += swap_margin;
        swap.SwapOut((u32)pG->room_data, size, 0);
        AdaResult* result = new AdaResult;
        result->init();
        while (result->move(3)) {
            SceSleep(1);
        }
        SceSleep(2);
        result->quit();
        delete result;
        swap.SwapIn();
    }
    FadeOut(2, 0);
    CardSysSave();
    SYS_ON(SYSTEM_FLAG_05);
    SceExit();
}

void Evt_R40ES00_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_END:
        FadeOut(2, 0);
        break;
    }
}
