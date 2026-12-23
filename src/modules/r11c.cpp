/* Room 11c: the house that the player holds together with Luis, and the lever for the two gates */
#include "noname.h"
#include "fade_white.h"
#include "new.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "TexRender.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "em10.h"
#include "em_door.h"
#include "em_rack.h"
#include "em_set.h"
#include "em_window.h"
#include "est.h"
#include "event.h"
#include "flr_at.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "merchant.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "obj.h"
#include "obj13.h"
#include "pl_luis.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "st1.h"

/* What the game remembers of this room. */
enum R11C_SAVE_FLAG {
    RSF_LEVER_PULLED = 1,
    RSF_LEVER_RIGHT = 2,             /* the second gate is open, not the first */
    RSF_LADDERS_SET = 6,
    RSF_LADDER_UP_0 = 7,
    RSF_LADDER_UP_1 = 8,
    RSF_LADDER_UP_2 = 9,
    RSF_LADDER_UP_3 = 10
};

/* What holds until the player leaves. */
enum R11C_ROOM_FLAG {
    RMF_FIGHT_ON = 1,
    RMF_CANCEL_LEVER = 3             /* the player has skipped the scene */
};

struct R11C_WORK {
    u8 field_0x00[0x4];              /* 0x00 */
    MODULE_DAT* luis_module;         /* 0x04 */
    u8 field_0x08[0x30];             /* 0x08 */
    cEm* luis;                       /* 0x38: fights at the player's side */
    cEm* man;                        /* 0x3C: is here until the fight begins */
    cObj* obj0;                      /* 0x40: three objects outside, only there during the fight */
    cObj* obj1;                      /* 0x44 */
    cObj* obj2;                      /* 0x48 */
    TexRenderMng* tex_render;        /* 0x4C */
    u8 field_0x50[0x80];             /* 0x50 */
    cObjLadder* ladder0;             /* 0xD0: at the windows of the upper floor */
    cObjLadder* ladder1;             /* 0xD4 */
    cObjLadder* ladder2;             /* 0xD8 */
    cObjLadder* ladder3;             /* 0xDC */
    float gate_y0;                   /* 0xE0: height of the closed gates */
    float gate_y1;                   /* 0xE4 */
    SCE_TASK* gate_task;             /* 0xE8 */
    SCE_TASK* gear_task;             /* 0xEC */
    SCE_TASK* weight_task;           /* 0xF0 */
    int core_kind;                   /* 0xF4: effects before the fight */
    int gear_kind;                   /* 0xF8: effects of the gears */
    int gate_kind;                   /* 0xFC: effects of the gate */
    u32 gear_snd;                    /* 0x100 */
    u32 gate_snd;                    /* 0x104 */
    int ladder_time[4];              /* 0x108: until a ladder that was thrown down stands again */
};

static R11C_WORK* pWork;

static void subCharSet();
static void ladderReset();
static void emLadderSet(cEm* em, int no);
static int emResetCk(cEm* em, int* count);
static void fightTask();
static void thunderTask();
static void gateInit();
static void gateOpen(int no);
static void gateCloseTask(int no);
static void gearTask(int dir);
static void weightTask(int dir);
static void leverBackTask(int dir);
static void leverMove(int dir, int only_lever);
static void leverEnd(int dir);
static void leverTask();
static void openTermTask();
static void fightObjSet();
static void fightObjDestroy();
void Evt_R11CS00_Func(Event*, u32);
void Evt_R11CS10_Func(Event*, u32);
void Evt_R11CS20_Func(Event*, u32);

static const int ladder_time_tbl[4] = { 60, 150, 210, 300 };

inline cObjLadder* getLadder(int no)
{
    cObjLadder* ladder = NULL;

    if (no == 0) {
        ladder = pWork->ladder0;
    }
    if (no == 1) {
        ladder = pWork->ladder1;
    }
    if (no == 2) {
        ladder = pWork->ladder2;
    }
    if (no == 3) {
        ladder = pWork->ladder3;
    }
    return ladder;
}

