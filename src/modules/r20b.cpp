/* Room 20b: a room of two floors with enemies that come by the places the player reaches, and the gate of the crest */
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em_box.h"
#include "em_door.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "rnd.h"
#include "room.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R20B_SAVE_FLAG {
    RSF_EVENT_S00_DONE = 0,
    RSF_GATE_OPEN = 1,
    RSF_AREA_0_EM_SET = 2,
    RSF_AREA_1_EM_SET = 3,
    RSF_AREA_3_EM_SET = 4,
    RSF_AREA_5_EM_SET = 5,
    RSF_AREA_6_EM_SET = 6,
    RSF_AREA_7_EM_SET = 7,
    RSF_AREA_8_EM_SET = 8,
    RSF_AREA_9_CALLED = 9,           /* the ones who are there go to the player */
    RSF_EM_18_SET = 10,
    RSF_AREA_11_CALLED = 11,
    RSF_EM_19_SET = 12,
    RSF_BOX_OPEN_0 = 13,
    RSF_BOX_OPEN_1 = 14,
    RSF_BOX_OPEN_2 = 15,
    RSF_BOX_OPEN_3 = 16,
    RSF_TERM_OPENED = 17,
    RSF_BOX_OPEN_4 = 19,
    RSF_AREA_7_MORE_SET = 20,
    RSF_VIEW_DONE = 21
};

/* What holds until the player leaves. */
enum R20B_ROOM_FLAG {
    RMF_UPPER_HIDDEN = 0
};

enum { R20B_EM_MAX = 18 };

struct R20B_WORK {
    cEmWrap em[R20B_EM_MAX];         /* 0x000 */
    int time;                        /* 0x0D8: since the first box was opened */
    u8 field_0x0dc[0x8D8];           /* 0x0DC */
    u32 str_no;                      /* 0x9B4: the voice of the first view */
    u8 field_0x9b8[0x8];             /* 0x9B8 */
};

static R20B_WORK* pWork;

static void viewTask();
static void viewCancel();
static void viewEnd();
static void setTransUpper(int is_on);
static void operatorTask();
static void setOpenedBox(int no);
static void openBox(int no);
static void enemyTask();
static int countEnemy();
static void strTask();
static void lockTask();
static void gateTask();
static void gateEnd();
static void eventTask();
void Evt_R20BS00_Func(Event* evt, u32 arg1);

