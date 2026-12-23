/* Room 333: the way out on the jet-ski, and the end of the game */
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "TexRender.h"
#include "act_btn.h"
#include "cam_ctrl.h"
#include "card.h"
#include "cdataswap.h"
#include "cockpit.h"
#include "dvd.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "fade.h"
#include "game.h"
#include "global.h"
#include "id_sys.h"
#include "id_tex.h"
#include "item.h"
#include "light.h"
#include "main.h"
#include "main_mem.h"
#include "main_sub.h"
#include "mercenaries.h"
#include "mes.h"
#include "model.h"
#include "option.h"
#include "pad.h"
#include "pl0e.h"
#include "pl_sub.h"
#include "ps2_dealtim2.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "se_at.h"
#include "sscrn.h"
#include "st3.h"

/* What the game remembers of this room. */
enum R333_SAVE_FLAG {
    RSF_EVENT_S00_DONE = 0,
    RSF_EVENT_S10_DONE = 1,
    RSF_SAVED = 2,
    RSF_DOOR_SEEN = 3,
};

/* What holds until the player leaves. */
enum R333_ROOM_FLAG {
    RMF_ON_BOAT = 0,
    RMF_ENDING = 1,
};

#define SOURCE_FILE "D:/ps2/Bio4/Prog/r333.cpp"

struct R333_WORK {
    TexRenderMng* tex_render;        /* 0x00 */
    cEmWrap boat;                    /* 0x04 */
    u8 field_0x10[0x50];             /* 0x10 */
    int timer;                       /* 0x60: when the event began */
    u32 se_id;                       /* 0x64 */
    u32* id_data;                    /* 0x68: the pictures of the end */
    u32 str_id;                      /* 0x6C */
};

static R333_WORK* pWork;

void R333EventS00();
void R333EventS10();
void Evt_R333S00_Func(Event* evt, u32 arg);
void Evt_R333S10_Func(Event* evt, u32 arg);
static void setTexBlend();
static void doorCutEnd();
static void doorCut();
static void splash07();
static void splash0A();
static void rockFall05();
static void rockFall04();
static void rockFall02();
static void rockFall03();
static void waitKey();
static void useKey();
static void rideOn();
static void ending();
static void saveContinue();
static void dummyTask();
static void hitSound();
static void readIdData();
static void setIdData();

void R333Init()
{
    pWork = (R333_WORK*)mem_calloc(sizeof(R333_WORK), NULL, 0, true, 13, 16);
    readIdData();
    SYS_OFF(SYSTEM_FLAG_15);
    EstSet(NULL, -1, NULL, NULL, 1, 11, 1, 2, NULL, NULL);
    EvtMgr.SetFunc("evt_r333s00_func", (u32)Evt_R333S00_Func);
    EvtMgr.SetFunc("evt_r333s10_func", (u32)Evt_R333S10_Func);
    SceAtDataSet_exec(14, SCE_LEVEL_ANY, 0, (void*)useKey, NULL, 1);
    SceExec(SCE_TASK_ANY, (void*)waitKey, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)dummyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)hitSound, NULL, 0, SCE_PRIORITY_2, NULL);
    if (!RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)R333EventS00, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_EVENT_S10_DONE)) {
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)R333EventS10, NULL, 1);
    }
    pWork->str_id = 0xFFFFFFFF;
    if (!RSF_CK(pG->room_no, RSF_DOOR_SEEN)) {
        pWork->str_id = SndStrReq(1, 0x3A, 0x80000001, 0, 0, 0.0f);
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)doorCut, NULL, 1);
    } else {
        EstSet(NULL, -1, NULL, NULL, 1, 1, 1, 5, NULL, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_SAVED)) {
        SceAtDataSet_exec(17, SCE_LEVEL_ANY, 0, (void*)saveContinue, NULL, 1);
    }

    pWork->boat.setEm(0xFE, -1, true, true, true);
    pWork->boat.setPos(-674136.0f, -26675.0f, -551098.0f);
    pWork->boat.setAng(0.0f, 2.2f, 0.0f);
    ((cPl0e*)pWork->boat.getPtr())->setRail(DataAdr(pG->room_data, 31));
    setTexBlend();
    SPF_ON(STOP_FLAG_0D);
    DPF_ON(DISP_FLAG_07);
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)splash07, NULL, 1);
    SceAtDataSet_exec(16, SCE_LEVEL_ANY, 0, (void*)splash0A, NULL, 1);
    SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)rockFall05, NULL, 1);
    SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)rockFall04, NULL, 1);
    SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)rockFall02, NULL, 1);
    SceAtDataSet_exec(12, SCE_LEVEL_ANY, 0, (void*)rockFall03, NULL, 1);
    SmdSetTrans(0x70, 0);
    SmdSetTrans(0x74, 0);
    SmdSetTrans(0x78, 0);
    SmdSetTrans(0x71, 0);
    SmdSetTrans(0x75, 0);
    SmdSetTrans(0x79, 0);
    SmdSetTrans(0x72, 0);
    SmdSetTrans(0x76, 0);
    SmdSetTrans(0x7A, 0);
    if (pG->room_no_old == 0xFFF) {
        pG->room_no_old = 0x331;
        st3_setCountDownTimer(3600);
    }
    st3_startCountDown();
    if (SYS_CK(SYSTEM_FLAG_0C) && st3_getCountDownTimer() < 2700) {
        st3_setCountDownTimer(2700);
    }
    pWork->se_id = SndCall(6, 6, NULL, 0, 0, NULL);
}

