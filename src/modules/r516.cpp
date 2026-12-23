/* Room 516: the player lands here; a box, and enemies */
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "eff_sys.h"
#include "em.h"
#include "em_window.h"
#include "em_wrap.h"
#include "est.h"
#include "fade.h"
#include "global.h"
#include "main_mem.h"
#include "model.h"
#include "obj19.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"

/* What the game remembers of this room. */
enum R516_SAVE_FLAG {
    RSF_START_DONE = 2,
    RSF_BOX_OPEN = 3,
};

struct R516_WORK {
    cEmWrap em[4];                   /* 0x00 */
};

static R516_WORK* pWork;

static void itemTask();
static void lightTask();
static void playerTask();
static void openBoxSub(int no, bool opened);
static void setOpenedBox(int no);
static void openBox(int no);
static void enemyTask0();
static void enemyTask1();
static void enemyTask2();
static void enemyTask3();

void R516Init()
{
    cEmWindow* broken;
    cEmWindow* window;

    pWork = (R516_WORK*)mem_calloc(sizeof(R516_WORK), NULL, 0, true, 13, 16);
    if (getRoomEtcWindow(4, &broken, 1)) {
        broken->SetBreakModel();
    }
    EmReadSearch(0x1E, NULL, 0);
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        RSF_ON(pG->room_no, RSF_START_DONE);
        SceExec(SCE_TASK_ANY, (void*)playerTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)enemyTask0, NULL, 1);
    SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)enemyTask1, NULL, 1);
    SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)enemyTask2, NULL, 1);
    SceAtDataSet_exec(11, SCE_LEVEL_ANY, 0, (void*)enemyTask3, NULL, 1);
    SceSetItemEvent(7, 0x84, RSF_BOX_OPEN, 2, (void*)openBox, (void*)setOpenedBox, NULL, false);
    SceExec(SCE_TASK_ANY, (void*)lightTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)itemTask, NULL, 0, SCE_PRIORITY_2, NULL);
    if (getRoomEtcWindow(16, &window, 1)) {
        window->light_info.mask &= ~0x10;
    }
    if (getRoomEtcWindow(17, &window, 1)) {
        window->light_info.mask &= ~0x10;
    }
    if (getRoomEtcWindow(18, &window, 1)) {
        window->light_info.mask &= ~0x10;
    }
    if (getRoomEtcWindow(24, &window, 1)) {
        window->light_info.mask &= ~0x10;
    }
    if (getRoomEtcWindow(25, &window, 1)) {
        window->light_info.mask &= ~0x10;
    }
    if (getRoomEtcWindow(26, &window, 1)) {
        window->light_info.mask &= ~0x10;
    }
    pG->em_list[160].flag &= ~2;
    pG->em_list[160].flag &= ~1;
}

void R516Main()
{
}

/* The item stays in its place until the box is broken. */
static void itemTask()
{
    cItemObj* item;

    SceAtSetEnable(0x83, true);
    item = (cItemObj*)SceAtItemModelPtr(0x83);
    if (item == NULL) {
        SceExit();
    }
    Vec pos = item->pos;
    while ((*GetEtcFlgPtr(6, pG->room_no) & 1) == 0) {
        item->speed = 0;
        item->setPos(pos);
        SceSleep(1);
    }
    SceExit();
}

/* An effect as long as the player stands in place 6 */
static void lightTask()
{
    int on = 0;
    int kind = EspPullCoreKind();

    for (;;) {
        if (on == 0) {
            if (SceAtHitCheck(6) == 1) {
                on = 1;
                EstSet(NULL, -1, NULL, NULL, 1, 0, 1, kind, NULL, NULL);
                STA_ON(STATUS_FLAG_55);
                SceSleep(30);
            }
        } else if (SceAtHitCheck(6) == 0) {
            on = 0;
            EffectEspDelete(0, kind, NULL, NULL);
            EffectEspgenDelete(0, kind, NULL);
            EffectEfmDelete(0, kind, NULL);
            EstSet(NULL, -1, NULL, NULL, 1, 1, 1, 0, NULL, NULL);
            STA_OFF(STATUS_FLAG_55);
            SceSleep(30);
        }
        SceSleep(1);
    }
}

/* The player lands in the room. */
static void playerTask()
{
    Vec pos;
    Vec se_pos;

    pos.x = -4588.0f;
    pos.y = 5375.0f;
    pos.z = -6271.0f;
    SceSleep(1);
    FadeOut(1, 0);
    pPL->pos = pos;
    SceSleep(1);
    pPL->setRno(PL_R0_MOVE, PL_R1_JUMP, 0, 0);
    pPL->setRno(PL_R0_MOVE, PL_R1_FALL, 0, 0);
    SceSleep(2);
    se_pos = pPL->pos;
    SndCall(6, 59, &se_pos, 0, 0, NULL);
    SceSleep(8);
    FadeIn(1, 36);
    pPL->pos = pos;
    SceSleep(30);
    pPL->ang.y = 0.4f;
    SceExit();
}

static void openBoxSub(int no, bool opened)
{
    if (no == 0) {
        OpenBoxMain(OPEN_BOX_DOOR_Y_PLUS, opened, 28, 63, -1, -1);
    }
}

static void setOpenedBox(int no)
{
    openBoxSub(no, true);
    SceExit();
}

static void openBox(int no)
{
    openBoxSub(no, false);
}

static void enemyTask0()
{
    pWork->em[0].setEm(170, -1, false, true, true);
    SceSleep(1);
    pWork->em[1].setEm(171, -1, false, true, true);
    SceExit();
}

static void enemyTask1()
{
    pWork->em[2].setEm(160, -1, false, true, true);
    if (pWork->em[2].isActive()) {
        pWork->em[2].getPtr()->setRno(1, 67, 0, 0);
    }
    SceExit();
}

static void enemyTask2()
{
    pWork->em[3].setEm(165, -1, false, true, true);
    SceExit();
}

/* The next one comes when the player does not look. */
static void enemyTask3()
{
    int loop = 1;

    while (loop) {
        SceSleep(1);
        if (pWork->em[2].isActive()) {
            break;
        }
        if (!(pPL->ang.y > -0.9f && pPL->ang.y < 0.6f)) {
            pWork->em[2].setEm(165, -1, false, true, true);
        }
    }
    SceExit();
}
