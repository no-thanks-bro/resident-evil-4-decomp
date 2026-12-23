/* Room 40f: with Ada: the gate that an enemy shuts, and its switch */
#include "flag_rsf.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "main_mem.h"
#include "ps2snd.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R40F_SAVE_FLAG {
    RSF_GATE_SEEN = 3,               /* an enemy has shut the gate in front of the player */
    RSF_GATE_SHUT = 5,
    RSF_SWITCH_USED = 6,
    RSF_EM_SET = 7,
};

struct R40F_WORK {
    cEmWrap em[15];                  /* 0x00 */
};

static R40F_WORK* pWork;

static void setEnemies();
static void walkToSwitch();
static void gateClose();
static void gateCloseEnd();
static void useSwitch();
static void gateOpenEnd();
static void setGate(int closed);

void R40fInit()
{
    pWork = (R40F_WORK*)mem_calloc(sizeof(R40F_WORK), NULL, 0, true, 13, 16);
    if (!RSF_CK(pG->room_no, RSF_GATE_SEEN)) {
        SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)gateClose, NULL, 1);
    }
    SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)useSwitch, NULL, 1);
    if (RSF_CK(pG->room_no, RSF_GATE_SHUT)) {
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 0, 0x2001, 2, NULL, NULL);
        setGate(1);
    } else {
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 1, 0x2001, 2, NULL, NULL);
        setGate(0);
    }
    if (!RSF_CK(pG->room_no, RSF_EM_SET)) {
        SceAtDataSet_exec(0xE, SCE_LEVEL_ANY, 0, (void*)setEnemies, NULL, 1);
    }
    SmdSetTrans(0x15, 0);
}

void R40fMain()
{
}

/* Two enemies who come when the player reaches place 14. */
static void setEnemies()
{
    if (RSF_CK(pG->room_no, RSF_EM_SET)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_EM_SET);
    SceAtSetEnable(0xE, false);
    pWork->em[13].setEm(0xAE, -1, true, true, true);
    pWork->em[14].setEm(0xAF, -1, true, true, true);
    pWork->em[13].setFlag(1);
    pWork->em[14].setFlag(1);
    Vec pos = { -6970.0f, -2000.0f, -1215.0f };
    Vec pos2 = { -9220.0f, -2000.0f, -2190.0f };
    pWork->em[13].setGoto(&pos, 1);
    pWork->em[14].setGoto(&pos2, 1);
    SceExit();
}

/* An enemy goes to the switch of the gate. */
static void walkToSwitch()
{
    Vec pos = { 6630.0f, 0.0f, 3660.0f };

    pWork->em[4].setEm(0xA4, -1, true, true, true);
    cEmWrap* em = &pWork->em[4];
    em->setNoSuspend(true);
    em->setGoto(&pos, 4);
    while (em->ckGoto()) {
        SceSleep(1);
    }
    for (int i = 0; i < 20; i++) {
        SceSleep(1);
    }
}

static void gateClose()
{
    if (RSF_CK(pG->room_no, RSF_GATE_SHUT)) {
        return;
    }
    if (RSF_CK(pG->room_no, RSF_GATE_SEEN)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_GATE_SEEN);
    SceAtSetEnable(9, false);
    SceEventStart(true);
    SceSetEventCancel(true, (void*)gateCloseEnd, NULL, -1, true);
    CamCtrl.CutCall(6);
    walkToSwitch();
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    EffectEspDelete(0x2001, 2, NULL, NULL);
    EffectEspgenDelete(0x2001, 2, NULL);
    EffectEfmDelete(0x2001, 2, NULL);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 0, 0x2001, 2, NULL, NULL);
    SceMesCamSndSet(9, 8, 5, UP_CUT_ATTR_CAMERA_STAYS);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    gateCloseEnd();
}

static void gateCloseEnd()
{
    setGate(1);
    EffectEspDelete(0x2001, 2, NULL, NULL);
    EffectEspgenDelete(0x2001, 2, NULL);
    EffectEfmDelete(0x2001, 2, NULL);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 0, 0x2001, 2, NULL, NULL);
    pWork->em[4].setNoSuspend(false);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The player uses the switch: the gate opens, and more enemies come through it. */
