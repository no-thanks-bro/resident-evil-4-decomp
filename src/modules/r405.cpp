/* Room 405: the first room of the game with Ada: the gate that goes up */
#include "noname.h"
#include "flag_rsf.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "em10.h"
#include "em_set.h"
#include "em_wrap.h"
#include "event.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "se_at.h"
#include "st4.h"

/* What the game remembers of this room. */
enum R405_SAVE_FLAG {
    RSF_START_DONE = 0,
    RSF_GATE_OPEN = 1,
    RSF_EM_SET = 2,
    RSF_SAVED = 3,
    RSF_FIRST_EM_GONE = 4,
};

struct R405_WORK {
    u8 field_0x00[0x8];              /* 0x00 */
    u32 set_num;                     /* 0x08: how often two more enemies have come */
    int wait;                        /* 0x0C: frames until the next two */
    u8 field_0x10[0x24];             /* 0x10 */
};

static R405_WORK* pWork;

static const AtEffInfo eff_info = {
    1, 1, 0x2C, 1, 0x2F, 1, 0x2E, 1, 0x2D, 1, 0x20, 1, 0x20, 1, 0x2B, 1, 0x2F
};

static void startEvent();
static void openGate();
static void setEnemies();
static void bgmTask();
static void deleteEnemies();
void Evt_R405S00_Func(Event* evt, u32 arg);
cEm* R405_EmSetEvent(EM_LIST* list);

static void leaveRoom()
{
    SndBgmTblSet(0x405, 3);
}

static void saveGame()
{
    RSF_ON(pG->room_no, RSF_SAVED);
    GameSave.save(pSaveData, -1);
    SceExit();
}

void R405Init()
{
    pWork = (R405_WORK*)mem_calloc(sizeof(R405_WORK), NULL, 0, true, 13, 16);
    st4_initAdaGame();
    GamePointInit(1);
    EvtMgr.SetFunc("evt_r405s00_func", (u32)Evt_R405S00_Func);
    EvtMgr.SetFunc("evt_r405s99_func", (u32)Evt_R405S00_Func);
    if (!RSF_CK(pG->room_no, RSF_GATE_OPEN)) {
        SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)openGate, NULL, 1);
        SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)openGate, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_EM_SET)) {
        SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)setEnemies, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_SAVED)) {
        SceAtDataSet_exec(0xA, SCE_LEVEL_ANY, 0, (void*)saveGame, NULL, 1);
    }
    if (SYS_CK(SYSTEM_FLAG_0C) && RSF_CK(pG->room_no, RSF_SAVED)) {
        SndRoomStrStart(1, 0, true);
    }
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        SceExec(SCE_TASK_ANY, (void*)startEvent, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    EatMgr.registEffInfo(EAT_EFFECT_TYPE_WATER, &eff_info);
    if (pG->pl_type == 2) {
        PlRegistMotion(DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35),
                       DataAdr(pG->room_data, 36), DataAdr(pG->room_data, 37), DataAdr(pG->room_data, 38), 0, 0, 0, 0, 0, 0);
    } else {
        PlRegistMotion(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    }
    SceSetRoomExitFunc((void*)leaveRoom, NULL);
    if (pG->room_no_old == 0x406) {
        SmdGetObjPtr(0x42)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0x42)->pos.y += 3000.0f;
    }
    if (pG->room_no_old == 0x406) {
        SceExec(SCE_TASK_ANY, (void*)deleteEnemies, NULL, 0, SCE_PRIORITY_2, NULL);
    } else if (!RSF_CK(pG->room_no, RSF_FIRST_EM_GONE)) {
        SceAtDataSet_exec(0xB, SCE_LEVEL_ANY, 0, (void*)deleteEnemies, NULL, 1);
    }
}

/* Behind the gate two more enemies come again and again, near the player's place. */
void R405Main()
{
    if (RSF_CK(pG->room_no, RSF_GATE_OPEN) && pWork->set_num < 6) {
        if (pWork->wait <= 0) {
            u32 num = SceCountEmAlive(0x10, 0x20);
            if (num < 8) {
                if (Flg_ck(pG->loop_flag, 2)) {
                    R405_EmSetEvent(&pG->em_list[0x10]);
                    R405_EmSetEvent(&pG->em_list[0x11]);
                    pWork->set_num++;
                    pWork->wait = 240;
                } else if (Flg_ck(pG->loop_flag, 3)) {
                    R405_EmSetEvent(&pG->em_list[0x13]);
                    R405_EmSetEvent(&pG->em_list[0x14]);
                    pWork->set_num++;
                    pWork->wait = 240;
                } else if (Flg_ck(pG->loop_flag, 1)) {
                    R405_EmSetEvent(&pG->em_list[0x25]);
                    R405_EmSetEvent(&pG->em_list[0x26]);
                    pWork->set_num++;
                    pWork->wait = 240;
                }
            }
        } else {
            pWork->wait--;
        }
    }
}