void R11cInit()
{
    cEmRack* rack;

    pWork = (R11C_WORK*)mem_calloc(sizeof(R11C_WORK), NULL, 0, true, 13, 16);
    STA_ON(STATUS_FLAG_53);
    SceExec(SCE_TASK_ANY, (void*)thunderTask, NULL, 0, SCE_PRIORITY_2, NULL);
    EstSet(pPL, -1, NULL, NULL, 1, 0, 0x800, 0, NULL, NULL);
    STA_ON(STATUS_FLAG_35);
    EstSet(NULL, -1, NULL, NULL, 1, 10, 1, 2, NULL, NULL);
    getRoomEtcLadder(6, &pWork->ladder0, 1);
    getRoomEtcLadder(7, &pWork->ladder1, 1);
    getRoomEtcLadder(8, &pWork->ladder2, 1);
    getRoomEtcLadder(9, &pWork->ladder3, 1);
    if (!RSF_CK(pG->room_no, RSF_LADDERS_SET)) {
        if (pWork->ladder0) {
            pWork->ladder0->setOff();
            pWork->ladder0->setDowned();
        }
        if (pWork->ladder1) {
            pWork->ladder1->setOff();
            pWork->ladder1->setDowned();
        }
        if (pWork->ladder2) {
            pWork->ladder2->setOff();
            pWork->ladder2->setDowned();
        }
        if (pWork->ladder3) {
            pWork->ladder3->setOff();
            pWork->ladder3->setDowned();
        }
    } else {
        if (!RSF_CK(pG->room_no, RSF_LADDER_UP_0) && pWork->ladder0) {
            pWork->ladder0->setDowned();
        }
        if (!RSF_CK(pG->room_no, RSF_LADDER_UP_1) && pWork->ladder1) {
            pWork->ladder1->setDowned();
        }
        if (!RSF_CK(pG->room_no, RSF_LADDER_UP_2) && pWork->ladder2) {
            pWork->ladder2->setDowned();
        }
        if (!RSF_CK(pG->room_no, RSF_LADDER_UP_3) && pWork->ladder3) {
            pWork->ladder3->setDowned();
        }
    }
    if (getRoomEtcRack(0, &rack, 1)) {
        rack->setRange(0.0f, 0.0f, 0.0f, 10000.0f);
    }
    if (getRoomEtcRack(1, &rack, 1)) {
        rack->setRange(0.0f, 10000.0f, 0.0f, 10000.0f);
    }
    if (getRoomEtcRack(2, &rack, 1)) {
        rack->setRange(0.0f, 10000.0f, 0.0f, 10000.0f);
    }
    if (!SCF_CK(SCENARIO_FLAG_0E)) {
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)fightTask, NULL, 1);
        subCharSet();
        if (!CkEmDie(0xC8)) {
            pWork->man = EmSetFromList2(0xC8, 0);
            if (pWork->man) {
                Vec pos = { 62402.0f, -0.33f, -58554.0f };
                setPosAng(pWork->man, pos, -2.86535f);
            }
        }
        pWork->core_kind = EspPullCoreKind();
        EstSet(NULL, -1, NULL, NULL, 1, 11, 1, pWork->core_kind, NULL, NULL);
    } else {
        if (!CkEmDie(0xC8)) {
            EmSetFromList2(0xC8, 0);
        }
        SceAtSetEnable(8, false);
        SceAtSetEnable(9, false);
        SmdGetObjPtr(0x3F)->setTrans(false);
    }
    cObj* gate0 = SmdGetObjPtr(0x33);
    cObj* gate1 = SmdGetObjPtr(0x34);
    if (gate0 && gate1) {
        gate0->setMove(true);
        gate1->setMove(true);
        pWork->gate_y0 = gate0->pos.y;
        pWork->gate_y1 = gate1->pos.y;
        pWork->gear_kind = EspPullCoreKind();
        pWork->gate_kind = EspPullCoreKind();
    }
    gateInit();
    EvtMgr.SetFunc("evt_r11cs00_func", (u32)Evt_R11CS00_Func);
    EvtMgr.SetFunc("evt_r11cs10_func", (u32)Evt_R11CS10_Func);
    EvtMgr.SetFunc("evt_r11cs20_func", (u32)Evt_R11CS20_Func);
    if (!SCF_CK(SCENARIO_FLAG_2E)) {
        SceAtDataSet_exec(12, SCE_LEVEL_ANY, 0, (void*)openTermTask, NULL, 1);
    }
    FlrAtSetDefVal(0, 0, 3);
    if (!SCF_CK(SCENARIO_FLAG_0E) && !RoomData.checkPassed(pG->room_no, 0)) {
        levelDataAdd(merchantData, level_null, 0);
        stockDataAdd(merchantData, stock_r11c, 0);
    }
    merchantChar.setChar(&merchant_info_A, merchantData, g_item_price_tbl, g_item_price_tbl, level_price);
    TexRenderInit(&pWork->tex_render, 0, RTX_REPTYPE_2);
    CamCtrl.AreaOnOff(1, 0, 0);
}

