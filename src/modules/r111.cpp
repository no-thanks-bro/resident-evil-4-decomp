/* Room 111: the village (r101) later, in a thunderstorm */
#include "new.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em_rack.h"
#include "em_set.h"
#include "em_window.h"
#include "est.h"
#include "flr_at.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "player.h"
#include "rnd.h"
#include "roomdata.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R111_SAVE_FLAG {
    RSF_EM_A1_SET = 0,
    RSF_EM_A6_SET = 1,
    RSF_AREA_0_EM_SET = 2,           /* both of the first area have come */
    RSF_EM_A7_SET = 3
};

/* What holds until the player leaves. */
enum R111_ROOM_FLAG {
    RMF_SMD_HIDDEN = 0               /* what stands in the way of two cameras */
};

struct R111_WORK {
    u8 field_0x00[0x1C];              /* 0x00 */
};

static R111_WORK* pWork;

void R111EmSet();
static void thunderTask();

void R111Init()
{
    cEmRack* rack;
    cEmWindow* window;

    pWork = (R111_WORK*)mem_calloc(sizeof(R111_WORK), NULL, 0, true, 13, 16);
    if (getRoomEtcRack(0xD, &rack, 1) != 0) {
        rack->setRange(0.0f, 1000.0f, 0.0f, 2000.0f);
    }
    if (getRoomEtcRack(0xF, &rack, 1) != 0) {
        rack->setRange(2000.0f, 2000.0f, 0.0f, 2600.0f);
    }
    if (getRoomEtcRack(0x11, &rack, 1) != 0) {
        rack->pos.x = 6656.0f;
        rack->pos.y = 902.0f;
        rack->pos.z = 8925.0f;
        rack->setRange(2000.0f, 800.0f, 0.0f, 4400.0f);
    }
    SceExec(SCE_TASK_ANY, (void*)thunderTask, NULL, 0, SCE_PRIORITY_2, NULL);
    EstSet(pPL, -1, NULL, NULL, 1, 0, 0x800, 0, NULL, NULL);
    EstSet(pPL, -1, NULL, NULL, 3, 1, 0x800, 0, NULL, NULL);
    STA_ON(STATUS_FLAG_35);
    if (getRoomEtcWindow(0, &window, 1) != 0) {
        window->SetBreakModel();
    }
    if (getRoomEtcWindow(0x13, &window, 1) != 0) {
        window->SetBreakModel();
    }
    FlrAtSetDefVal(0, 0, 3);
    SceExec(SCE_TASK_ANY, (void*)R111EmSet, NULL, 0, SCE_PRIORITY_2, NULL);
}

void R111Main()
{
    if ((u32) (CamCtrl.CurrentCameraNo() - 0xD) < 2) {
        if (!RMF_CK(RMF_SMD_HIDDEN)) {
            RMF_ON(RMF_SMD_HIDDEN);
            SmdSetTrans(0x1E, 0);
        }
    } else {
        if (RMF_CK(RMF_SMD_HIDDEN)) {
            RMF_OFF(RMF_SMD_HIDDEN);
            SmdSetTrans(0x1E, 1);
        }
    }
}

void R111EmSet()
{
    SceSleep(2);
    for (;;) {
        if (!RSF_CK(pG->room_no, RSF_EM_A7_SET) && Flg_ck(pG->loop_flag, 1)) {
            if (SceCountEmAlive(0x10, 0x20) < 5) {
                RSF_ON(pG->room_no, RSF_EM_A7_SET);
                EmSetFromList2(0xA7, 1);
            }
        }
        if (!RSF_CK(pG->room_no, RSF_AREA_0_EM_SET) && Flg_ck(pG->loop_flag, 0) && (SceCountEmAlive(0x10, 0x20) < 5)) {
            if (!RSF_CK(pG->room_no, RSF_EM_A1_SET)) {
                RSF_ON(pG->room_no, RSF_EM_A1_SET);
                EmSetFromList2(0xA1, 1);
            } else if (!RSF_CK(pG->room_no, RSF_EM_A6_SET)) {
                RSF_ON(pG->room_no, RSF_EM_A6_SET);
                RSF_ON(pG->room_no, RSF_AREA_0_EM_SET);
                EmSetFromList2(0xA6, 1);
            }
        }
        SceSleep(1);
    }
}

static void thunderTask()
{
    int wait;

    SceSleep(1);
    wait = (u8)(Rnd() % 30) * 5 + 0x5A;
    for (;;) {
        if (wait == 0) {
            if (!STA_CK(STATUS_FLAG_26)) {
                EstSet(NULL, -1, NULL, NULL, 1, 2, 1, 0, NULL, NULL);
            } else {
                EstSet(NULL, -1, NULL, NULL, 1, 0x10, 1, 0, NULL, NULL);
            }
            if (EffGetAreaState(0) != 0) {
                EstSet(NULL, -1, NULL, NULL, 1, 4, 0, 0, NULL, NULL);
            }
            if (EffGetAreaState(1) != 0) {
                EstSet(NULL, -1, NULL, NULL, 1, 6, 0, 0, NULL, NULL);
            }
            if (EffGetAreaState(2) != 0) {
                EstSet(NULL, -1, NULL, NULL, 1, 8, 0, 0, NULL, NULL);
            }
            if (EffGetAreaState(3) != 0) {
                EstSet(NULL, -1, NULL, NULL, 1, 0xA, 0, 0, NULL, NULL);
            }
            if (EffGetAreaState(4) != 0) {
                EstSet(NULL, -1, NULL, NULL, 1, 0xC, 0, 0, NULL, NULL);
            }
            if (EffGetAreaState(5) != 0) {
                EstSet(NULL, -1, NULL, NULL, 1, 0xE, 0, 0, NULL, NULL);
            }
            wait = (u8)(Rnd() % 30) * 5 + 0x5A;
            SceSndCallThunder();
        }
        wait--;
        SceSleep(1);
    }
}
