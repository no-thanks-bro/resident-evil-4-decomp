/* Room 201: the prisoner behind the gate, the wall with the three pieces, the fire that a switch puts out */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "area.h"
#include "cam_ctrl.h"
#include "datactrl.h"
#include "eff_sys.h"
#include "em.h"
#include "em10.h"
#include "em_barred.h"
#include "em_switch.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "game.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "model.h"
#include "obj14.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_obj.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R201_SAVE_FLAG {
    RSF_PRISONER_DEAD = 0,
    RSF_GATE_OPEN = 1,
    RSF_PRISONER_SEEN = 2,
    RSF_KNOCK_DONE = 4,
    RSF_FIRE_STOPPED = 5,
    RSF_PIECE_SET_0 = 6,
    RSF_PIECE_SET_1 = 7,
    RSF_PIECE_SET_2 = 8,
    RSF_WALL_CLOSED = 9,             /* it has come up before the player once */
    RSF_BELL_BROKEN_0 = 10,
    RSF_BELL_BROKEN_1 = 11,
    RSF_BOX_OPEN_0 = 12,
    RSF_BOX_OPEN_1 = 13
};

/* What holds until the player leaves. */
enum R201_ROOM_FLAG {
    RMF_GATE_MOVED_UP = 1,
    RMF_CANCEL_WALL = 2,             /* the player has skipped the scene */
    RMF_FIRE_SOUND_OFF = 3,
    RMF_FIRE_OFF = 4
};

struct R201_WORK {
    cEmSwitch* sw;                   /* 0x00: stops the fire */
    cEmBarred* barred;               /* 0x04 */
    u8 fire_kind;                    /* 0x08 */
    u32 fire_se[2];                  /* 0x0C */
    float gate_y;                    /* 0x14: its height when it is closed */
    Vec fire_pos[2];                 /* 0x20 */
    cDataUnit* evd;                  /* 0x40 */
    cEmWrap em2[3];                  /* 0x44 */
    cEmWrap em[3];                   /* 0x68 */
    u8 field_0x8c[0x4];              /* 0x8C */
    cModel* piece[3];                /* 0x90: the parts of the picture in the wall */
    cObjBell* bell[2];               /* 0x9C */
    cSceObj wall;                    /* 0xB0 */
    u32 str_id;                      /* 0x1F0 */
    u32 wall_se;                     /* 0x1F4 */
    int wall_kind;                   /* 0x1F8 */
};

static R201_WORK* pWork;

static void openBox(int no, bool opened);
static void openBoxTask(int no);
static void setOpenedBox(int no);
static void bellTask();
static void itemEvent();
static void wallCloseEnd();
static void wallCloseEvent();
static void setWall();
static void moveWall(int open, int now);
static void setPieces();
static bool putPiece(u32 no);
static void wallOpenEnd();
static void pieceTask();
static bool checkPieces();
static void lookPieces();
static void keyTask();
static void lookGate();
static void gateCloseEvent();
static void gateAtTask(int open);
static void moveGate(int open, int now);
static void chaseTask2();
static void chaseTask();
static void fireStopEnd();
static void fireStopEvent();
static void prisonerEventEnd();
static void prisonerEvent();
static void prisonerTask();
static void setFireSound(int stop);
static void setFire(int stop);
static void fireTask(int stop);
static void startEvent();
static void knockTask();

