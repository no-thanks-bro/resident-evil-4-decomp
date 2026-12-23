/* Room 203: a hall with a locked door, where Ashley runs away and is found again */
#include "noname.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "em10.h"
#include "em_ctrl.h"
#include "em_door.h"
#include "em_wrap.h"
#include "event.h"
#include "game.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "room.h"
#include "room_sub.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R203_SAVE_FLAG {
    RSF_ASHLEY_BACK = 3,
    RSF_BOX_OPEN_0 = 4,
    RSF_BOX_OPEN_1 = 6
};

struct R203_WORK {
    cEmWrap em[14];                  /* 0x00 */
    u8 field_0xa8[0x4];              /* 0xA8 */
    /* size 0xAC */
};

/* The same memory when the player comes back later */
struct R203_WANDER {
    cEmWrap em[3];                   /* 0x00 */
    s8 place[3];                     /* 0x24: where each of them goes */
};

/* An enemy: his place in the work memory, his line in the list */
struct R203_EM {
    int no;
    u32 id;
};

static R203_WORK* pWork;

inline R203_WANDER* Wander() { return (R203_WANDER*)pWork; }

static void lockLook();
static void lockTask();
static void gatherTask();
static void ambush();
static void wanderTask(int no);
static void ashleyEvent();
static void openBox(int no);
static void setOpenedBox(int no);
static void openBox2();
static void setOpenedBox2();
static void bgmTask();
void Evt_R203S00_Func(Event* evt, u32 arg);

static Vec wander_pos[3] = { { -54690.0f, 3172.0f, 6440.0f }, { -38430.0f, 4155.0f, -9730.0f }, { -49710.0f, 4155.0f, -18410.0f } };

void R203Init()
{
    const R203_EM tbl[7] = { { 2, 0x46 }, { 3, 0x47 }, { 4, 0x48 }, { 5, 0x37 }, { 6, 0x39 }, { 7, 0x3A }, { 8, 0x3B } };

    pWork = (R203_WORK*)mem_calloc(sizeof(R203_WORK), NULL, 0, true, 13, 16);
    if (isEasy() == true) {
        cEmDoor* door;
        Flg_on(pG->door_flag, 14);
        if (getRoomEtcDoor(5, &door, 1)) {
            door->setCloseLock();
        }
    } else {
        SceAtSetEnable(6, false);
    }
    EmReadSearch(0x11, NULL, 0);
    if (SCF_CK(SCENARIO_FLAG_0F)) {
        setEm(0x27, -1, false, true, false);
        setEm(0x29, -1, false, true, false);
        if (pG->not_easy) {
            if (pWork->em[0].setEm(0x34, 2, false, true, false) == true) {
                SceExec(SCE_TASK_ANY, (void*)wanderTask, NULL, 0, SCE_PRIORITY_2, NULL);
            }
            if (pWork->em[1].setEm(0x35, 2, false, true, false) == true) {
                SceExec(SCE_TASK_ANY, (void*)wanderTask, (void*)1, 0, SCE_PRIORITY_2, NULL);
            }
            if (pWork->em[2].setEm(0x36, 2, false, true, false) == true) {
                SceExec(SCE_TASK_ANY, (void*)wanderTask, (void*)2, 0, SCE_PRIORITY_2, NULL);
            }
        }
    } else if (pG->not_easy) {
        for (u32 i = 0; i < 7; i++) {
            pWork->em[tbl[i].no].setEm(tbl[i].id, 2, false, true, false);
        }
        SceAtDataSet_exec(0x8A, SCE_LEVEL_ANY, 0, (void*)ambush, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)gatherTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!Flg_ck(pG->door_flag, 14)) {
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)lockLook, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)lockTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_ASHLEY_BACK)) {
        if (!STA_CK(STATUS_FLAG_65)) {
            STA_ON(STATUS_FLAG_65);
            SubCharInit(1, pPL->pos, pPL->ang.y);
            SubCharCtrl(SCC_MODE_FOLLOW, 0);
        }
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)ashleyEvent, NULL, 1);
        EvtMgr.SetFunc("evt_r203s00_func", (u32)Evt_R203S00_Func);
    }
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceSetItemEvent(7, 0x8A, RSF_BOX_OPEN_0, 3, (void*)openBox, (void*)setOpenedBox, (void*)0x17, false);
    SceSetItemEvent(8, 0x88, RSF_BOX_OPEN_1, 4, (void*)openBox2, (void*)setOpenedBox2, NULL, false);
}

void R203Main()
{
}

static void lockLook()
{
    SceUpCut(0, -1, 3, UP_CUT_ATTR_CAMERA_STAYS);
    if (ItemMgr.num(ITEM_CASTLE_GATE_KEY)) {
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    } else {
        CamCtrl.Comeback(0);
    }
    SceExit();
}

/* Waits until the key is used. */
static void lockTask()
{
    while (!ItemMgr.check(ITEM_CASTLE_GATE_KEY)) {
        SceSleep(1);
    }
    SceAtDataReset(1);
    Flg_on(pG->door_flag, 14);
    SceUpCut(1, -1, 4, UP_CUT_ATTR_NONE);
    SceExit();
}

/* One of them runs off when he has seen the player, another comes. */
static void gatherTask()
{
    Vec pos[3] = { { -42953.0f, 4155.0f, -15051.0f }, { -50199.0f, 4155.0f, -19637.0f }, { -48575.0f, 4155.0f, -7620.0f } };

    while (pWork->em[6].ckFindPL() != true) {
        SceSleep(1);
    }
    pWork->em[6].setGoto(&pos[0], 1);
    while (pWork->em[6].ckGoto() == 1) {
        SceSleep(1);
    }
    pWork->em[6].setGoto(&pos[1], 1);
    SceSleep(150);
    if (!Flg_ck(pG->loop_flag, 0)) {
        pWork->em[2].setGoto(&pPL->pos, 0xD);
    }
    SceExit();
}

