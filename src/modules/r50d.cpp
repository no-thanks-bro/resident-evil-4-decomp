/* Room 50d: five boxes, and a door that is looked at first */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "em_door.h"
#include "em_wrap.h"
#include "global.h"
#include "item.h"
#include "main_mem.h"
#include "player.h"
#include "ps2snd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"

/* What the game remembers of this room. */
enum R50D_SAVE_FLAG {
    RSF_BOX0_OPEN = 2,
    RSF_BOX1_OPEN = 3,
    RSF_BOX2_OPEN = 4,
    RSF_BOX3_OPEN = 5,
    RSF_BOX4_OPEN = 6,
    RSF_DOOR_SEEN = 7,
};

struct R50D_WORK {
    cEmDoor* door;                   /* 0x00 */
    u8 field_0x04[4];                /* 0x04 */
    cEmWrap em[11];                  /* 0x08 */
};

static R50D_WORK* pWork;

static void itemTask();
static void openBox(int no);
static void setOpenedBox(int no);
static void doorLook();
static void setEnemies();
static void deleteEnemies();
static void initFromR50f();
static void enemyTask();

void R50dInit()
{
    pWork = (R50D_WORK*)mem_calloc(sizeof(R50D_WORK), NULL, 0, true, 13, 16);
    WireSetMot((WireIdEnum)4, 0, 0, 0, 0, 0, 0, DataAdr(pG->room_data, 35), PlData(146));
    if (getRoomEtcDoor(17, &pWork->door, 1) == 0) {
        pWork->door = NULL;
    } else {
        pWork->door->setCloseLock();
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)doorLook, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_DOOR_SEEN)) {
        SceAtSetEnable(5, false);
    }
    SceSetItemEvent(7, 0x88, RSF_BOX0_OPEN, 9, (void*)openBox, (void*)setOpenedBox, (void*)33, false);
    SceSetItemEvent(8, 0x90, RSF_BOX1_OPEN, 10, (void*)openBox, (void*)setOpenedBox, (void*)35, false);
    SceSetItemEvent(12, 0x8A, RSF_BOX2_OPEN, 11, (void*)openBox, (void*)setOpenedBox, (void*)38, false);
    SceSetItemEvent(11, 0x80, RSF_BOX3_OPEN, 12, (void*)openBox, (void*)setOpenedBox, (void*)39, false);
    SceSetItemEvent(14, 0x91, RSF_BOX4_OPEN, 13, (void*)openBox, (void*)setOpenedBox, (void*)42, false);
    SceAtSetActColor(13, SCEAT_ACT_COL_GREEN);
    if (pG->room_no_old == 0x50E) {
        setEnemies();
    } else if (pG->room_no_old == 0x50F) {
        initFromR50f();
    }
    SceAtDataSet_exec(21, SCE_LEVEL_ANY, 0, (void*)deleteEnemies, NULL, 1);
    SceAtDataSet_exec(20, SCE_LEVEL_ANY, 0, (void*)enemyTask, NULL, 1);
    SceExec(SCE_TASK_ANY, (void*)itemTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

void R50dMain()
{
}

static void itemTask()
{
    do {
        if (ItemMgr.num(ITEM_HOURGLASS)) {
            break;
        }
        SceSleep(1);
    } while (1);
    SCF_ON(SCENARIO_FLAG_C7);
    SCF_ON(SCENARIO_FLAG_C8);
    SceExit();
}

static void openBox(int no)
{
    switch (no) {
    case 33:
        OpenBoxMain(OPEN_BOX_PARTS_X_MINUS, false, 91, no, -1, -1);
        break;
    case 35:
    case 38:
    case 39:
        OpenBoxMain(OPEN_BOX_PARTS_Z_PLUS, false, 91, no, -1, -1);
        break;
    case 42:
        OpenBoxMain(OPEN_BOX_SLIDE_X_PLUS, false, 27, no, -1, -1);
        break;
    }
}

static void setOpenedBox(int no)
{
    switch (no) {
    case 33:
        OpenBoxMain(OPEN_BOX_PARTS_X_MINUS, true, 91, no, -1, -1);
        break;
    case 35:
    case 38:
    case 39:
        OpenBoxMain(OPEN_BOX_PARTS_Z_PLUS, true, 91, no, -1, -1);
        break;
    case 42:
        OpenBoxMain(OPEN_BOX_SLIDE_X_PLUS, true, 27, no, -1, -1);
        break;
    }
    SceExit();
}

static void doorLook()
{
    if (!RSF_CK(pG->room_no, RSF_DOOR_SEEN)) {
        SceEventStart(false);
        CamCtrl.CutCall(7);
        SndCall(6, 3, NULL, 0, 0, NULL);
        while (CamCtrl.IsMotionEnd() == 0) {
            SceSleep(1);
        }
        SceMesSet(0, 0, 1, 100, mesBottom());
        RSF_ON(pG->room_no, RSF_DOOR_SEEN);
        SceAtSetEnable(5, true);
        SceEventEnd(0);
    } else {
        SndCall(6, 3, NULL, 0, 0, NULL);
        if (Flg_ck(pG->loop_flag, 0)) {
            SceMesSet(1, 0, 1, 100, mesBottom());
        } else {
            SceMesSet(0, 0, 1, 100, mesBottom());
        }
    }
    SceExit();
}

static void setEnemies()
{
    pWork->em[0].setEm(15, -1, false, true, true);
    pWork->em[1].setEm(20, -1, false, true, true);
    pWork->em[2].setEm(21, -1, false, true, true);
    pWork->em[3].setEm(22, -1, false, true, true);
    pWork->em[4].setEm(23, -1, false, true, true);
    SceAtSetEnable(20, false);
}

static void deleteEnemies()
{
    EmFarDelete(0, (EM_WRAP_NO)11, 1, pWork->em);
    pG->em_list[15].flag &= ~2;
    pG->em_list[20].flag &= ~2;
    pG->em_list[21].flag &= ~2;
    pG->em_list[22].flag &= ~2;
    pG->em_list[23].flag &= ~2;
    SceAtSetEnable(20, true);
    SceExit();
}

static void initFromR50f()
{
}

static struct {
    u32 list;
    int no;
} emTbl[] = { { 15, 0 }, { 20, 1 }, { 21, 2 }, { 22, 3 }, { 23, 4 } };

static void enemyTask()
{
    int i;

    EmFarDelete(0, (EM_WRAP_NO)11, 1, pWork->em);
    for (i = 0; i < 5; i++) {
        if ((u32)SceCountEmAlive(0x10, 0x20) >= 8) {
            break;
        }
        pWork->em[emTbl[i].no].setEm(emTbl[i].list, -1, false, true, true);
        SceSleep(1);
    }
    SceAtSetEnable(21, true);
    SceExit();
}