void R333Main()
{
    if (RMF_CK(RMF_ENDING)) {
        return;
    }
    if (!RSF_CK(pG->room_no, RSF_EVENT_S10_DONE)) {
        st3_checkCountDown();
    }
    if (!RSF_CK(pG->room_no, RSF_EVENT_S10_DONE)) {
        if (CheckDoorJumpWithAshley() == 1) {
            SceAtSetEnable(15, true);
        } else {
            SceAtSetEnable(15, false);
        }
    }
}

void R333EventS00()
{
    if (pG->pl_life <= 0) {
        SceExit();
    }
    if (RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_EVENT_S00_DONE);
    SceAtSetEnable(1, false);
    cPl0e* boat = (cPl0e*)pWork->boat.getPtr();
    boat->stopEngine();
    SndRoomStrVolSet(10, 600);
    EvtMgr.EvtReadExec("event/evd/r333s00.evd", 0, 0);
    SndRoomStrVolReset(200);
    boat->set2ndRail();
    SPF_ON(STOP_FLAG_0D);
    DPF_ON(DISP_FLAG_07);
    SceSleep(15);
    for (u32 i = 0; i < 150; i++) {
        ActBtn.set(ACTION_TYPE_ACCELERATE, SCE_PRIORITY_5, NULL, NULL, 2, ActionButton::BTN_16, ACTION_FUNC_TYPE_CALL, NULL);
        SceSleep(1);
    }
    SceExit();
}

void R333EventS10()
{
    if (pG->pl_life <= 0) {
        SceExit();
    }
    if (RSF_CK(pG->room_no, RSF_EVENT_S10_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_EVENT_S10_DONE);
    SceAtSetEnable(2, false);
    SndRoomStrStop(0);
    SndRoomBgmStop(0, 0);
    EffectEspDelete(1, 2, NULL, NULL);
    EffectEspgenDelete(1, 2, NULL);
    EffectEfmDelete(1, 2, NULL);
    ((cPl0e*)pWork->boat.getPtr())->stopEngine();
    SceEventStart(false);
    EvtMgr.EvtReadExec("event/evd/r333s10.evd", 0, 0);
    FadeOut(2, 0);
    SceSleep(90);
    SetGameTime();
    SceExec(SCE_TASK_ANY, (void*)ending, NULL, 0, SCE_PRIORITY_2, NULL);
    SceEventEnd(0);
    SceExit();
}

void Evt_R333S00_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        pWork->timer = st3_getCountDownTimer();
        break;
    case EVT_FUNC_MOVE:
        break;
    case EVT_FUNC_END:
        st3_setCountDownTimer(pWork->timer - evt->getTotalFrame());
        st3_startCountDown();
        break;
    }
}

