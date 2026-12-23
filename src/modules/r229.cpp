/* Room 229: the film of the boss and the end of the chapter */
#include "new.h"
#include "noname.h"
#include "flag_rsf.h"
#include "TexRender.h"
#include "eff_sys.h"
#include "est.h"
#include "event.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "model.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R229_SAVE_FLAG {
    RSF_MOVIE_DONE = 0,
    RSF_BOSS_EVENT_DONE = 1,
    RSF_TERM_OPENED = 2
};

struct R229_WORK {
    TexRenderMng* tex_render[2];     /* 0x00 */
    cLight* light;                   /* 0x08 */
    u32 eff_kind;                    /* 0x0C */
    u32 str_id;                      /* 0x10 */
    /* size 0x14 */
};

static TEXBLEND_TBL lava_blend;
static TEXBLEND_TBL fire_blend;
static R229_WORK* pWork;

static const PlEffRoom pl_eff_room = { 1, 0x21, 1, 0x22, 1, 0x23, 1, 0xA, 1, 0xB, 1, 0xC };

static void radioTask();
static void movieEventEnd();
static void movieEvent();
static void bossEvent();
static void Evt_R229S00_Func(Event* evt, u32 arg);
static void setTexBlend();

void R229Init()
{
    SYS_OFF(SYSTEM_FLAG_15);
    pWork = (R229_WORK*)mem_calloc(sizeof(R229_WORK), NULL, 0, true, 13, 16);
    if (!RSF_CK(pG->room_no, RSF_MOVIE_DONE)) {
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)movieEvent, NULL, 1);
    }
    /* GUESS: this part is switched off in the game; known are only the two texts and that it uses the two functions */
    if (0) {
        EvtMgr.EvtReadMram("event/evd/r229s00.evd", 0, NULL, (EventMgr::EvtReadBlockType)0, 0);
        EvtMgr.SetFunc("evt_r229s00_func", (u32)Evt_R229S00_Func);
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)bossEvent, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_TERM_OPENED)) {
        SceExec(SCE_TASK_ANY, (void*)radioTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    setTexBlend();
    PlRegistRoomEff(pl_eff_room);
    pPL->ot_kind = 5;
    SCF_ON(SCENARIO_FLAG_46);
}

void R229Main()
{
}

static void radioTask()
{
    RSF_ON(pG->room_no, RSF_TERM_OPENED);
    OpeSetOpenTerm((OpeMdtNo)0x11, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    SceExit();
}

static void movieEventEnd()
{
    pPL->setNoSuspend(0);
    if (pWork->eff_kind) {
        EffectEspDelete(0, pWork->eff_kind, NULL, NULL);
        EffectEspgenDelete(0, pWork->eff_kind, NULL);
        EffectEfmDelete(0, pWork->eff_kind, NULL);
    }
    if (pWork->str_id != 0xFFFFFFFF) {
        SndStrReq(pWork->str_id, 4, 200, 0);
    }
    SceEventEnd(0);
    SndRoomBgmMuteAll(false, 0);
    SetSstAddAreaFlag(0);
    SceExit();
}

static void movieEvent()
{
    RSF_ON(pG->room_no, RSF_MOVIE_DONE);
    while (!SceCheckEventStart()) {
        SceSleep(1);
    }
    SetSstAddAreaFlag(2);
    pWork->eff_kind = 0;
    SceSetEventCancel(true, (void*)movieEventEnd, NULL, -1, true);
    SceEventStart(false);
    pPL->setNoSuspend(1);
    Sofdec.Initialize("movie/r229_ev2.sfd", 0);
    SceSleep(1);
    pWork->str_id = 0xFFFFFFFF;
    SceSetEventCancel(false, NULL, NULL, -1, true);
    movieEventEnd();
}

static void bossEvent()
{
    RSF_ON(pG->room_no, RSF_BOSS_EVENT_DONE);
    while (!SceCheckEventStart()) {
        SceSleep(1);
    }
    EvtMgr.EvtReadExec("event/evd/r229s00.evd", 0, 0x40);
    SceAtExecute(2);
    SceExit();
}

static void Evt_R229S00_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        pWork->light = LightMgr.create((cLightMgr::LIT_TYPE)1, 7, 7, 0);
        break;
    case EVT_FUNC_MOVE:
        pWork->light->pos = pG->camera.pos;
        break;
    case EVT_FUNC_END:
        break;
    }
}

/* The surface of the lava and the fire are drawn by effects. */
static void setTexBlend()
{
    TEXBLEND_TBL* lava = &lava_blend;
    TEXBLEND_TBL* fire = &fire_blend;
    cObj* obj;

    if (GetTexRenderMgr(&pWork->tex_render[0])) {
        lava->num = 1;
        lava->field_0x01 = 0;
        lava->tex[0].no = 0xF7;
        lava->tex[0].render_no = pWork->tex_render[0]->no;
        pWork->tex_render[0]->type = (RTX_REPTYPE)1;
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 0, pWork->tex_render[0]->est_flag | 1, 0, NULL, NULL);
    }
    obj = SmdGetObjPtr(0xA);
    obj->model_info->setTexBlendTbl(lava);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->color.a = 0xF0;
    obj->overlay_kind = 2;
    obj->field_0x15f = 0x10;
    obj->overlay_rate = 0x30;
    obj = SmdGetObjPtr(0xC);
    obj->model_info->setTexBlendTbl(lava);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->color.a = 0xF0;
    obj->overlay_kind = 2;
    obj->field_0x15f = 0x10;
    obj->overlay_rate = 0x30;
    obj = SmdGetObjPtr(0xD);
    obj->model_info->setTexBlendTbl(lava);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->color.a = 0xF0;
    obj->overlay_kind = 2;
    obj->field_0x15f = 0x10;
    obj->overlay_rate = 0x30;
    obj = SmdGetObjPtr(0xE);
    obj->model_info->setTexBlendTbl(lava);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->color.a = 0xF0;
    obj->overlay_kind = 2;
    obj->field_0x15f = 0x10;
    obj->overlay_rate = 0x30;
    if (GetTexRenderMgr(&pWork->tex_render[1])) {
        fire->num = 1;
        fire->field_0x01 = 0;
        fire->tex[0].no = 0xF7;
        fire->tex[0].render_no = pWork->tex_render[1]->no;
        pWork->tex_render[1]->type = (RTX_REPTYPE)1;
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 3, pWork->tex_render[1]->est_flag | 1, 0, NULL, NULL);
    }
    obj = SmdGetObjPtr(0xF);
    obj->model_info->setTexBlendTbl(fire);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->setBlendType((TEXANM_BLND_TYPE)1);
    obj->model_info->color.a = 0xF0;
    obj->overlay_kind = 2;
    obj->field_0x15f = 8;
    obj->overlay_rate = 0x30;
}