void R11cMain()
{
    cObjLadder* ladder;

    if (RSF_CK(pG->room_no, RSF_LADDERS_SET)) {
        if (getRoomEtcLadder(6, &ladder, 1) && ladder->getStatus() == 0) {
            RSF_ON(pG->room_no, RSF_LADDER_UP_0);
        }
        if (getRoomEtcLadder(7, &ladder, 1) && ladder->getStatus() == 0) {
            RSF_ON(pG->room_no, RSF_LADDER_UP_1);
        }
        if (getRoomEtcLadder(8, &ladder, 1) && ladder->getStatus() == 0) {
            RSF_ON(pG->room_no, RSF_LADDER_UP_2);
        }
        if (getRoomEtcLadder(9, &ladder, 1) && ladder->getStatus() == 0) {
            RSF_ON(pG->room_no, RSF_LADDER_UP_3);
        }
    }
}

static void subCharSet()
{
    EmReadSearch(0x13, NULL, 0);
    EmReadSearch(3, NULL, 0);
    EmReadSearch(4, NULL, 0);
    STA_ON(STATUS_FLAG_65);
    SubCharInit(1, pPL->pos, pPL->ang.y);
    SubCharCtrl(SCC_MODE_FOLLOW, 0);
}

/* The enemies put the ladders up again that the player threw down. */
static void ladderReset()
{
    for (int i = 0; i < 4; i++) {
        cObjLadder* ladder = getLadder(i);
        if (!ladder) {
            continue;
        }
        if (ladder->getStatus() != 1) {
            continue;
        }
        pWork->ladder_time[i]--;
        if (pWork->ladder_time[i] <= 0) {
            pWork->ladder_time[i] = ladder_time_tbl[Rnd() & 3];
            ladder->setReset(1);
        }
    }
}

