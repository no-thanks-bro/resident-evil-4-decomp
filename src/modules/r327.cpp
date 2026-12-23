/* Room 327: the gate with two slots for a card */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em10.h"
#include "em_ctrl.h"
#include "em_door.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "game.h"
#include "global.h"
#include "item.h"
#include "item_model.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "obj.h"
#include "player.h"
#include "ps2snd.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_obj.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "vu0math.h"

/* What the game remembers of this room. */
enum R327_SAVE_FLAG {
    RSF_SLOT0_USED = 0,
    RSF_SLOT1_USED = 1,
    RSF_LEADER_CAME = 2,
    RSF_BOX0_OPEN = 3,
    RSF_BOX1_OPEN = 4,
    RSF_BOX2_OPEN = 5,
    RSF_BOX3_OPEN = 6,
    RSF_BOX4_OPEN = 7,
    RSF_BOX5_OPEN = 9,
    RSF_CARD_USED = 11,
    RSF_SLOTS_LOCKED = 12,
    RSF_LOCK_SEEN = 13,              /* the scene in which an enemy locks them */
    RSF_BOX6_OPEN = 14,
    RSF_SAVED = 15,
    RSF_DOOR_EM_SET = 16,            /* the two who wait behind the door */
};

/* What holds until the player leaves. */
enum R327_ROOM_FLAG {
    RMF_CANCEL = 0,                  /* the player has cancelled the scene, whichever it is */
    RMF_AMBUSH_SIDE2 = 1,            /* those from the other side come too */
};

#define EM_NUM 33
#define GATE_OBJ 0x52
#define GATE_HEIGHT 9400.0f
#define CARD_ITEM 0x74

/* Leads an enemy over a few places, at a run. */
class cEmRun : public cEmControl {
public:
    int active;                      /* 0x220 */
    /* size 0x230 */

    int SetRoute(int no, Vec* pos, int num);
    int Move();
};

struct R327_EM {
    int used;                        /* 0x000 */
    cEmRun run;                      /* 0x010 */
    u32 list_no;                     /* 0x240 */
    /* size 0x250 */
};

struct R327_WORK {
    R327_EM info[EM_NUM];            /* 0x0000 */
    cEmWrap em[EM_NUM];              /* 0x4C50 */
    cEmWrap event_em;                /* 0x4DDC: only in the scene with the card */
    cObj* card;                      /* 0x4DE8 */
    int em_on;                       /* 0x4DEC: 0 = the enemies of the room are gone for good */
    int em_count;                    /* 0x4DF0 */
    /* size 0x4E00 */
};

#define setRoomEm(em_no, list)                                                                                         \
    pWork->em[em_no].setEm(list, 7, false, true, true);                                                                \
    pWork->info[em_no].used = 1;                                                                                       \
    pWork->info[em_no].list_no = list

/* An enemy of the room and his line in the list of the stage. */
struct EM_TBL {
    int no;                          /* 0x00 */
    int list_no;                     /* 0x04 */
};

static R327_WORK* pWork;

static EM_TBL first_tbl[9] = {
    { 0, 0x79 }, { 1, 0x7A }, { 4, 0x7D }, { 5, 0x81 }, { 6, 0x82 }, { 7, 0x85 }, { 8, 0x86 }, { 9, 0x8E }, { 31, 0x9C },
};
static EM_TBL add_tbl0[2] = { { 18, 0x8B }, { 20, 0x90 } };
static EM_TBL add_tbl1[3] = { { 15, 0x80 }, { 16, 0x87 }, { 17, 0x88 } };
static EM_TBL add_tbl2[2] = { { 11, 0x7E }, { 12, 0x7F } };
static EM_TBL add_tbl3[2] = { { 13, 0x89 }, { 14, 0x8A } };
/* Not used: the same four as in the first line of gate_tbl. */
static EM_TBL back_tbl[4] = { { 25, 0x94 }, { 26, 0x96 }, { 29, 0x99 }, { 30, 0x9A } };
static EM_TBL gate_tbl[2][4] = {
    { { 25, 0x94 }, { 26, 0x96 }, { 29, 0x99 }, { 30, 0x9A } },
    { { 24, 0x92 }, { 23, 0x91 }, { 28, 0x98 }, { 27, 0x97 } },
};

