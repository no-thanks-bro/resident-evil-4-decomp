/* Room 40a: Ada lands here when she comes from r406; six enemies on the way back */
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em_door.h"
#include "em_wrap.h"
#include "est.h"
#include "flag_rsf.h"
#include "global.h"
#include "main_mem.h"
#include "model.h"
#include "motion.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"

/* What the game remembers of this room. */
enum R40A_SAVE_FLAG {
    RSF_LID_OPEN = 1,
    RSF_SHELF0_OPEN = 2,
    RSF_SHELF1_OPEN = 3,
};

struct R40A_WORK {
};

static R40A_WORK* pWork;

static void setEnemiesAt();
static void setEnemiesItem();
static void playerLand();

static void openLid(int no)
{
    OpenBoxMain(OPEN_BOX_PARTS_X_PLUS, false, 0x18, no, -1, -1);
}

static void setLidOpen(int no)
{
    OpenBoxMain(OPEN_BOX_PARTS_X_PLUS, true, -1, no, -1, -1);
    SceExit();
}

static void openShelf(int no)
{
    if (no == 0x19) {
        OpenBoxMain(OPEN_BOX_DOORS, false, 3, 0x19, 0x1A, -1);
    } else {
        OpenBoxMain(OPEN_BOX_DOORS, false, 3, 0x1B, 0x1C, -1);
    }
}

static void setShelfOpen(int no)
{
    if (no == 0x19) {
        OpenBoxMain(OPEN_BOX_DOORS, true, -1, 0x19, 0x1A, -1);
    } else {
        OpenBoxMain(OPEN_BOX_DOORS, true, -1, 0x1B, 0x1C, -1);
    }
    SceExit();
}

void R40aInit()
{
    pWork = (R40A_WORK*)mem_calloc(sizeof(R40A_WORK), NULL, 0, true, 13, 16);
    EmReadSearch(0x1F, NULL, 0);
    SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)setEnemiesAt, NULL, 1);
    SceExec(SCE_TASK_ANY, (void*)setEnemiesItem, NULL, 0, SCE_PRIORITY_2, NULL);
    if (pG->room_no_old == 0x407) {
        cEmWrap em;
        em.setEm(0x65, -1, true, true, true);
        em.setFlag(1);
    }
    if (pG->room_no_old == 0x406) {
        SceExec(SCE_TASK_ANY, (void*)playerLand, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceSetItemEvent(8, 0x80, RSF_LID_OPEN, 9, (void*)openLid, (void*)setLidOpen, (void*)0x17, false);
    SceSetItemEvent(9, 0x87, RSF_SHELF0_OPEN, 8, (void*)openShelf, (void*)setShelfOpen, (void*)0x19, false);
    SceSetItemEvent(0xA, 0x83, RSF_SHELF1_OPEN, 7, (void*)openShelf, (void*)setShelfOpen, (void*)0x1B, false);

    cEmDoor* door;
    cEmDoor* door2;
    if (getRoomEtcDoor(0x14, &door, 1) && getRoomEtcDoor(0x15, &door2, 1)) {
        door->setDoor(door2);
    }
}

void R40aMain()
{
}

/* Six enemies at the way back, when the player has one of the two items. */
static void setEnemiesAt()
{
    int num = 0;

    if (Flg_ck(pG->item_flag, 28)) {
        num++;
    }
    if (Flg_ck(pG->item_flag, 29)) {
        num++;
    }
    if (num == 0) {
        SceExit();
    }
    if (num == 1) {
        SceExit();
    }
    setEm(0x6C, -1, true, true, true);
    setEm(0x6D, -1, true, true, true);
    setEm(0x6E, -1, true, true, true);
    setEm(0x6F, -1, true, true, true);
    setEm(0x70, -1, true, true, true);
    setEm(0x71, -1, true, true, true);
    SceExit();
}

/* The same enemies when he takes the item of this room. */
static void setEnemiesItem()
{
    int num = 0;

    do {
        if (SceAtItemFlgCk(0x88)) {
            num++;
        }
        SceSleep(1);
    } while (num == 0);
    setEm(0x6C, -1, true, true, true);
    setEm(0x6D, -1, true, true, true);
    setEm(0x6E, -1, true, true, true);
    setEm(0x6F, -1, true, true, true);
    setEm(0x70, -1, true, true, true);
    setEm(0x71, -1, true, true, true);
    SceExit();
}

/* The player comes from room 406 and lands on the floor. */
static void playerLand()
{
    SceEventStart(false);
    SceSleep(1);
    float y = pPL->pos.y;
    pPL->setNoSuspend(1);
    pPL->setPos(773.0f, 4010.0f, 939.0f);
    pPL->setAng(0.0f, 1.59f, 0.0f);
    EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 1, 4, 1, 0, NULL, NULL);
    MotionSetCore(pPL, &pPL->motion, (void*)DataAdr(pG->room_data, 33), NULL, 0xF, 0x201, 0);
    u32 time = (u32)MotionGetMaxFrame(&pPL->motion);
    SceSleep(30);
    SndCall(5, 0x14, &pPL->pos, 0, 0, NULL);
    SceSleep(time - 30);
    pPL->setNoSuspend(0);
    pPL->pos.y = y;
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}