void R20bInit()
{
    cEmBox* box;
    cEmDoor* door0;
    cEmDoor* door1;
    cEmDoor* door;

    pWork = (R20B_WORK*)mem_calloc(sizeof(R20B_WORK), NULL, 0, true, 13, 16);
    if (isEasy() == true) {
        RSF_ON(pG->room_no, RSF_GATE_OPEN);
        SmdSetTrans(0x86, 0);
        SmdSetTrans(0x87, 0);
        SmdSetTrans(0x88, 0);
        SmdSetTrans(0x89, 0);
        SmdSetTrans(0x8A, 0);
        SceAtSetEnable(0x80, false);
        SceAtSetEnable(0x81, false);
        SceAtSetEnable(0x82, false);
        SceAtSetEnable(0x88, false);
        if (getRoomEtcBox(9, &box, 1)) {
            EmMgr.destroy(box);
        }
        if (getRoomEtcBox(10, &box, 1)) {
            EmMgr.destroy(box);
        }
        if (getRoomEtcBox(14, &box, 1)) {
            EmMgr.destroy(box);
        }
        if (getRoomEtcBox(15, &box, 1)) {
            EmMgr.destroy(box);
        }
    } else {
        SceAtSetEnable(0x1C, false);
        SmdSetTrans(0xA6, 0);
    }
    EvtMgr.SetFunc("evt_r20bs00_func", (u32)Evt_R20BS00_Func);
    EvtMgr.SetFunc("evt_r20bs99_func", (u32)Evt_R20BS00_Func);
    RMF_OFF(RMF_UPPER_HIDDEN);
    setTransUpper(true);
    if (getRoomEtcDoor(3, &door0, 1) && getRoomEtcDoor(8, &door1, 1)) {
        door0->setDoor(door1);
    }
    if (!RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)eventTask, NULL, 1);
        SmdSetTrans(0x51, 1);
        SmdSetTrans(0x52, 0);
        SmdSetTrans(0x53, 0);
    } else {
        SmdSetTrans(0x51, 0);
        SmdSetTrans(0x52, 1);
        SmdSetTrans(0x53, 1);
        SceAtSetEnable(0x1B, false);
    }
    if (!STA_CK(STATUS_FLAG_65)) {
        EmReadSearch(GetEmIdFromList(0x11), NULL, 0);
    }
    getRoomEtcDoor(6, &door, 1);
    if (door) {
        door->setLock(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), 0, 0);
    }
    getRoomEtcDoor(7, &door, 1);
    if (door) {
        door->setLock(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), 0, 0);
    }
    SceAtSetEnable(0x8C, true);
    cModel* item = SceAtItemModelPtr(0x8C);
    if (item) {
        item->light_info.flag = (item->light_info.flag & ~0x20) | 0x10;
        item->setNoSuspend(1);
    }
    SceAtSetEnable(0x8C, false);
    if (!RSF_CK(pG->room_no, RSF_GATE_OPEN)) {
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)lockTask, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)gateTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        SceAtSetEnable(5, false);
        SmdSetTrans(0x8F, 0);
    }
    SceSetItemEvent(0x12, 0x86, RSF_BOX_OPEN_0, 6, (void*)openBox, (void*)setOpenedBox, (void*)0x86, false);
    SceSetItemEvent(0x13, 0x89, RSF_BOX_OPEN_1, 9, (void*)openBox, (void*)setOpenedBox, (void*)0x89, false);
    SceSetItemEvent(0x14, 0x84, RSF_BOX_OPEN_2, 8, (void*)openBox, (void*)setOpenedBox, (void*)0x84, false);
    SceSetItemEvent(0x15, 0x87, RSF_BOX_OPEN_3, 7, (void*)openBox, (void*)setOpenedBox, (void*)0x87, false);
    SceSetItemEvent(0x18, 0x8D, RSF_BOX_OPEN_4, 0xB, (void*)openBox, (void*)setOpenedBox, (void*)0x8D, false);
    if (isEasy() != true) {
        if (!RSF_CK(pG->room_no, RSF_TERM_OPENED)) {
            SceAtDataSet_exec(0x16, SCE_LEVEL_ANY, 0, (void*)operatorTask, NULL, 1);
        }
        if (!RSF_CK(pG->room_no, RSF_VIEW_DONE)) {
            SceExec(SCE_TASK_ANY, (void*)viewTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        if (!STA_CK(STATUS_FLAG_65)) {
            pWork->time = 0;
            SceExec(SCE_TASK_ANY, (void*)enemyTask, NULL, 0, SCE_PRIORITY_2, NULL);
            SceExec(SCE_TASK_ANY, (void*)strTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
    }
    SmdSetTrans(0xA1, 0);
    SetSstAddAreaFlag(0x800);
    pWork->str_no = 0xFFFFFFFF;
    if (Flg_ck(pG->em_die_flag[3], 2) || Flg_ck(pG->em_die_flag[4], 16)) {
        switch (pG->em_list_no) {
        case 3:
            EmListSetAlive(2, false);
            break;
        case 4:
            EmListSetAlive(0x10, false);
            break;
        }
    }
}

void R20bMain()
{
    if (Flg_ck(pG->loop_flag, 12) || pPL->pos.y <= 100.0f) {
        if (!RMF_CK(RMF_UPPER_HIDDEN)) {
            RMF_ON(RMF_UPPER_HIDDEN);
            setTransUpper(false);
        }
    } else {
        if (RMF_CK(RMF_UPPER_HIDDEN)) {
            RMF_OFF(RMF_UPPER_HIDDEN);
            setTransUpper(true);
        }
    }
}

/* The view of the room when the player comes in for the first time */
static void viewTask()
{
    if (RSF_CK(pG->room_no, RSF_VIEW_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_VIEW_DONE);
    SceEventStart(true);
    SceSetEventCancel(true, (void*)viewCancel, NULL, -1, true);
    pWork->str_no = SndStrReq(0, 0x15, 0x80000003, 0, 0, 0.0f);
    CamCtrl.CutCall(1);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    viewEnd();
}

static void viewCancel()
{
    FadeOut(0, 0);
    if (pWork->str_no != 0xFFFFFFFF) {
        SndStrStopBlock(pWork->str_no);
        pWork->str_no = 0xFFFFFFFF;
    }
    FadeIn(0, 10);
    viewEnd();
}

static void viewEnd()
{
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The upper floor is not drawn while the player is below it. */
static void setTransUpper(int is_on)
{
    int i;

    SmdSetTrans(0x33, is_on);
    SmdSetTrans(0x34, is_on);
    SmdSetTrans(0x46, is_on);
    SmdSetTrans(0x4B, is_on);
    SmdSetTrans(0x50, is_on);
    SmdSetTrans(0x54, is_on);
    SmdSetTrans(0x55, is_on);
    SmdSetTrans(0x56, is_on);
    SmdSetTrans(0x59, is_on);
    SmdSetTrans(0x5A, is_on);
    for (i = 0x5C; i <= 0x60; i++) {
        SmdSetTrans(i, is_on);
    }
    for (i = 0x63; i <= 0x66; i++) {
        SmdSetTrans(i, is_on);
    }
    for (i = 0x68; i <= 0x6A; i++) {
        SmdSetTrans(i, is_on);
    }
    for (i = 0x6D; i <= 0x72; i++) {
        SmdSetTrans(i, is_on);
    }
    for (i = 0x76; i <= 0x7E; i++) {
        SmdSetTrans(i, is_on);
    }
    for (i = 0x80; i <= 0x82; i++) {
        SmdSetTrans(i, is_on);
    }
    for (i = 0x91; i <= 0x93; i++) {
        SmdSetTrans(i, is_on);
    }
    for (i = 0x9C; i <= 0xA0; i++) {
        SmdSetTrans(i, is_on);
    }
}

static void operatorTask()
{
    SceAtSetEnable(0x16, false);
    RSF_ON(pG->room_no, RSF_TERM_OPENED);
    OpeSetOpenTerm((OpeMdtNo)15, 0, 34050.0f, 4000.0f, -7340.0f, 2.45f);
    SceExit();
}

static void setOpenedBox(int no)
{
    if (no == 0x86) {
        OpenBoxMain(OPEN_BOX_LID_X_PLUS, true, 0x5B, 0x87, -1, -1);
    }
    if (no == 0x89) {
        OpenBoxMain(OPEN_BOX_LID_X_PLUS, true, 0x5B, 0x88, -1, -1);
    }
    if (no == 0x84) {
        OpenBoxMain(OPEN_BOX_LID_Z_MINUS, true, 0x5B, 0x89, -1, -1);
    }
    if (no == 0x87) {
        OpenBoxMain(OPEN_BOX_LID_X_PLUS, true, 0x5B, 0x8A, -1, -1);
    }
    if (no == 0x8D) {
        OpenBoxMain(OPEN_BOX_DOORS_WIDE, true, 0x19, 0x9E, 0x9F, -1);
    }
    SceExit();
}

static void openBox(int no)
{
    if (no == 0x86) {
        OpenBoxMain(OPEN_BOX_LID_X_PLUS, false, 0x5B, 0x87, -1, -1);
    }
    if (no == 0x89) {
        OpenBoxMain(OPEN_BOX_LID_X_PLUS, false, 0x5B, 0x88, -1, -1);
    }
    if (no == 0x84) {
        OpenBoxMain(OPEN_BOX_LID_Z_MINUS, false, 0x5B, 0x89, -1, -1);
    }
    if (no == 0x87) {
        OpenBoxMain(OPEN_BOX_LID_X_PLUS, false, 0x5B, 0x8A, -1, -1);
    }
    if (no == 0x8D) {
        OpenBoxMain(OPEN_BOX_DOORS_WIDE, false, 0x19, 0x9E, 0x9F, -1);
    }
}

/* Sends the enemies, one group after the other, by the places the player reaches and what he takes. */
static void enemyTask()
{
    SceSleep(1);
    if (RSF_CK(pG->room_no, RSF_AREA_1_EM_SET)) {
        pWork->em[2].setEm(4, -1, false, true, true);
        pWork->em[3].setEm(5, -1, false, true, true);
        pWork->em[2].setFlag(1);
        pWork->em[3].setFlag(1);
    }
    if (RSF_CK(pG->room_no, RSF_AREA_3_EM_SET)) {
        pWork->em[4].setEm(6, -1, false, true, true);
        pWork->em[4].setFlag(1);
    }
    for (;;) {
        if (Flg_ck(pG->loop_flag, 0) && !RSF_CK(pG->room_no, RSF_AREA_0_EM_SET)) {
            RSF_ON(pG->room_no, RSF_AREA_0_EM_SET);
            pWork->em[0].setEm(0x11, -1, false, true, true);
            pWork->em[0].setFlag(1);
            pWork->em[4].setEm(6, -1, false, true, true);
            pWork->em[2].setEm(4, -1, false, true, true);
            pWork->em[3].setEm(5, -1, false, true, true);
        }
        if ((Flg_ck(pG->loop_flag, 1) || Flg_ck(pG->loop_flag, 2)) && !RSF_CK(pG->room_no, RSF_AREA_1_EM_SET)) {
            RSF_ON(pG->room_no, RSF_AREA_1_EM_SET);
            pWork->em[2].setEm(4, -1, false, true, true);
            pWork->em[3].setEm(5, -1, false, true, true);
            pWork->em[2].setFlag(1);
            pWork->em[3].setFlag(1);
        }

        int is_damage = false;
        if (pWork->em[2].isActive()) {
            is_damage = pWork->em[2].getHp() < pWork->em[2].getHpMax();
        }
        if (pWork->em[3].isActive()) {
            if (pWork->em[3].getHp() < pWork->em[3].getHpMax()) {
                is_damage = true;
            }
        }
        if ((Flg_ck(pG->loop_flag, 9) || is_damage == true) && !RSF_CK(pG->room_no, RSF_AREA_9_CALLED)) {
            RSF_ON(pG->room_no, RSF_AREA_9_CALLED);
            if (pWork->em[2].isActive() || pWork->em[3].isActive()) {
                cEmDoor* door;
                getRoomEtcDoor(6, &door, 1);
                Vec pos = { 17000.0f, 87.0f, -3600.0f };
                if (door) {
                    door->setOpen(&pos, 0, 0, 1);
                }
            }
        }
        if ((Flg_ck(pG->loop_flag, 3) || Flg_ck(pG->loop_flag, 4)) && !RSF_CK(pG->room_no, RSF_AREA_3_EM_SET)) {
            RSF_ON(pG->room_no, RSF_AREA_3_EM_SET);
            pWork->em[4].setEm(6, -1, false, true, true);
            pWork->em[4].setFlag(1);
        }
        if (Flg_ck(pG->loop_flag, 11) && !RSF_CK(pG->room_no, RSF_AREA_11_CALLED)) {
            RSF_ON(pG->room_no, RSF_AREA_11_CALLED);
            if (pWork->em[4].isActive()) {
                cEmDoor* door;
                getRoomEtcDoor(7, &door, 1);
                Vec pos = { -1100.0f, 0.0f, -39000.0f };
                if (door) {
                    door->setOpen(&pos, 0, 0, 1);
                }
            }
        }
        if (countEnemy() < 5 && Flg_ck(pG->loop_flag, 6) && !RSF_CK(pG->room_no, RSF_AREA_6_EM_SET)) {
            RSF_ON(pG->room_no, RSF_AREA_6_EM_SET);
            pWork->em[8].setEm(0x17, -1, false, true, true);
            pWork->em[8].setFlag(1);
        }
        if (countEnemy() < 4 && Flg_ck(pG->loop_flag, 5) && !RSF_CK(pG->room_no, RSF_AREA_5_EM_SET)) {
            RSF_ON(pG->room_no, RSF_AREA_5_EM_SET);

            u8 no = Rnd() % 6;
            switch (no) {
            case 0:
                pWork->em[5].setEm(0x14, -1, false, true, true);
                break;
            case 2:
                pWork->em[7].setEm(0x16, -1, false, true, true);
                break;
            case 3:
                pWork->em[5].setEm(0x14, -1, false, true, true);
                break;
            case 1:
            case 4:
                pWork->em[6].setEm(0x15, -1, false, true, true);
                break;
            case 5:
                pWork->em[7].setEm(0x16, -1, false, true, true);
                break;
            }
            pWork->em[5].setFlag(1);
            pWork->em[6].setFlag(1);
            pWork->em[7].setFlag(1);
        }
        if (SceAtItemFlgCk(0x81) == true && Flg_ck(pG->loop_flag, 7) && !RSF_CK(pG->room_no, RSF_AREA_7_EM_SET) && countEnemy() < 5) {
            RSF_ON(pG->room_no, RSF_AREA_7_EM_SET);
            pWork->em[9].setEm(0x1A, -1, false, true, true);
            pWork->em[9].setFlag(1);
            pWork->em[10].setEm(0x1B, -1, false, true, true);
            pWork->em[10].setFlag(1);
        }
        if (SceAtItemFlgCk(0x81) == true && Flg_ck(pG->loop_flag, 7) && !RSF_CK(pG->room_no, RSF_AREA_7_MORE_SET) && countEnemy() < 5) {
            RSF_ON(pG->room_no, RSF_AREA_7_MORE_SET);

            u8 no = Rnd() % 3;
            switch (no) {
            case 0:
                pWork->em[17].setEm(0x1C, -1, false, true, true);
                pWork->em[11].setEm(0xD, -1, false, true, true);
                break;
            case 1:
                pWork->em[17].setEm(0x1C, -1, false, true, true);
                pWork->em[12].setEm(0xE, -1, false, true, true);
                break;
            case 2:
                pWork->em[11].setEm(0xD, -1, false, true, true);
                pWork->em[12].setEm(0xE, -1, false, true, true);
                break;
            }
            pWork->em[11].setFlag(1);
            pWork->em[12].setFlag(1);
        }
        if (countEnemy() < 5 && SceAtItemFlgCk(0x86) == true && !RSF_CK(pG->room_no, RSF_EM_19_SET)) {
            RSF_ON(pG->room_no, RSF_EM_19_SET);
            pWork->em[16].setEm(0x19, -1, false, true, true);
            pWork->em[16].setFlag(1);
        }
        if (countEnemy() < 5 && SceAtItemFlgCk(0x86) == true && !RSF_CK(pG->room_no, RSF_EM_18_SET)) {
            pWork->time++;
            if (pWork->time > 150) {
                RSF_ON(pG->room_no, RSF_EM_18_SET);
                pWork->em[15].setEm(0x18, -1, false, true, true);
                pWork->em[15].setFlag(1);
            }
        }

        int is_open = false;
        cEmDoor* door;
        getRoomEtcDoor(6, &door, 1);
        if (door) {
            is_open = door->ckOpen() == true;
        }
        getRoomEtcDoor(7, &door, 1);
        if (door) {
            if (door->ckOpen() == true) {
                is_open = true;
            }
        }
        if (countEnemy() < 4 && is_open == true && Flg_ck(pG->loop_flag, 8) && !RSF_CK(pG->room_no, RSF_AREA_8_EM_SET)) {
            RSF_ON(pG->room_no, RSF_AREA_8_EM_SET);
            switch (Rnd() & 1) {
            case 0:
                pWork->em[13].setEm(0xA, -1, false, true, true);
                break;
            case 1:
                pWork->em[14].setEm(0xB, -1, false, true, true);
                break;
            }
            pWork->em[13].setFlag(1);
            pWork->em[14].setFlag(1);
        }
        SceSleep(1);
    }
}

static int countEnemy()
{
    int num = 0;

    for (int i = 0; i < R20B_EM_MAX; i++) {
        if (pWork->em[i].isActive() == true) {
            num++;
        }
    }
    return num;
}

/* The music plays as long as an enemy sees the player. */
static void strTask()
{
    int is_play = 0;

    for (;;) {
        if (SceCkFindPL(NULL) == 1) {
            if (is_play == 0) {
                SndRoomStrStart(1, 0, true);
                is_play = 1;
            }
        } else if (is_play == 1) {
            SndRoomStrStop(3);
            is_play = 0;
        }
        SceSleep(1);
    }
}

/* The place for the crest: opens the case when the player has it, whole or in parts. */
static void lockTask()
{
    if (RSF_CK(pG->room_no, RSF_GATE_OPEN)) {
        SceExit();
    }
    SceUpCut(1, 4, 2, UP_CUT_ATTR_CAMERA_STAYS);
    if (ItemMgr.num(ITEM_BLUE_MOONSTONE) || (ItemMgr.num(ITEM_MOONSTONE_RIGHT) && ItemMgr.num(ITEM_MOONSTONE_LEFT))) {
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    } else {
        CamCtrl.Comeback(0);
        SceExit();
    }
    SceExit();
}

/* The gate goes up as soon as the crest has been used. */
static void gateTask()
{
    if (RSF_CK(pG->room_no, RSF_GATE_OPEN)) {
        SceExit();
    }
    while (ItemMgr.check(ITEM_BLUE_MOONSTONE) != true) {
        SceSleep(1);
    }
    SceEventStart(true);
    Flg_on(pG->door_flag, 55);
    RSF_ON(pG->room_no, RSF_GATE_OPEN);
    SceAtSetEnable(4, false);
    SceAtSetEnable(0x19, false);
    SceAtSetEnable(0x8C, true);
    SndCall(6, 0, NULL, 0, 0, NULL);
    CamCtrl.CutCall(4);
    SceMesSet(2, 0x20, 1, 100, mesBottom());
    SceSetEventCancel(true, (void*)gateEnd, NULL, -1, true);
    CamCtrl.CutCall(5);
    cObj* gate = SmdGetObjPtr(0x8F);
    cModel* item = SceAtItemModelPtr(0x8C);
    if (gate && item) {
        SndCall(6, 1, NULL, 0, 0, NULL);
        gate->be_flag |= BE_MOVE;
        for (int i = 0; i < 60; i++) {
            float y = i * 4000.0f / 60.0f + 4000.0f;
            item->pos.y += y - gate->pos.y;
            gate->pos.y = y;
            SceSleep(1);
        }
    }
    SceSleep(30);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    gateEnd();
}

static void gateEnd()
{
    SceAtSetEnable(5, false);
    SmdSetTrans(0x8F, 0);
    SceAtSetEnable(0x8C, false);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void eventTask()
{
    if (RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_EVENT_S00_DONE);
    SceAtSetEnable(2, false);
    SceDestroyEm(0x22, 0x22);
    SceSleep(1);
    EvtMgr.EvtReadExec("event/evd/r20bs00.evd", 0, 0);
    EvtMgr.EvtPosSet(32128.6f, 3999.99f, 1743.32f, -2.86485f);
    SceSetChapterEnd(CHAPTER_3_2, -1);
    SceExit();
}

void Evt_R20BS00_Func(Event* evt, u32 arg1)
{
    if (evt->func_no == EVT_FUNC_END) {
        SmdSetTrans(0x51, 0);
        SmdSetTrans(0x52, 1);
        SmdSetTrans(0x53, 1);
        SceAtSetEnable(0x1B, false);
    }
}