void Evt_R333S10_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        st3_endCountDown();
        break;
    case EVT_FUNC_MOVE:
        if (evt->cut == 19 && evt->frame == 380) {
            FadeOut(2, evt->max_frame - 380);
        }
        break;
    case EVT_FUNC_END:
        break;
    }
}

/* The surface of the water is drawn by an effect. */
static void setTexBlend()
{
    static TEXBLEND_TBL water_blend;
    TEXBLEND_TBL* water = &water_blend;
    cObj* obj;

    if (GetTexRenderMgr(&pWork->tex_render)) {
        water->num = 1;
        water->field_0x01 = 0;
        water->tex[0].no = 0xF7;
        water->tex[0].render_no = pWork->tex_render->no;
        pWork->tex_render->type = RTX_REPTYPE_1;
        EstSet(NULL, -1, NULL, NULL, 1, 0, pWork->tex_render->est_flag | 1, 0, NULL, NULL);
    }
    obj = SmdGetObjPtr(7);
    obj->model_info->setTexBlendTbl(water);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->color.a = 0xF0;
    obj->overlay_kind = 2;
    obj->field_0x15f = 30;
    obj->overlay_rate = 0x80;
}

static void doorCutEnd()
{
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceAtSetEnable(5, true);
    SceExit();
}

static void doorCut()
{
    Flg_on(pG->door_flag, 0x73);
    RSF_ON(pG->room_no, RSF_DOOR_SEEN);
    SceEventStart(true);
    if (pWork->str_id != 0xFFFFFFFF) {
        SndStrReq(pWork->str_id, 2, 0, 0);
    }
    EstSet(NULL, -1, NULL, NULL, 1, 1, 1, 5, NULL, NULL);
    CamCtrl.CutCall(10);
    SceSetEventCancel(true, (void*)doorCutEnd, NULL, -1, false);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    doorCutEnd();
}

static void splash07()
{
    SndCall(6, 0, NULL, 0, 0, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 7, 1, 0, NULL, NULL);
    SceExit();
}

static void splash0A()
{
    SndCall(6, 0, NULL, 0, 0, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 10, 1, 0, NULL, NULL);
    SceExit();
}

static void rockFall05()
{
    EstSet(NULL, -1, NULL, NULL, 1, 5, 1, 0, NULL, NULL);
    SndCall(6, 4, NULL, 0, 0, NULL);
    SceSleep(47);
    SndCall(6, 5, NULL, 0, 0, NULL);
    SceExit();
}

static void rockFall04()
{
    EstSet(NULL, -1, NULL, NULL, 1, 4, 1, 0, NULL, NULL);
    SndCall(6, 4, NULL, 0, 0, NULL);
    SceSleep(47);
    SndCall(6, 5, NULL, 0, 0, NULL);
    SceExit();
}

static void rockFall02()
{
    EstSet(NULL, -1, NULL, NULL, 1, 2, 1, 0, NULL, NULL);
    SndCall(6, 4, NULL, 0, 0, NULL);
    SceSleep(47);
    SndCall(6, 5, NULL, 0, 0, NULL);
    SceExit();
}

static void rockFall03()
{
    EstSet(NULL, -1, NULL, NULL, 1, 3, 1, 0, NULL, NULL);
    SndCall(6, 4, NULL, 0, 0, NULL);
    SceSleep(47);
    SndCall(6, 5, NULL, 0, 0, NULL);
    SceExit();
}

/* Until the player has the key of the boat. */
static void waitKey()
{
    while (ItemMgr.check(ITEM_JET_SKI_KEY) != 1) {
        SceSleep(1);
    }
    rideOn();
    SceExit();
}

static void useKey()
{
    if (CheckDoorJumpWithAshley() == 1) {
        if (ItemMgr.num(ITEM_JET_SKI_KEY)) {
            SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
        }
    } else {
        cMes.MesSet(0x76, 100, mesBottom(), 1, 0, 0, 4);
    }
    SceExit();
}