/* An enemy comes up a ladder. */
static void emLadderSet(cEm* em, int no)
{
    Vec pos[4] = {
        { 107926.0f, 3181.0f, -49960.0f },
        { 115960.0f, 3181.0f, -49790.0f },
        { 109610.0f, 3181.0f, -53220.0f },
        { 114510.0f, 3181.0f, -53210.0f },
    };

    if (no < 0) {
        return;
    }
    if (no < 4) {
        cObjLadder* ladder = getLadder(no);
        if (ladder && ladder->getStatus() == 0) {
            Rnd();
            if (em) {
                ((cEm10*)em)->wk.ladder = ladder;
                ladder->setClimb();
                em->r_no[0] = 1;
                em->r_no[1] = 0x40;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
    }
}

/* A dead enemy comes back as another one. */
static int emResetCk(cEm* em, int* count)
{
    if (((cEm10*)em)->ckResetEnable() == 1) {
        if (RSF_CK(pG->room_no, RSF_LADDERS_SET)) {
            ((cEm10*)em)->chgSet(14);
        }
        ((cEm10*)em)->setReset();
        (*count)++;
        return 1;
    }
    return 0;
}

inline void windowFenceSet(bool on)
{
    cEmWindow* window;

    if (getRoomEtcWindow(3, &window, 1)) {
        window->SetEnableFence(on, cEmWindow::ENABLE_FENCE_PLAYER);
    }
    if (getRoomEtcWindow(4, &window, 1)) {
        window->SetEnableFence(on, cEmWindow::ENABLE_FENCE_PLAYER);
    }
    if (getRoomEtcWindow(5, &window, 1)) {
        window->SetEnableFence(on, cEmWindow::ENABLE_FENCE_PLAYER);
    }
    if (getRoomEtcWindow(0x12, &window, 1)) {
        window->SetEnableFence(on, cEmWindow::ENABLE_FENCE_PLAYER);
    }
    if (getRoomEtcWindow(0x13, &window, 1)) {
        window->SetEnableFence(on, cEmWindow::ENABLE_FENCE_PLAYER);
    }
    if (getRoomEtcWindow(0x14, &window, 1)) {
        window->SetEnableFence(on, cEmWindow::ENABLE_FENCE_PLAYER);
    }
    if (getRoomEtcWindow(0x15, &window, 1)) {
        window->SetEnableFence(on, cEmWindow::ENABLE_FENCE_PLAYER);
    }
}

/* The fight in the house, together with Luis. */
static void fightTask()
{
    SCF_ON(SCENARIO_FLAG_0E);
    Flg_off(pG->door_flag, 0x2E);
    RMF_ON(RMF_FIGHT_ON);
    EffectEspDelete(0, pWork->core_kind, NULL, NULL);
    EffectEspgenDelete(0, pWork->core_kind, NULL);
    EffectEfmDelete(0, pWork->core_kind, NULL);
    SceEventStart(false);
    if (pSUB) {
        EmMgr.destroy(pSUB);
        STA_OFF(STATUS_FLAG_65);
    }
    {
        cEmDoor* door;
        if (getRoomEtcDoor(10, &door, 1)) {
            door->setNoSuspend(0);
            door->setCloseLock();
        }
    }
    SYS_ON(SYSTEM_FLAG_15);
    if (pWork->man && pWork->man->isAlive() == true) {
        EmMgr.destroy(pWork->man);
    }
    SndRoomBgmStop(0, 0);
    SndRoomBgmStop(1, 0);
    EvtMgr.EvtReadExec("event/evd/r11cs00.evd", 0, 0);
    EvtMgr.EvtPosSet(107759.0f, 28.0739f, -47128.5f, 2.91425f);
    STA_OFF(STATUS_FLAG_73);
    SYS_ON(SYSTEM_FLAG_15);
    pWork->luis = EmMgr.cManager<cEm>::create(4);
    {
        Vec pos = { 107427.0f, 4.0f, -48370.0f };
        setPosAng(pWork->luis, pos, 1.27f);
    }
    pWork->luis->set_no = 1;
    pWork->luis_module = SearchEmModule(4);
    setPosAng(pPL, 107436.0f, 4.0f, -47160.0f, -2.41f);
    SceSleep(2);
    SYS_OFF(SYSTEM_FLAG_15);
    SceEventEnd(0);
    CamCtrl.AreaOnOff(1, 0, 1);
    SndRoomStrStart(1, 3, true);
    EffectEspDelete(0, 2, NULL, NULL);
    EffectEspgenDelete(0, 2, NULL);
    EffectEfmDelete(0, 2, NULL);
    fightObjSet();
    windowFenceSet(false);

    cEm* first_em[20];
    cEm* second_em[20];
    cEm* em;
    for (int i = 0; i < 5; i++) {
        first_em[i] = NULL;
        second_em[i] = NULL;
    }
    int first_no[5] = { 0xC9, 0xCA, 0xCC, 0xCE, 0xCF };
    int second_no[5] = { 0x99, 0x9A, 0x9C, 0x9D, 0x9F };
    int ladder_no[5] = { 1, -1, 3, 0, 2 };
    for (int i = 0; i < 5; i++) {
        em = EmSetFromList2(first_no[i], 0);
        if (em) {
            first_em[i] = em;
        }
    }
    for (int i = 0; i < 4; i++) {
        pWork->ladder_time[i] = ladder_time_tbl[i];
    }
    int time_max;
    int count_max;
    if (pG->not_easy) {
        time_max = 9000;
        count_max = 40;
    } else {
        time_max = 7200;
        count_max = 30;
    }
    int i;
    int count = 0;
    int time = 0;
    for (;;) {
        if (RMF_CK(RMF_LUIS_ANGRY)) {
            SceEventStart(false);
            SndRoomStrStop(3);
            SYS_ON(SYSTEM_FLAG_15);
            SceDestroyEm(0x10, 0x20);
            SceSleep(2);
            InitModule(SearchEmModule(0x13));
            EvtMgr.EvtReadExec("event/evd/r11cs20.evd", 0, 2);
            SceEventEnd(0);
            SceExit();
        }
        if (SceCountEmAlive(0x10, 0x20) < 5) {
            for (i = 0; i < 5; i++) {
                if (Flg_ck(pG->loop_flag, 1)) {
                    em = second_em[i];
                    if (!em) {
                        em = EmSetFromList2(second_no[i], 0);
                        if (em) {
                            second_em[i] = em;
                            count++;
                            emLadderSet(em, ladder_no[i]);
                            break;
                        }
                    } else if (emResetCk(em, &count)) {
                        emLadderSet(em, ladder_no[i]);
                        break;
                    }
                } else {
                    em = first_em[i];
                    if (!em) {
                        em = EmSetFromList2(first_no[i], 0);
                        if (em) {
                            first_em[i] = em;
                            count++;
                            break;
                        }
                    } else if (emResetCk(em, &count)) {
                        break;
                    }
                }
            }
        }
        time++;
        if (time == 3600) {
            RSF_ON(pG->room_no, RSF_LADDERS_SET);
            pWork->luis->set_no = 2;
            cObjLadder* ladder;
            if (getRoomEtcLadder(6, &ladder, 1)) {
                ladder->setOn();
            }
            if (getRoomEtcLadder(7, &ladder, 1)) {
                ladder->setOn();
            }
            if (getRoomEtcLadder(8, &ladder, 1)) {
                ladder->setOn();
            }
            if (getRoomEtcLadder(9, &ladder, 1)) {
                ladder->setOn();
            }
        }
        if (RSF_CK(pG->room_no, RSF_LADDERS_SET)) {
            ladderReset();
        }
        if (count >= count_max) {
            break;
        }
        if (time >= time_max) {
            break;
        }
        if (DebugTrg(0) == 1) {
            break;
        }
        SceSleep(1);
    }
    EffectEspDelete(0, 2, NULL, NULL);
    EffectEspgenDelete(0, 2, NULL);
    EffectEfmDelete(0, 2, NULL);
    fightObjDestroy();
    if (pWork->ladder0) {
        pWork->ladder0->setTrans(false);
    }
    if (pWork->ladder1) {
        pWork->ladder1->setTrans(false);
    }
    if (pWork->ladder2) {
        pWork->ladder2->setTrans(false);
    }
    if (pWork->ladder3) {
        pWork->ladder3->setTrans(false);
    }
    SndRoomStrStop(5);
    SndRoomBgmStop(0, 0);
    SndRoomBgmStop(1, 0);
    SndSeStopDoor();
    SndBlkStop(0);
    SndBlkStop(1);
    SceEventStart(false);
    SYS_ON(SYSTEM_FLAG_15);
    for (i = 0; i < 5; i++) {
        em = first_em[i];
        if (em && em->isAlive() == true) {
            EmMgr.destroy(em);
        }
    }
    for (i = 0; i < 5; i++) {
        em = second_em[i];
        if (em && em->isAlive() == true) {
            EmMgr.destroy(em);
        }
    }
    EmMgr.destroy(pWork->luis);
    pSUB = NULL;
    for (u32 no = 0; no < ObjMgr.getArrayNum(); no++) {
        cObj* obj = ObjMgr.fastAt(no);
        if (obj->id == 0x1E && obj->isAlive() == true) {
            ObjMgr.destroy(obj);
        }
    }
    SceSleep(2);
    InitModule(pWork->luis_module);
    EvtMgr.EvtReadExec("event/evd/r11cs10.evd", 0, 0x10);
    EvtMgr.EvtPosSet(107577.0f, 4.12316f, -51213.7f, -1.94195f);
    SYS_OFF(SYSTEM_FLAG_15);
    SceEventEnd(0);
    gateInit();
    STA_ON(STATUS_FLAG_65);
    SubCharInit(1, pPL->pos, pPL->ang.y);
    SubCharCtrl(SCC_MODE_FOLLOW, 0);
    if (!CkEmDie(0xC8)) {
        pG->em_list[0xC8].flag &= ~0x2;
        EmSetFromList2(0xC8, 0);
    }
    CamCtrl.AreaOnOff(1, 0, 0);
    {
        cEmDoor* door;
        if (getRoomEtcDoor(10, &door, 1)) {
            door->setNormal();
        }
    }
    windowFenceSet(true);
    if (pWork->ladder0) {
        pWork->ladder0->setTrans(true);
    }
    if (pWork->ladder1) {
        pWork->ladder1->setTrans(true);
    }
    if (pWork->ladder2) {
        pWork->ladder2->setTrans(true);
    }
    if (pWork->ladder3) {
        pWork->ladder3->setTrans(true);
    }
    if (pWork->ladder0 && pWork->ladder0->getStatus() == 4) {
        pWork->ladder0->setDowned();
    }
    if (pWork->ladder1 && pWork->ladder1->getStatus() == 4) {
        pWork->ladder1->setDowned();
    }
    if (pWork->ladder2 && pWork->ladder2->getStatus() == 4) {
        pWork->ladder2->setDowned();
    }
    if (pWork->ladder3 && pWork->ladder3->getStatus() == 4) {
        pWork->ladder3->setDowned();
    }
    SCF_ON(SCENARIO_FLAG_19);
    Flg_on(pG->door_flag, 0x2E);
    stockDataAdd(merchantData, stock_r11c_after_event, 0);
    merchantChar.setChar(&merchant_info_A, merchantData, g_item_price_tbl, g_item_price_tbl, level_price);
    SceAtSetEnable(8, false);
    SceAtSetEnable(9, false);
    SmdGetObjPtr(0x3F)->setTrans(false);
    EstSet(NULL, -1, NULL, NULL, 1, 10, 1, 0, NULL, NULL);
    RMF_OFF(RMF_FIGHT_ON);
    SceSetChapterEnd(CHAPTER_2_2, -1);
    SceExit();
}

static void thunderTask()
{
    SceSleep(1);
    int time = 0;
    for (;;) {
        if (!RMF_CK(RMF_FIGHT_ON)) {
            if (time <= 0) {
                if (!EffGetAreaState(3)) {
                    EstSet(NULL, -1, NULL, NULL, 1, 1, 1, 0, NULL, NULL);
                } else {
                    EstSet(NULL, -1, NULL, NULL, 1, 12, 1, 0, NULL, NULL);
                }
                SceSndCallThunder();
                u8 rnd = Rnd() % 30;
                time = rnd * 5 + 90;
            }
            time--;
        } else {
            u8 rnd = Rnd() % 30;
            time = rnd * 5 + 90;
        }
        SceSleep(1);
    }
}

/* The two gates stand as the lever was left. */
static void gateInit()
{
    cObj* gate0 = SmdGetObjPtr(0x33);
    cObj* gate1 = SmdGetObjPtr(0x34);

    if (gate0 && gate1) {
        if (!SCF_CK(SCENARIO_FLAG_0E)) {
            gate0->pos.y += 3600.0f;
            gate1->pos.y += 3600.0f;
        } else {
            SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)leverTask, NULL, 2);
            if (!RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
                gate0->pos.y = 0.0f;
                gate1->pos.y = 0.0f;
            } else {
                if (RSF_CK(pG->room_no, RSF_LEVER_RIGHT)) {
                    gate1->pos.y += 3600.0f;
                    SceAtSetEnable(5, false);
                } else {
                    gate0->pos.y += 3600.0f;
                    SceAtSetEnable(6, false);
                }
                SceAtSetEnable(10, false);
                SceAtSetEnable(11, false);
            }
        }
    }
}

