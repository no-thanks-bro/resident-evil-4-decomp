/* Room 118: thunder, a scene when the player comes, and Ashley, who speaks to him */
#include "new.h"
#include "flag_rsf.h"
#include "cam_ctrl.h"
#include "cockpit.h"
#include "eff_sys.h"
#include "em3b.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "flr_at.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "pl_npc.h"
#include "player.h"
#include "ps2snd.h"
#include "r108.h"
#include "room_sub.h"
#include "rnd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R118_SAVE_FLAG {
    RSF_SCENE_DONE = 0,
    RSF_ASHLEY_DONE = 1,
    RSF_EM_7D_SET = 2
};

struct R118_WORK {
    u8 bgm_quiet;                    /* 0x00 */
    cEmWrap em;                      /* 0x04 */
    u32 str_id;                      /* 0x10: the speech of the scene */
    int se_id;                       /* 0x14 */
};

/* The shadows in the scenery that only lightning shows */
int KageTbl[] = { 0, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xAB };
int NumKageTbl = sizeof(KageTbl) / sizeof(KageTbl[0]);

static R118_WORK* pWork;

static void sceneEnd();
static void sceneTask();
static void ashleyMesTask();
static void ashleyTask();
static void bgmTask();
static void itemTask();
static void doorTask();
static void lightningOn();
static void lightningOff();
static void thunderTask();
static void emTask();

void R118Init()
{
    SYS_OFF(SYSTEM_FLAG_14);
    pWork = (R118_WORK*)mem_calloc(sizeof(R118_WORK), NULL, 0, true, 13, 16);
    for (int i = 0; i < NumKageTbl; i++) {
        SmdGetObjPtr(KageTbl[i])->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(KageTbl[i])->light_info.flag = 0;
    }
    SceExec(SCE_TASK_ANY, (void*)thunderTask, NULL, 0, SCE_PRIORITY_2, NULL);
    EstSet(pPL, -1, NULL, NULL, 3, 2, 0x800, 0, NULL, NULL);
    EstSet(pPL, -1, NULL, NULL, 1, 5, 0x800, 0, NULL, NULL);
    STA_ON(STATUS_FLAG_35);
    SceAtSetEnable(0x80, true);
    cModel* item = SceAtItemModelPtr(0x80);
    if (item) {
        item->light_info.flag = (item->light_info.flag & ~0x20) | 0x10;
        item->setNoSuspend(1);
    }
    if (!Flg_ck(pG->door_flag, 3)) {
        SceAtSetEnable(0x80, false);
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)doorTask, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)itemTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (SCF_CK(SCENARIO_FLAG_0B)) {
        pG->em_list[0x82].flag &= ~1;
        pG->em_list[0x83].flag &= ~1;
        pG->em_list[0x84].flag &= ~1;
        EmSetFromList2(0x79, 1);
        EmSetFromList2(0x7A, 1);
        EmSetFromList2(0x7B, 1);
        EmSetFromList2(0x7C, 1);
        EmSetFromList2(0x7E, 1);
        EmSetFromList2(0x7F, 1);
        SceExec(SCE_TASK_ANY, (void*)emTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SndRoomStrStart(1, 5, true);
        if (!RSF_CK(pG->room_no, RSF_SCENE_DONE)) {
            SceExec(SCE_TASK_ANY, (void*)sceneTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        EspDataLoad(DataAdr(pG->room_data, 31), 0xCE, ESP_DATALOAD_FLG_0);
        pWork->em.setEm(0x78, -1, false, true, true);
        if (!RSF_CK(pG->room_no, RSF_ASHLEY_DONE)) {
            SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)ashleyTask, NULL, 1);
        }
        SceAtSetEnable(1, false);
        SmdSetTrans(0x26, 0);
    } else {
        SmdSetTrans(0x1B, 0);
        SceAtSetEnable(8, false);
        SceAtSetEnable(2, false);
    }
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    r108_initPuzzle(0x31, 0x32, 0x33, 2);
    FlrAtSetDefVal(0, 0, 3);
}

void R118Main()
{
}