static void useSwitch()
{
    int i;

    if (!RSF_CK(pG->room_no, RSF_GATE_SHUT)) {
        SceUpCut(6, -1, -1, UP_CUT_ATTR_CAMERA_STAYS);
        SceExit();
    }
    SceEventStart(true);
    SceMesCamSndSet(5, -1, -1, UP_CUT_ATTR_CAMERA_STAYS);
    if (SceMesGetSelection() != 1) {
        CamCtrl.Comeback(0);
        SceEventEnd(0);
        SceExit();
        return;
    }
    EffectEspDelete(0x2001, 2, NULL, NULL);
    EffectEspgenDelete(0x2001, 2, NULL);
    EffectEfmDelete(0x2001, 2, NULL);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 1, 0x2001, 2, NULL, NULL);
    SndCall(6, 7, NULL, 0, 0, NULL);
    SceMesCamSndSet(0xA, 8, 6, UP_CUT_ATTR_CAMERA_STAYS);
    pWork->em[13].destroy();
    pWork->em[14].destroy();
    pWork->em[6].destroy();
    pWork->em[7].destroy();
    pWork->em[2].destroy();
    if (!RSF_CK(pG->room_no, RSF_SWITCH_USED)) {
        int num = SceCountEmAlive(0x10, 0x20);
        if (num < 5) {
            pWork->em[8].setEm(0xA8, -1, true, true, true);
        }
        if (num < 6) {
            pWork->em[9].setEm(0xA9, -1, true, true, true);
        }
        if (num < 7) {
            pWork->em[10].setEm(0xAA, -1, true, true, true);
        }
        if (num < 8) {
            pWork->em[11].setEm(0xAB, -1, true, true, true);
        }
        if (num < 9) {
            pWork->em[12].setEm(0xAC, -1, true, true, true);
        }
        pWork->em[8].setNoSuspend(true);
        pWork->em[9].setNoSuspend(true);
        pWork->em[10].setNoSuspend(true);
        pWork->em[11].setNoSuspend(true);
        pWork->em[12].setNoSuspend(true);
    }
    SceSetEventCancel(true, (void*)gateOpenEnd, NULL, -1, true);
    CamCtrl.CutCall(7);
    pWork->em[8].setNoSuspend(true);
    pWork->em[9].setNoSuspend(true);
    pWork->em[10].setNoSuspend(true);
    pWork->em[11].setNoSuspend(true);
    pWork->em[12].setNoSuspend(true);
    pWork->em[8].setFlag(1);
    pWork->em[9].setFlag(1);
    pWork->em[10].setFlag(1);
    pWork->em[11].setFlag(1);
    pWork->em[12].setFlag(1);
    Vec pos = { 14280.0f, 0.0f, 3170.0f };
    Vec pos2 = { 10814.0f, 0.0f, 6055.0f };
    pWork->em[8].setGoto(&pos, 1);
    pWork->em[9].setGoto(&pos, 1);
    pWork->em[10].setGoto(&pos2, 1);
    pWork->em[11].setGoto(&pos2, 1);
    pWork->em[12].setGoto(&pos2, 1);
    for (i = 0; i < 20; i++) {
        SceSleep(1);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    if (!RSF_CK(pG->room_no, RSF_SWITCH_USED)) {
        for (i = 0; i < 30; i++) {
            SceSleep(1);
        }
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    gateOpenEnd();
}

static void gateOpenEnd()
{
    if (!RSF_CK(pG->room_no, RSF_SWITCH_USED)) {
        RSF_ON(pG->room_no, RSF_SWITCH_USED);
        pWork->em[8].setFlag(1);
        pWork->em[9].setFlag(1);
        pWork->em[10].setFlag(1);
        pWork->em[11].setFlag(1);
        pWork->em[12].setFlag(1);
        pWork->em[8].setNoSuspend(false);
        pWork->em[9].setNoSuspend(false);
        pWork->em[10].setNoSuspend(false);
        pWork->em[11].setNoSuspend(false);
        pWork->em[12].setNoSuspend(false);
    }
    setGate(0);
    EffectEspDelete(0x2001, 2, NULL, NULL);
    EffectEspgenDelete(0x2001, 2, NULL);
    EffectEfmDelete(0x2001, 2, NULL);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 1, 0x2001, 2, NULL, NULL);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void setGate(int closed)
{
    if (closed == 1) {
        SceAtSetEnable(0xD, true);
        SceAtSetEnable(1, false);
        RSF_ON(pG->room_no, RSF_GATE_SHUT);
        Flg_off(pG->door_flag, 125);
    } else {
        SceAtSetEnable(0xD, false);
        SceAtSetEnable(1, true);
        RSF_OFF(pG->room_no, RSF_GATE_SHUT);
        Flg_on(pG->door_flag, 125);
    }
}
