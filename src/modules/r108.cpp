/* Room 108: the bell, and the door with the dial and its seven signs */
#include "flag_rsf.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "em10.h"
#include "em_hit.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "player.h"
#include "ps2snd.h"
#include "r108.h"
#include "read.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "vu0math.h"

/* What the game remembers of this room. */
enum R108_SAVE_FLAG {
    RSF_TERM_OPENED = 0,
    RSF_SCENE_DONE = 1
};

/* What holds until the player leaves. */
enum R108_ROOM_FLAG {
    RMF_SIGN_LIT = 0                 /* one for each of the seven signs of the dial */
};

struct R108_WORK {
    u8 bgm_quiet;                    /* 0x00 */
    u32 str_id;                      /* 0x04: the speech of the scene */
};

/* The lock: a dial with seven signs. A sign lights up or goes out when the dial stops at it. */
#define SIGN_NUM 7
#define SIGN_ANG (2.0f * PI / SIGN_NUM)

struct LOCK_SIGN {
    u8 flag;                         /* 0x00: room flag, 1 = it is lit */
    u8 est_no;                       /* 0x01: its light */
    u8 answer;                       /* 0x02: 1 = it has to be lit */
    u8 core_kind;                    /* 0x03 */
};

static R108_WORK* pWork;
static u8 dial_no;
static u8 mes_no;
static cModel* pDial;
static cModel* pDoorL;
static cModel* pDoorR;

static LOCK_SIGN sign_tbl[SIGN_NUM] = {
    { RMF_SIGN_LIT, 9, 1, 0 },
    { RMF_SIGN_LIT + 1, 10, 0, 0 },
    { RMF_SIGN_LIT + 2, 11, 1, 0 },
    { RMF_SIGN_LIT + 3, 12, 1, 0 },
    { RMF_SIGN_LIT + 4, 13, 0, 0 },
    { RMF_SIGN_LIT + 5, 14, 0, 0 },
    { RMF_SIGN_LIT + 6, 15, 0, 0 },
};

static void sceneEnd();
static void sceneTask();
static void termTask();
static void bellEmSet();
static void bellTask();
static void doorTask();
static void bgmTask();
static void itemTask();
static void turnDial(int num);
static void openDoor();
static void puzzleTask();
static void battleTask();

void R108Init()
{
    SYS_OFF(SYSTEM_FLAG_14);
    pWork = (R108_WORK*)mem_calloc(sizeof(R108_WORK), NULL, 0, true, 13, 16);
    SceExec(SCE_TASK_ANY, (void*)battleTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    r108_initPuzzle(0x31, 0x32, 0x33, 2);
    SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)doorTask, NULL, 1);
    SceExec(SCE_TASK_ANY, (void*)bellTask, NULL, 0, SCE_PRIORITY_2, NULL);
    EmReadSearch(0x17, NULL, 0);
    if (!RSF_CK(pG->room_no, RSF_TERM_OPENED)) {
        SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)termTask, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_SCENE_DONE)) {
        SceAtDataSet_exec(18, SCE_LEVEL_ANY, 0, (void*)sceneTask, NULL, 1);
    }
    SceAtSetActColor(4, SCEAT_ACT_COL_GREEN);
}

void R108Main()
{
}

static void sceneEnd()
{
    CamCtrl.Comeback(0);
    SndStrReq(pWork->str_id, 4, 200, 0);
    SceEventEnd(0);
    SceExit();
}

static void sceneTask()
{
    RSF_ON(pG->room_no, RSF_SCENE_DONE);
    pWork->str_id = SndStrReq(0, 0x33, 0x80000003, 0, 0, 0.0f);
    SceSetEventCancel(true, (void*)sceneEnd, NULL, -1, true);
    SceEventStart(true);
    EffectEventDelete();
    CamCtrl.CutCall(11);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    sceneEnd();
}

