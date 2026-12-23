/* Room 220: a lift; no enemies and no events */
#include "fade_white.h"
#include "flag_rsf.h"
#include "cam_ctrl.h"
#include "global.h"
#include "main_mem.h"
#include "player.h"
#include "ps2snd.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_obj.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "vu0math.h"

struct R220_WORK {
    cSceObj door[2];                 /* 0x00 */
    /* size 0x280 */
};

static R220_WORK* pWork;

static void moveDoor(int open, int now);
static void liftTask(int arrive);
static void liftStart();
static void initLift();

void R220Init()
{
    SYS_OFF(SYSTEM_FLAG_15);
    pWork = (R220_WORK*)mem_calloc(sizeof(R220_WORK), NULL, 0, true, 13, 16);
    initLift();
}

void R220Main()
{
}

/* The two halves of the door of the lift; `now` = without the movement. */
static void moveDoor(int open, int now)
{
    cObj* door0 = SmdGetObjPtr(7);
    cObj* door1 = SmdGetObjPtr(6);

    if (door0 && door1) {
        Vec pos0 = (Vec){ -195.0f, door0->pos.y, 8986.0f };
        Vec pos1 = (Vec){ -240.0f, door1->pos.y, 9029.0f };
        if (now == 1) {
            Vec move0;
            Vec move1;
            PSVECSubtract(&pos0, &door0->pos, &move0);
            PSVECSubtract(&pos1, &door1->pos, &move1);
            pWork->door[0].initMove1_pos(door0, 60, move0, 30.0f, 20.0f);
            pWork->door[1].initMove1_pos(door1, 30, move1, 30.0f, 20.0f);
            pWork->door[0].setVibration(10, 10, 1.0f, 0.3f, 1.0f);
            pWork->door[1].setVibration(10, 10, 1.0f, 0.3f, 1.0f);
            if (open == 1) {
                pWork->door[0].setReverse(true);
                pWork->door[1].setReverse(true);
            }
        } else {
            if (open == 1) {
                pWork->door[0].setReverse(false);
                pWork->door[1].setReverse(false);
            } else {
                pWork->door[0].setReverse(true);
                pWork->door[1].setReverse(true);
            }
            SndCall(6, 2, NULL, 0, 0, NULL);
            int start = 0;
            for (u32 i = 0; i < 60; i++) {
                if (i == 25) {
                    start = 1;
                }
                pWork->door[0].move();
                if (start == 1) {
                    pWork->door[1].move();
                }
                SceSleep(1);
            }
        }
    }
}

/* The lift goes up with the player, or arrives with him. */
static void liftTask(int arrive)
{
    cObj* lift = SmdGetObjPtr(5);
    if (lift == NULL) {
        SceExit();
    }
    lift->be_flag |= BE_TRANS | BE_MOVE;
    int event = 1;
    int leave = 0;
    switch (arrive) {
    case 0:
        leave = 1;
        break;
    case 1:
        break;
    }
    Vec move = { 0.0f, 3000.0f, 0.0f };
    cSceObj obj;
    obj.initMove1_pos(lift, 90, move, 40.0f, 0.0f);
    obj.setVibration(10, 10, 2.0f, 0.5f, 2.0f);
    if (event == 1) {
        SceEventStart(false);
        obj.addChild(pPL);
        pPL->setNoSuspend(1);
        if (leave == 1) {
            CamCtrl.CutCall(1);
        }
    }
    if (leave == 1) {
        moveDoor(0, 0);
        SceSleep(15);
        SndCall(6, 4, NULL, 0, 0, NULL);
    } else {
        SndCall(6, 0, NULL, 0, 0, NULL);
        obj.setReverse(true);
    }
    for (u32 i = 0; i < 90; i++) {
        if (leave == 1 && i == 60) {
            FadeOut(1, 30);
        }
        obj.move();
        SceSleep(1);
    }
    if (leave == 0) {
        SndCall(6, 1, NULL, 0, 0, NULL);
        moveDoor(1, 0);
    } else {
        SceAtExecute(0);
    }
    if (event == 1) {
        pPL->setNoSuspend(0);
        CamCtrl.Comeback(0);
        SceEventEnd(2);
    }
    SceExit();
}

static void liftStart()
{
    SndRoomStrStop(3);
    liftTask(0);
}

static void initLift()
{
    if ((pG->room_no_old == 0x221 || pG->room_no_old == 0x22B) && !SYS_CK(SYSTEM_FLAG_17) && !SYS_CK(SYSTEM_FLAG_0C)) {
        moveDoor(0, 1);
        SceExec(SCE_TASK_ANY, (void*)liftTask, (void*)1, 0, SCE_PRIORITY_2, NULL);
    } else {
        moveDoor(1, 1);
    }
    SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)liftStart, NULL, 1);
    SceAtSetActColor(3, SCEAT_ACT_COL_GREEN);
}