static void sceneEnd()
{
    SndStrReq(pWork->str_id, 4, 0x32, 0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void sceneTask()
{
    SceSleep(1);
    RSF_ON(pG->room_no, RSF_SCENE_DONE);
    pWork->str_id = SndStrReq(1, 0xE0, 0x80000003, 0, 0, 0.0f);
    SceSetEventCancel(true, (void*)sceneEnd, NULL, -1, true);
    SceEventStart(false);
    STA_OFF(STATUS_FLAG_23);
    CamCtrl.CutCall(10);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    sceneEnd();
}

/* What Ashley says stops when something happens to her. */
static void ashleyMesTask()
{
    if (pSUB) {
        for (u32 i = 0; i < 120; i++) {
            if (pG->sub_life <= 0 || (SubCharGetCondition() & 8) || (SubCharGetStatus() & 0x80)) {
                SndStop(pWork->se_id, 0);
                cMes.DeleteAll();
                Cckpt.lifeMeterDisp(true);
                break;
            }
            SceSleep(1);
        }
    }
    SceExit();
}

static void ashleyTask()
{
    RSF_ON(pG->room_no, RSF_ASHLEY_DONE);
    if (CheckAshleyActive() == 0) {
        SceExit();
    }
    if (SceCountEmAlive(0x10, 0x20) == 0) {
        SceExit();
    }
    cEmWrap em;
    em.setPtr(0x78, -1, false);
    if (em.isActive() == true) {
        SceAtSetEnable(9, false);
        pWork->se_id = SndCall(6, 0, NULL, 0, 0, NULL);
        SceExec(SCE_TASK_ANY, (void*)ashleyMesTask, NULL, 4, SCE_PRIORITY_2, NULL);
        SceMesSet(8, 0xB0, 1, 100, mesBottom());
        SceSleep(90);
        cMes.DeleteAll();
        Cckpt.lifeMeterDisp(true);
    }
    SceExit();
}

/* The music is quieter in one part of the room. */
static void bgmTask()
{
    SceSleep(1);
    if (pG->room_no_old == 0x119) {
        pWork->bgm_quiet = 1;
        SndRoomBgmStart(1, 0);
    } else {
        pWork->bgm_quiet = 0;
        SndRoomBgmStart(1, 1);
    }
    SceSleep(1);
    for (;;) {
        if (SceAtHitCheck(7) == 1) {
            if (pWork->bgm_quiet == 0) {
                pWork->bgm_quiet = 1;
                SndRoomBgmVolReset(1, 2000);
            }
        } else {
            if (pWork->bgm_quiet == 1) {
                pWork->bgm_quiet = 0;
                SndRoomBgmVolSet(1, 1, 2000);
            }
        }
        SceSleep(1);
    }
}

static void itemTask()
{
    while (ItemMgr.check(ITEM_ROUND_INSIGNIA) != 1) {
        SceSleep(1);
    }
    SceEventStart(false);
    CamCtrl.CutCall(9);
    SceSleep(20);
    SceAtSetEnable(0x80, true);
    SndCall(6, 8, NULL, 0, 0, NULL);
    SceMesSet(1, 0, 1, 100, mesBottom());
    Flg_on(pG->door_flag, 3);
    SceAtDataReset(4);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void doorTask()
{
    SceUpCut(0, 9, 7, UP_CUT_ATTR_CAMERA_STAYS);
    if (ItemMgr.num(ITEM_ROUND_INSIGNIA) == 0) {
        CamCtrl.Comeback(0);
        if (!SCF_CK(SCENARIO_FLAG_2C)) {
            SCF_ON(SCENARIO_FLAG_2C);
            OpeSetOpenTerm((OpeMdtNo)7, 0, 22600.0f, 11775.0f, -26200.0f, 1.6f);
        }
    } else {
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    }
    SceExit();
}

static void lightningOn()
{
    for (int i = 0; i < NumKageTbl; i++) {
        SmdGetObjPtr(KageTbl[i])->be_flag |= BE_TRANS;
    }
    SmdGetObjPtr(0x64)->model_info->color.r = 0xEB;
    SmdGetObjPtr(0x64)->model_info->color.g = 0xF9;
    SmdGetObjPtr(0x64)->model_info->color.b = 0xFF;
}

static void lightningOff()
{
    for (int i = 0; i < NumKageTbl; i++) {
        SmdGetObjPtr(KageTbl[i])->be_flag &= ~BE_TRANS;
    }
    SmdGetObjPtr(0x64)->model_info->color.r = 0x5F;
    SmdGetObjPtr(0x64)->model_info->color.g = 0x61;
    SmdGetObjPtr(0x64)->model_info->color.b = 0x67;
}

/* Lightning from time to time */
static void thunderTask()
{
    SceSleep(1);
    EffSetToolStateCallBack(0, lightningOn, lightningOff);
    int wait = (u8)(Rnd() % 30) * 5 + 90;
    cEm3b* em = (cEm3b*)pWork->em.getPtr();
    for (;;) {
        if (wait <= 0) {
            if (EffGetAreaState(3) == 0 && (em == NULL || em->ckFire() != 1)) {
                if (Rnd() & 0x80) {
                    EstSet(NULL, -1, NULL, NULL, 1, 4, 1, 0, NULL, NULL);
                } else {
                    EstSet(NULL, -1, NULL, NULL, 1, 1, 1, 0, NULL, NULL);
                }
                if (EffGetAreaState(4)) {
                    wait = (u8)(Rnd() % 30) * 3 + 30;
                } else {
                    wait = (u8)(Rnd() % 30) * 5 + 90;
                }
            } else {
                wait = (u8)(Rnd() % 30) * 5 + 90;
            }
            SceSndCallThunder();
        }
        wait--;
        SceSleep(1);
    }
}

static void emTask()
{
    for (;;) {
        if (Flg_ck(pG->loop_flag, 0) && !RSF_CK(pG->room_no, RSF_EM_7D_SET) && SceCountEmAlive(0x10, 0x20) < 6) {
            EmSetFromList2(0x7D, 1);
            RSF_ON(pG->room_no, RSF_EM_7D_SET);
            SceExit();
        }
        SceSleep(1);
    }
}