static void termTask()
{
    if (!SCF_CK(SCENARIO_FLAG_2C)) {
        RSF_ON(pG->room_no, RSF_TERM_OPENED);
        OpeSetOpenTerm((OpeMdtNo)6, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    SceExit();
}

/* Up to three more enemies come, on the side of the room where the player is. */
static void bellEmSet()
{
    u32 right_tbl[] = { 0x01, 0x02, 0x2D, 0x33, 0x35, 0x3B };
    u32 left_tbl[] = { 0x47, 0x4B, 0x4D, 0x67, 0x6A };

    u32 alive = SceCountEmAlive(0x10, 0x20);
    if (alive < 8) {
        u32 num = 0;
        if (pPL->pos.x > 13500.0f) {
            for (u32 i = 0; i < 6; i++) {
                if (!EmListIsAlive(right_tbl[i])) {
                    setEm(right_tbl[i], -1, false, true, true);
                    num++;
                    if (num >= 3) {
                        break;
                    }
                }
            }
        } else {
            for (u32 i = 0; i < 5; i++) {
                if (!EmListIsAlive(left_tbl[i])) {
                    setEm(left_tbl[i], -1, false, true, true);
                    num++;
                    if (num >= 3) {
                        break;
                    }
                }
            }
        }
    }
}

/* The bell of the church rings when it is hit. */
static void bellTask()
{
    Vec pos = { 36794.0f, 24251.0f, -23146.0f };
    Vec ang = { 0.0f, -1.1920075f, 0.0f };
    cEmHit* em = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pos, &ang, 1);

    YarareInitCube(em, 0.0f, 0.0f, 500.0f, 1000.0f, 3000.0f, 1000.0f, 0, 1);
    for (;;) {
        if (em->ckStatus() == 1) {
            switch (em->dmg_info.kind) {
            case WEP_LAUNCHER:
            case WEP_MAGNUM:
            case WEP_BLAST:
            case WEP_HAND_GRE:
                SndCall(6, 13, &pos, 0, 0, NULL);
                break;
            default:
                SndCall(6, 12, &pos, 0, 0, NULL);
                break;
            }
            bellEmSet();
        }
        SceSleep(1);
    }
}

static void doorTask()
{
    SndCall(6, 7, NULL, 0, 0, NULL);
    SceMesSet(0, 0, 1, 100, mesBottom());
    if (!SCF_CK(SCENARIO_FLAG_2C)) {
        SCF_ON(SCENARIO_FLAG_2C);
        OpeSetOpenTerm((OpeMdtNo)7, 0, 22600.0f, 11775.0f, -26200.0f, 1.6f);
    }
    SceExit();
}

/* One music for each side of the room */
static void bgmTask()
{
    SceSleep(1);
    if (pG->room_no_old == 0x109) {
        pWork->bgm_quiet = 1;
        SndRoomBgmStart(0, 1);
        SndRoomBgmStart(1, 0);
    } else {
        pWork->bgm_quiet = 0;
        SndRoomBgmStart(0, 0);
        SndRoomBgmStart(1, 1);
    }
    SceSleep(1);
    for (;;) {
        if (SceAtHitCheck(5) == 1) {
            if (pWork->bgm_quiet == 0) {
                pWork->bgm_quiet = 1;
                SndRoomBgmVolReset(1, 2000);
                SndRoomBgmVolSet(0, 1, 2000);
            }
        } else {
            if (pWork->bgm_quiet == 1) {
                pWork->bgm_quiet = 0;
                SndRoomBgmVolReset(0, 2000);
                SndRoomBgmVolSet(1, 1, 2000);
            }
        }
        SceSleep(1);
    }
}

static void itemTask()
{
    SceAtExecute(0x82);
    SceAtSetEnable(10, false);
    SceExit();
}

/* dial, left, right: the numbers of the dial and the two halves of the door in the scenery; mes: the first of the two messages. */
void r108_initPuzzle(u32 dial, u32 left, u32 right, u32 mes)
{
    for (u32 i = 0; i < SIGN_NUM; i++) {
        sign_tbl[i].core_kind = EspPullCoreKind();
    }
    pDial = SmdGetObjPtr(dial);
    pDial->be_flag |= BE_MOVE;
    pDoorL = SmdGetObjPtr(left);
    pDoorR = SmdGetObjPtr(right);
    pDoorL->be_flag |= BE_MOVE;
    pDoorR->be_flag |= BE_MOVE;
    mes_no = mes;
    SceAtSetEnable(0x82, true);
    cModel* item = SceAtItemModelPtr(0x82);
    if (item) {
        item->setNoSuspend(1);
    }
    if (!SCF_CK(SCENARIO_FLAG_10)) {
        SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)puzzleTask, NULL, 1);
    } else {
        pDoorL->pos.x += 220.0f;
        pDoorR->pos.x -= 220.0f;
        if (!Flg_ck(pG->item_flag, 1)) {
            SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)itemTask, NULL, 1);
            SceAtPtr(10)->act_type = ACTION_TYPE_TAKE;
        }
    }
}

