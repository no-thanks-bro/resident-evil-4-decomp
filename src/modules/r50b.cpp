/* Room 50b: the enemy who carries the item */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em10.h"
#include "em_door.h"
#include "em_hit.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "main_mem.h"
#include "model.h"
#include "obj00.h"
#include "ps2snd.h"
#include "r50b.h"
#include "read.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "se_at.h"

/* What the game remembers of this room. */
enum R50B_SAVE_FLAG {
    RSF_CARRIER_SET = 0,
    RSF_START_DONE = 2,
};

/* What holds until the player leaves. */
enum R50B_ROOM_FLAG {
    RMF_START_ON = 2,                /* during the scene */
    RMF_BGM_CHANGED = 3,
};

struct R50B_WORK {
    cEmWrap em[3];                   /* 0x00 */
    u8 field_0x24[4];                /* 0x24 */
    cModelInfo* item;                /* 0x28: what the enemy carries */
    u8 est_id;                       /* 0x2C: its effect */
};

static R50B_WORK* pWork;

static void setPlaces();
static void setCarrier();
static void itemTask();
static void startEnd();
static void startTask();
static void enemyTask();
static void doorLook();
static void bgmTask();

void R50bInit()
{
    pWork = (R50B_WORK*)mem_calloc(sizeof(R50B_WORK), NULL, 0, true, 13, 16);
    setPlaces();
    EmReadSearch(0x16, NULL, 0);
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        SceAtDataSet_exec(25, SCE_LEVEL_ANY, 0, (void*)startTask, NULL, 1);
    }
    if (RSF_CK(pG->room_no, RSF_R50B_ITEM_GOT)) {
        SndBgmTblSet(0x50B, 1);
    }
    SeAtSetOnOff(0, 0);
    SeAtSetOnOff(1, 0);

    Vec pos = { 38391.0f, -5950.0f, -38581.0f };
    Vec ang = { 0.0f, -0.49f, 0.0f };
    cEmHit* hit = SetEmHit(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), &pos, &ang, 2);
    if (hit) {
        hit->setBeetle(DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 35), DataAdr(pG->room_data, 34));
    }
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);

    cEmDoor* door;
    cEmDoor* door2;
    if (getRoomEtcDoor(1, &door, 1) && getRoomEtcDoor(2, &door2, 1)) {
        door->setDoor(door2);
    }
}

void R50bMain()
{
    if (RSF_CK(pG->room_no, RSF_R50B_ITEM_GOT)) {
        if (!SCF_CK(SCENARIO_FLAG_C2) && Flg_ck(pG->item_flag, 149)) {
            SCF_ON(SCENARIO_FLAG_C2);
        }
    }
}

static void setPlaces()
{
    SceAtSetEnable(1, false);
    SceAtSetEnable(8, false);
    SceAtSetEnable(6, false);
    SceAtSetEnable(24, false);
    SceAtSetEnable(3, false);
    SceAtSetEnable(4, false);
    SceAtSetEnable(7, false);
}

/* The enemy who carries the item */
static void setCarrier()
{
    if (!RSF_CK(pG->room_no, RSF_R50B_ITEM_GOT)) {
        if (GetEmPtrFromList(160) == NULL) {
            SceSleep(1);
        }
        pWork->em[0].setEm(160, -1, false, true, true);
        if (pWork->em[0].isAlive() == true) {
            RSF_ON(pG->room_no, RSF_CARRIER_SET);
            Vec pos = { 0.0f, -40.0f, 230.0f };
            cObj* obj = SetObj00(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pos, NULL);
            OyaSetObj00(obj, pWork->em[0].getPtr(), 2);
            obj->setNoSuspend(1);
            pWork->item = ModInfoMgr.create(DataAdr(pG->room_data, 36), DataAdr(pG->room_data, 37));
            if (pWork->item) {
                pWork->em[0].addModel(pWork->item);
            }
            pWork->est_id = EspPullCoreKind();
            EstSet(obj, 0xFFFFFFFF, NULL, NULL, 0, 0x2D, 0x801, pWork->est_id, NULL, NULL);
            SceExec(SCE_TASK_ANY, (void*)itemTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
    }
}

static void itemTask()
{
    while (SceAtItemFlgCk(0x80) == 0) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_R50B_ITEM_GOT);
    pWork->item->be_flag &= ~INFO_BE_TRANS;
    EffectEspDelete(0, pWork->est_id, NULL, NULL);
    EffectEspgenDelete(0, pWork->est_id, NULL);
    EffectEfmDelete(0, pWork->est_id, NULL);
    SceExit();
}

static void startEnd()
{
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pWork->em[0].setNoSuspend(false);
    setEm(167, -1, true, true, true);
    SceSleep(1);
    cEm* em = setEm(168, -1, false, true, true);
    if (em) {
        ((cEm10*)em)->setFindPL();
    }
    SceSleep(1);
    SceAtDataSet_exec(26, SCE_LEVEL_ANY, 0, (void*)enemyTask, NULL, 1);
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)doorLook, NULL, 1);
    RMF_OFF(RMF_START_ON);
    SceExit();
}

static void startTask()
{
    RSF_ON(pG->room_no, RSF_START_DONE);
    setCarrier();
    RMF_ON(RMF_START_ON);
    SceSleep(1);
    SndRoomBgmVolSet(0, 1, 200);
    SceEventStart(false);
    pWork->em[0].setFindPL();
    pWork->em[0].setNoSuspend(true);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 9, 1, 3, NULL, NULL);
    cEm* em = pWork->em[0].getPtr();
    if (em) {
        em->r_no[0] = 1;
        em->r_no[1] = 90;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
    SceSetEventCancel(true, (void*)startEnd, NULL, -1, true);
    CamCtrl.CutCall(12);
    while (CamCtrl.IsMotionEnd() == 0) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    startEnd();
}

static void enemyTask()
{
    if (!RSF_CK(pG->room_no, RSF_R50B_ITEM_GOT)) {
        setEm(161, -1, true, true, true);
        SceSleep(1);
        setEm(163, -1, true, true, true);
        SceSleep(1);
        setEm(165, -1, true, true, true);
        SceSleep(1);
        setEm(166, -1, true, true, true);
    } else {
        pWork->em[1].setEm(162, -1, true, true, true);
        SceSleep(1);
        pWork->em[2].setEm(164, -1, true, true, true);
    }
    SceExit();
}

static void doorLook()
{
    if (!RSF_CK(pG->room_no, RSF_R50B_ITEM_GOT)) {
        SceMesSet(0, 0, 1, 100, mesBottom());
    } else {
        SceAtExecute(0);
    }
    SceExit();
}

/* Is there a fight? */
inline bool isBattle()
{
    if (RMF_CK(RMF_START_ON)) {
        return true;
    }
    if (SceCkFindPL(NULL) == true) {
        return true;
    }
    return false;
}

/* The music of a fight, as long as an enemy sees the player */
static void bgmTask()
{
    while (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        SceSleep(1);
    }
    int on = 0;
    for (;;) {
        if (isBattle() == true) {
            if (on == 0) {
                if (RSF_CK(pG->room_no, RSF_R50B_ITEM_GOT)) {
                    if (!RMF_CK(RMF_BGM_CHANGED)) {
                        RMF_ON(RMF_BGM_CHANGED);
                        SndBgmTblSet(0x50B, 1);
                    }
                }
                SndRoomStrStart(1, 0, true);
                on = 1;
            }
        } else if (on == 1) {
            SndRoomStrStop(3);
            on = 0;
        }
        SceSleep(1);
    }
}