void R201Init()
{
    pWork = (R201_WORK*)mem_calloc(sizeof(R201_WORK), NULL, 0, true, 13, 16);
    SceAtSetEnable(0, false);
    SceAtSetEnable(1, false);
    setWall();
    if (!SCF_CK(SCENARIO_FLAG_23)) {
        SceAtSetEnable(0x25, false);
    } else {
        SceAtSetEnable(7, false);
        SceAtSetEnable(0x25, true);
        SceAtSetActColor(0x25, SCEAT_ACT_COL_GREEN);
    }
    if (!SceAtItemFlgCk(0x80)) {
        SceAtDataSet_exec(0x20, SCE_LEVEL_ANY, 0, (void*)itemEvent, NULL, 1);
        SceAtSetEnable(0x80, true);
        cModel* item = SceAtItemModelPtr(0x80);
        if (item) {
            item->setNoSuspend(1);
        }
    }
    SceAtSetEnable(0x29, false);
    if (!RSF_CK(pG->room_no, RSF_PRISONER_SEEN)) {
        SceAtDataSet_exec(0xF, SCE_LEVEL_ANY, 0, (void*)prisonerEvent, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_PRISONER_DEAD)) {
        cEmWrap em;

        em.setEm(0x56, 2, false, true, true);
        if (em.getPtr()) {
            ((cEm10*)em.getPtr())->setEvtMotion(DataAdr(pG->room_data, 32), 0, DataAdr(pG->room_data, 33), 0);
        }
        SceAtDataSet_exec(0x10, SCE_LEVEL_ANY, 0, (void*)prisonerTask, NULL, 1);
    } else {
        cObj* obj = SmdGetObjPtr(0x57);
        if (obj) {
            obj->be_flag &= ~BE_TRANS;
        }
        if (SYS_CK(SYSTEM_FLAG_17) || pG->room_no_old == 0x203 || pG->room_no_old == 0xFFF) {
            if (RSF_CK(pG->room_no, RSF_FIRE_STOPPED)) {
                SceAtDataSet_exec(0xC, SCE_LEVEL_ANY, 0, (void*)chaseTask, NULL, 1);
            }
        }
    }
    pWork->gate_y = SmdGetObjPtr(0x53)->pos.y;
    if (!Flg_ck(pG->door_flag, 16)) {
        moveGate(0, 1);
        SceAtDataSet_exec(0xB, SCE_LEVEL_ANY, 0, (void*)lookGate, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)keyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else if (RSF_CK(pG->room_no, RSF_GATE_OPEN)) {
        moveGate(1, 1);
    } else {
        moveGate(0, 1);
    }
    getRoomEtcBarred(0x10, &pWork->barred, 1);
    getRoomEtcSwitch(0x1C, &pWork->sw, 1);
    if (pWork->barred && pWork->sw) {
        pWork->sw->setOpenOnly();
        if (!RSF_CK(pG->room_no, RSF_FIRE_STOPPED)) {
            pWork->barred->setClosed();
            pWork->sw->setClosed();
            SceExec(SCE_TASK_ANY, (void*)fireTask, NULL, 0, SCE_PRIORITY_2, NULL);
        } else {
            pWork->barred->setOpened();
            pWork->sw->setOpened();
            SceAtSetEnable(0, false);
            SceAtSetEnable(1, false);
            SceAtSetEnable(3, false);
            SceAtSetEnable(0x28, false);
            SceAtSetEnable(5, false);
        }
    }
    if (!SCF_CK(SCENARIO_FLAG_0F)) {
        pWork->evd = DC.setData(EvtMgr.NameChange("evd/r201s00.evd"));
        EmReadSearch(0x1B, NULL, 0);
        SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)startEvent, NULL, 1);
    } else {
        EmReadSearch(0x1B, NULL, 0);
    }
    if (!RSF_CK(pG->room_no, RSF_KNOCK_DONE)) {
        SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)knockTask, NULL, 1);
    }
    Vec pos;
    Vec ang;
    if (!RSF_CK(pG->room_no, RSF_BELL_BROKEN_0)) {
        pos.x = 27273.0f;
        pos.y = 178.0f;
        pos.z = -33277.0f;
        ang.x = 0.0f;
        ang.y = PI;
        ang.z = 0.0f;
        pWork->bell[0] = SetObjBell(DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), &pos, &ang);
    }
    if (!RSF_CK(pG->room_no, RSF_BELL_BROKEN_1)) {
        pos.x = 26972.0f;
        pos.y = 178.0f;
        pos.z = -50004.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        pWork->bell[1] = SetObjBell(DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), &pos, &ang);
    }
    SceExec(SCE_TASK_ANY, (void*)bellTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceSetItemEvent(0x26, 0x8F, RSF_BOX_OPEN_0, 0x10, (void*)openBoxTask, (void*)setOpenedBox, NULL, false);
    SceSetItemEvent(0x27, 0x90, RSF_BOX_OPEN_1, 0x11, (void*)openBoxTask, (void*)setOpenedBox, (void*)1, false);
    SceAtPtr(0x26)->act_type = ACTION_TYPE_CHECK;
    SceAtPtr(0x27)->act_type = ACTION_TYPE_CHECK;
}

void R201Main()
{
}

