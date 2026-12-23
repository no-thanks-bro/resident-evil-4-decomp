/* Room 107: two shelves and three groups of enemies that come when the player goes by */
#include "new.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "atari.h"
#include "em27.h"
#include "em_door.h"
#include "em_set.h"
#include "em_wrap.h"
#include "esp_call.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "ps2snd.h"
#include "read.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R107_SAVE_FLAG {
    RSF_VISITED = 0,
    RSF_SHELF_OPEN_0 = 1,
    RSF_SHELF_OPEN_1 = 2,
    RSF_EM_SET_0 = 3,
    RSF_EM_SET_1 = 4,
    RSF_EM_SET_2 = 5
};

struct R107_WORK {
};

static R107_WORK* pWork;

static void setEmTask0();
static void setEmTask1();
static void setEmTask2();
static void setWaterTask();
static void openShelf_main(int no, int opened);
static void openedShelf(int no);
static void openShelf(int no);
static void bgmTask();

static const AtEffInfo eff_info = {
    1, 1, 0x2C, 1, 0x2F, 1, 0x2E, 1, 0x2D, 1, 0x20, 1, 0x20, 1, 0x2B, 1, 0x2F
};

void R107Init()
{
    cEmDoor* door;
    cEmDoor* door2;

    pWork = (R107_WORK*)mem_calloc(sizeof(R107_WORK), NULL, 0, true, 13, 16);
    if ((getRoomEtcDoor(0, &door, 1) != 0) && (getRoomEtcDoor(0x15, &door2, 1) != 0)) {
        door->setDoor(door2);
    }
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    if (!RSF_CK(pG->room_no, RSF_VISITED)) {
        RSF_ON(pG->room_no, RSF_VISITED);
    }
    SceSetItemEvent(3, 0x92, RSF_SHELF_OPEN_0, 0xB, (void*)openShelf, (void*)openedShelf, NULL, false);
    SceSetItemEvent(5, 0x93, RSF_SHELF_OPEN_1, 0xC, (void*)openShelf, (void*)openedShelf, (void*)1, false);
    EatMgr.registEffInfo(EAT_EFFECT_TYPE_WATER, &eff_info);
    SceExec(SCE_TASK_ANY, (void*)setWaterTask, NULL, 0, SCE_PRIORITY_2, NULL);
    if (!RSF_CK(pG->room_no, RSF_EM_SET_0)) {
        SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)setEmTask0, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_EM_SET_1)) {
        SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)setEmTask1, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_EM_SET_2)) {
        SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)setEmTask2, NULL, 1);
    }
    EmReadSearch(GetEmIdFromList(0xEF) & 0xFF, NULL, 0);
    EmReadSearch(GetEmIdFromList(0xA5) & 0xFF, NULL, 0);
}

void R107Main()
{
    setPlWaterOtType();
    if (Flg_ck(pG->loop_flag, 0)) {
        SmdSetTrans(0x32, 0);
        SmdSetTrans(0x64, 0);
        SmdSetTrans(0x3C, 1);
        SmdSetTrans(0x46, 1);
        SmdSetTrans(0x50, 1);
        SmdSetTrans(0x5A, 1);
    } else if (Flg_ck(pG->loop_flag, 1)) {
        SmdSetTrans(0x32, 0);
        SmdSetTrans(0x3C, 0);
        SmdSetTrans(0x46, 0);
        SmdSetTrans(0x50, 0);
        SmdSetTrans(0x5A, 1);
        SmdSetTrans(0x64, 1);
    } else {
        SmdSetTrans(0x46, 0);
        SmdSetTrans(0x50, 0);
        SmdSetTrans(0x5A, 0);
        SmdSetTrans(0x64, 0);
        SmdSetTrans(0x32, 1);
        SmdSetTrans(0x3C, 1);
    }
}

static void setEmTask0()
{
    RSF_ON(pG->room_no, RSF_EM_SET_0);
    setEm(0xEF, -1, true, true, true);
    SceExit();
}

static void setEmTask1()
{
    RSF_ON(pG->room_no, RSF_EM_SET_1);
    setEm(0xED, -1, true, true, true);
    SceExit();
}

static void setEmTask2()
{
    RSF_ON(pG->room_no, RSF_EM_SET_2);
    setEm(0xEE, -1, true, true, true);
    setEm(0xA5, -1, true, true, true);
    setEm(0xA6, -1, true, true, true);
    setEm(0xA7, -1, true, true, true);
    setEm(0xA8, -1, true, true, true);
    setEm(0xA9, -1, true, true, true);
    SceExit();
}

/* The water that the fish swim in */
static void setWaterTask()
{
    SceSleep(1);
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm27* em = (cEm27*)EmMgr.fastAt(i);
        if (em->id == 0x27 && em->isAlive() == true) {
            em->setWaterHeight(-13700.0f);
        }
    }
    SceExit();
}

/* The two doors of a shelf turn open, or are open at once. */
static void openShelf_main(int no, int opened)
{
    cObj* left = NULL;
    cObj* right = NULL;
    float ang = 0.0f;

    switch (no) {
    case 0:
        left = SmdGetObjPtr(0x3F);
        right = SmdGetObjPtr(0x40);
        ang = -1.9f;
        break;
    case 1:
        left = SmdGetObjPtr(0x41);
        right = SmdGetObjPtr(0x42);
        ang = 1.9f;
        break;
    default:
        SceExit();
        break;
    }
    if (left && right) {
        left->be_flag |= BE_MOVE;
        right->be_flag |= BE_MOVE;
        if (opened == 1) {
            left->parts->ang.y -= ang;
            right->parts->ang.y += ang;
        } else {
            ang /= 30.0f;
            SndCall(6, 0x1C, NULL, 0, 0, NULL);
            for (int i = 0; i < 30; i++) {
                left->parts->ang.y -= ang;
                right->parts->ang.y += ang;
                SceSleep(1);
            }
        }
    }
}

static void openedShelf(int no)
{
    openShelf_main(no, 1);
    SceExit();
}

static void openShelf(int no)
{
    openShelf_main(no, 0);
}

static void bgmTask()
{
    for (;;) {
        while (SceCkFindPL(NULL) != true) {
            SceSleep(1);
        }
        SndRoomStrStart(1, 3, true);
        while (SceCountEmAlive(0x10, 0x20) != 0) {
            SceSleep(1);
        }
        SndRoomStrStop(3);
        SceSleep(30);
    }
}