static void gateOpen(int no)
{
    cObj* gate = SmdGetObjPtr(no);

    gate->setMove(true);
    float end_y = gate->pos.y + 3600.0f;
    EstSet(NULL, -1, NULL, NULL, 1, 6, 1, pWork->gate_kind, NULL, NULL);
    pWork->gate_snd = SndCall(6, 0x57, NULL, 0, 0, NULL);
    float shake[4] = { 10.0f, -10.0f, 20.0f, -20.0f };
    for (int i = 0; i < 80; i++) {
        gate->pos.y += shake[i % 4] + 45.0f;
        SceSleep(1);
    }
    gate->pos.y -= 45.0f;
    SceSleep(1);
    gate->pos.y += 45.0f;
    SceSleep(1);
    gate->pos.y = end_y;
    Flg_on(pG->loop_flag, 0);
    SceSleep(10);
    EffectEspDelete(0, pWork->gate_kind, NULL, NULL);
    EffectEspgenDelete(0, pWork->gate_kind, NULL);
    EffectEfmDelete(0, pWork->gate_kind, NULL);
}

static void gateCloseTask(int no)
{
    cObj* gate = SmdGetObjPtr(no);

    gate->setMove(true);
    float end_y = gate->pos.y - 3600.0f;
    float speed = 0.0f;
    for (;;) {
        gate->pos.y -= speed;
        speed += 20.0f;
        if (gate->pos.y < end_y) {
            gate->pos.y = end_y;
            break;
        }
        SceSleep(1);
    }
    pWork->gate_task = NULL;
    SceExit();
}