/* The two boxes; `opened` = without the movement. */
static void openBox(int no, bool opened)
{
    switch (no) {
    case 0: {
        OpenBoxMain(OPEN_BOX_FALL_TILT, opened, 0x15, 0x63, -1, -1);
        cObj* obj = SmdGetObjPtr(0x63);
        if (obj) {
            obj->pos.x = 4569.0f;
            obj->pos.y = 8756.0f;
            obj->pos.z = -44044.0f;
            obj->ang.x = 1.5707964f;
            obj->ang.y = -0.39f;
            obj->ang.z = 0.0f;
            obj->parts->ang.x = 0.0f;
            obj->parts->ang.y = 0.0f;
            obj->parts->ang.z = 0.0f;
            setPosAng(obj, obj->pos, obj->ang);
        }
        break;
    }
    case 1: {
        OpenBoxMain(OPEN_BOX_FALL, opened, 0x15, 0x40, -1, -1);
        cObj* obj = SmdGetObjPtr(0x40);
        if (obj) {
            obj->pos.x = 24520.0f;
            obj->pos.y = 2000.0f;
            obj->pos.z = -22563.0f;
            obj->ang.x = -1.5707964f;
            obj->ang.y = -0.23f;
            obj->ang.z = 0.0f;
            obj->parts->ang.x = 0.0f;
            obj->parts->ang.y = 0.0f;
            obj->parts->ang.z = 0.0f;
            setPosAng(obj, obj->pos, obj->ang);
        }
        break;
    }
    }
}

static void openBoxTask(int no)
{
    openBox(no, false);
}

static void setOpenedBox(int no)
{
    openBox(no, true);
    SceExit();
}

static void bellTask()
{
    if (RSF_CK(pG->room_no, RSF_BELL_BROKEN_0)) {
        SceAtSetEnable(0x24, false);
    }
    if (RSF_CK(pG->room_no, RSF_BELL_BROKEN_1)) {
        SceAtSetEnable(0x23, false);
    }
    if (!isJapanese()) {
        SceAtSetEnable(0x24, false);
        SceAtSetEnable(0x23, false);
    }
    while (!RSF_CK(pG->room_no, RSF_BELL_BROKEN_0) || !RSF_CK(pG->room_no, RSF_BELL_BROKEN_1)) {
        if (!RSF_CK(pG->room_no, RSF_BELL_BROKEN_0)) {
            if (pWork->bell[0] && pWork->bell[0]->ckBreak() == true) {
                RSF_ON(pG->room_no, RSF_BELL_BROKEN_0);
                SceAtSetEnable(0x24, false);
            }
        }
        if (!RSF_CK(pG->room_no, RSF_BELL_BROKEN_1)) {
            if (pWork->bell[1] && pWork->bell[1]->ckBreak() == true) {
                RSF_ON(pG->room_no, RSF_BELL_BROKEN_1);
                SceAtSetEnable(0x23, false);
            }
        }
        SceSleep(1);
    }
    SceExit();
}