static void turnDial(int num)
{
    float ang = dial_no * SIGN_ANG;

    for (int i = 0; i < num; i++) {
        SndCall(6, 3, NULL, 0, 0, NULL);
        dial_no++;
        float end = dial_no * SIGN_ANG;
        for (;;) {
            pDial->parts->ang.y = -LIMIT_ANGLE(ang);
            ang += RAD(6.0f);
            if (ang >= end) {
                break;
            }
            SceSleep(1);
        }
        pDial->parts->ang.y = -LIMIT_ANGLE(end);
        SceSleep(2);
    }
    dial_no %= SIGN_NUM;
    RMF_REV(sign_tbl[dial_no].flag);
    if (RMF_CK(sign_tbl[dial_no].flag)) {
        EstSet(NULL, -1, NULL, NULL, 1, sign_tbl[dial_no].est_no, 1, sign_tbl[dial_no].core_kind, NULL, NULL);
    } else {
        EffectEspDelete(0, sign_tbl[dial_no].core_kind, NULL, NULL);
        EffectEspgenDelete(0, sign_tbl[dial_no].core_kind, NULL);
        EffectEfmDelete(0, sign_tbl[dial_no].core_kind, NULL);
    }
    SceSleep(15);
}

static void openDoor()
{
    float move = 0.0f;
    float left = pDoorL->pos.x;
    float right = pDoorR->pos.x;

    SceSleep(15);
    SndCall(6, 4, NULL, 0, 0, NULL);
    for (;;) {
        move += 10.0f;
        pDoorL->pos.x = left + move;
        pDoorR->pos.x = right - move;
        if (move >= 220.0f) {
            pDoorL->pos.x = left + 220.0f;
            pDoorR->pos.x = right - 220.0f;
            break;
        }
        SceSleep(1);
    }
    SceSleep(15);
}

static void puzzleTask()
{
    u32 i;

    SceEventStart(false);
    LightMgr.endEvent();
    dial_no = 0;
    for (i = 0; i < SIGN_NUM; i++) {
        RMF_OFF(sign_tbl[i].flag);
    }
    bool end = false;
    CamCtrl.CutCall(5);
    SceSleep(1);
    SceMesSet(mes_no, 0x30, 1, 100, mesBottom());
    SceMesWait();
    int sel = 1;
    do {
        SceMesSet(mes_no + 1, 0x2B0, sel, 100, mesBottom());
        SceMesWait();
        sel = SceMesGetSelection();
        switch (sel) {
        case 0:
            break;
        case 1:
            turnDial(3);
            break;
        case 2:
            turnDial(4);
            break;
        case -1:
        case 3:
            end = true;
            break;
        }
        bool solved = true;
        for (i = 0; i < SIGN_NUM; i++) {
            if (!RMF_CK(sign_tbl[i].flag) != !sign_tbl[i].answer) {
                solved = false;
                break;
            }
        }
        if (solved == true) {
            openDoor();
            SCF_ON(SCENARIO_FLAG_10);
            SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)itemTask, NULL, 1);
            SceAtPtr(10)->act_type = ACTION_TYPE_TAKE;
            break;
        }
        SceSleep(1);
    } while (!end);
    pDial->parts->ang.y = 0.0f;
    dial_no = 0;
    for (i = 0; i < SIGN_NUM; i++) {
        EffectEspDelete(0, sign_tbl[i].core_kind, NULL, NULL);
        EffectEspgenDelete(0, sign_tbl[i].core_kind, NULL);
        EffectEfmDelete(0, sign_tbl[i].core_kind, NULL);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* Other music as long as an enemy is near who has seen the player. */
static void battleTask()
{
    float near_dist = 30000.0f * 30000.0f;
    bool play = false;

    for (;;) {
        bool near = false;
        for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
            cEm* em = EmMgr.fastAt(i);
            if (em->id >= 0x10 && em->id <= 0x20) {
                if (!em->checkStatus(EM_STATUS_5)) {
                    continue;
                }
                if (em->hp <= 0) {
                    continue;
                }
                if (em->isAlive() != true) {
                    continue;
                }
                if (((cEm10*)em)->ckFindPL() != true) {
                    continue;
                }
                if (em->pl_dist < near_dist) {
                    near = true;
                }
            }
        }
        if (near == true) {
            if (!play) {
                SndRoomStrStart(1, 0, true);
                play = true;
            }
        } else {
            if (play == true) {
                SndRoomStrStop(3);
                play = false;
            }
        }
        SceSleep(1);
    }
}