/* New ones come for those who are not in the hall. */
static void ambush()
{
    const R203_EM tbl[4] = { { 9, 0x4B }, { 10, 0x4C }, { 11, 0x4D }, { 12, 0x4E } };
    const int no[7] = { 2, 3, 4, 5, 6, 7, 8 };
    Vec pos[2] = { { -61082.0f, 4189.0f, 1275.0f }, { -65049.0f, 3156.0f, 8665.0f } };
    u32 hit = 0;
    u32 max = 4;
    u32 num = 4;
    u32 i;

    SceAtDataReset(0x8A);
    SceAtExecute(0x8A);
    for (i = 0; i < 7; i++) {
        if (SceAtCheckHitModel(2, pWork->em[no[i]].getPtr()) == true) {
            hit++;
        }
    }
    if (max >= hit) {
        num = max - hit;
    }
    for (i = 0; i < num; i++) {
        pWork->em[tbl[i].no].setEm(tbl[i].id, 2, false, true, false);
        pWork->em[tbl[i].no].setGoto(&pos[i & 1], 0xD);
    }
    {
        const R203_EM tbl[2] = { { 0, 0x44 }, { 1, 0x45 } };
        Vec pos[2] = { { -58190.0f, 3156.0f, 9560.0f }, { -58190.0f, 3156.0f, 9560.0f } };
        u32 num = 2;
        for (i = 0; i < num; i++) {
            pWork->em[tbl[i].no].setEm(tbl[i].id, 2, false, true, false);
            pWork->em[tbl[i].no].setGoto(&pos[i & 1], 0xD);
        }
    }
    {
        const R203_EM tbl[4] = { { 2, 0x46 }, { 3, 0x47 }, { 4, 0x48 }, { 6, 0x39 } };
        Vec pos[2] = { { -52300.0f, 3166.0f, 8840.0f }, { -58190.0f, 3156.0f, 9560.0f } };
        u32 num = 4;
        for (i = 0; i < num; i++) {
            if (pWork->em[tbl[i].no].isAlive() == true) {
                pWork->em[tbl[i].no].setGoto(&pos[i & 1], 0xD);
            }
        }
    }
    SceExit();
}

/* He goes from place to place until he finds the player. */
static void wanderTask(int no)
{
    bool on = true;

    Wander()->place[no] = no;
    do {
        cEmWrap* em = &pWork->em[no];
        if (em->ckFindPL() == true) {
            on = false;
        } else if (!em->isActive()) {
            on = false;
        } else if (em->ckGoto() != 6) {
            Wander()->place[no]++;
            Wander()->place[no] = ROUND_LIMIT(Wander()->place[no], 0, 2);
            em->setGoto(&wander_pos[Wander()->place[no]], 6);
        }
        SceSleep(1);
    } while (on);
    SceExit();
}

/* Ashley is found again. */
static void ashleyEvent()
{
    Vec pos = { -27823.0f, 4155.0f, -7863.0f };

    RSF_ON(pG->room_no, RSF_ASHLEY_BACK);
    SearchEmModule(0x11);
    SceEventStart(false);
    EvtMgr.EvtReadExec("event/evd/r203s00.evd", 0, 0);
    EvtMgr.EvtPosSet(-27822.5f, 4155.77f, -7861.77f, 0.76103f);
    setPosAng(pPL, pos, -2.45f);
    if (pSUB) {
        setPosAng(pSUB, pPL->pos, -2.45f);
        SubCharCtrl(SCC_MODE_FOLLOW, 0);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    GameSave.save(pSaveData, -1);
    SceExit();
}

static void openBox(int no)
{
    OpenBoxMain(OPEN_BOX_LID_Z_PLUS, false, 0x5B, no, -1, -1);
}

static void setOpenedBox(int no)
{
    OpenBoxMain(OPEN_BOX_LID_Z_PLUS, true, 0x5B, no, -1, -1);
    SceExit();
}

static void openBox2()
{
    OpenBoxMain(OPEN_BOX_DOORS, false, 0x1A, 0x1B, 0x1A, -1);
}

static void setOpenedBox2()
{
    OpenBoxMain(OPEN_BOX_DOORS, true, 0x1A, 0x1B, 0x1A, -1);
    SceExit();
}

/* The music of the fight, as long as an enemy near the player knows of him. */
static void bgmTask()
{
    float dis = 30000.0f * 30000.0f;
    bool play = false;

    for (;;) {
        bool find = false;
        for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
            cEm* em = EmMgr.fastAt(i);
            if (em->id >= 0x10 && em->id <= 0x20) {
                if (!em->checkStatus(EM_STATUS_5)) {
                    continue;
                }
                if (em->hp <= 0) {
                    continue;
                }
                if (em->isAlive() != true) {
                    continue;
                }
                if (((cEm10*)em)->ckFindPL() != true) {
                    continue;
                }
                if (em->pl_dist < dis) {
                    find = true;
                }
            }
        }
        if (find == true) {
            if (!play) {
                SndRoomStrStart(1, 0, true);
                play = true;
            }
        } else if (play == true) {
            SndRoomStrStop(3);
            play = false;
        }
        SceSleep(1);
    }
}

void Evt_R203S00_Func(Event* evt, u32 arg)
{
}