static void gearTask(int dir)
{
    SceSleep(15);
    cObj* gear0 = SmdGetObjPtr(0x10);
    cObj* gear1 = SmdGetObjPtr(0x11);
    cObj* gear2 = SmdGetObjPtr(0x32);
    gear0->setMove(true);
    gear1->setMove(true);
    gear2->setMove(true);
    float speed = 0.0f;
    pWork->gear_snd = SndCall(6, 0x56, NULL, 0, 0, NULL);
    gear0->parts->ang.z += dir * RAD(0.2f);
    SceSleep(1);
    gear0->parts->ang.z += dir * RAD(0.4f);
    SceSleep(1);
    gear0->parts->ang.z += dir * RAD(0.6f);
    gear1->parts->ang.y += dir * RAD(0.6f);
    SceSleep(1);
    EstSet(NULL, -1, NULL, NULL, 1, 5, 1, pWork->gear_kind, NULL, NULL);
    while (!Flg_ck(pG->loop_flag, 0)) {
        speed += 0.04f;
        if (speed > 1.0f) {
            speed = 1.0f;
        }
        float ang0 = speed * RAD(1.0f) * dir;
        float ang1 = -ang0 * 72.0f / 36.0f;
        float ang2 = ang1 * 63.0f / 72.0f;
        gear0->parts->ang.z += ang0;
        gear1->parts->ang.y += ang1;
        gear2->parts->ang.z += ang2;
        SceSleep(1);
    }
    EffectEspDelete(0, pWork->gear_kind, NULL, NULL);
    EffectEspgenDelete(0, pWork->gear_kind, NULL);
    EffectEfmDelete(0, pWork->gear_kind, NULL);
    SceSleep(10);
    Flg_off(pG->loop_flag, 0);
    pWork->gear_task = NULL;
    SceExit();
}

static void weightTask(int dir)
{
    int no = 2;

    if (dir == 1) {
        no = 3;
    }
    SceSleep(15);
    cObj* weight = SmdGetObjPtr(no);
    weight->setMove(true);
    float speed = 0.0f;
    while (!Flg_ck(pG->loop_flag, 0)) {
        speed += 1.0f;
        if (speed > 15.0f) {
            speed = 15.0f;
        }
        weight->pos.y -= speed;
        SceSleep(1);
    }
    pWork->weight_task = NULL;
    SceExit();
}

