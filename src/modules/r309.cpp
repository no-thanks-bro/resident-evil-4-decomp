/* Room 309: the enemy who breaks out and carries the key on his back */
#include "flag_rsf.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "item_id.h"
#include "item_model.h"
#include "main_mem.h"
#include "obj.h"
#include "obj00.h"
#include "ps2snd.h"
#include "read.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_obj.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R309_SAVE_FLAG {
    RSF_BOX0_OPEN = 0,
    RSF_EM_BROKE_OUT = 1,
    RSF_BOX1_OPEN = 3,
    RSF_BGM_CHANGED = 4,             /* other music plays in the rooms around */
};

struct R309_WORK {
    int key_kind;                    /* 0x00: the effects on the key that the enemy wears */
    int start_kind;                  /* 0x04: the effects of the first scene */
    cEmWrap em;                      /* 0x08 */
};

static R309_WORK* pWork;

static void bgmTblTask();
static void endStart();
static void startTask();
static void keyTask(u32 no);
static void openBoxSub(int no, bool opened);
static void setOpenedBox(int no);
static void openBox(int no);
static void bgmTask();

void R309Init()
{
    pWork = (R309_WORK*)mem_calloc(sizeof(R309_WORK), NULL, 0, true, 13, 16);
    if (!RSF_CK(pG->room_no, RSF_EM_BROKE_OUT)) {
        EmReadSearch(0x36, NULL, 0);
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)startTask, NULL, 1);
    } else {
        SceExec(SCE_TASK_ANY, (void*)keyTask, (void*)0x34, 0, SCE_PRIORITY_2, NULL);
        if (CkEmDie(0x34)) {
            EmListSetAlive(0x34, false);
        }
    }
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceSetItemEvent(2, 0x81, RSF_BOX0_OPEN, 4, (void*)openBox, (void*)setOpenedBox, NULL, false);
    SceSetItemEvent(4, 0x85, RSF_BOX1_OPEN, 5, (void*)openBox, (void*)setOpenedBox, (void*)1, false);
    if (!RSF_CK(pG->room_no, RSF_BGM_CHANGED)) {
        SceExec(SCE_TASK_ANY, (void*)bgmTblTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
}

void R309Main()
{
    if (!SCF_CK(SCENARIO_FLAG_4D) && Flg_ck(pG->item_flag, 25) && !SceAtCheckSaveItemId(ITEM_STORAGE_ROOM_CARD_KEY, 0xFFFF)) {
        SCF_ON(SCENARIO_FLAG_4D);
    }
}

/* From then on other music plays in the rooms around. */
static void bgmTblTask()
{
    while (!SCF_CK(SCENARIO_FLAG_4D)) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_BGM_CHANGED);
    SndBgmTblSet(0x30E, 1);
    SndBgmTblSet(0x30B, 1);
    SndBgmTblSet(0x30C, 1);
    SceExit();
}

static void endStart()
{
    if (!pWork->em.isAlive()) {
        pWork->em.setEm(0x34, -1, true, true, true);
        pWork->em.setFlag(1);
        SceExec(SCE_TASK_ANY, (void*)keyTask, (void*)0x34, 0, SCE_PRIORITY_2, NULL);
    } else {
        pWork->em.setNoSuspend(false);
    }
    pG->em_list[0x34] = pG->em_list[0x66];
    EmListSetAlive(0x34, true);
    EffectEspDelete(0, pWork->start_kind, NULL, NULL);
    EffectEspgenDelete(0, pWork->start_kind, NULL);
    EffectEfmDelete(0, pWork->start_kind, NULL);
    SceEventEnd(0);
    SceExit();
}

/* The enemy breaks out. */
static void startTask()
{
    RSF_ON(pG->room_no, RSF_EM_BROKE_OUT);
    pWork->start_kind = EspPullCoreKind();
    SceSetEventCancel(true, (void*)endStart, NULL, -1, true);
    SceEventStart(false);
    CamCtrl.CutCall(1);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    EstSet(NULL, -1, NULL, NULL, 1, 0, 1, pWork->start_kind, NULL, NULL);
    SndRoomStrStart(1, 0, true);
    CamCtrl.CutCall(2);
    SceSleep(45);
    pWork->em.setEm(0x34, -1, true, true, true);
    pWork->em.setFlag(1);
    pWork->em.setNoSuspend(true);
    SceExec(SCE_TASK_ANY, (void*)keyTask, (void*)0x34, 0, SCE_PRIORITY_2, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(3);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endStart();
}

/* The enemy carries the key on his back until he dies. */
static void keyTask(u32 no)
{
    SceSleep(1);

    cEmWrap em;

    em.setPtr(no, -1, false);
    if (em.isActive() == true) {
        Vec pos = { 106.31f, -44.79f, 168.65f };
        Vec ang = { 0.0f, 0.0f, 0.0f };
        u32 bin;
        u32 tpl;
        cObj* obj;
        bool ok = ItemGetBinTplAddr(ITEM_STORAGE_ROOM_CARD_KEY, &bin, &tpl) != 0;

        if (ok == true) {
            obj = SetObj00(bin, tpl, &pos, &ang);
        } else {
            obj = SetObj00(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pos, &ang);
        }
        if (obj) {
            OyaSetObj00(obj, em.getPtr(), 0x11);
            obj->setNoSuspend(1);
            pWork->key_kind = EspPullCoreKind();
            EstSet(obj, -1, NULL, NULL, 0, 0x2D, 0xC01, pWork->key_kind, NULL, NULL);
        }
        while (em.isActive() == true) {
            SceSleep(1);
        }
        if (obj) {
            ObjMgr.destroy(obj);
            EffectEspDelete(0, pWork->key_kind, NULL, NULL);
            EffectEspgenDelete(0, pWork->key_kind, NULL);
            EffectEfmDelete(0, pWork->key_kind, NULL);
        }
        EmListSetAlive(0x34, false);
    }
    SceExit();
}

static void openBoxSub(int no, bool opened)
{
    cSceObj lock;

    switch (no) {
    case 0: {
        cObj* lid = SmdGetObjPtr(200);
        cObj* obj = SmdGetObjPtr(201);

        if (lid && obj) {
            lid->be_flag |= BE_MOVE;
            obj->be_flag |= BE_MOVE;

            Vec d;
            Vec zero = { 0.0f, 0.0f, 0.0f };

            PSVECSubtract(&obj->pos, &lid->pos, &d);
            obj->setParent(lid, d, zero);
            if (!opened) {
                Vec ang = { -PI, 0.0f, 0.0f };

                lock.initMove1_ang(obj, 40, ang, 20.0f, 20.0f, SCE_OBJ_PARTS_ANG);
                SndCall(6, 0, NULL, 0, 0, NULL);
                while (lock.move() == 1) {
                    SceSleep(1);
                }
                SceSleep(15);
            }
        }
        OpenBoxMain(OPEN_BOX_DOOR_Y_PLUS, opened, 1, 200, -1, -1);
        break;
    }
    case 1:
        OpenBoxMain(OPEN_BOX_PARTS_Z_PLUS, opened, 0x18, 0x30, -1, -1);
        break;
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

static void bgmTask()
{
    SceSleep(30);
    while (!SceCkFindPL(NULL)) {
        SceSleep(1);
    }
    SndRoomStrStart(1, 3, true);
    while (SceCountEmAlive(0x36, -1)) {
        SceSleep(1);
    }
    SndRoomStrStop(3);
    SceExit();
}
