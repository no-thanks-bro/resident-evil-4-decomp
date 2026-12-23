#include "EtcModel.h"
#include "cam_ctrl.h"
#include "em_barred.h"
#include "em_window.h"
#include "em_wrap.h"
#include "flag_rsf.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

struct R40B_WORK {
};

static R40B_WORK* pWork;

static void lookItem();
static void setEnemies();

void R40bInit()
{
    cEmWindow* window;

    pWork = (R40B_WORK*)mem_calloc(sizeof(R40B_WORK), NULL, 0, true, 13, 16);
    if (getRoomEtcWindow(0xA, &window, 1) != 0) {
        window->SetEnableFence(false, cEmWindow::ENABLE_FENCE_ALL);
    }
    if (getRoomEtcWindow(0xB, &window, 1) != 0) {
        window->SetEnableFence(false, cEmWindow::ENABLE_FENCE_ALL);
    }
    cObj* obj = SmdGetObjPtr(6);
    if (obj) {
        obj->be_flag &= ~BE_TRANS;
    }
    if (!RSF_CK(pG->room_no, 0)) {
        SceExec(SCE_TASK_ANY, (void*)setEnemies, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!Flg_ck(pG->item_flag, 28)) {
        SceAtSetEnable(0x81, true);
        cModel* item = SceAtItemModelPtr(0x81);
        if (item) {
            item->setNoSuspend(1);
        }
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)lookItem, NULL, 1);
    }
}

void R40bMain()
{
}

/* Shows the item from near before the player takes it. */
static void lookItem()
{
    SceEventStart(false);
    LightMgr.onKind(0x7F);
    cModel* item = SceAtItemModelPtr(0x81);
    if (item) {
        item->setNoSuspend(1);
    }
    CamCtrl.CutCall(6);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceAtExecute(0x81);
    SceSleep(1);
    if (SceAtItemFlgCk(0x81) == 1) {
        SceAtSetEnable(1, false);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* Three enemies come when the player reaches place 2. */
static void setEnemies()
{
    cEmBarred* barred;

    getRoomEtcBarred(0x32, &barred, 1);
    while (SceAtHitCheck(2) != 1) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, 0);
    setEm(0x7A, -1, true, true, true);
    setEm(0x7B, -1, true, true, true);
    setEm(0x7C, -1, true, true, true);
    SceExit();
}
