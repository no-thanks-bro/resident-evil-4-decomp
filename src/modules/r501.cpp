/* Room 501: a lid, and enemies */
#include "new.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "em_door.h"
#include "em_wrap.h"
#include "espgen42.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "model.h"
#include "ps2snd.h"
#include "read.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R501_SAVE_FLAG {
    RSF_LID_OPEN = 0,
    RSF_EM_SET_0 = 2,
};

struct R501_WORK {
    u8 field_0x00[0x8];              /* 0x00 */
};

static R501_WORK* pWork;

static void enemyTask0();
static void enemyTask1();
static void bgmTask();
static void battleTask();
static void openLidTask();
static void doorLook();

void R501Init()
{
    pWork = (R501_WORK*)mem_calloc(sizeof(R501_WORK), NULL, 0, true, 13, 16);
    EmReadSearch(0x16, NULL, 0);
    SceAtSetActColor(0, SCEAT_ACT_COL_GREEN);
    Espgen42SetNoWater(1);
    if (!RSF_CK(pG->room_no, RSF_LID_OPEN)) {
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)openLidTask, NULL, 2);
    } else {
        SmdGetObjPtr(37)->parts->ang.z = -2.46091f;
        SmdGetObjPtr(37)->be_flag |= BE_MOVE;
    }
    SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)enemyTask0, NULL, 1);
    SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)enemyTask1, NULL, 1);
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)battleTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

void R501Main()
{
}

static void enemyTask0()
{
    cEmWrap em;
    cEmDoor* door;

    if (RSF_CK(pG->room_no, RSF_EM_SET_0)) {
        SceExit();
    }
    em.setEm(4, -1, false, true, true);
    SceSleep(1);
    setEm(5, -1, true, true, true);
    if (getRoomEtcDoor(0, &door, 1) && door->hp) {
        PlSeCall(25, &door->pos, 0, 0, NULL);
    }
    RSF_ON(pG->room_no, RSF_EM_SET_0);
    SceExit();
}

static void enemyTask1()
{
    setEm(3, -1, true, true, true);
    SceSleep(1);
    setEm(6, -1, true, true, true);
    SceSleep(1);
    setEm(7, -1, true, true, true);
    SceSleep(1);
    setEm(8, -1, true, true, true);
    SceExit();
}

static void bgmTask()
{
    int far_bgm;

    SceSleep(1);
    if (pG->room_no_old == 0x500) {
        far_bgm = 0;
        SndRoomBgmStart(0, 1);
    } else {
        far_bgm = 1;
        SndRoomBgmStart(0, 0);
    }
    SceSleep(1);
    for (;;) {
        if (SceAtHitCheck(4) == 1) {
            if (far_bgm == 1) {
                far_bgm = 0;
                SndRoomBgmVolSet(0, 1, 600);
            }
        } else {
            if (far_bgm == 0) {
                far_bgm = 1;
                SndRoomBgmVolReset(0, 600);
            }
        }
        SceSleep(1);
    }
}

/* The music of a fight, until all enemies are dead */
static void battleTask()
{
    for (;;) {
        while (!SceCkFindPL(NULL)) {
            SceSleep(1);
        }
        SndRoomStrStart(1, 3, true);
        while (SceCountEmAlive(0x10, 0x20) != 0) {
            SceSleep(1);
        }
        SndRoomStrStop(3);
        SceSleep(90);
    }
}

static void openLidTask()
{
    RSF_ON(pG->room_no, RSF_LID_OPEN);
    SceEventStart(false);
    CamCtrl.CutCall(4);
    SndCall(6, 3, NULL, 0, 0, NULL);
    cObj* obj = SmdGetObjPtr(37);
    obj->be_flag |= BE_MOVE;
    obj->parts->ang.z += -0.05235988f;
    SceSleep(1);
    obj->parts->ang.z += -0.05235988f;
    SceSleep(1);
    SceSleep(1);
    for (int i = 0; i < 25; i++) {
        obj->parts->ang.z += -0.09424778f;
        SceSleep(1);
    }
    obj->parts->ang.z -= -0.02094395f;
    SceSleep(1);
    obj->parts->ang.z += -0.02094395f;
    SceSleep(10);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void doorLook()
{
    SceMesSet(1, 0, 1, 100, mesBottom());
    SceExit();
}