/* The first film of the game with Ada. */
static void startEvent()
{
    if (RSF_CK(pG->room_no, RSF_START_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_START_DONE);
    SeAtSetOnOff(0, 0);
    SeAtSetOnOff(1, 0);
    SeAtSetOnOff(2, 0);
    SeAtSetOnOff(3, 0);
    SeAtSetOnOff(4, 0);
    SeAtSetOnOff(5, 0);
    SceEventStart(false);
    SYS_ON(SYSTEM_FLAG_15);
    SceSleep(1);
    EvtMgr.EvtReadExec("event/evd/r405s00.evd", 0, 0);
    SceEventEnd(0);
    SndRoomStrStart(1, 0, true);
    SeAtSetOnOff(0, 1);
    SeAtSetOnOff(1, 1);
    SeAtSetOnOff(2, 1);
    SeAtSetOnOff(3, 1);
    SeAtSetOnOff(4, 1);
    SeAtSetOnOff(5, 1);
    SndBgmTblSet(0x405, 2);
    SndRoomBgmStart(0, 0);
    SndRoomBgmStart(1, 0);
    SceSleep(2);
    SceMesSet(0, 0, 1, 100, mesBottom());
    SceExit();
}

void Evt_R405S00_Func(Event* evt, u32 arg)
{
}

/* The gate goes up and three enemies run to the player. */
static void openGate()
{
    if (RSF_CK(pG->room_no, RSF_GATE_OPEN)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_GATE_OPEN);
    SndRoomStrStop(3);
    SndBgmTblSet(0x405, 1);
    SndRoomStrStart(1, 0, true);
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);

    cEmWrap em1;
    cEmWrap em2;
    cEmWrap em3;
    em1.setEm(0xC, -1, true, true, true);
    em2.setEm(0xD, -1, true, true, true);
    em3.setEm(0xE, -1, true, true, true);
    em1.setNoSuspend(true);
    em2.setNoSuspend(true);
    em3.setNoSuspend(true);
    em1.setGoto(&pPL->pos, 7);
    em2.setGoto(&pPL->pos, 7);
    em3.setGoto(&pPL->pos, 7);
    SceEventStart(false);
    CamCtrl.CutCall(14);
    SmdGetObjPtr(0x42)->be_flag |= BE_MOVE;
    SndCall(6, 13, &SmdGetObjPtr(0x42)->pos, 0, 0, NULL);
    for (u32 i = 0; i < 25; i++) {
        SmdGetObjPtr(0x42)->pos.y += 120.0f;
        SceSleep(1);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    em1.setNoSuspend(false);
    em2.setNoSuspend(false);
    em3.setNoSuspend(false);
    SceExit();
}

/* Makes an enemy who knows at once where the player is. */
cEm* R405_EmSetEvent(EM_LIST* list)
{
    cEm* em = EmSetEvent(list);
    if (em) {
        ((cEm10*)em)->setFindPL();
    }
    return em;
}

static void setEnemies()
{
    if (RSF_CK(pG->room_no, RSF_EM_SET)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_EM_SET);
    u32 num = SceCountEmAlive(0x10, 0x20);
    cEmWrap em1;
    cEmWrap em2;
    cEmWrap em3;
    if (num < 9) {
        em1.setEm(0x22, -1, true, true, true);
        em1.setGoto(&pPL->pos, 7);
    }
    if (num < 8) {
        em2.setEm(0x23, -1, true, true, true);
    }
    if (num < 7) {
        em3.setEm(0x24, -1, true, true, true);
    }
    SceExit();
}

/* The music of the fight plays as long as an enemy sees the player. */
static void bgmTask()
{
    bool on = false;

    for (;;) {
        if (SceCkFindPL(NULL) == 1) {
            if (!on) {
                SndRoomStrStart(1, 0, true);
                on = true;
            }
        } else if (on == 1) {
            SndRoomStrStop(3);
            on = false;
        }
        SceSleep(1);
    }
}

/* The first five enemies go when the player comes back from r406 or is far enough. */
static void deleteEnemies()
{
    if (pG->room_no_old != 0x406) {
        if (RSF_CK(pG->room_no, RSF_FIRST_EM_GONE)) {
            SceExit();
        }
        RSF_ON(pG->room_no, RSF_FIRST_EM_GONE);
    }
    for (int i = 0; i < 5; i++) {
        EmMgr.destroy(GetEmPtrFromList(i));
    }
    SceExit();
}