static void itemEvent()
{
    SceEventStart(false);
    LightMgr.onKind(0x7F);
    CamCtrl.CutCall(0xC);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceAtExecute(0x80);
    while (!SceAtItemFlgCk(0x80)) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void wallCloseEnd()
{
    if (RMF_CK(RMF_CANCEL_WALL)) {
        SndStop(pWork->wall_se, 0);
        EffectEspDelete(0, pWork->wall_kind, NULL, NULL);
        EffectEspgenDelete(0, pWork->wall_kind, NULL);
        EffectEfmDelete(0, pWork->wall_kind, NULL);
        pWork->wall.setEndPos();
        SceAtSetEnable(0x1A, true);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The wall comes up before the player. */
static void wallCloseEvent()
{
    RSF_ON(pG->room_no, RSF_WALL_CLOSED);
    Flg_off(pG->door_flag, 52);
    RMF_OFF(RMF_CANCEL_WALL);
    SceSetEventCancel(true, (void*)wallCloseEnd, NULL, RMF_CANCEL_WALL, true);
    SceEventStart(true);
    EffectEventDelete();
    CamCtrl.CutCall(0xA);
    SceSleep(15);
    moveWall(0, 0);
    SceSleep(15);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    wallCloseEnd();
}

static void setWall()
{
    if (!RSF_CK(pG->room_no, RSF_WALL_CLOSED)) {
        moveWall(1, 1);
        SceAtDataSet_exec(0x22, SCE_LEVEL_ANY, 0, (void*)wallCloseEvent, NULL, 1);
    } else if (RSF_CK(pG->room_no, RSF_PIECE_SET_0) && RSF_CK(pG->room_no, RSF_PIECE_SET_1) && RSF_CK(pG->room_no, RSF_PIECE_SET_2)) {
        moveWall(1, 1);
        SceAtSetEnable(0x94, false);
        SceAtSetEnable(0x95, false);
        SceAtSetEnable(0x96, false);
        return;
    } else {
        moveWall(0, 1);
    }
    setPieces();
    SceExec(SCE_TASK_ANY, (void*)pieceTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtDataSet_exec(0x1B, SCE_LEVEL_ANY, 0, (void*)lookPieces, NULL, 1);
}

/* The wall goes down or up; `now` = without the movement. */
static void moveWall(int open, int now)
{
    cObj* obj = SmdGetObjPtr(0x5C);
    if (obj) {
        Vec pos = { 0.0f, -6012.0f, 0.0f };

        if (now == true) {
            pWork->wall_kind = EspPullCoreKind();
            pWork->wall.initMove1_pos(obj, 120, pos, 10.0f, 10.0f);
            pWork->wall.setVibration(10, 10, 2.0f, 0.5f, 2.0f);
            if (open == true) {
                SceAtSetEnable(0x1A, false);
                pWork->wall.setReverse(true);
            } else {
                SceAtSetEnable(0x1A, true);
                pWork->wall.setReverse(false);
            }
        } else {
            pWork->wall_se = SndCall(6, 0x12, NULL, 0, 0, NULL);
            if (open == true) {
                pWork->wall.addChild(pWork->piece[0]);
                pWork->wall.addChild(pWork->piece[1]);
                pWork->wall.addChild(pWork->piece[2]);
                pWork->wall.setReverse(false);
                EstSet(NULL, -1, NULL, NULL, 1, 8, 1, pWork->wall_kind, NULL, NULL);
            } else {
                pWork->wall.setReverse(true);
                EstSet(NULL, -1, NULL, NULL, 1, 9, 1, pWork->wall_kind, NULL, NULL);
            }
            for (;;) {
                if (open == true) {
                    if (!pWork->wall.move()) {
                        SceAtSetEnable(0x1A, false);
                        break;
                    }
                } else {
                    if (!pWork->wall.move()) {
                        SceAtSetEnable(0x1A, true);
                        break;
                    }
                }
                SceSleep(1);
            }
            SndCall(6, 0x13, NULL, 0, 0, NULL);
        }
    }
}

/* The three parts of the picture that are in the wall already */
static void setPieces()
{
    SceAtSetEnable(0x94, true);
    SceAtSetEnable(0x95, true);
    SceAtSetEnable(0x96, true);
    pWork->piece[0] = SceAtItemModelPtr(0x94);
    pWork->piece[1] = SceAtItemModelPtr(0x95);
    pWork->piece[2] = SceAtItemModelPtr(0x96);
    pWork->piece[0]->pos.x = 141.0f;
    pWork->piece[0]->pos.y = 3908.0f;
    pWork->piece[0]->pos.z = -31679.0f;
    pWork->piece[1]->pos.x = 517.0f;
    pWork->piece[1]->pos.y = 3908.0f;
    pWork->piece[1]->pos.z = -31679.0f;
    pWork->piece[2]->pos.x = 858.0f;
    pWork->piece[2]->pos.y = 3908.0f;
    pWork->piece[2]->pos.z = -31679.0f;
    pWork->piece[0]->setNoSuspend(1);
    pWork->piece[1]->setNoSuspend(1);
    pWork->piece[2]->setNoSuspend(1);
    pWork->piece[0]->light_info.flag &= ~0x20;
    pWork->piece[0]->light_info.flag |= 0x10;
    pWork->piece[1]->light_info.flag &= ~0x20;
    pWork->piece[1]->light_info.flag |= 0x10;
    pWork->piece[2]->light_info.flag &= ~0x20;
    pWork->piece[2]->light_info.flag |= 0x10;
    SceAtSetEnable(0x94, false);
    SceAtSetEnable(0x95, false);
    SceAtSetEnable(0x96, false);
    if (RSF_CK(pG->room_no, RSF_PIECE_SET_0)) {
        SceAtSetEnable(0x94, true);
    }
    if (RSF_CK(pG->room_no, RSF_PIECE_SET_1)) {
        SceAtSetEnable(0x95, true);
    }
    if (RSF_CK(pG->room_no, RSF_PIECE_SET_2)) {
        SceAtSetEnable(0x96, true);
    }
}

/* Puts one part into the wall; true = that was the last one. */
static bool putPiece(u32 no)
{
    bool all = false;

    SceEventStart(false);
    CamCtrl.CutCall(0xD);
    SceSleep(15);
    SndCall(6, 0x14, NULL, 0, 0, NULL);
    switch (no) {
    case 0:
        RSF_ON(pG->room_no, RSF_PIECE_SET_0);
        SceAtSetEnable(0x94, true);
        break;
    case 1:
        RSF_ON(pG->room_no, RSF_PIECE_SET_1);
        SceAtSetEnable(0x95, true);
        break;
    case 2:
        RSF_ON(pG->room_no, RSF_PIECE_SET_2);
        SceAtSetEnable(0x96, true);
        break;
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    if (checkPieces() == true) {
        all = true;
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    return all;
}

static void wallOpenEnd()
{
    if (RMF_CK(RMF_CANCEL_WALL)) {
        SndStop(pWork->wall_se, 0);
        EffectEspDelete(0, pWork->wall_kind, NULL, NULL);
        EffectEspgenDelete(0, pWork->wall_kind, NULL);
        EffectEfmDelete(0, pWork->wall_kind, NULL);
        pWork->wall.setEndPos();
        SceAtSetEnable(0x1A, false);
    }
    if (pWork->piece[0]) {
        pWork->piece[0]->be_flag &= ~BE_TRANS;
    }
    if (pWork->piece[1]) {
        pWork->piece[1]->be_flag &= ~BE_TRANS;
    }
    if (pWork->piece[2]) {
        pWork->piece[2]->be_flag &= ~BE_TRANS;
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SCF_ON(SCENARIO_FLAG_45);
    Flg_on(pG->door_flag, 52);
    SceExit();
}

/* Waits until the three parts are in the wall, then it opens. */
static void pieceTask()
{
    for (;;) {
        if (ItemMgr.check(ITEM_LION_ORNAMENT) == true && putPiece(0) == true) {
            break;
        }
        if (ItemMgr.check(ITEM_GOAT_ORNAMENT) == true && putPiece(1) == true) {
            break;
        }
        if (ItemMgr.check(ITEM_SERPENT_ORNAMENT) == true && putPiece(2) == true) {
            break;
        }
        SceSleep(1);
    }
    SceAtSetEnable(0x1B, false);
    RMF_OFF(RMF_CANCEL_WALL);
    SceEventStart(false);
    CamCtrl.CutCall(0xE);
    SceSleep(15);
    SceSetEventCancel(true, (void*)wallOpenEnd, NULL, RMF_CANCEL_WALL, true);
    moveWall(1, 0);
    SceSleep(15);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    wallOpenEnd();
}

/* Are all three parts in the wall? If not, a message says how many are missing. */
static bool checkPieces()
{
    u32 num = 0;

    if (RSF_CK(pG->room_no, RSF_PIECE_SET_0)) {
        num++;
    }
    if (RSF_CK(pG->room_no, RSF_PIECE_SET_1)) {
        num++;
    }
    if (RSF_CK(pG->room_no, RSF_PIECE_SET_2)) {
        num++;
    }
    switch (num) {
    case 0:
        SceMesSet(3, 0, 1, 100, mesBottom());
        break;
    case 1:
        SceMesSet(4, 0, 1, 100, mesBottom());
        break;
    case 2:
        SceMesSet(4, 0, 1, 100, mesBottom());
        break;
    case 3:
        return true;
    }
    return false;
}

static void lookPieces()
{
    SceEventStart(false);
    CamCtrl.CutCall(0xD);
    SceSleep(15);
    checkPieces();
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    if (ItemMgr.num(ITEM_LION_ORNAMENT) || ItemMgr.num(ITEM_GOAT_ORNAMENT) || ItemMgr.num(ITEM_SERPENT_ORNAMENT)) {
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    }
    SceEventEnd(0);
    SceExit();
}

/* Waits until the key of the gate is used. */
static void keyTask()
{
    while (ItemMgr.check(ITEM_PRISON_KEY) != 1) {
        SceSleep(1);
    }
    SceEventStart(false);
    pPL->setNoSuspend(1);
    if (pSUB) {
        pSUB->setNoSuspend(1);
    }
    Flg_on(pG->door_flag, 16);
    SceAtSetEnable(0xB, false);
    SceUpCut(1, -1, 1, UP_CUT_ATTR_NONE);
    pPL->setNoSuspend(0);
    if (pSUB) {
        pSUB->setNoSuspend(0);
    }
    SceEventEnd(0);
    RSF_ON(pG->room_no, RSF_GATE_OPEN);
    Flg_on(pG->door_flag, 67);
    GameSave.save(pSaveData, -1);
    SceSleep(12);
    moveGate(1, 0);
    SceExit();
}

static void lookGate()
{
    SceUpCut(0, -1, 0, UP_CUT_ATTR_CAMERA_STAYS);
    if (!ItemMgr.num(ITEM_PRISON_KEY)) {
        CamCtrl.Comeback(0);
    } else {
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    }
    SceExit();
}

static void gateCloseEvent()
{
    SceEventStart(true);
    CamCtrl.CutCall(5);
    SceSleep(15);
    moveGate(0, 0);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSleep(15);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The wall of the gate goes when it is high enough. */
static void gateAtTask(int open)
{
    if (open == true) {
        RSF_ON(pG->room_no, RSF_GATE_OPEN);
        Flg_on(pG->door_flag, 67);
        cObj* obj = SmdGetObjPtr(0x53);
        while (obj->pos.y - pWork->gate_y < 1600.0f) {
            SceSleep(1);
        }
        SceAtSetEnable(0xA, false);
    } else {
        RSF_OFF(pG->room_no, RSF_GATE_OPEN);
        Flg_off(pG->door_flag, 67);
        SceAtSetEnable(0xA, true);
        if (pSUB && SceAtHitCheck(0x2A) == true) {
            pSUB->setPos(pSUB->pos.x, 2000.0f, -37000.0f);
        }
    }
    SceExit();
}

/* Opens or closes the gate; `now` = without the movement. */
static void moveGate(int open, int now)
{
    if (open == true) {
        if (RMF_CK(RMF_GATE_MOVED_UP)) {
            return;
        }
        RMF_ON(RMF_GATE_MOVED_UP);
    } else {
        if (!RMF_CK(RMF_GATE_MOVED_UP)) {
            return;
        }
        RMF_OFF(RMF_GATE_MOVED_UP);
    }
    cObj* obj = SmdGetObjPtr(0x53);
    obj->be_flag |= BE_MOVE;
    if (now == true) {
        if (open == true) {
            SceAtSetEnable(0xA, false);
            obj->pos.y += 2600.0f;
        } else {
            SceAtSetEnable(0xA, true);
        }
    } else {
        float speed = 0.0f;

        if (open == true) {
            SndCall(6, 0x24, NULL, 0, 0, NULL);
        } else {
            SndCall(6, 0x26, NULL, 0, 0, NULL);
        }
        SceExec(SCE_TASK_ANY, (void*)gateAtTask, (void*)open, 0, SCE_PRIORITY_2, NULL);
        if (open == true) {
            EstSet(NULL, -1, NULL, NULL, 1, 10, 1, 0, NULL, NULL);
        } else {
            EstSet(NULL, -1, NULL, NULL, 1, 11, 1, 0, NULL, NULL);
        }
        for (;;) {
            if (open == true) {
                obj->pos.y += 2600.0f / 45.0f;
                if (obj->pos.y > pWork->gate_y + 2600.0f) {
                    obj->pos.y = pWork->gate_y + 2600.0f;
                    SndCall(6, 0x25, NULL, 0, 0, NULL);
                    return;
                }
            } else {
                obj->pos.y -= speed;
                speed += 20.0f;
                if (obj->pos.y < pWork->gate_y) {
                    obj->pos.y = pWork->gate_y;
                    SndCall(6, 0x27, NULL, 0, 0, NULL);
                    return;
                }
            }
            SceSleep(1);
        }
    }
}

/* Three more come when the player is on his way. */
static void chaseTask2()
{
    Vec pos;

    while (SceAtHitCheck(0x12) != true && SceAtHitCheck(0x16) != true) {
        SceSleep(1);
    }
    pWork->em2[0].setPtr(0x58, 2, false);
    pWork->em2[1].setPtr(0x59, 2, false);
    pWork->em2[2].setPtr(0x5A, 2, false);
    pWork->em2[2].setFlag(1);
    SceSleep(60);
    AreaGetCenterPos(pos, SceAtPtr(0x13)->area);
    pWork->em2[0].setGoto(&pos, 1);
    SceSleep(15);
    AreaGetCenterPos(pos, SceAtPtr(0x14)->area);
    pWork->em2[1].setGoto(&pos, 1);
    SceSleep(150);
    for (;;) {
        if (pWork->em2[2].isAlive() == true && ((cEm10*)pWork->em2[2].getPtr())->ckBombFire()) {
            SceSleep(1);
        } else {
            break;
        }
    }
    AreaGetCenterPos(pos, SceAtPtr(0x15)->area);
    pWork->em2[2].setGoto(&pos, 1);
    SceExit();
}

static void chaseTask()
{
    Vec pos;

    pWork->em[0].setPtr(0x57, 2, false);
    pWork->em[1].setPtr(0x5B, 2, false);
    pWork->em[2].setPtr(0x5C, 2, false);
    SceExec(SCE_TASK_ANY, (void*)chaseTask2, NULL, 0, SCE_PRIORITY_2, NULL);
    AreaGetCenterPos(pos, SceAtPtr(0xD)->area);
    pWork->em[0].setGoto(&pos, 2);
    while (pWork->em[0].ckGoto()) {
        SceSleep(1);
    }
    AreaGetCenterPos(pos, SceAtPtr(0x18)->area);
    pWork->em[1].setGoto(&pos, 11);
    pWork->em[2].setGoto(&pos, 11);
    SceSleep(30);
    AreaGetCenterPos(pos, SceAtPtr(0x17)->area);
    pWork->em[0].setGoto(&pos, 1);
    while (pWork->em[0].ckGoto()) {
        SceSleep(1);
    }
    pWork->em[0].clearFindPL();
    pWork->em[0].setFlag(0x10);
    SceExit();
}

static void fireStopEnd()
{
    if (!RMF_CK(RMF_FIRE_SOUND_OFF)) {
        setFireSound(1);
    }
    if (!RMF_CK(RMF_FIRE_OFF)) {
        setFire(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pPL->setNoSuspend(0);
    if (RSF_CK(pG->room_no, RSF_PRISONER_DEAD)) {
        SceAtDataSet_exec(0xC, SCE_LEVEL_ANY, 0, (void*)chaseTask, NULL, 1);
    }
    SceExit();
}

static void fireStopEvent()
{
    pPL->setNoSuspend(1);
    pWork->sw->setNoSuspend(1);
    SceSetEventCancel(true, (void*)fireStopEnd, NULL, -1, true);
    SceEventStart(true);
    CamCtrl.CutCall(6);
    RMF_ON(RMF_FIRE_SOUND_OFF);
    setFireSound(1);
    SndCall(6, 0xC, NULL, 0, 0, NULL);
    SndCall(6, 0xD, NULL, 0, 0, NULL);
    SceSleep(60);
    RMF_ON(RMF_FIRE_OFF);
    setFire(1);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    fireStopEnd();
}

static void prisonerEventEnd()
{
    cEmWrap em;

    em.setPtr(0x56, -1, true);
    em.setNoSuspend(false);
    SndStrReq(pWork->str_id, 4, 200, 0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The view of the one who is chained to the wall */
static void prisonerEvent()
{
    SceSetEventCancel(true, (void*)prisonerEventEnd, NULL, -1, true);
    SceEventStart(true);
    EffectEventDelete();
    RSF_ON(pG->room_no, RSF_PRISONER_SEEN);
    cEmWrap em;
    em.setPtr(0x56, 2, false);
    em.setNoSuspend(true);
    pWork->str_id = SndStrReq(0, 0x1E, 0x80000003, 0, 0, 0.0f);
    CamCtrl.CutCall(9);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(7);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    prisonerEventEnd();
}

/* He wakes up; the gate is closed until he is dead. */
static void prisonerTask()
{
    cEmWrap em;

    em.setPtr(0x56, 2, false);
    em.setFlag(1);
    EstSet(NULL, -1, NULL, NULL, 1, 4, 0, 0, NULL, NULL);
    SndRoomStrStart(1, 0, true);
    SceAtSetEnable(0x29, true);
    SceAtDataSet_exec(0x11, SCE_LEVEL_ANY, 0, (void*)gateCloseEvent, NULL, 1);
    SceSleep(17);
    cObj* obj = SmdGetObjPtr(0x57);
    if (obj) {
        obj->be_flag &= ~BE_TRANS;
    }
    while (em.isActive() == true) {
        if (DebugTrg(0) == 1) {
            if (em.getPtr()) {
                em.getPtr()->hp = 1;
            }
        }
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_PRISONER_DEAD);
    if (!RMF_CK(RMF_GATE_MOVED_UP)) {
        SceEventStart(false);
        CamCtrl.CutCall(5);
        SceSleep(15);
        moveGate(1, 0);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        SceSleep(15);
        CamCtrl.Comeback(0);
        SceEventEnd(0);
    }
    SceAtSetEnable(0x29, false);
    SceAtSetEnable(0x11, false);
    SndRoomStrStop(3);
    if (RSF_CK(pG->room_no, RSF_FIRE_STOPPED)) {
        SceAtDataSet_exec(0xC, SCE_LEVEL_ANY, 0, (void*)chaseTask, NULL, 1);
    }
    SceExit();
}

static void setFireSound(int stop)
{
    pWork->fire_pos[0].x = 41100.0f;
    pWork->fire_pos[0].y = 3500.0f;
    pWork->fire_pos[0].z = -41000.0f;
    pWork->fire_pos[1].x = 41100.0f;
    pWork->fire_pos[1].y = 3500.0f;
    pWork->fire_pos[1].z = -41000.0f;
    if (stop == true) {
        if (pWork->fire_se[0]) {
            SndStop(pWork->fire_se[0], 0);
            SndCall(6, 0xC, &pWork->fire_pos[0], 0, 0, NULL);
            pWork->fire_se[0] = 0;
        }
        if (pWork->fire_se[1]) {
            SndStop(pWork->fire_se[1], 0);
            SndCall(6, 0xD, &pWork->fire_pos[0], 0, 0, NULL);
            pWork->fire_se[1] = 0;
        }
    } else {
        pWork->fire_se[0] = SndCall(6, 0xA, &pWork->fire_pos[0], 0, 0, NULL);
        pWork->fire_se[1] = SndCall(6, 0xB, &pWork->fire_pos[0], 0, 0, NULL);
    }
}

static void setFire(int stop)
{
    pWork->fire_pos[0].x = 41100.0f;
    pWork->fire_pos[0].y = 3500.0f;
    pWork->fire_pos[0].z = -41000.0f;
    pWork->fire_pos[1].x = 41100.0f;
    pWork->fire_pos[1].y = 3500.0f;
    pWork->fire_pos[1].z = -41000.0f;
    if (stop == true) {
        RSF_ON(pG->room_no, RSF_FIRE_STOPPED);
        pWork->barred->setOpen(0);
        EffectEspgenDelete(0, pWork->fire_kind, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 3, 1, 0, NULL, NULL);
        SceAtSetEnable(0, false);
        SceAtSetEnable(1, false);
        SceAtSetEnable(3, false);
        SceAtSetEnable(0x28, false);
        SceAtSetEnable(5, false);
    } else {
        RSF_OFF(pG->room_no, RSF_FIRE_STOPPED);
        pWork->barred->setClose(0);
        EstSet(NULL, -1, NULL, NULL, 1, 0, 1, pWork->fire_kind, NULL, NULL);
        SceAtSetEnable(3, true);
        SceAtSetEnable(0x28, true);
        SceAtSetEnable(5, true);
        if (!SceAtHitCheck(2)) {
            SceAtSetEnable(0, true);
            SceAtPtr(3)->damage.ang = 0.0f;
            SceAtPtr(0x28)->damage.ang = 0.0f;
        } else {
            SceAtSetEnable(1, true);
            SceAtPtr(3)->damage.ang = PI;
            SceAtPtr(0x28)->damage.ang = PI;
        }
    }
}

/* The fire in the corridor, until the lever is pulled */
static void fireTask(int stop)
{
    pWork->fire_kind = EspPullCoreKind();
    setFireSound(stop);
    setFire(stop);
    if (stop != true) {
        do {
            if (pWork->sw && pWork->sw->ckOpen() == true) {
                SndCall(6, 0x23, NULL, 0, 0, NULL);
                SceExec(SCE_TASK_ANY, (void*)fireStopEvent, NULL, 0, SCE_PRIORITY_2, NULL);
                break;
            }
            SceSleep(1);
        } while (stop != true);
    }
    SceExit();
}

static void startEvent()
{
    SCF_ON(SCENARIO_FLAG_0F);
    SceEventStart(false);
    SYS_ON(SYSTEM_FLAG_15);
    SceSleep(2);
    EvtMgr.EvtReadExec("event/evd/r201s00.evd", 0, 0x20);
    SceEventEnd(0);
    OpeOwTypeSet(4);
    SceExit();
}

static void knockTask()
{
    RSF_ON(pG->room_no, RSF_KNOCK_DONE);
    SndCall(6, 3, NULL, 0, 0, NULL);
    for (int i = 0; i < 120; i++) {
        if (SCF_CK(SCENARIO_FLAG_0F)) {
            SceExit();
        }
        SceSleep(1);
    }
    SndCall(6, 3, NULL, 0, 0, NULL);
    SceExit();
}