static void leverBackTask(int dir)
{
    cObj* lever = SmdGetObjPtr(0x35);
    int i;

    float fdir = dir;
    float speed = fdir * RAD(5.5f);
    for (i = 0; i < 10; i++) {
        lever->parts->ang.z -= speed;
        SceSleep(1);
    }
    for (i = 0; i < 3; i++) {
        lever->parts->ang.z += dir * RAD(1.0f);
        SceSleep(1);
    }
    lever->parts->ang.z = 0.0f;
    SceExit();
}

static void leverMove(int dir, int only_lever)
{
    cObj* lever = SmdGetObjPtr(0x35);
    int i;

    lever->setMove(true);
    lever->parts->ang.z = 0.0f;
    float fdir = dir;
    float speed = fdir * RAD(5.5f);
    SndCall(6, 10, NULL, 0, 0, NULL);
    for (i = 0; i < 3; i++) {
        lever->parts->ang.z += dir * RAD(1.0f);
        SceSleep(1);
    }
    for (i = 0; i < 10; i++) {
        lever->parts->ang.z += speed;
        SceSleep(1);
    }
    for (i = 0; i < 3; i++) {
        lever->parts->ang.z -= dir * RAD(1.0f);
        SceSleep(1);
    }
    if (!only_lever) {
        pWork->gear_task = SceExec(SCE_TASK_ANY, (void*)gearTask, (void*)dir, 0, SCE_PRIORITY_2, NULL);
        pWork->weight_task = SceExec(SCE_TASK_ANY, (void*)weightTask, (void*)dir, 0, SCE_PRIORITY_2, NULL);
    }
}

