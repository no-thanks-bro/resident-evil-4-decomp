/* Room 330: an event at a screen */
#include "noname.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "TexRender.h"
#include "cam_ctrl.h"
#include "cockpit.h"
#include "em.h"
#include "em_barred.h"
#include "event.h"
#include "global.h"
#include "hermite.h"
#include "id_sys.h"
#include "id_tex.h"
#include "main_mem.h"
#include "mes.h"
#include "model.h"
#include "player.h"
#include "ps2snd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "se_at.h"

#define ID_MONITOR ((ID_CLASS)0x2C)          /* the picture on the screen in the room */

/* What the game remembers of this room. */
enum R330_SAVE_FLAG {
    RSF_EVENT_DONE = 0,
};

struct R330_WORK {
    TexRenderMng* tex_render[2];     /* 0x00 */
    u8 field_0x08[0x8C8];            /* 0x08 */
};

/* The picture on a screen of the room: a number that goes up, with lines that run. */
class idR330 {
public:
    u32 type;                        /* 0x00 */
    u32 count;                       /* 0x04: frames */

    void init(u32);
    void move();
    void quit();
};

static R330_WORK* pWork;
idR330 id;

void R330EventS00Main();
void R330EventS00End();
void Evt_R330S00_Func(Event* evt, u32 arg);

void R330Init()
{
    pWork = (R330_WORK*)mem_calloc(sizeof(R330_WORK), NULL, 0, true, 13, 16);

    cEmBarred* barred;
    cEmBarred* barred2;
    if (getRoomEtcBarred(10, &barred, 1) && getRoomEtcBarred(11, &barred2, 1)) {
        barred->setDouble(barred2);
    }
    EvtMgr.SetFunc("evt_r330s00_func", (u32)Evt_R330S00_Func);
    if (!RSF_CK(pG->room_no, RSF_EVENT_DONE)) {
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)R330EventS00Main, NULL, 1);
        cEmBarred* em;
        cEmBarred* em2;
        if (getRoomEtcBarred(10, &em, 1)) {
            em->setLockMode(1);
        }
        if (getRoomEtcBarred(11, &em2, 1)) {
            em2->setLockMode(1);
        }
    }
    TexRenderInit(&pWork->tex_render[0], 0, RTX_REPTYPE_1);
    TexRenderInit(&pWork->tex_render[1], 0, RTX_REPTYPE_1);
    SmdSetTrans(0x28, 0);
    SmdSetTrans(0x29, 0);
}

void R330Main()
{
}

void R330EventS00Main()
{
    cEmBarred* barred;
    cEmBarred* barred2;

    if (RSF_CK(pG->room_no, RSF_EVENT_DONE)) {
        SceExit();
    }
    if (!CheckDoorJumpWithAshley()) {
        cMes.MesSet(0x76, 100, mesBottom(), 1, 0, 0, 4);
        SceExit();
    }
    Flg_on(pG->door_flag, 0x7C);
    RSF_ON(pG->room_no, RSF_EVENT_DONE);
    SCF_ON(SCENARIO_FLAG_5E);
    SceAtSetEnable(3, false);
    if (getRoomEtcBarred(10, &barred, 1)) {
        barred->setLockMode(0);
    }
    if (getRoomEtcBarred(11, &barred2, 1)) {
        barred2->setLockMode(0);
    }
    SceEventStart(false);
    SndSeStopDoor();
    SceSetEventCancel(true, (void*)R330EventS00End, NULL, -1, true);
    pPL->beginEvent(0);
    pPL->setNoSuspend(1);
    if (pSUB) {
        pSUB->beginEvent(0);
        pSUB->setNoSuspend(1);
    }
    CamCtrl.CutCall(1);
    for (int i = 0; i < 15; i++) {
        SceSleep(1);
    }
    if (getRoomEtcBarred(10, &barred, 1)) {
        barred->setNoSuspend(0);
    }
    if (getRoomEtcBarred(11, &barred2, 1)) {
        barred2->setNoSuspend(0);
    }
    pPL->endEvent(0);
    pPL->setNoSuspend(0);
    if (pSUB) {
        pSUB->endEvent(0);
        pSUB->setNoSuspend(0);
    }
    CamCtrl.Comeback(0);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    EvtMgr.EvtReadExec("event/evd/r330s00.evd", 0, 0);
    EvtMgr.EvtPosSet(6922.65f, -4566.88f, 7348.69f, -1.50996f);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    R330EventS00End();
}