static void addEmTask();
static int addEm(EM_TBL* tbl0, u32 num0, EM_TBL* tbl1, u32 num1);
static void reinforceTask();
static void leaderTask();
static void leaderEnd(int no);
static void checkSlot(int no);
static void useCard(int no);
static void useCardEnd();
static void ambushTask();
static void ambushEnd(bool side);
static void checkGate();
static void openGate();
static void openGateEnd(int se);
static void routeTask();
static void checkCardPlace();
static void cardTask();
static void lampTask();
static void lampEnd();
static void cardScene();
static void cardSceneEnd();
static void doorTask();
static void autoSave();
static void strTask();
static void openBox(int no);
static void setOpenedBox(int no);
void r327EmFarDelete(int num, EM_WRAP_NO max);

void R327Init()
{
    pWork = (R327_WORK*)mem_calloc(sizeof(R327_WORK), NULL, 0, true, 13, 16);
    pWork->em_on = 1;
    if (SCF_CK(SCENARIO_FLAG_41)) {
        for (int i = 0; i < 256; i++) {
            EM_LIST* list = &pG->em_list[i];

            if (list->room_no == 0x327 && list->id == 0x1D) {
                list->flag &= ~1;
            }
        }
        pWork->em_on = 0;
    }
    if (pWork->em_on) {
        for (u32 i = 0; i < 9; i++) {
            setRoomEm(first_tbl[i].no, first_tbl[i].list_no);
        }
        SceExec(SCE_TASK_ANY, (void*)addEmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (RSF_CK(pG->room_no, RSF_SLOT0_USED) && RSF_CK(pG->room_no, RSF_SLOT1_USED)) {
        SceAtSetEnable(5, false);
        SceAtSetEnable(6, false);
        SmdGetObjPtr(GATE_OBJ)->pos.y = GATE_HEIGHT;
        SmdGetObjPtr(GATE_OBJ)->matUpdate();
        EstSet(NULL, -1, NULL, NULL, 1, 0, 1, 5, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 1, 1, 5, NULL, NULL);
    } else {
        if (!RSF_CK(pG->room_no, RSF_SLOT0_USED)) {
            SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)checkSlot, (void*)0, 1);
        } else {
            EstSet(NULL, -1, NULL, NULL, 1, 0, 1, 5, NULL, NULL);
        }
        if (!RSF_CK(pG->room_no, RSF_SLOT1_USED)) {
            SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)checkSlot, (void*)1, 1);
        } else {
            EstSet(NULL, -1, NULL, NULL, 1, 1, 1, 5, NULL, NULL);
        }
        SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)checkGate, NULL, 1);
    }
    if (RSF_CK(pG->room_no, RSF_SLOTS_LOCKED)) {
        EstSet(NULL, -1, NULL, NULL, 1, 2, 1, 2, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 4, 1, 3, NULL, NULL);
    } else {
        EstSet(NULL, -1, NULL, NULL, 1, 3, 1, 2, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 5, 1, 3, NULL, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_LEADER_CAME)) {
        SceExec(SCE_TASK_ANY, (void*)leaderTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceExec(SCE_TASK_ANY, (void*)routeTask, NULL, 0, SCE_PRIORITY_2, NULL);
    if (!RSF_CK(pG->room_no, RSF_CARD_USED)) {
        SceAtDataSet_exec(0x18, SCE_LEVEL_ANY, 0, (void*)checkCardPlace, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)cardTask, NULL, 0, SCE_PRIORITY_2, NULL);
        if (RSF_CK(pG->room_no, RSF_LOCK_SEEN)) {
            EstSet(NULL, -1, NULL, NULL, 1, 6, 1, 4, NULL, NULL);
        } else {
            EstSet(NULL, -1, NULL, NULL, 1, 7, 1, 4, NULL, NULL);
        }
    } else {
        EstSet(NULL, -1, NULL, NULL, 1, 7, 1, 0, NULL, NULL);
    }
    SceSetItemEvent(0x10, 0x83, RSF_BOX0_OPEN, 0x15, (void*)openBox, (void*)setOpenedBox, (void*)0x68, false);
    SceSetItemEvent(0x11, 0x82, RSF_BOX1_OPEN, 0x18, (void*)openBox, (void*)setOpenedBox, (void*)0x4A, false);
    SceSetItemEvent(0x13, -1, RSF_BOX3_OPEN, 0x17, (void*)openBox, (void*)setOpenedBox, (void*)0x48, false);
    SceSetItemEvent(0x12, 0x8C, RSF_BOX2_OPEN, 0x13, (void*)openBox, (void*)setOpenedBox, (void*)0x4C, false);
    SceSetItemEvent(0x14, -1, RSF_BOX4_OPEN, 0x12, (void*)openBox, (void*)setOpenedBox, (void*)0x4E, false);
    SceSetItemEvent(0x16, 0x87, RSF_BOX5_OPEN, 0x14, (void*)openBox, (void*)setOpenedBox, (void*)0x79, false);
    SceSetItemEvent(0x1A, 0x89, RSF_BOX6_OPEN, 0x16, (void*)openBox, (void*)setOpenedBox, (void*)0x6A, false);
    SceAtDataSet_exec(0x1B, SCE_LEVEL_ANY, 0, (void*)autoSave, NULL, 1);
    SceExec(SCE_TASK_ANY, (void*)strTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)doorTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

void R327Main()
{
    for (int i = 0; i < EM_NUM; i++) {
        R327_EM* info = &pWork->info[i];
        cEmWrap* em = &pWork->em[i];

        if (em->isActive()) {
            cEmRun* run = &info->run;

            if (run->active) {
                em->setFindPL();
                run->Move();
            }
        } else if (em->ckResetEnable() == true) {
            em->destroy();
        }
    }
    if (SceAtHitCheck(12)) {
        SmdSetTrans(0x7C, 0);
        SmdSetTrans(8, 0);
        SmdSetTrans(0x7D, 0);
    } else {
        SmdSetTrans(0x7C, 1);
        SmdSetTrans(8, 1);
        SmdSetTrans(0x7D, 1);
    }
}

/* Three more enemies, one after the other. */
static void addEmTask()
{
    EM_TBL tbl[4] = { { 19, 0x8F }, { 10, 0x93 }, { 2, 0x7B }, { -1, -1 } };
    int i = 0;

    SceSleep(1);
    while (tbl[i].no != -1) {
        if ((u32)SceCountEmAlive(0x10, 0x20) < 8 && Flg_ck(pG->loop_flag, 0)) {
            pWork->em[tbl[i].no].setEm(tbl[i].list_no, -1, false, true, true);
            i++;
        }
        SceSleep(1);
    }
    SceExit();
}

/* Makes the first enemy of each table that was not there yet. */
static int addEm(EM_TBL* tbl0, u32 num0, EM_TBL* tbl1, u32 num1)
{
    int ret = 0;

    if (pWork->em_on == 0) {
        return 0;
    }
    for (u32 i = 0; i < num0; i++) {
        if (pWork->info[tbl0[i].no].used == 0) {
            setRoomEm(tbl0[i].no, tbl0[i].list_no);
            pWork->em[tbl0[i].no].setFindPL();
            ret = 1;
            break;
        }
    }
    if ((u32)SceCountEmAlive(0x1D, -1) < 9) {
        for (u32 i = 0; i < num1; i++) {
            if (pWork->info[tbl1[i].no].used == 0) {
                setRoomEm(tbl1[i].no, tbl1[i].list_no);
                pWork->em[tbl1[i].no].setFindPL();
                ret = 1;
                break;
            }
        }
    }
    return ret;
}

/* For every enemy that dies others come, from the places that the player does not see. */
static void reinforceTask()
{
    u32 old = 0;
    u32 num0 = 2;
    u32 num1 = 3;
    u32 num2 = 2;
    int num;

    for (;;) {
        num = SceCountEmAlive(0x1D, -1);
        if ((u32)num < old) {
            if (SceAtHitCheck(12)) {
                switch ((u8)(Rnd() % 3)) {
                case 0:
                    addEm(add_tbl1, num1, add_tbl2, num2);
                    break;
                case 1:
                    addEm(add_tbl2, num2, add_tbl3, 2);
                    break;
                case 2:
                    addEm(add_tbl3, 2, add_tbl1, num1);
                    break;
                }
            } else if (SceAtHitCheck(11)) {
                switch ((u8)(Rnd() % 3)) {
                case 0:
                    addEm(add_tbl0, num0, add_tbl2, num2);
                    break;
                case 1:
                    addEm(add_tbl2, num2, add_tbl3, 2);
                    break;
                case 2:
                    addEm(add_tbl3, num2, add_tbl0, num0);
                    break;
                }
            } else if (SceAtHitCheck(9)) {
                switch ((u8)(Rnd() % 3)) {
                case 0:
                    addEm(add_tbl0, num0, add_tbl1, num1);
                    break;
                case 1:
                    addEm(add_tbl1, num1, add_tbl3, 2);
                    break;
                case 2:
                    addEm(add_tbl3, 2, add_tbl0, num0);
                    break;
                }
            } else if (SceAtHitCheck(10)) {
                switch ((u8)(Rnd() % 3)) {
                case 0:
                    addEm(add_tbl0, num0, add_tbl1, num1);
                    break;
                case 1:
                    addEm(add_tbl1, num1, add_tbl2, num2);
                    break;
                case 2:
                    addEm(add_tbl2, num2, add_tbl0, num0);
                    break;
                }
            } else {
                switch ((u8)(Rnd() % 4)) {
                case 0:
                    addEm(add_tbl0, num0, add_tbl1, num1);
                    break;
                case 1:
                    addEm(add_tbl1, num1, add_tbl2, num2);
                    break;
                case 2:
                    addEm(add_tbl2, num2, add_tbl3, 2);
                    break;
                case 3:
                    addEm(add_tbl3, 2, add_tbl0, num0);
                    break;
                }
            }
        }
        old = num;
        SceSleep(1);
    }
}

/* When five are dead another one appears, with a scene. */
static void leaderTask()
{
    u32 count;
    int no;

    if (pWork->em_on == 0) {
        SceExit();
    }
    for (;;) {
        count = 0;
        for (int i = 0; i < EM_NUM; i++) {
            R327_EM* info = &pWork->info[i];
            cEmWrap* em = &pWork->em[i];

            if (info->used && !em->isActive()) {
                count++;
            }
        }
        if (count >= 5) {
            break;
        }
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_LEADER_CAME);
    SceEventStart(true);
    if (SceAtHitCheck(11)) {
        no = 32;
        pWork->em[32].setEm(0x9D, 7, false, true, true);
        pWork->info[32].list_no = 0x9D;
        CamCtrl.CutCall(7);
    } else {
        no = 3;
        pWork->em[3].setEm(0x7C, 7, false, true, true);
        pWork->info[3].list_no = 0x7C;
        CamCtrl.CutCall(5);
    }
    r327EmFarDelete(8, (EM_WRAP_NO)EM_NUM);
    pWork->em[no].setNoSuspend(true);
    pWork->em[no].setFindPL();
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)leaderEnd, (void*)no, RMF_CANCEL, true);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    leaderEnd(no);
}