static void rideOn()
{
    if (pWork->str_id != 0xFFFFFFFF) {
        SndStrReq(pWork->str_id, 8, 0, 0);
    }
    PlEndCamera();
    SceMesSet(0, 0, 1, 100, mesBottom());
    RMF_ON(RMF_ON_BOAT);
    EffectEspDelete(1, 5, NULL, NULL);
    EffectEspgenDelete(1, 5, NULL);
    EffectEfmDelete(1, 5, NULL);
    SndStrReq(1, 0x74, 0x80000003, 0, 0, 0.0f);
    ((cPl0e*)pWork->boat.getPtr())->setRide();
    SndStop(pWork->se_id, 0);
    SndBlkStop(6);
    SeAtSetOnOff(1, 0);
    SceSleep(90);
    cMes.MesSet(2, 100, mesBottom(), 0x02000052, 0, 0, 4);
}

/* The film, the result of the game and what it opens, then the title again. */
static void ending()
{
    static u32 save_sel;
    static u32 stop_flag;
    static u32 disp_flag;
    static u32 fade_time = 15;
    static char name[] = "SS/___/result.dat";
    static u32 swap_margin = 0x20000;
    int i;

    RMF_ON(RMF_ENDING);
    cDataSwap swap;
    SceEventStart(false);
    disp_flag = pG->disp_flag[0];
    pG->disp_flag[0] = 0xFFFFFFFF;
    DPF_OFF(DISP_FLAG_12);
    DPF_OFF(DISP_FLAG_14);
    DPF_OFF(DISP_FLAG_0F);
    stop_flag = pG->stop_flag[0];
    pG->stop_flag[0] = 0xFFFFFFFF;
    SPF_OFF(STOP_FLAG_08);
    SPF_OFF(STOP_FLAG_19);
    SceSleep(2);
    systemVISetBlack(1);
    FadeKill(FADE_NO_2);
    ScreenReSize(512, 448);
    Bg_color_setting(true);
    Sofdec.Initialize("movie/r333s20.sfd", 0);
    SceSleep(1);
    while (Sofdec.isPlay()) {
        SceSleep(1);
    }
    FadeOut(2, 0);
    SceSleep(1);
    systemVISetBlack(1);
    ScreenReSize(640, 448);
    systemVISetBlack(0);
    FadeKill(FADE_NO_2);
    Bg_color_setting(true);
    SYS_ON(SYSTEM_FLAG_15);
    Cckpt.lifeMeterDisp(false);
    setIdData();
    SceSleep(1);
    SYS_OFF(SYSTEM_FLAG_15);
    for (i = 0; i < 300; i++) {
        SceSleep(1);
    }
    SceEventEnd(0);
    OpeSetOpenTerm((OpeMdtNo)0x17, 1, -675462.0f, -26062.0f, -552700.0f, 0.665f);
    STA_ON(STATUS_FLAG_23);
    SceEventStart(false);

    u32 size;
    u32* data;
    setLangExt3(name + 3);
    Dvd.FileExistCheck(name, &size);
    size += sizeof(GameResult);
    size += swap_margin;
    swap.SwapOut((u32)pG->room_data, size, 0);
    GameResult* result = new GameResult;
    Dvd.ReadCheck(DvdReadN(name, 0, 0, 0, 0, 5, SOURCE_FILE, 823), NULL, NULL, (u32*)&data);
    result->init(data);
    SndStrReq(0, 0x3A, 0x80000003, 0, 0, 0.0f);
    FadeKillAll();
    FadeIn(2, fade_time);
    while (!result->move()) {
        SceSleep(1);
    }
    while (!(Key.trg & 0xC0010000)) {
        SceSleep(1);
    }
    SndStrReq(0, 0x3A, 4, 800, 0, 0.0f);
    FadeOut(2, fade_time);
    while (FadeCheck(2)) {
        SceSleep(1);
    }
    if (pG->clear_cnt == 0) {
        result->omake_init(data, false);
        FadeIn(2, fade_time);
        while (FadeCheck(2)) {
            SceSleep(1);
        }
        cMes.MesSet(1, 100, mesBottom(), 0x01000052, 0, 0, 4);
        while (!result->omake_move()) {
            SceSleep(1);
        }
        cMes.DeleteAll();
        FadeOut(2, fade_time);
        while (FadeCheck(2)) {
            SceSleep(1);
        }
    }
    if (palger == 1 && pG->level == 6 && !Flg_ck(pSys->extra_flag, 2)) {
        Flg_on(pSys->extra_flag, 2);
        result->omake_init(data, true);
        FadeIn(2, fade_time);
        while (FadeCheck(2)) {
            SceSleep(1);
        }
        cMes.MesSet(3, 100, mesBottom(), 0x01000052, 0, 0, 4);
        while (!result->omake_move()) {
            SceSleep(1);
        }
        cMes.DeleteAll();
        FadeOut(2, fade_time);
        while (FadeCheck(2)) {
            SceSleep(1);
        }
    }
    if (palger != 2 && pG->level == 6 && !Flg_ck(pSys->extra_flag, 13)) {
        omakeGet* omake = new omakeGet;
        omake->init();
        while (omake->move(0xB7)) {
            SceSleep(1);
        }
        omake->quit();
        delete omake;
    }
    Bg_color_setting(false);
    SceMesSet(0x8F, 1, 1, 100, mesBottom());
    save_sel = SceMesGetSelection();
    result->quit();
    delete result;
    swap.SwapIn();

    pG->clear_cnt++;
    if (pG->clear_cnt >= 100) {
        pG->clear_cnt = 99;
    }
    if (!Flg_ck(pSys->extra_flag, 0)) {
        Flg_on(&pSys->extra_new_flag, 1);
        Flg_on(&pSys->extra_new_flag, 3);
        Flg_on(&pSys->extra_new_flag, 4);
        Flg_on(&pSys->extra_new_flag, 5);
        Flg_on(&pSys->extra_new_flag, 6);
        Flg_on(&pSys->extra_new_flag, 7);
    }
    Flg_on(pSys->extra_flag, 0);
    if (pG->level >= 5) {
        if (!isEnglishUS() && !Flg_ck(pSys->extra_flag, 1)) {
            Flg_on(&pSys->extra_new_flag, 0);
        }
        Flg_on(pSys->extra_flag, 1);
    }
    Flg_on(pSys->extra_flag, 8);
    if (!Flg_ck(pSys->extra_flag, 9)) {
        Flg_on(pSys->extra_flag, 9);
        for (int i = 0; i < 4; i++) {
            pSys->merc_point[i] = 0;
        }
        for (int i = 0; i < 2; i++) {
            pSys->merc_flag[i] = 0;
        }
        MercSysSaveWork save;
        MercSysGetSaveWork(&save);
        for (int i = 0; i < MERC_STAGE_NUM; i++) {
            save.best[i].point = 0;
            save.best[i].player = 0;
        }
        MercSysSetSaveWork(&save);
    }
    Flg_on(pSys->extra_flag, 11);
    if (save_sel == 1) {
        CardSave(0, 18);
        SceSleep(1);
    }
    SYS_ON(SYSTEM_FLAG_05);
    SceExit();
}

static void saveContinue()
{
    RSF_ON(pG->room_no, RSF_SAVED);
    GameSave.save(pSaveData, -1);
    SceExit();
}

static void dummyTask()
{
    SceExit();
}

/* The sound when the boat touches the rock. */
static void hitSound()
{
    for (;;) {
        if (Flg_ck(pG->loop_flag, 0)) {
            SndCall(6, 3, NULL, 0, 0, NULL);
            SceSleep(30);
        }
        SceSleep(1);
    }
}

static void readIdData()
{
    static char name[] = "SS/___/id333.dat";
    u32* data;

    setLangExt3(name + 3);
    Dvd.ReadCheck(DvdReadN(name, 0, 0, 0, 0, 5, SOURCE_FILE, 1135), NULL, NULL, (u32*)&data);
    pWork->id_data = data;
}

static void setIdData()
{
    u32* data = pWork->id_data;

    IdTexDataLoad(DataAdr(data, 4), TEX_OWNER_7);
    IdSys.set((_ID_FILE_HEADER*)DataAdr(data, 5), 0xFF, (ID_CLASS)0x28, 13, 6, 0);
}