/* Also called when the player skips the scene. */
static void leverEnd(int dir)
{
    cObj* gate0 = SmdGetObjPtr(0x33);
    cObj* gate1 = SmdGetObjPtr(0x34);
    cObj* lever = SmdGetObjPtr(0x35);

    if (RMF_CK(RMF_CANCEL_LEVER)) {
        if (lever) {
            lever->parts->ang.z = 0.0f;
        }
        if (pWork->gate_task) {
            SceKill(pWork->gate_task);
        }
        if (pWork->gear_task) {
            SceKill(pWork->gear_task);
        }
        if (pWork->weight_task) {
            SceKill(pWork->weight_task);
        }
        if (pWork->gate_snd) {
            SndStop(pWork->gate_snd, 0);
        }
        if (pWork->gear_snd) {
            SndStop(pWork->gear_snd, 0);
        }
        EffectEspDelete(0, pWork->gear_kind, NULL, NULL);
        EffectEspgenDelete(0, pWork->gear_kind, NULL);
        EffectEfmDelete(0, pWork->gear_kind, NULL);
        EffectEspDelete(0, pWork->gate_kind, NULL, NULL);
        EffectEspgenDelete(0, pWork->gate_kind, NULL);
        EffectEfmDelete(0, pWork->gate_kind, NULL);
        Flg_off(pG->loop_flag, 0);
    }
    pWork->gear_snd = 0;
    pWork->gate_snd = 0;
    if (dir < 0) {
        if (RMF_CK(RMF_CANCEL_LEVER)) {
            if (gate0) {
                gate0->pos.y = pWork->gate_y0 + 3600.0f;
            }
            if (gate1) {
                gate1->pos.y = pWork->gate_y1;
            }
        }
        RSF_ON(pG->room_no, RSF_LEVER_PULLED);
        RSF_OFF(pG->room_no, RSF_LEVER_RIGHT);
        SceAtSetEnable(6, false);
        SceAtSetEnable(5, true);
        SceAtSetEnable(10, false);
        SceAtSetEnable(11, false);
    } else {
        if (RMF_CK(RMF_CANCEL_LEVER)) {
            if (gate0) {
                gate0->pos.y = pWork->gate_y0;
            }
            if (gate1) {
                gate1->pos.y = pWork->gate_y1 + 3600.0f;
            }
        }
        RSF_ON(pG->room_no, RSF_LEVER_PULLED);
        RSF_ON(pG->room_no, RSF_LEVER_RIGHT);
        SceAtSetEnable(6, true);
        SceAtSetEnable(5, false);
        SceAtSetEnable(10, false);
        SceAtSetEnable(11, false);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void leverTask()
{
    pWork->gate_task = NULL;
    pWork->gear_task = NULL;
    pWork->weight_task = NULL;
    pWork->gate_snd = 0;
    pWork->gear_snd = 0;
    Flg_off(pG->loop_flag, 0);
    SceEventStart(false);
    CamCtrl.CutCall(3);
    SceMesSet(0, 0x220, 1, 100, mesBottom());
    int sel = SceMesGetSelection();
    switch (sel) {
    case 1:
        Flg_off(pG->door_flag, 0x2F);
        Flg_on(pG->door_flag, 0x30);
        if (RSF_CK(pG->room_no, RSF_LEVER_PULLED) && !RSF_CK(pG->room_no, RSF_LEVER_RIGHT)) {
            leverMove(-1, 1);
            SceExec(SCE_TASK_ANY, (void*)leverBackTask, (void*)-1, 0, SCE_PRIORITY_2, NULL);
        } else {
            SceSetEventCancel(true, (void*)leverEnd, (void*)-1, RMF_CANCEL_LEVER, true);
            leverMove(-1, 0);
            CamCtrl.CutCall(4);
            while (!CamCtrl.IsMotionEnd()) {
                SceSleep(1);
            }
            CamCtrl.CutCall(5);
            while (!CamCtrl.IsMotionEnd()) {
                SceSleep(1);
            }
            CamCtrl.CutCall(6);
            gateOpen(0x33);
            if (RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
                pWork->gate_task = SceExec(SCE_TASK_ANY, (void*)gateCloseTask, (void*)0x34, 0, SCE_PRIORITY_2, NULL);
            }
            while (!CamCtrl.IsMotionEnd()) {
                SceSleep(1);
            }
            SceExec(SCE_TASK_ANY, (void*)leverBackTask, (void*)-1, 0, SCE_PRIORITY_2, NULL);
            SceSetEventCancel(false, NULL, NULL, -1, true);
            leverEnd(-1);
            return;
        }
        break;
    case 2:
        Flg_on(pG->door_flag, 0x2F);
        Flg_off(pG->door_flag, 0x30);
        if (RSF_CK(pG->room_no, RSF_LEVER_PULLED) && RSF_CK(pG->room_no, RSF_LEVER_RIGHT)) {
            leverMove(1, 1);
            SceExec(SCE_TASK_ANY, (void*)leverBackTask, (void*)1, 0, SCE_PRIORITY_2, NULL);
        } else {
            SceSetEventCancel(true, (void*)leverEnd, (void*)1, RMF_CANCEL_LEVER, true);
            leverMove(1, 0);
            CamCtrl.CutCall(4);
            while (!CamCtrl.IsMotionEnd()) {
                SceSleep(1);
            }
            CamCtrl.CutCall(5);
            while (!CamCtrl.IsMotionEnd()) {
                SceSleep(1);
            }
            CamCtrl.CutCall(7);
            gateOpen(0x34);
            if (RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
                pWork->gate_task = SceExec(SCE_TASK_ANY, (void*)gateCloseTask, (void*)0x33, 0, SCE_PRIORITY_2, NULL);
            }
            while (!CamCtrl.IsMotionEnd()) {
                SceSleep(1);
            }
            SceExec(SCE_TASK_ANY, (void*)leverBackTask, (void*)1, 0, SCE_PRIORITY_2, NULL);
            SceSetEventCancel(false, NULL, NULL, -1, true);
            leverEnd(1);
            return;
        }
        break;
    case -1:
    case 0:
    case 3:
        break;
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void openTermTask()
{
    if (!SCF_CK(SCENARIO_FLAG_2E)) {
        SCF_ON(SCENARIO_FLAG_2E);
        SceAtSetEnable(12, false);
        OpeSetOpenTerm((OpeMdtNo)11, 0, 71600.0f, -10.0f, -55420.0f, 1.6f);
        SceExit();
    }
}

static void fightObjSet()
{
    cObj* obj;
    {
        Vec pos = { 112339.0f, -522.0f, -61101.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };
        pWork->obj0 = obj = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), pos, ang, 0x10, true);
    }
    if (!obj) {
        return;
    }
    MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 33), NULL, 0, 5, 0);
    {
        Vec pos = { 97770.0f, -598.0f, -49354.0f };
        Vec ang = { 0.0f, -RAD(80.0f), 0.0f };
        pWork->obj1 = obj = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), pos, ang, 0x10, true);
    }
    if (!obj) {
        return;
    }
    MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 33), NULL, 0, 5, 0);
    {
        Vec pos = { 122765.0f, -516.0f, -51246.0f };
        Vec ang = { 0.0f, -RAD(80.0f), 0.0f };
        pWork->obj2 = obj = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), pos, ang, 0x10, true);
    }
    if (!obj) {
        return;
    }
    MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 33), NULL, 0, 5, 0);
}

static void fightObjDestroy()
{
    ObjMgr.destroy(pWork->obj0);
    ObjMgr.destroy(pWork->obj1);
    ObjMgr.destroy(pWork->obj2);
}

void Evt_R11CS00_Func(Event* evt, u32 arg)
{
}

void Evt_R11CS10_Func(Event* evt, u32 arg)
{
}

void Evt_R11CS20_Func(Event* evt, u32 arg)
{
}