static void leaderEnd(int no)
{
    CamCtrl.Comeback(0);
    pWork->em[no].setNoSuspend(false);
    SceEventEnd(0);
    SceExit();
}

/* The two slots for the card, beside the gate. */
static void checkSlot(int no)
{
    if (RSF_CK(pG->room_no, RSF_SLOTS_LOCKED)) {
        SceUpCut(4, -1, -1, UP_CUT_ATTR_NONE);
    } else if (!RSF_CK(pG->room_no, RSF_LOCK_SEEN)) {
        SceExec(SCE_TASK_ANY, (void*)cardScene, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        SceEventStart(true);
        SceMesSet(1, 0, 1, 100, mesBottom());
        if (SceMesGetSelection() == 1) {
            RoomSeCall(0, NULL, 0, 0, NULL);
            SceSleep(5);
            SceExec(SCE_TASK_ANY, (void*)useCard, (void*)no, 0, SCE_PRIORITY_2, NULL);
        }
        SceEventEnd(0);
    }
    SceExit();
}

static void useCard(int no)
{
    int est;

    if (no == 0) {
        RSF_ON(pG->room_no, RSF_SLOT0_USED);
        SceAtSetEnable(4, false);
        est = 0;
    } else {
        RSF_ON(pG->room_no, RSF_SLOT1_USED);
        SceAtSetEnable(3, false);
        est = 1;
    }
    SceEventStart(true);
    CamCtrl.CutCall(4);
    RMF_OFF(RMF_CANCEL);
    SceSleep(10);
    RoomSeCall(0x1F, NULL, 0, 0, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, est, 1, 0, NULL, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    useCardEnd();
}

static void useCardEnd()
{
    /* GUESS: what stood here is gone from the game; known is only that pG was used before Comeback() */
    if (RMF_CK(RMF_CANCEL)) {
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    if (RSF_CK(pG->room_no, RSF_SLOT0_USED) && RSF_CK(pG->room_no, RSF_SLOT1_USED)) {
        SceExec(SCE_TASK_ANY, (void*)openGate, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceExit();
}

/* Four enemies come from one side, and as many from the other as there is room for. */
static void ambushTask()
{
    int side = 0;
    int few = 0;
    EM_TBL* tbl;

    if (pWork->em_on == 0) {
        SceExit();
    }
    EmFarDelete(5, (EM_WRAP_NO)EM_NUM, 0, pWork->em);
    pWork->em_count = SceCountEmAlive(0x1D, -1);
    if (pWork->em_count <= 1) {
        few = 1;
    }
    SceEventStart(true);
    if (few == 0) {
        side = 0;
    }
    for (int i = 0; i < 4; i++) {
        tbl = &gate_tbl[side][i];
        setRoomEm(tbl->no, tbl->list_no);
        pWork->em[tbl->no].setNoSuspend(true);
    }
    CamCtrl.CutCall(side == 0 ? 16 : 8);
    if (pWork->em_count) {
        pWork->em_count--;
    }
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)ambushEnd, (void*)side, RMF_CANCEL, true);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    RMF_ON(RMF_AMBUSH_SIDE2);
    side = 1;
    for (int i = pWork->em_count; i < 4; i++) {
        tbl = &gate_tbl[side][i];
        setRoomEm(tbl->no, tbl->list_no);
        pWork->em[tbl->no].setNoSuspend(true);
    }
    CamCtrl.CutCall(side == 0 ? 16 : 8);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    ambushEnd(side);
}

static void ambushEnd(bool side)
{
    int i;

    for (i = 0; i < 4; i++) {
        EM_TBL* tbl = &gate_tbl[0][i];

        if (pWork->info[tbl->no].used == 0) {
            setRoomEm(tbl->no, tbl->list_no);
        }
        pWork->em[tbl->no].setNoSuspend(false);
        pWork->em[tbl->no].setFindPL();
    }
    for (i = pWork->em_count; i < 4; i++) {
        EM_TBL* tbl = &gate_tbl[1][i];

        if (pWork->info[tbl->no].used == 0) {
            setRoomEm(tbl->no, tbl->list_no);
        }
        pWork->em[tbl->no].setNoSuspend(false);
        pWork->em[tbl->no].setFindPL();
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExec(SCE_TASK_ANY, (void*)reinforceTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void checkGate()
{
    if (RSF_CK(pG->room_no, RSF_LOCK_SEEN)) {
        SceUpCut(0, -1, 2, UP_CUT_ATTR_NONE);
    } else {
        SceExec(SCE_TASK_ANY, (void*)cardScene, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceExit();
}

static void openGate()
{
    cObj* gate = SmdGetObjPtr(GATE_OBJ);
    int se;

    SceEventStart(true);
    CamCtrl.CutCall(3);
    se = RoomSeCall(1, &gate->pos, 0, 0, NULL);
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)openGateEnd, (void*)se, RMF_CANCEL, true);
    gate->be_flag |= BE_MOVE;
    while (gate->pos.y < GATE_HEIGHT) {
        gate->pos.y += 40.0f;
        SceSleep(1);
    }
    gate->pos.y = GATE_HEIGHT;
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    openGateEnd(se);
}

static void openGateEnd(int se)
{
    if (RMF_CK(RMF_CANCEL)) {
        SmdGetObjPtr(GATE_OBJ)->pos.y = GATE_HEIGHT;
        SndStop(se, 0);
    }
    CamCtrl.Comeback(0);
    SceAtSetEnable(5, false);
    SceAtSetEnable(6, false);
    Flg_on(pG->door_flag, 0x6B);
    SceEventEnd(0);
    SceExit();
}

/* While the player stands on the upper floor the enemies below run up to him, on one of three ways. */
static void routeTask()
{
    Vec route0[3] = {
        { -19170.0f, 6079.0f, 43324.0f }, { -23135.0f, 6078.0f, 43810.0f }, { -27515.0f, 6078.0f, 41375.0f },
    };
    Vec route1[3] = {
        { -22857.0f, 6078.0f, 30100.0f }, { -24502.0f, 6078.0f, 24525.0f }, { -27820.0f, 6078.0f, 26791.0f },
    };
    Vec route2[1] = { { -23076.0f, 6078.0f, 34282.0f } };

    for (;;) {
        if (SceAtCheckHitModel(13, pPL) == true) {
            for (int i = 0; i < EM_NUM; i++) {
                R327_EM* info = &pWork->info[i];
                cEmWrap* em = &pWork->em[i];

                if (!em->isActive() || info->run.active) {
                    continue;
                }
                if (((cEm10*)em->getPtr())->wk.flag & 1) {
                    continue;
                }
                if (!SceAtCheckHitModel(13, em->getPtr()) && !SceAtCheckHitModel(14, em->getPtr()) &&
                    !SceAtCheckHitModel(15, em->getPtr())) {
                    switch ((u8)(Rnd() % 3)) {
                    case 0:
                        info->run.SetRoute(info->list_no, route0, 3);
                        break;
                    case 1:
                        info->run.SetRoute(info->list_no, route1, 3);
                        break;
                    case 2:
                        info->run.SetRoute(info->list_no, route2, 1);
                        break;
                    }
                }
            }
        }
        SceSleep(1);
    }
}

static void checkCardPlace()
{
    if (RSF_CK(pG->room_no, RSF_SLOTS_LOCKED)) {
        SceUpCut(6, 9, -1, UP_CUT_ATTR_CAMERA_STAYS);
    } else {
        SceUpCut(5, 9, -1, UP_CUT_ATTR_CAMERA_STAYS);
    }
    if (ItemMgr.num(CARD_ITEM)) {
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    } else {
        CamCtrl.Comeback(0);
    }
    SceExit();
}

/* Waits until the player uses the card. */
static void cardTask()
{
    while (!ItemMgr.check(CARD_ITEM)) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_CARD_USED);
    EffectEspDelete(1, 4, NULL, NULL);
    EffectEspgenDelete(1, 4, NULL);
    EffectEfmDelete(1, 4, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 7, 1, 4, NULL, NULL);
    SceUpCut(3, 9, 0x1D, UP_CUT_ATTR_NONE);
    SceAtSetEnable(0x18, false);
    SceExec(SCE_TASK_ANY, (void*)lampTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* The lamps of the two slots change. */
static void lampTask()
{
    RSF_OFF(pG->room_no, RSF_SLOTS_LOCKED);
    SceEventStart(true);
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)lampEnd, NULL, RMF_CANCEL, true);
    CamCtrl.CutCall(13);
    SceSleep(10);
    RoomSeCall(0x1E, NULL, 0, 0, NULL);
    EffectEspDelete(1, 3, NULL, NULL);
    EffectEspgenDelete(1, 3, NULL);
    EffectEfmDelete(1, 3, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 5, 1, 3, NULL, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(14);
    SceSleep(10);
    RoomSeCall(0x1E, NULL, 0, 0, NULL);
    EffectEspDelete(1, 2, NULL, NULL);
    EffectEspgenDelete(1, 2, NULL);
    EffectEfmDelete(1, 2, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 3, 1, 2, NULL, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    lampEnd();
}

static void lampEnd()
{
    if (RMF_CK(RMF_CANCEL)) {
        EffectEspDelete(1, 2, NULL, NULL);
        EffectEspgenDelete(1, 2, NULL);
        EffectEfmDelete(1, 2, NULL);
        EffectEspDelete(1, 3, NULL, NULL);
        EffectEspgenDelete(1, 3, NULL);
        EffectEfmDelete(1, 3, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 3, 1, 2, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 5, 1, 3, NULL, NULL);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* An enemy above pushes his card into the reader and locks the two slots. */
static void cardScene()
{
    Vec goal = { -23793.0f, 12126.0f, 28944.0f };
    Vec pos0 = { -26300.0f, 13480.0f, 21560.0f };
    Vec pos1 = { -26200.0f, 13580.0f, 21560.0f };
    Vec ang = { 0.0f, PI / 2.0f, -0.8f };
    Vec d;
    cSceObj move;
    u32 bin;
    u32 tpl;

    if (ItemGetBinTplAddr(CARD_ITEM, &bin, &tpl) == true) {
        pWork->card = SetObjSmd(bin, tpl, pos0, ang, 0x10, true);
        pWork->card->setNoSuspend(1);
    }
    RSF_ON(pG->room_no, RSF_SLOTS_LOCKED);
    RSF_ON(pG->room_no, RSF_LOCK_SEEN);
    SceEventStart(true);
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)cardSceneEnd, NULL, RMF_CANCEL, true);
    pWork->event_em.setEm(0x9E, -1, false, false, false);
    pWork->event_em.setNoSuspend(true);
    CamCtrl.CutCall(17);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(9);
    SceSleep(10);
    EffectEspDelete(1, 4, NULL, NULL);
    EffectEspgenDelete(1, 4, NULL);
    EffectEfmDelete(1, 4, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 6, 1, 4, NULL, NULL);
    PSVECSubtract(&pos1, &pos0, &d);
    move.initMove1_all(pWork->card, 10, d, ang, 0.0f, 0.0f, 1);
    RoomSeCall(0x20, &pWork->card->pos, 0, 0, NULL);
    while (move.move() == 1) {
        SceSleep(1);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    pWork->card->be_flag &= ~BE_TRANS;
    pWork->event_em.setGoto(&goal, 1);
    CamCtrl.CutCall(15);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(13);
    SceSleep(15);
    RoomSeCall(0x1E, NULL, 0, 0, NULL);
    EffectEspDelete(1, 3, NULL, NULL);
    EffectEspgenDelete(1, 3, NULL);
    EffectEfmDelete(1, 3, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 4, 1, 3, NULL, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(14);
    SceSleep(15);
    RoomSeCall(0x1E, NULL, 0, 0, NULL);
    EffectEspDelete(1, 2, NULL, NULL);
    EffectEspgenDelete(1, 2, NULL);
    EffectEfmDelete(1, 2, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 2, 1, 2, NULL, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(3);
    SceSleep(15);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    cardSceneEnd();
}

static void cardSceneEnd()
{
    if (RMF_CK(RMF_CANCEL)) {
        EffectEspDelete(1, 2, NULL, NULL);
        EffectEspgenDelete(1, 2, NULL);
        EffectEfmDelete(1, 2, NULL);
        EffectEspDelete(1, 3, NULL, NULL);
        EffectEspgenDelete(1, 3, NULL);
        EffectEfmDelete(1, 3, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 2, 1, 2, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 4, 1, 3, NULL, NULL);
        EffectEspDelete(1, 4, NULL, NULL);
        EffectEspgenDelete(1, 4, NULL);
        EffectEfmDelete(1, 4, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 6, 1, 4, NULL, NULL);
    }
    pWork->event_em.destroy();
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    ObjMgr.destroy(pWork->card);
    pWork->card = NULL;
    SceExec(SCE_TASK_ANY, (void*)ambushTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* Two enemies wait behind the door. */
static void doorTask()
{
    if (!RSF_CK(pG->room_no, RSF_DOOR_EM_SET)) {
        cEmDoor* door[1];

        getRoomEtcDoor(1, door, 1);
        if (door[0]) {
            while (!(door[0]->em_flag & 0x10000000)) {
                SceSleep(1);
            }
            RSF_ON(pG->room_no, RSF_DOOR_EM_SET);
            if ((u32)SceCountEmAlive(0x1D, -1) < 8) {
                setEm(0x83, 7, false, true, true);
                setEm(0x84, 7, false, true, true);
            }
        }
    }
    SceExit();
}

static void autoSave()
{
    if (!RSF_CK(pG->room_no, RSF_SAVED)) {
        RSF_ON(pG->room_no, RSF_SAVED);
        GameSave.save(pSaveData, -1);
    }
    SceExit();
}

/* The music plays from the first sight of the player until the last enemy is dead. */
static void strTask()
{
    for (;;) {
        while (!SceCkFindPL(NULL)) {
            SceSleep(1);
        }
        SndRoomStrStart(1, 0, true);
        while (SceCountEmAlive(0x1D, -1)) {
            SceSleep(1);
        }
        SndRoomStrStop(3);
    }
}

static void openBox(int no)
{
    switch (no) {
    case 0x68:
        OpenBoxMain(OPEN_BOX_PARTS_X_MINUS, false, 0x18, no, -1, -1);
        break;
    case 0x48:
    case 0x4A:
    case 0x4C:
    case 0x4E:
    case 0x78:
    case 0x79:
    case 0x7A:
        OpenBoxMain(OPEN_BOX_DOOR_Y_MINUS, false, 0x1C, no, -1, -1);
        break;
    case 0x6A:
        OpenBoxMain(OPEN_BOX_DOORS, false, 0x1C, no, 0x6B, -1);
        break;
    }
}

static void setOpenedBox(int no)
{
    switch (no) {
    case 0x68:
        OpenBoxMain(OPEN_BOX_PARTS_X_MINUS, true, -1, no, -1, -1);
        break;
    case 0x48:
    case 0x4A:
    case 0x4C:
    case 0x4E:
    case 0x78:
    case 0x79:
    case 0x7A:
        OpenBoxMain(OPEN_BOX_DOOR_Y_MINUS, true, -1, no, -1, -1);
        break;
    case 0x6A:
        OpenBoxMain(OPEN_BOX_DOORS, false, -1, no, 0x6B, -1);
        break;
    }
    SceExit();
}

int cEmRun::SetRoute(int no, Vec* pos, int num)
{
    if (!SetControl(no, pos, num, false)) {
        return 0;
    }
    active = 1;
    return 1;
}

int cEmRun::Move()
{
    cEmWrap* wrap = &em;

    if (!on || !wrap->isActive()) {
        active = 0;
        return 0;
    }
    if (wrap->ckGoto() != 13) {
        if (now >= num) {
            active = 0;
            return 0;
        }
        wrap->setGoto(&target[now].pos, 13);
        old = now;
        now++;
    }
    return 1;
}

/* Takes away the enemies that are farthest from the player, until num are left. */
void r327EmFarDelete(int num, EM_WRAP_NO max)
{
    int alive = SceCountEmAlive(0x10, 0x20);

    if (alive > num) {
        int count = alive - num;

        for (int i = 0; i < count; i++) {
            u32 far_no = 0xFFFFFFFF;
            float far_dis = 0.0f;

            for (int j = 0; j < max; j++) {
                if (j == 25) {
                    continue;
                }
                if (j == 26) {
                    continue;
                }
                if (j == 29) {
                    continue;
                }
                if (j == 30) {
                    continue;
                }
                if (pWork->em[j].isActive() == true && pWork->em[j].getType() != 0x16 && pWork->em[j].getType() != 2 &&
                    pWork->em[j].getType() != 5 && pWork->em[j].getType() != 6 && pWork->em[j].getType() != 10 &&
                    pWork->em[j].getType() != 13 && pWork->em[j].getType() != 11 && pWork->em[j].getType() != 12) {
                    float dis = SQ_DIST(&pWork->em[j].getPtr()->pos, &pPL->pos);

                    if (dis > 3000.0f && dis > far_dis) {
                        far_dis = dis;
                        far_no = j;
                    }
                }
            }
            if (far_no != 0xFFFFFFFF) {
                pWork->em[far_no].destroy();
            }
        }
    }
}