void R330EventS00End()
{
    cEmBarred* barred;
    cEmBarred* barred2;

    if (getRoomEtcBarred(10, &barred, 1)) {
        barred->setNoSuspend(1);
        barred->setLockMode(0);
        barred->setClosed();
    }
    if (getRoomEtcBarred(11, &barred2, 1)) {
        barred2->setNoSuspend(1);
        barred2->setLockMode(0);
        barred2->setClosed();
    }
    pPL->endEvent(0);
    pPL->setNoSuspend(0);
    if (pSUB) {
        pSUB->endEvent(0);
        pSUB->setNoSuspend(0);
    }
    pPL->setPos(7806.0f, -4649.0f, 7377.0f);
    pPL->setAng(0.0f, -1.66f, 0.0f);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SCF_ON(SCENARIO_FLAG_54);
    SceSetChapterEnd(CHAPTER_5_4, -1);
    SeAtSndCall(0);
    SceExit();
}

void Evt_R330S00_Func(Event* evt, u32 arg)
{
}

void idR330::init(u32 no)
{
    type = no;
    IdTexRelease(TEX_OWNER_COCKPIT);
    IdSys.roomInit();
    IdTexDataLoad(DataAdr(pG->room_data, 31), TEX_OWNER_7);
    switch (type) {
    case 0:
        IdSys.set((_ID_FILE_HEADER*)DataAdr(pG->room_data, 34), 0xFF, ID_MONITOR, 5, 6, 0);
        break;
    case 1:
        IdSys.set((_ID_FILE_HEADER*)DataAdr(pG->room_data, 32), 0xFF, ID_MONITOR, 5, 6, 0);
        break;
    case 2:
        IdSys.set((_ID_FILE_HEADER*)DataAdr(pG->room_data, 33), 0xFF, ID_MONITOR, 5, 6, 0);
        break;
    }
    count = 0;
}

/* Frames that a line needs for its way. */
static s16 line_time[5] = { 30, 15, 20, 25, 40 };

void idR330::move()
{
    ID_UNIT* unit;
    int digit[3];

    count++;
    for (int i = 0; i < 5; i++) {
        u8 no;
        switch (i) {
        case 0:
            no = 9;
            break;
        case 1:
            no = 16;
            break;
        case 2:
            no = 17;
            break;
        case 3:
            no = 18;
            break;
        case 4:
        default:
            no = 19;
            break;
        }
        unit = IdSys.unitPtr(no, ID_MONITOR);
        float v = (float)(count % line_time[i]) / line_time[i];
        unit->v0 = v;
        unit->v1 = v + 1.0f;
    }

    int num;
    int num2;
    switch (type) {
    case 0:
        num = count + 20;
        num2 = (int)(count * 0.8f) + 15;
        break;
    case 1: {
        ID_UNIT* unit = IdSys.unitPtr(20, ID_MONITOR);
        num = (int)(Hermite_1CurveCalc(unit->scale_time, unit->scale_frame) * 100.0f);
        unit = IdSys.unitPtr(21, ID_MONITOR);
        num2 = (int)(Hermite_1CurveCalc(unit->scale_time, unit->scale_frame) * 100.0f);
        break;
    }
    case 2:
        num = 100;
        num2 = 100;
        break;
    default:
        num = 0;
        num2 = 0;
        break;
    }
    /* Three digits and the sign behind them. */
    bool on;
    int n = num;
    for (int i = 0; i < 3; i++) {
        digit[i] = n % 10;
        n /= 10;
    }
    on = false;
    for (int i = 2; i >= 0; i--) {
        unit = IdSys.unitPtr(3 - i, ID_MONITOR);
        if (!on && digit[i] == 0 && i != 0) {
            unit->be_flag &= ~ID_BE_TRANS;
        } else {
            on = true;
            unit->be_flag |= ID_BE_TRANS;
            unit->anm_flag |= 2;
            unit->ptn_no = digit[i];
        }
    }
    unit = IdSys.unitPtr(4, ID_MONITOR);
    unit->anm_flag |= 2;
    unit->ptn_no = 10;

    n = num2;
    for (int i = 0; i < 3; i++) {
        digit[i] = n % 10;
        n /= 10;
    }
    on = false;
    for (int i = 2; i >= 0; i--) {
        unit = IdSys.unitPtr(7 - i, ID_MONITOR);
        if (!on && digit[i] == 0 && i != 0) {
            unit->be_flag &= ~ID_BE_TRANS;
        } else {
            on = true;
            unit->be_flag |= ID_BE_TRANS;
            unit->anm_flag |= 2;
            unit->ptn_no = digit[i];
        }
    }
    unit = IdSys.unitPtr(8, ID_MONITOR);
    unit->anm_flag |= 2;
    unit->ptn_no = 10;
}

void idR330::quit()
{
    Cckpt.roomInit();
    Cckpt.move();
    IdSys.dispSw(ID_LIFE_METER, false);
    IdSys.dispSw(ID_WEAPON, false);
}
