/* Room 31c: the ruins with the fight against Krauser and the bombs in the tower */
#include "fade_white.h"
#include "flag_rsf.h"
#include "noname.h"
#include "EtcModel.h"
#include "act_btn.h"
#include "at_check.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "cockpit.h"
#include "em.h"
#include "em39.h"
#include "em_atck.h"
#include "em_door.h"
#include "em_hit.h"
#include "em_rack.h"
#include "em_set.h"
#include "em_switch.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "fade.h"
#include "game.h"
#include "global.h"
#include "item.h"
#include "item_model.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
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
#include "ps2scheduler.h"
#include "vu0math.h"

/* What the game remembers of this room. */
enum R31C_SAVE_FLAG {
    RSF_START_DONE = 0,
    RSF_FIGHT_STARTED = 1,           /* the second fight, on the tower */
    RSF_ITEM_SEEN = 2,               /* the scene with the first piece */
    RSF_PIECE0_SET = 3,              /* the three pieces of the picture in the last door */
    RSF_PIECE1_SET = 4,
    RSF_PIECE2_SET = 5,
    RSF_POST0_BROKEN = 7,            /* the pillars and walls that can be shot */
    RSF_POST1_BROKEN = 8,
    RSF_POST2_BROKEN = 9,
    RSF_POST3_BROKEN = 10,
    RSF_POST4_BROKEN = 11,
    RSF_POST5_BROKEN = 12,
    RSF_POST6_BROKEN = 13,
    RSF_POST7_BROKEN = 14,
    RSF_DOOR1_OPEN = 15,
    RSF_DOOR2_OPEN = 16,
    RSF_WAY_BACK_SHUT = 17,
    RSF_SWITCH0_ON = 18,
    RSF_SWITCH1_ON = 19,
    RSF_CHAPTER_ENDED = 20,
    RSF_AMBUSH_DONE = 21,
    RSF_RACK_UP = 23,                /* the statue has come up out of the floor */
    RSF_WAY_OUT_OPEN = 24,
    RSF_TALK1_DONE = 25,             /* nothing sets this one and the next, only those below */
    RSF_TALK2_DONE = 26,
    RSF_PL_LEAVES = 27,
};

/* What holds until the player leaves. */
enum R31C_ROOM_FLAG {
    RMF_CANCEL = 0,                  /* the player has cancelled the scene, whichever it is */
    RMF_DOOR_TRIED = 1,
    RMF_DOOR1_OPEN = 2,
    RMF_BUTTON_PRESSED = 3,
    RMF_TALK_ANSWERED = 4,
    RMF_TOWER_SHUT = 5,              /* the player is in the tower, its gate is closed behind him */
    RMF_CANCEL_FIGHT = 6,
    RMF_TALK1_DONE = 25,
    RMF_TALK2_DONE = 26,
};

#define POST_NUM 8
#define DOOR_NUM 9
#define CARD_NUM 3
#define EM_NUM 15

/* A pillar or a wall that the player can shoot to pieces. */
class cR31CPost {
public:
    enum { TYPE_HIGH, TYPE_LOW, TYPE_WALL };

    u16 r_no0;                       /* 0x00: 0 = stands, 1 = breaks */
    u16 r_no1;                       /* 0x02 */
    cObj* obj;                       /* 0x04 */
    cEmHit* hit;                     /* 0x08 */
    YARARE_INFO yarare;              /* 0x10 */
    cSat* eat;                       /* 0x50 */
    int type;                        /* 0x54 */
    int eff;                         /* 0x58: 4 = blown up, 3 = shot */
    u16 no;                          /* 0x5C */
    s16 hp;                          /* 0x5E */
    /* size 0x60 */

    void init(u32 no);
    void move();
    void atari_set();
    void dmg_ck();
    void die();
};

/* A door that slides, a bridge, a lift: one of the moving parts of the ruins. */
class cR31CDoor {
public:
    enum { STATUS_CLOSED, STATUS_OPENED, STATUS_MOVE };

    u8 r_no0;                        /* 0x00: 0 = waits, 1 = opens, 2 = closes */
    u8 r_no1;                        /* 0x01 */
    u16 no;                          /* 0x02: number of the model */
    cObj* obj;                       /* 0x04 */
    Vec pos;                         /* 0x10: where it is closed */
    float dist;                      /* 0x20: how far it opens */
    float speed;                     /* 0x24 */
    u32 se;                          /* 0x28 */
    cSat* sat;                       /* 0x2C */
    cSat* eat;                       /* 0x30 */
    int active;                      /* 0x34 */
    int status;                      /* 0x38 */
    int timer;                       /* 0x3C */
    int door_flag;                   /* 0x40 */
    /* size 0x50 */

    void init(u32 no);
    void move();
    void wait();
    void open();
    void close();
    void setOpen();
    void setClose();
    int getStatus();
    void setOpened();
    void setClosed();
    /* The door takes the pieces of the picture with it. */
    void moveCard();
};

/* The clock of the second fight. */
class cR31CCountDown {
public:
    enum { STATE_NONE, STATE_RUN, STATE_PAUSE };

    int active;                      /* 0x0 */
    int state;                       /* 0x4 */

    void countStart();
    void countEnd();
    void setPause(bool on);
    void setDisp(bool on);
    int isTimeOut();
};

struct R31C_WORK {
    cObj* card[CARD_NUM];            /* 0x000: the pieces of the picture in the door */
    Vec card_pos[CARD_NUM];          /* 0x010: from the door */
    cR31CPost post[POST_NUM];        /* 0x040 */
    cEmWrap boss;                    /* 0x340 */
    cEmWrap boss2;                   /* 0x34C: in the second fight */
    cEmDoor* door;                   /* 0x358 */
    cEmRack* rack;                   /* 0x35C */
    SCE_TASK* task;                  /* 0x360 */
    cR31CDoor gate[DOOR_NUM];        /* 0x370 */
    cR31CCountDown count_down;       /* 0x640 */
    cEmSwitch* sw[2];                /* 0x648 */
    cEmWrap em[EM_NUM];              /* 0x650 */
    cSat* sat;                       /* 0x704 */
    cSat* eat;                       /* 0x708 */
    u32 se;                          /* 0x70C */
    int talk_no;                     /* 0x710 */
    /* size 0x720 */
};

static R31C_WORK* pWork;

inline void cR31CDoor::moveCard()
{
    for (int i = 0; i < CARD_NUM; i++) {
        if (pWork->card[i]) {
            PSVECAdd(&obj->pos, &pWork->card_pos[i], &pWork->card[i]->pos);
        }
    }
}

static void cardTask();
static void setCard(u32 no);
static void lookSlot();
static void openLastDoor();
static void openLastDoorEnd();
static void emTask(int at);
static void ambushTask();
static void ambushScene(int no);
static void ambushSceneEnd(int no);
static void talkTask(int no);
static void talkScene(int no);
static void talkSceneEnd(int no);
static void talkSkip();
static void bossDieTask(cEm39* em);
static void bossDieEnd(cEm39* em);
static void bridgeTask();
static void bridgeEnd();
static void checkDoor();
static void doorClockTask();
static void doorClockEnd();
static void bossHideTask();
static void openFirstDoor();
static void rackTask();
static void rackTaskEnd();
static void rackPlaceTask();
static void rackPlaceEnd();
static void switchTask();
static void switchScene(int no);
static void switchSceneEnd(int no);
static void leaveTask();
static void clockTask();
static void closeGateTask();
static void closeGateEnd();
static void bombTask();
static void bombEnd();
static void towerTask();
static void towerEnd();
static void bombScene(cEm39* em);
static void bombSceneEnd();
static void setTowerSmd(int no, int on);
static void chapterEndTask();
static void autoSave(int no);
static void startTask();
static void secondFightTask();
static void secondFightStart();
static void itemTask();
static void itemTaskEnd();
static void evt_r31cs00_func(Event* evt, int);
static void pushButton();
static void evt_r31cs01_func(Event* evt, int);
static void evt_r31cs02_func(Event* evt, int);
static void lookDownTask();

static inline void deleteEffect(u16 id, u8 kind)
{
    EffectEspDelete(id, kind, NULL, NULL);
    EffectEspgenDelete(id, kind, NULL);
    EffectEfmDelete(id, kind, NULL);
}

void R31cInit()
{
    Vec zero = { 0.0f, 0.0f, 0.0f };

    pWork = (R31C_WORK*)mem_calloc(sizeof(R31C_WORK), NULL, 0, true, 13, 16);
    pWork->gate[0].init(0x78);
    pWork->gate[1].init(0x79);
    pWork->gate[1].setOpened();
    pWork->gate[2].init(0x7C);
    pWork->gate[3].init(0x7B);
    pWork->gate[3].setOpened();
    pWork->gate[4].init(0x7D);
    pWork->gate[5].init(0x7E);
    pWork->gate[6].init(0x7F);
    pWork->gate[7].init(0x80);
    pWork->gate[8].init(0x6D);
    pWork->gate[8].setOpened();
    if (getRoomEtcRack(0x10, &pWork->rack, 1)) {
        pWork->rack->setRange(0.0f, 0.0f, 9000.0f, 5000.0f);
    }
    if (!RSF_CK(pG->room_no, RSF_RACK_UP)) {
        SmdGetObjPtr(0x6A)->pos.y = 2000.0f;
        pWork->rack->pos.y = 2000.0f;
    } else {
        pWork->rack->pos.x = 31157.0f;
        pWork->rack->pos.y = 5200.0f;
        pWork->rack->pos.z = -8384.0f;
        pWork->rack->range_flag |= 0x20;
    }
    pWork->sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 7);
    SceAtDataSet_exec(0x19, SCE_LEVEL_ANY, 0, (void*)closeGateTask, NULL, 1);
    if (SCF_CK(SCENARIO_FLAG_43)) {
        setTowerSmd(0, 0);
        setTowerSmd(1, 1);
        SceAtSetEnable(0x87, false);
        SceAtSetEnable(0x8F, false);
        pWork->eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &zero, &zero, 5);
    } else {
        setTowerSmd(0, 1);
        setTowerSmd(1, 0);
        pWork->eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &zero, &zero, 4);
        EstSet(NULL, -1, NULL, NULL, 1, 0x1B, 1, 5, NULL, NULL);
    }
    if (getRoomEtcSwitch(0x11, &pWork->sw[0], 1)) {
        pWork->sw[0]->setLongCk();
    }
    if (getRoomEtcSwitch(0x12, &pWork->sw[1], 1)) {
        pWork->sw[1]->setLongCk();
    }
    SceExec(SCE_TASK_ANY, (void*)switchTask, NULL, 0, SCE_PRIORITY_2, NULL);
    EvtMgr.SetFunc("evt_r31cs00_func", (u32)evt_r31cs00_func);
    EvtMgr.SetFunc("evt_r31cs01_func", (u32)evt_r31cs01_func);
    EvtMgr.SetFunc("evt_r31cs02_func", (u32)evt_r31cs02_func);
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)startTask, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)bossHideTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else if (!RSF_CK(pG->room_no, RSF_ITEM_SEEN)) {
        SceAtDataSet_exec(0x14, SCE_LEVEL_ANY, 0, (void*)itemTask, NULL, 1);
        SndRoomStrStart(1, 0, true);
    } else if (!RSF_CK(pG->room_no, RSF_FIGHT_STARTED)) {
        SceAtDataSet_exec(0x81, SCE_LEVEL_ANY, 0, (void*)secondFightTask, NULL, 1);
        SndRoomStrStart(1, 0, true);
    }
    {
        Vec pos;
        Vec ang = { 0.0f, 0.0f, 0.0f };
        u32 bin;
        u32 tpl;

        if (ItemGetBinTplAddr(ITEM_HOLY_BEAST_PANTHER, &bin, &tpl) == 1) {
            pos.x = -14604.0f;
            pos.y = 1249.0f;
            pos.z = -20437.0f;
            pWork->card[0] = SetObjSmd(bin, tpl, pos, ang, 0x10, true);
            PSVECSubtract(&pWork->card[0]->pos, &SmdGetObjPtr(0x78)->pos, &pWork->card_pos[0]);
            if (!RSF_CK(pG->room_no, RSF_PIECE0_SET)) {
                pWork->card[0]->be_flag &= ~BE_TRANS;
            }
        }
        if (ItemGetBinTplAddr(ITEM_HOLY_BEAST_SERPENT, &bin, &tpl) == 1) {
            pos.x = -14240.0f;
            pos.y = 1106.0f;
            pos.z = -20437.0f;
            pWork->card[1] = SetObjSmd(bin, tpl, pos, ang, 0x10, true);
            PSVECSubtract(&pWork->card[1]->pos, &SmdGetObjPtr(0x78)->pos, &pWork->card_pos[1]);
            if (!RSF_CK(pG->room_no, RSF_PIECE1_SET)) {
                pWork->card[1]->be_flag &= ~BE_TRANS;
            }
        }
        if (ItemGetBinTplAddr(ITEM_HOLY_BEAST_EAGLE, &bin, &tpl) == 1) {
            pos.x = -13954.0f;
            pos.y = 1460.0f;
            pos.z = -20437.0f;
            pWork->card[2] = SetObjSmd(bin, tpl, pos, ang, 0x10, true);
            PSVECSubtract(&pWork->card[2]->pos, &SmdGetObjPtr(0x78)->pos, &pWork->card_pos[2]);
            if (!RSF_CK(pG->room_no, RSF_PIECE2_SET)) {
                pWork->card[2]->be_flag &= ~BE_TRANS;
            }
        }
    }
    if (!Flg_ck(pG->door_flag, 0x16)) {
        SceExec(SCE_TASK_ANY, (void*)cardTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceAtSetEnable(0, false);
        SceAtDataSet_exec(0x10, SCE_LEVEL_ANY, 0, (void*)lookSlot, NULL, 1);
    } else {
        pWork->gate[0].setOpened();
    }
    EmReadSearch(0x3A, NULL, 0);
    SceAtDataSet_exec(11, SCE_LEVEL_ANY, 0, (void*)emTask, (void*)11, 1);
    SceAtDataSet_exec(12, SCE_LEVEL_ANY, 0, (void*)emTask, (void*)12, 1);
    SceAtDataSet_exec(21, SCE_LEVEL_ANY, 0, (void*)emTask, (void*)21, 1);
    SceAtDataSet_exec(22, SCE_LEVEL_ANY, 0, (void*)emTask, (void*)22, 1);
    SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)emTask, (void*)6, 1);
    for (u32 i = 0; i < POST_NUM; i++) {
        pWork->post[i].init(i);
    }
    SmdSetTrans(0xB5, 0);
    if (!RSF_CK(pG->room_no, RSF_WAY_BACK_SHUT)) {
        pWork->boss.setEm(0x19, 7, false, true, false);
        cEm39* em = (cEm39*)pWork->boss.getPtr();
        if (RSF_CK(pG->room_no, RSF_DOOR1_OPEN)) {
            em->set1stDoorClear();
        }
        if (RSF_CK(pG->room_no, RSF_DOOR2_OPEN)) {
            em->set2ndDoorClear();
        }
    } else {
        pWork->gate[8].setClosed();
        if (RSF_CK(pG->room_no, RSF_WAY_OUT_OPEN)) {
            pWork->gate[7].setOpened();
            SmdSetTrans(0xB5, 1);
            SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 9);
            EatMgr.create(DataAdr(pG->room_data, 18), 0, &zero, &zero, 6);
        }
    }
    Flg_on(pG->door_flag, 0x70);
    getRoomEtcDoor(8, &pWork->door, 1);
    if (pWork->door) {
        EstSet(pWork->door, -1, NULL, NULL, 1, 0x18, 1, 3, NULL, NULL);
        if (!RSF_CK(pG->room_no, RSF_DOOR1_OPEN)) {
            pWork->door->setCloseLock();
            SceAtDataSet_exec(0x11, SCE_LEVEL_ANY, 0, (void*)checkDoor, NULL, 1);
        }
    }
    SceExec(SCE_TASK_ANY, (void*)ambushTask, NULL, 0, SCE_PRIORITY_2, NULL);
    if (!RSF_CK(pG->room_no, RSF_CHAPTER_ENDED)) {
        SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)chapterEndTask, NULL, 1);
    }
    SceAtDataSet_exec(0x1B, SCE_LEVEL_ANY, 0, (void*)talkTask, (void*)1, 1);
    if (DebugTrg(1) == 1) {
        SceAtDataSet_exec(0x81, SCE_LEVEL_ANY, 0, (void*)secondFightTask, NULL, 1);
        setPosAng(pPL, -5971.0f, 12000.0f, -14945.0f, 2.86f);
        SceKill((void* (*)(void*))bossHideTask);
    }
    SCF_ON(SCENARIO_FLAG_52);
    EmReadSearch(GetEmIdFromList(0x13), NULL, 0);
}

void R31cMain()
{
    for (u32 i = 0; i < POST_NUM; i++) {
        pWork->post[i].move();
    }
    for (u32 i = 0; i < DOOR_NUM; i++) {
        pWork->gate[i].move();
    }
}

/* The three pieces of the picture open the last door. */
static void cardTask()
{
    for (;;) {
        if (!RSF_CK(pG->room_no, RSF_PIECE0_SET) && ItemMgr.check(ITEM_HOLY_BEAST_PANTHER) == 1) {
            setCard(0);
        }
        if (!RSF_CK(pG->room_no, RSF_PIECE1_SET) && ItemMgr.check(ITEM_HOLY_BEAST_SERPENT) == 1) {
            setCard(1);
        }
        if (!RSF_CK(pG->room_no, RSF_PIECE2_SET) && ItemMgr.check(ITEM_HOLY_BEAST_EAGLE) == 1) {
            setCard(2);
        }
        if (RSF_CK(pG->room_no, RSF_PIECE0_SET) && RSF_CK(pG->room_no, RSF_PIECE1_SET) &&
            RSF_CK(pG->room_no, RSF_PIECE2_SET)) {
            SceExec(SCE_TASK_ANY, (void*)openLastDoor, NULL, 0, SCE_PRIORITY_2, NULL);
            SceExit();
        }
        SceSleep(1);
    }
}

static void setCard(u32 no)
{
    SceEventStart(true);
    switch (no) {
    case 0:
        RSF_ON(pG->room_no, RSF_PIECE0_SET);
        break;
    case 1:
        RSF_ON(pG->room_no, RSF_PIECE1_SET);
        break;
    case 2:
        RSF_ON(pG->room_no, RSF_PIECE2_SET);
        break;
    }
    CamCtrl.CutCall(0x17);
    SceSleep(15);
    pWork->card[no]->be_flag |= BE_TRANS;
    RoomSeCall(9, NULL, 0, 0, NULL);
    SceSleep(30);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
}

static void lookSlot()
{
    u8 num = 0;

    if (RSF_CK(pG->room_no, RSF_PIECE0_SET)) {
        num++;
    }
    if (RSF_CK(pG->room_no, RSF_PIECE1_SET)) {
        num++;
    }
    if (RSF_CK(pG->room_no, RSF_PIECE2_SET)) {
        num++;
    }
    if (num) {
        SceUpCut(1, 0x17, -1, UP_CUT_ATTR_CAMERA_STAYS);
    } else {
        SceUpCut(0, 0x17, -1, UP_CUT_ATTR_CAMERA_STAYS);
    }
    if (ItemMgr.num(ITEM_HOLY_BEAST_PANTHER) || ItemMgr.num(ITEM_HOLY_BEAST_SERPENT) || ItemMgr.num(ITEM_HOLY_BEAST_EAGLE)) {
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    } else {
        CamCtrl.Comeback(0);
    }
    SceExit();
}

static void openLastDoor()
{
    Flg_on(pG->door_flag, 0x16);
    SCF_ON(SCENARIO_FLAG_53);
    SceAtSetEnable(0, true);
    SceAtSetEnable(0x10, false);
    SceEventStart(true);
    EstSet(NULL, -1, NULL, NULL, 1, 0x19, 1, 2, NULL, NULL);
    pWork->gate[0].setOpen();
    CamCtrl.CutCall(0x18);
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)openLastDoorEnd, NULL, RMF_CANCEL, true);
    while (pWork->gate[0].getStatus() != cR31CDoor::STATUS_OPENED) {
        SceSleep(1);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    openLastDoorEnd();
}

static void openLastDoorEnd()
{
    if (RMF_CK(RMF_CANCEL)) {
        pWork->gate[0].setOpened();
        deleteEffect(1, 2);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The flying machines appear where the player goes. */
static void emTask(int at)
{
    cEmWrap em;

    SceAtSetEnable(at, false);
    switch (at) {
    case 11:
        if (pWork->em[0].setEm(0x12, 7, false, true, false)) {
            pWork->em[0].setFlag(1);
        }
        if (pWork->em[1].setEm(0x1D, 7, false, true, false)) {
            pWork->em[1].setFlag(1);
        }
        SceExec(SCE_TASK_ANY, (void*)ambushScene, (void*)1, 0, SCE_PRIORITY_2, NULL);
        break;
    case 12:
        if (pWork->em[2].setEm(0x23, 7, false, true, false)) {
            pWork->em[2].setFlag(1);
        }
        if (pWork->em[3].setEm(0x21, 7, false, true, false)) {
            pWork->em[3].setFlag(1);
        }
        if (pWork->em[4].setEm(0x15, 7, false, true, false)) {
            pWork->em[4].setFlag(1);
        }
        SceAtSetEnable(21, false);
        break;
    case 21:
        if (pWork->em[7].setEm(0x25, 7, false, true, false)) {
            pWork->em[7].setFlag(1);
        }
        if (pWork->em[8].setEm(0x26, 7, false, true, false)) {
            pWork->em[8].setFlag(1);
        }
        SceAtSetEnable(11, false);
        break;
    case 22:
        if (pWork->em[9].setEm(0x18, 7, false, true, false)) {
            pWork->em[9].setFlag(1);
        }
        if (pWork->em[10].setEm(0x20, 7, false, true, false)) {
            pWork->em[10].setFlag(1);
        }
        break;
    case 6:
        pWork->em[0].setEm(0x12, 7, false, true, false);
        pWork->em[1].setEm(0x1D, 7, false, true, false);
        pWork->em[9].setEm(0x18, 7, false, true, false);
        break;
    }
    SceExit();
}

/* Who stands in one place for 10 seconds is found by two of them. */
static void ambushTask()
{
    u32 count = 0;

    if (RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
        SceExit();
    }
    for (;;) {
        if (SceAtHitCheck(14)) {
            count++;
        } else {
            count = 0;
        }
        if (count > 300) {
            pWork->em[11].setEm(0x1B, 7, false, true, true);
            pWork->em[12].setEm(0x1E, 7, false, true, true);
            SceExec(SCE_TASK_ANY, (void*)ambushScene, (void*)0, 0, SCE_PRIORITY_2, NULL);
            SceExit();
            return;
        }
        SceSleep(1);
    }
}

static void ambushScene(int no)
{
    if (RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_AMBUSH_DONE);
    SceEventStart(true);
    STA_ON(STATUS_FLAG_46);
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)ambushSceneEnd, (void*)no, RMF_CANCEL, true);
    if (no == 0) {
        pWork->em[11].setNoSuspend(true);
        pWork->em[11].setFlag(1);
        CamCtrl.CutCall(0x1C);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        pWork->em[12].setNoSuspend(true);
        pWork->em[12].setFlag(1);
        CamCtrl.CutCall(0x1D);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
    } else {
        pWork->em[0].setNoSuspend(true);
        pWork->em[0].setFlag(1);
        pWork->em[1].setNoSuspend(true);
        pWork->em[1].setFlag(1);
        CamCtrl.CutCall(0x1E);
        RoomSeCall(0x20, NULL, 0, 0, NULL);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    ambushSceneEnd(no);
}

static void ambushSceneEnd(int no)
{
    int em0 = -1;
    int em1 = -1;

    if (no == 0) {
        em0 = 11;
        em1 = 12;
    } else if (no == 1) {
        em0 = 0;
        em1 = 1;
    }
    if (RMF_CK(RMF_CANCEL)) { /* FAKE: what the original did here came to nothing, only the address of pG is left */
    }
    pWork->em[em0].setFlag(1);
    pWork->em[em0].setNoSuspend(false);
    pWork->em[em1].setFlag(1);
    pWork->em[em1].setNoSuspend(false);
    CamCtrl.Comeback(0);
    STA_OFF(STATUS_FLAG_46);
    SceEventEnd(0);
    SceExit();
}

/* He speaks to the player from above, twice. */
static void talkTask(int no)
{
    int (cEm39::*check)();
    int flag;

    if (no == 0) {
        check = &cEm39::ckTalk1st;
        flag = RSF_TALK1_DONE;
    } else {
        check = &cEm39::ckTalk2nd;
        flag = RSF_TALK2_DONE;
    }
    if (RSF_CK(pG->room_no, flag)) {
        SceExit();
    }
    if (pWork->boss.isActive()) {
        cEm39* em = (cEm39*)pWork->boss.getPtr();

        while (pWork->boss.isActive()) {
            if ((em->*check)() == 1) {
                pWork->task = SceExec(SCE_TASK_ANY, (void*)talkScene, (void*)no, 0, SCE_PRIORITY_2, NULL);
                break;
            }
            SceSleep(1);
        }
    }
    SceExit();
}

static void talkScene(int no)
{
    cEm39* em = (cEm39*)pWork->boss.getPtr();
    u32 count = 0;
    u32 step = 0;
    int button = 0;
    int loop = 1;

    pWork->talk_no = no;
    SceSleep(5);
    SceEventStart(false);
    pPL->setNoSuspend(1);
    pWork->boss.setNoSuspend(true);
    if (no == 0) {
        RMF_ON(RMF_TALK1_DONE);
        em->setPos(29231.0f, 8609.0f, -10844.0f);
        setPosAng(pPL, 35137.0f, 5200.0f, -12965.0f, -1.25f);
        em->setTalk1st();
    } else {
        RMF_ON(RMF_TALK2_DONE);
        setPosAng(em, -719.0f, 2054.0f, -5022.0f, -1.94f);
        setPosAng(pPL, -5290.0f, -3200.0f, -7903.0f, 1.18f);
        em->setTalk2nd();
    }
    pWork->se = RoomSeCall(no == 0 ? 0x16 : 0x18, NULL, 0, 0, NULL);
    if (isEnglishUS() != true || isEnglishUK() != true) {
        cMes.MesSet(no == 0 ? 5 : 8, 100, mesBottom(), 0x01000052, 0, 0, 4);
    }
    CamCtrl.CutCall(no == 0 ? 0xA : 0xD);
    while (loop) {
        switch (step) {
        case 0:
            if (count++ >= 30) {
                count = 0;
                button = 1;
                cMes.DeleteAll();
                RMF_OFF(RMF_TALK_ANSWERED);
                step++;
            }
            break;
        case 1:
            if (RMF_CK(RMF_TALK_ANSWERED)) {
                button = 0;
            }
            if (SndEndCheck(pWork->se) == 1 && CamCtrl.IsMotionEnd() == true) {
                count = 0;
                step++;
            }
            break;
        case 2:
            if (count++ >= 30 || RMF_CK(RMF_TALK_ANSWERED)) {
                button = 0;
                loop = 0;
            }
            break;
        }
        if (button == 1) {
            ActBtn.set(ACTION_TYPE_RESPOND, SCE_PRIORITY_5, (void*)talkSkip, NULL, 6, ActionButton::BTN_A,
                       ACTION_FUNC_TYPE_TASK, NULL);
            SPF_OFF(STOP_FLAG_17);
        }
        SceSleep(1);
    }
    if (!RMF_CK(RMF_TALK_ANSWERED)) {
        talkSceneEnd(no);
        SceExit();
    }
    SceExit();
}

static void talkSceneEnd(int no)
{
    cEm39* em = (cEm39*)pWork->boss.getPtr();

    if (RMF_CK(RMF_CANCEL)) {
        SndStop(pWork->se, 0);
        cMes.DeleteAll();
    }
    pPL->setNoSuspend(0);
    pWork->boss.setNoSuspend(false);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    if (no == 0) {
        em->setTalk1stCancel();
        if (isJapanese() == true && RMF_CK(RMF_TALK_ANSWERED)) {
            cMes.MesSet(0xB, 100, mesBottom(), 0x01000052, 0, 0, 4);
            SceSleep(30);
            cMes.DeleteAll();
        }
    } else {
        em->setTalk2ndCancel();
        if (pWork->em[5].setEm(0x16, 7, false, true, false)) {
            pWork->em[5].setFlag(1);
        }
        if (pWork->em[6].setEm(0x22, 7, false, true, false)) {
            pWork->em[6].setFlag(1);
        }
    }
    SceExit();
}

struct R31C_TALK {
    u32 se;                          /* 0x0 */
    u32 mes;                         /* 0x4 */
    int cut;                         /* 0x8 */
};

/* The player answers. */
static void talkSkip()
{
    int no = pWork->talk_no;
    R31C_TALK tbl[2][2] = {
        { { 0x1B, 6, 0xB }, { 0x17, 7, 0xC } },
        { { 0x1C, 9, 0xE }, { 0x19, 10, 0xF } },
    };

    RMF_ON(RMF_TALK_ANSWERED);
    while (!SndEndCheck(pWork->se)) {
        SceSleep(1);
    }
    pWork->se = RoomSeCall(tbl[no][0].se, NULL, 0, 0, NULL);
    if (isEnglishUS() != true || isEnglishUK() != true) {
        cMes.MesSet(tbl[no][0].mes, 100, mesBottom(), 0x01000052, 0, 0, 4);
    }
    CamCtrl.CutCall(tbl[no][0].cut);
    SceSleep(1);
    while (!SndEndCheck(pWork->se)) {
        SceSleep(1);
    }
    cMes.DeleteAll();
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    pWork->se = RoomSeCall(tbl[no][1].se, NULL, 0, 0, NULL);
    if (isEnglishUS() != true || isEnglishUK() != true) {
        cMes.MesSet(tbl[no][1].mes, 100, mesBottom(), 0x01000052, 0, 0, 4);
    }
    CamCtrl.CutCall(tbl[no][1].cut);
    SceSleep(1);
    while (!SndEndCheck(pWork->se)) {
        SceSleep(1);
    }
    cMes.DeleteAll();
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    talkSceneEnd(no);
    SceExit();
}

static void bossDieTask(cEm39* em)
{
    while (em->hp > 0) {
        SceSleep(1);
    }
    if ((Cckpt.getCountDown()->flag & CountDown::FLAG_USE) == 0) {
        SceExit();
    }
    Flg_on(pG->door_flag, 0x7B);
    pWork->count_down.setPause(true);
    pWork->count_down.setDisp(false);
    SceAtSetEnable(0x1C, false);
    SndRoomStrStop(1);
    SceEventStart(false);
    STA_ON(STATUS_FLAG_46);
    em->setNoSuspend(1);
    CamCtrl.clearAttachCamera();
    em->setDie();
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)bossDieEnd, em, RMF_CANCEL, true);
    while (!(MotionGetState(pWork->boss2.getPtr()) & 4)) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    bossDieEnd(em);
}

static void bossDieEnd(cEm39* em)
{
    Vec area[4];

    if (RMF_CK(RMF_CANCEL)) {
        em->setDieCancel();
    }
    setPosAng(pPL, 5907.0f, 12000.0f, -14740.0f, 1.88f);
    CamCtrl.Comeback(0);
    em->setNoSuspend(0);
    STA_OFF(STATUS_FLAG_46);
    SceEventEnd(0);
    SceExec(SCE_TASK_ANY, (void*)bridgeTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtDataSet_exec(0x18, SCE_LEVEL_ANY, 0, (void*)leaveTask, NULL, 1);
    area[0].x = 750.0f;
    area[0].y = 0.0f;
    area[0].z = -750.0f;
    area[1].x = 750.0f;
    area[1].y = 0.0f;
    area[1].z = 750.0f;
    area[2].x = -750.0f;
    area[2].y = 0.0f;
    area[2].z = 750.0f;
    area[3].x = -750.0f;
    area[3].y = 0.0f;
    area[3].z = -750.0f;
    SceAtCreateExecAt(pWork->boss2.getPtr(), area, 1000.0f, 1, 8, 1, 1, 0.0f, 0.0f, 1, SCE_LEVEL_ANY, (void*)lookDownTask,
                      NULL, 2);
    pWork->count_down.setPause(false);
    pWork->count_down.setDisp(true);
    SceExit();
}

/* With the last piece the way out of the tower opens. */
static void bridgeTask()
{
    while (!SceAtItemFlgCk(0x82)) {
        SceSleep(1);
    }
    while (SceAtCheckSaveItemId(ITEM_HOLY_BEAST_SERPENT, 0xFFFF) == 1) {
        SceSleep(1);
    }
    STA_ON(STATUS_FLAG_4E);
    SceEventStart(true);
    CamCtrl.CutCall(0x15);
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)bridgeEnd, NULL, RMF_CANCEL, true);
    if (RMF_CK(RMF_TOWER_SHUT)) {
        pWork->gate[3].setOpen();
        while (pWork->gate[3].getStatus() != cR31CDoor::STATUS_OPENED) {
            SceSleep(1);
        }
        pWork->gate[2].setClose();
        while (pWork->gate[2].getStatus() != cR31CDoor::STATUS_CLOSED) {
            SceSleep(1);
        }
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
    }
    CamCtrl.CutCall(0x1B);
    EstSet(NULL, -1, NULL, NULL, 1, 0x15, 1, 2, NULL, NULL);
    pWork->gate[7].setOpen();
    while (pWork->gate[7].getStatus() != cR31CDoor::STATUS_OPENED) {
        SceSleep(1);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    bridgeEnd();
}

static void bridgeEnd()
{
    Vec zero = { 0.0f, 0.0f, 0.0f };

    if (RMF_CK(RMF_CANCEL)) {
        pWork->gate[2].setClosed();
        pWork->gate[3].setOpened();
        pWork->gate[7].setOpened();
        deleteEffect(1, 2);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    RSF_ON(pG->room_no, RSF_WAY_OUT_OPEN);
    STA_OFF(STATUS_FLAG_4E);
    SmdSetTrans(0xB5, 1);
    SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 9);
    EatMgr.create(DataAdr(pG->room_data, 18), 0, &zero, &zero, 6);
    SceExit();
}

/* The first door has a clock: it opens by itself after a while. */
static void checkDoor()
{
    SceEventStart(true);
    CamCtrl.CutCall(0x11);
    if (!RMF_CK(RMF_DOOR_TRIED)) {
        RMF_ON(RMF_DOOR_TRIED);
        SceSleep(10);
        deleteEffect(1, 3);
        EstSet(pWork->door, -1, NULL, NULL, 1, 0x17, 1, 3, NULL, NULL);
        Flg_off(pG->door_flag, 0x70);
        RoomSeCall(0x12, NULL, 0, 0, NULL);
        SceExec(SCE_TASK_ANY, (void*)doorClockTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        RoomSeCall(0x11, NULL, 0, 0, NULL);
    }
    SceMesSet(2, 0x20, 1, 100, mesBottom());
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static inline bool isActBtn()
{
    bool ret = false;

    if (ActBtn.active == 1) {
        ret = true;
    }
    return ret;
}

static void doorClockTask()
{
    int is_hide = 0;
    int count = 2700;
    cEm39* em = (cEm39*)pWork->boss.getPtr();

    SceCTask()->task->attr &= ~0x2;
    while (count) {
        if (em->ckHide() == 1) {
            is_hide = 1;
            SceSleep(90);
            break;
        }
        count--;
        SceSleep(1);
    }
    if (!is_hide) {
        while (isActBtn() == true) {
            SceSleep(1);
        }
    }
    while (PlGetStatus() & 0xC0080) {
        SceSleep(1);
    }
    SceEventStart(true);
    CamCtrl.CutCall(0x11);
    SceSleep(10);
    deleteEffect(1, 3);
    EstSet(pWork->door, -1, NULL, NULL, 1, 0x18, 1, 0, NULL, NULL);
    Flg_on(pG->door_flag, 0x70);
    RoomSeCall(0x12, NULL, 0, 0, NULL);
    SceMesSet(3, 0x20, 1, 100, mesBottom());
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    doorClockEnd();
}

static void doorClockEnd()
{
    pWork->door->setNormal();
    CamCtrl.Comeback(0);
    SceAtSetEnable(0x11, false);
    cEm39* em = (cEm39*)pWork->boss.getPtr();
    if (em) {
        em->set1stDoorClear();
    }
    SceEventEnd(0);
    SceAtDataSet_exec(0x17, SCE_LEVEL_ANY, 0, (void*)autoSave, (void*)0, 1);
    RMF_ON(RMF_DOOR1_OPEN);
    SceExit();
}

/* The door is open at once when he hides again before the player has tried it. */
static void bossHideTask()
{
    cEm39* em = (cEm39*)pWork->boss.getPtr();

    if (em) {
        while (em->ckHide() == 1) {
            SceSleep(1);
        }
        for (;;) {
            if (em->ckHide() == 1) {
                openFirstDoor();
                break;
            }
            if (RMF_CK(RMF_DOOR_TRIED)) {
                break;
            }
            SceSleep(1);
        }
    }
    SceExit();
}

static void openFirstDoor()
{
    pWork->door->setNormal();
    SceAtSetEnable(0x11, false);
    cEm39* em = (cEm39*)pWork->boss.getPtr();
    if (em) {
        em->set1stDoorClear();
    }
    SceAtDataSet_exec(0x17, SCE_LEVEL_ANY, 0, (void*)autoSave, (void*)0, 1);
    RMF_ON(RMF_DOOR1_OPEN);
}

/* The statue that the player has to push comes up out of the floor. */
static void rackTask()
{
    cEm39* em = (cEm39*)pWork->boss.getPtr();
    cObj* lid = SmdGetObjPtr(0x69);
    cObj* lift = SmdGetObjPtr(0x6A);

    lid->be_flag |= BE_MOVE;
    lift->be_flag |= BE_MOVE;
    SceSleep(30);
    SceExec(SCE_TASK_ANY, (void*)talkTask, (void*)0, 0, SCE_PRIORITY_2, NULL);
    while (em->ckHide() != 1) {
        SceSleep(1);
    }
    SceSleep(60);
    SceEventStart(true);
    if (pWork->rack) {
        CamCtrl.CutCall(0x21);
        RMF_OFF(RMF_CANCEL);
        SceSetEventCancel(true, (void*)rackTaskEnd, NULL, RMF_CANCEL, true);
        EstSet(NULL, -1, NULL, NULL, 1, 0x1C, 1, 2, NULL, NULL);
        pWork->se = RoomSeCall(0x1F, &lid->pos, 0, 0, lid);
        while (lid->pos.x > 34780.0f) {
            lid->pos.x -= 50.0f;
            SceSleep(1);
        }
        lid->pos.x = 34780.0f;
        pWork->se = RoomSeCall(0xD, &pWork->rack->pos, 0, 0, pWork->rack);
        while (pWork->rack->pos.y < 5200.0f) {
            pWork->rack->pos.y += 50.0f;
            lift->pos.y += 50.0f;
            SceSleep(1);
        }
        pWork->se = RoomSeCall(0xE, &pWork->rack->pos, 0, 0, pWork->rack);
        pWork->rack->pos.y = 5200.0f;
        lift->pos.y = 5200.0f;
        SceSetEventCancel(false, NULL, NULL, -1, true);
    }
    rackTaskEnd();
}

static void rackTaskEnd()
{
    if (RMF_CK(RMF_CANCEL)) {
        SndStop(pWork->se, 0);
        deleteEffect(1, 2);
    }
    SmdGetObjPtr(0x69)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(0x6A)->pos.y = 5200.0f;
    if (pWork->rack) {
        pWork->rack->pos.y = 5200.0f;
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    if (SceAtHitCheck(0x1E)) {
        setPosAng(pPL, 36176.0f, 5200.0f, -4098.0f, 3.1f);
    }
    RSF_ON(pG->room_no, RSF_RACK_UP);
    SceExec(SCE_TASK_ANY, (void*)rackPlaceTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* Its weight on the right place opens two doors. */
static void rackPlaceTask()
{
    if (pWork->rack) {
        while (!SceAtCheckHitModel(0x12, pWork->rack)) {
            SceSleep(1);
        }
        pWork->rack->range_flag |= 0x20;
        RoomSeCall(0x13, &pWork->rack->pos, 0, 0, NULL);
        SceEventStart(true);
        RMF_OFF(RMF_CANCEL);
        SceSetEventCancel(true, (void*)rackPlaceEnd, NULL, RMF_CANCEL, true);
        CamCtrl.CutCall(0x12);
        EstSet(NULL, -1, NULL, NULL, 1, 0x10, 1, 2, NULL, NULL);
        pWork->gate[4].setOpen();
        while (pWork->gate[4].getStatus() != cR31CDoor::STATUS_OPENED) {
            SceSleep(1);
        }
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        CamCtrl.CutCall(0x1A);
        EstSet(NULL, -1, NULL, NULL, 1, 0x14, 1, 2, NULL, NULL);
        pWork->gate[5].setOpen();
        while (pWork->gate[5].getStatus() != cR31CDoor::STATUS_OPENED) {
            SceSleep(1);
        }
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        SceSetEventCancel(false, NULL, NULL, -1, true);
        rackPlaceEnd();
    }
    SceExit();
}

static void rackPlaceEnd()
{
    if (RMF_CK(RMF_CANCEL)) {
        pWork->gate[4].setOpened();
        pWork->gate[5].setOpened();
        deleteEffect(1, 2);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The two levers behind these doors. */
static void switchTask()
{
    pWork->sw[0]->setClosed();
    pWork->sw[0]->setNoSuspend(1);
    pWork->sw[1]->setClosed();
    pWork->sw[1]->setNoSuspend(1);
    if (RSF_CK(pG->room_no, RSF_DOOR2_OPEN)) {
        pWork->gate[4].setOpened();
        pWork->gate[5].setOpened();
    }
    for (;;) {
        if (!RSF_CK(pG->room_no, RSF_SWITCH0_ON)) {
            if (pWork->gate[4].getStatus() == cR31CDoor::STATUS_OPENED) {
                pWork->sw[0]->setActButton(true);
            } else {
                pWork->sw[0]->setActButton(false);
            }
            if (pWork->sw[0]->ckSwitch() == 1) {
                RSF_ON(pG->room_no, RSF_SWITCH0_ON);
                pWork->sw[0]->setActButton(false);
                SceExec(SCE_TASK_ANY, (void*)switchScene, (void*)0, 0, SCE_PRIORITY_2, NULL);
            }
        } else {
            pWork->sw[0]->setOpened();
            pWork->sw[0]->setActButton(false);
            pWork->gate[4].setOpened();
        }
        if (!RSF_CK(pG->room_no, RSF_SWITCH1_ON)) {
            if (pWork->gate[5].getStatus() == cR31CDoor::STATUS_OPENED) {
                pWork->sw[1]->setActButton(true);
            } else {
                pWork->sw[1]->setActButton(false);
            }
            if (pWork->sw[1]->ckSwitch() == 1) {
                RSF_ON(pG->room_no, RSF_SWITCH1_ON);
                pWork->sw[1]->setActButton(false);
                SceExec(SCE_TASK_ANY, (void*)switchScene, (void*)1, 0, SCE_PRIORITY_2, NULL);
            }
        } else {
            pWork->sw[1]->setOpened();
            pWork->sw[1]->setActButton(false);
            pWork->gate[5].setOpened();
            if (!SCF_CK(SCENARIO_FLAG_43)) {
                pWork->gate[6].setOpened();
            }
        }
        if (RSF_CK(pG->room_no, RSF_SWITCH0_ON) && RSF_CK(pG->room_no, RSF_SWITCH1_ON)) {
            break;
        }
        SceSleep(1);
    }
    pWork->sw[0]->setOpened();
    if (SCF_CK(SCENARIO_FLAG_43)) {
        pWork->sw[1]->setClosed();
        pWork->gate[6].setClosed();
    }
    pWork->sw[0]->setActButton(false);
    pWork->sw[1]->setActButton(false);
    SceExit();
}

static void switchScene(int no)
{
    SceEventStart(true);
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)switchSceneEnd, (void*)no, RMF_CANCEL, true);
    if (no == 0) {
        CamCtrl.CutCall(0x13);
        EstSet(NULL, -1, NULL, NULL, 1, 0x11, 1, 0, NULL, NULL);
        pWork->gate[1].setOpen();
        while (pWork->gate[1].getStatus() != cR31CDoor::STATUS_OPENED) {
            SceSleep(1);
        }
    } else {
        CamCtrl.CutCall(0x14);
        EstSet(NULL, -1, NULL, NULL, 1, 0x12, 1, 0, NULL, NULL);
        pWork->gate[6].setOpen();
        while (pWork->gate[6].getStatus() != cR31CDoor::STATUS_OPENED) {
            SceSleep(1);
        }
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    switchSceneEnd(no);
}

static void switchSceneEnd(int no)
{
    if (RMF_CK(RMF_CANCEL)) {
        if (no == 0) {
            pWork->gate[1].setOpened();
        } else {
            pWork->gate[6].setOpened();
        }
    }
    CamCtrl.Comeback(0);
    if (no == 0) {
        cEm39* em = (cEm39*)pWork->boss.getPtr();
        if (em) {
            em->set2ndDoorClear();
        }
        autoSave(1);
    }
    SceEventEnd(0);
    SceExit();
}

static inline bool isGameJapanese() { return pG->not_easy == 0; }

static void leaveTask()
{
    while (PlGetStatus() != 1) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_PL_LEAVES);
    if (isGameJapanese() == true) {
        pWork->count_down.setDisp(false);
    }
    SceExit();
}

static void clockTask()
{
    SceCTask()->task->attr &= ~0x2;
    pWork->count_down.countStart();
    for (;;) {
        if (pWork->count_down.isTimeOut() == 1) {
            pWork->count_down.countEnd();
            SceExec(SCE_TASK_ANY, (void*)bombTask, NULL, 0, SCE_PRIORITY_2, NULL);
            STA_OFF(STATUS_FLAG_4E);
            break;
        }
        SceSleep(1);
    }
    SceExit();
}

/* The way back is shut. */
static void closeGateTask()
{
    if (RSF_CK(pG->room_no, RSF_WAY_BACK_SHUT)) {
        SceExit();
    }
    Flg_off(pG->door_flag, 0x7A);
    Flg_off(pG->door_flag, 0x7B);
    SceEventStart(false);
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)closeGateEnd, NULL, RMF_CANCEL, true);
    CamCtrl.CutCall(0x20);
    EstSet(NULL, -1, NULL, NULL, 1, 0x16, 1, 2, NULL, NULL);
    pWork->gate[8].setClose();
    while (pWork->gate[8].getStatus() != cR31CDoor::STATUS_CLOSED) {
        SceSleep(1);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    closeGateEnd();
}

static void closeGateEnd()
{
    if (RMF_CK(RMF_CANCEL)) {
        pWork->gate[8].setClosed();
        deleteEffect(1, 2);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceAtDataSet_exec(0x1A, SCE_LEVEL_ANY, 0, (void*)autoSave, (void*)2, 1);
    pWork->gate[6].setClosed();
    pWork->sw[1]->setClosed();
    SceExit();
}

/* The time is up: the tower is blown up. */
static void bombTask()
{
    Vec zero = { 0.0f, 0.0f, 0.0f };

    if (pWork->boss2.isAlive()) {
        pWork->boss2.destroy();
    }
    SCF_ON(SCENARIO_FLAG_43);
    SceEventStart(false);
    CamCtrl.CutCall(0x22);
    deleteEffect(1, 5);
    EstSet(NULL, -1, NULL, NULL, 1, 0xB, 1, 2, NULL, NULL);
    setTowerSmd(0, 0);
    setTowerSmd(1, 1);
    EatMgr.destroy(pWork->eat);
    pWork->eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &zero, &zero, 5);
    SceAtSetEnable(0x87, false);
    SceAtSetEnable(0x8F, false);
    pWork->se = SndStrReq(1, 0xEE, 0x80000003, 0, 0, 0.0f);
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)bombEnd, NULL, RMF_CANCEL, true);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    bombEnd();
}

static void bombEnd()
{
    int is_die = 0;

    if (RMF_CK(RMF_CANCEL)) {
        deleteEffect(1, 2);
        SndStop(pWork->se, 0);
    }
    if (isGameJapanese() == true && RSF_CK(pG->room_no, RSF_PL_LEAVES)) {
        CamCtrl.Comeback(0);
    } else {
        is_die = 1;
    }
    if (is_die) {
        pPL->be_flag &= ~BE_TRANS;
        DiedemoExec(0, 0);
    } else {
        SceEventEnd(0);
    }
    SceExit();
}

static void towerTask()
{
    STA_ON(STATUS_FLAG_4E);
    SceEventStart(true);
    CamCtrl.CutCall(0x15);
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)towerEnd, NULL, RMF_CANCEL, true);
    pWork->gate[2].setOpen();
    while (pWork->gate[2].getStatus() != cR31CDoor::STATUS_OPENED) {
        SceSleep(1);
    }
    pWork->gate[3].setClose();
    EstSet(NULL, -1, NULL, NULL, 1, 0x13, 1, 0, NULL, NULL);
    while (pWork->gate[3].getStatus() != cR31CDoor::STATUS_CLOSED) {
        SceSleep(1);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    towerEnd();
}

static void towerEnd()
{
    if (RMF_CK(RMF_CANCEL)) {
        pWork->gate[2].setOpened();
        pWork->gate[3].setClosed();
    }
    RMF_ON(RMF_TOWER_SHUT);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_4E);
    SceExit();
}

/* He starts the bombs. */
static void bombScene(cEm39* em)
{
    int count = -3;
    Vec pos = { 1356.0f, 7882.0f, -9857.0f };

    if (em) {
        while (em->ckBombCutEnable() != 1) {
            SceSleep(1);
        }
        SceEventStart(true);
        EstSet(NULL, -1, NULL, NULL, 1, 0xF, 1, 5, NULL, NULL);
        RMF_OFF(RMF_CANCEL);
        SceSetEventCancel(true, (void*)bombSceneEnd, NULL, RMF_CANCEL, true);
        CamCtrl.CutCall(0x1F);
        while (!CamCtrl.IsMotionEnd()) {
            if (count % 11 == 0) {
                RoomSeCall(0x1E, &pos, 0, 0, NULL);
            }
            count++;
            SceSleep(1);
        }
        SceSetEventCancel(false, NULL, NULL, -1, true);
        bombSceneEnd();
    }
}

static void bombSceneEnd()
{
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExec(SCE_TASK_ANY, (void*)clockTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* The tower, whole (0) or broken (1). */
static void setTowerSmd(int no, int on)
{
    if (no == 0) {
        SmdSetTrans(0xB4, on);
        SmdSetTrans(0x96, on);
        SmdSetTrans(0x97, on);
        SmdSetTrans(0x99, on);
        SmdSetTrans(0x9A, on);
        SmdSetTrans(0x8C, on);
        SmdSetTrans(0x91, on);
        SmdSetTrans(0x8D, on);
        SmdSetTrans(0x7C, on);
        SmdSetTrans(0x7B, on);
        SmdSetTrans(0x80, on);
        SmdSetTrans(0x6D, on);
        SmdSetTrans(0xA0, on);
    } else {
        SmdSetTrans(0xC8, on);
    }
}

static void chapterEndTask()
{
    if (!RSF_CK(pG->room_no, RSF_CHAPTER_ENDED)) {
        RSF_ON(pG->room_no, RSF_CHAPTER_ENDED);
        SceEventStart(false);
        pPL->setNoSuspend(1);
        FadeOut(1, 30);
        while (FadeCheck(1)) {
            SceSleep(1);
        }
        SceSetChapterEnd(CHAPTER_5_3, 0);
        SceSleep(1);
    }
    SceExit();
}

static void autoSave(int no)
{
    static int flag[3] = { RSF_DOOR1_OPEN, RSF_DOOR2_OPEN, RSF_WAY_BACK_SHUT };

    if (!RSF_CK(pG->room_no, flag[no])) {
        RSF_ON(pG->room_no, flag[no]);
        GameSave.save(pSaveData, -1);
    }
    if (no != 1) {
        SceExit();
    }
}

static void startTask()
{
    RSF_ON(pG->room_no, RSF_START_DONE);
    EvtMgr.EvtReadExec("event/evd/r31cs00.evd", 0, 0);
    EvtMgr.EvtPosSet(627.345f, 0.00048f, 8472.52f, 0.71107f);
    SceAtDataSet_exec(0x14, SCE_LEVEL_ANY, 0, (void*)itemTask, NULL, 1);
    setPosAng(pPL, 3805.0f, 0.0f, 10095.0f, -2.49f);
    SndBgmTblSet(0x31C, 1);
    GamePointBossReset();
    for (int i = 0; i < POST_NUM; i++) {
        pWork->post[i].atari_set();
    }
    SndRoomStrStart(1, 0, true);
    SceExit();
}

/* The player takes the second piece: the fight on the tower begins. */
static void secondFightTask()
{
    cModel* item = SceAtItemModelPtr(0x81);

    if (RSF_CK(pG->room_no, RSF_FIGHT_STARTED)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_FIGHT_STARTED);
    SndRoomStrStop(1);
    SceEventStart(true);
    if (item) {
        item->setNoSuspend(1);
        item->light_info.flag &= ~0x20;
        item->light_info.flag |= 0x10;
    }
    CamCtrl.CutCall(0x16);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    if (item) {
        item->setNoSuspend(0);
        item->light_info.flag |= 0x20;
        item->light_info.flag &= ~0x10;
    }
    SceAtDataReset(0x81);
    SceAtExecute(0x81);
    while (!SceAtItemFlgCk(0x81)) {
        SceSleep(1);
    }
    SceEventEnd(0);
    RMF_OFF(RMF_CANCEL);
    EvtMgr.EvtReadExec("event/evd/r31cs01.evd", 0, 0);
    if (RMF_CK(RMF_CANCEL_FIGHT)) {
        EvtMgr.EvtReadExec("event/evd/r31cs01c.evd", 0, 0);
    }
    EvtMgr.EvtPosSet(-4440.88f, 12000.0f, -9225.78f, 0.90377f);
    SndBgmTblSet(0x31C, 0);
    SndRoomStrStart(1, 0, true);
    secondFightStart();
}

static void secondFightStart()
{
    EM_LIST* list = &pG->em_list[0x13];

    list->set_no = pG->room_flag[0] & 0x10000000 ? 2 : 3; /* RMF_CK(RMF_BUTTON_PRESSED) */
    pWork->boss2.setEm(0x13, -1, true, true, true);
    pWork->boss.destroy();
    CamCtrl.Comeback(0);
    GamePointBossReset();
    SceExec(SCE_TASK_ANY, (void*)bossDieTask, pWork->boss2.getPtr(), 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)bombScene, pWork->boss2.getPtr(), 0, SCE_PRIORITY_2, NULL);
    for (int i = 0; i < EM_NUM; i++) {
        if (pWork->em[i].isAlive()) {
            pWork->em[i].destroy();
        }
    }
    SceAtDataSet_exec(0x1C, SCE_LEVEL_ANY, 0, (void*)towerTask, NULL, 1);
    SceExit();
}

/* The first piece. */
static void itemTask()
{
    if (RSF_CK(pG->room_no, RSF_ITEM_SEEN)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_ITEM_SEEN);
    RMF_OFF(RMF_CANCEL);
    SndRoomStrStop(1);
    EvtMgr.EvtReadExec("event/evd/r31cs02.evd", 0, 0);
    EvtMgr.EvtPosSet(33418.0f, 5200.0f, -13596.9f, 0.88104f);
    SceEventStart(true);
    if (RMF_CK(RMF_CANCEL)) {
        ItemMgr.get(ITEM_HOLY_BEAST_PANTHER, 1);
        Flg_on(pG->item_flag, 30);
        SceAtSetEnable(0x80, false);
        itemTaskEnd();
    } else {
        SceEventEnd(0);
        SceAtDataReset(0x80);
        SceAtExecute(0x80);
        while (!SceAtItemFlgCk(0x80)) {
            SceSleep(1);
        }
        SceEventStart(true);
        EstSet(NULL, -1, NULL, NULL, 1, 0x1A, 1, 2, NULL, NULL);
        CamCtrl.CutCall(0x13);
        pWork->gate[1].setClose();
        RMF_OFF(RMF_CANCEL);
        SceSetEventCancel(true, (void*)itemTaskEnd, NULL, RMF_CANCEL, true);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        SceSetEventCancel(false, NULL, NULL, -1, true);
        itemTaskEnd();
    }
    SceExit();
}

static void itemTaskEnd()
{
    if (RMF_CK(RMF_CANCEL)) {
        deleteEffect(1, 2);
        pWork->gate[1].setClosed();
    }
    CamCtrl.Comeback(0);
    pPL->setAng(0.0f, -1.66f, 0.0f);
    SceEventEnd(0);
    ((cEm39*)pWork->boss.getPtr())->set2ndBattle();
    SceExec(SCE_TASK_ANY, (void*)rackTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtDataSet_exec(0x81, SCE_LEVEL_ANY, 0, (void*)secondFightTask, NULL, 1);
    SndRoomStrStart(1, 0, false);
    SceExit();
}

static void evt_r31cs00_func(Event* evt, int)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
    case EVT_FUNC_MOVE:
    case EVT_FUNC_END:
        break;
    case EVT_FUNC_CANCEL:
        RMF_ON(RMF_CANCEL);
        break;
    }
}

static void pushButton()
{
    RMF_ON(RMF_BUTTON_PRESSED);
    SceExit();
}

/* In one cut of the scene the player has to press a button. */
static void evt_r31cs01_func(Event* evt, int)
{
    static int is_button = 0;
    static int disp;

    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        RMF_OFF(RMF_BUTTON_PRESSED);
        disp = Rnd() & 1 ? 3 : 4;
        if (RMF_CK(RMF_CANCEL_FIGHT)) {
            EvtCancelCut(evt, 11);
        }
        break;
    case EVT_FUNC_MOVE:
        if (evt->cut == 11) {
            evt->CancelNoSet();
            if (evt->frame == 102) {
                is_button = 1;
            }
            if (evt->frame == 120) {
                is_button = 0;
            }
        }
        break;
    case EVT_FUNC_CANCEL:
        if (!evt->FlgCkStatus(Event::EVT_STATUS_17)) {
            RMF_ON(RMF_CANCEL_FIGHT);
        }
        break;
    case EVT_FUNC_END:
        break;
    }
    if (is_button == 1) {
        if (RMF_CK(RMF_BUTTON_PRESSED)) {
            is_button = 0;
            evt->CancelSet();
        } else {
            evt->ActBtnInit();
            ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_5, (void*)pushButton, NULL, 0x46, (ActionButton::DISP_FLAG)disp,
                       ACTION_FUNC_TYPE_TASK, NULL);
            SPF_OFF(STOP_FLAG_17);
        }
    }
}

static void evt_r31cs02_func(Event* evt, int)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
    case EVT_FUNC_MOVE:
    case EVT_FUNC_END:
        break;
    case EVT_FUNC_CANCEL:
        RMF_ON(RMF_CANCEL);
        break;
    }
}

static void lookDownTask()
{
    CamCtrl.StartLookDownEm(pWork->boss2.getPtr());
    SceEventStart(true);
    pWork->boss2.setNoSuspend(true);
    SceMesSet(4, 0x20, 1, 100, mesBottom());
    SceEventEnd(0);
    CamCtrl.EndLookDownEm();
    SceExit();
}

static Vec post_pos[POST_NUM] = {
    { -9139.0f, 2000.0f, -3502.0f }, { 7684.0f, 2000.0f, -548.0f },
    { -700.0f, 2000.0f, -3502.0f }, { 7870.0f, 2000.0f, -3502.0f },
    { -4890.0f, 0.0f, 9037.0f },         { -676.0f, 2000.0f, -521.0f },
    { -9031.0f, 2000.0f, -521.0f }, { -1245.0f, 0.0f, 7546.0f },
};
static Vec post_ang[POST_NUM] = {
    { 0.0f, 0.0f, 0.0f }, { 0.0f, 1.5707964f, 0.0f }, { 0.0f, -1.5707964f, 0.0f }, { 0.0f, 3.1415927f, 0.0f },
};
static int post_flag[POST_NUM] = {
    RSF_POST0_BROKEN, RSF_POST1_BROKEN, RSF_POST2_BROKEN, RSF_POST3_BROKEN,
    RSF_POST4_BROKEN, RSF_POST5_BROKEN, RSF_POST6_BROKEN, RSF_POST7_BROKEN
};

void cR31CPost::init(u32 no)
{
    Vec zero = { 0.0f, 0.0f, 0.0f };

    this->no = no;
    switch (no) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        type = TYPE_LOW;
        obj = SetObjSmd(DataAdr(pG->room_data, 32), DataAdr(pG->room_data, 33), post_pos[no], post_ang[no], 0x10, true);
        if (obj) {
            obj->be_flag |= BE_NO_CLIP;
            if (RSF_CK(pG->room_no, RSF_START_DONE)) {
                atari_set();
            }
            eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &post_pos[no], &post_ang[no], 2);
            hp = 1000;
            r_no0 = 0;
        }
        break;
    case 5:
    case 6:
        type = TYPE_HIGH;
        obj = SetObjSmd(DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), post_pos[no], post_ang[no], 0x10, true);
        if (obj) {
            obj->be_flag |= BE_NO_CLIP;
            if (RSF_CK(pG->room_no, RSF_START_DONE)) {
                atari_set();
            }
            eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &post_pos[no], &post_ang[no], 1);
            hp = 1000;
            r_no0 = 0;
        }
        break;
    default:
        type = TYPE_WALL;
        obj = SetObjSmd(DataAdr(pG->room_data, 36), DataAdr(pG->room_data, 37), post_pos[no], post_ang[no], 0x10, true);
        if (obj) {
            obj->be_flag |= BE_NO_CLIP;
            if (RSF_CK(pG->room_no, RSF_START_DONE)) {
                atari_set();
            }
            eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &zero, &zero, 3);
            hp = 500;
            r_no0 = 0;
        }
    }
}

static void (cR31CPost::*post_func[2])() = { &cR31CPost::dmg_ck, &cR31CPost::die };

void cR31CPost::move()
{
    if (obj) {
        (this->*post_func[r_no0])();
    }
}

void cR31CPost::atari_set()
{
    Vec zero = { 0.0f, 0.0f, 0.0f };

    switch (type) {
    case TYPE_LOW:
        hit = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &zero, NULL, 1);
        YarareInit(hit, 0.0f, 1200.0f, 0.0f, 600.0f, 1300.0f, 1, 0x41);
        YarareAdd(hit, &yarare, 0.0f, 0.0f, 0.0f, 900.0f, 500.0f, 1, 0x41);
        break;
    case TYPE_HIGH:
        hit = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &zero, NULL, 1);
        YarareInit(hit, 0.0f, 1200.0f, 0.0f, 600.0f, 2600.0f, 1, 0x41);
        YarareAdd(hit, &yarare, 0.0f, 0.0f, 0.0f, 900.0f, 500.0f, 1, 0x41);
        break;
    case TYPE_WALL:
        hit = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &zero, NULL, 1);
        YarareInitCube(hit, 0.0f, 0.0f, 0.0f, 2500.0f, 2150.0f, 700.0f, 1, 0x41);
        break;
    }
    hit->setParent((cEm*)obj, 0, 0);
}

void cR31CPost::dmg_ck()
{
    if (hit) {
        if (hit->ckStatus() == 1) {
            switch (hit->dmg_info.kind) {
            case WEP_NONE:
            case WEP_MINE:
            case WEP_KICK:
            case WEP_SPEAR:
            case WEP_GRE_FIRE:
            case WEP_GRE_LIGHT:
            case WEP_EGG:
            case WEP_EGG_BROWN:
            case WEP_EGG_GOLD:
            case WEP_KLAUSER_GRE_LIGHT:
                break;
            case WEP_LAUNCHER:
            case WEP_BLAST:
            case WEP_HAND_GRE:
                hp -= 250;
                eff = 4;
                break;
            case WEP_SHOTGUN:
            case WEP_STRIKER:
            case WEP_RIOT_GUN:
                EmDmBloodSet2(hit, 1, 5, 0, 0, 0);
                hp -= 25;
                eff = 3;
                break;
            default:
                EmDmBloodSet2(hit, 1, 4, 0, 0, 0);
                hp -= 25;
                eff = 3;
                break;
            }
        }
        if (hp <= 0) {
            r_no0++;
            r_no1 = 0;
        }
    }
}

void cR31CPost::die()
{
    if (r_no1 == 0) {
        obj->be_flag &= ~BE_TRANS;
        eat->offFlag(4);
        switch (type) {
        case TYPE_LOW:
            if (eff == 4) {
                EstSet(NULL, -1, &post_pos[no], &post_ang[no], 1, 1, 1, 0, NULL, NULL);
            } else {
                EstSet(NULL, -1, &post_pos[no], &post_ang[no], 1, 0, 1, 0, NULL, NULL);
            }
            YarareInit(hit, 0.0f, 0.0f, 0.0f, 600.0f, 2500.0f, 1, 0);
            break;
        case TYPE_HIGH:
            if (eff == 4) {
                EstSet(NULL, -1, &post_pos[no], &post_ang[no], 1, 3, 1, 0, NULL, NULL);
            } else {
                EstSet(NULL, -1, &post_pos[no], &post_ang[no], 1, 2, 1, 0, NULL, NULL);
            }
            YarareInit(hit, 0.0f, 0.0f, 0.0f, 600.0f, 3800.0f, 1, 0);
            break;
        default:
            if (eff == 4) {
                EstSet(NULL, -1, &post_pos[no], &post_ang[no], 1, 7, 1, 0, NULL, NULL);
            } else {
                EstSet(NULL, -1, &post_pos[no], &post_ang[no], 1, 6, 1, 0, NULL, NULL);
            }
            YarareInit(hit, 0.0f, 0.0f, 0.0f, 600.0f, 3800.0f, 1, 0);
        }
        RoomSeCall(0, &obj->pos, 0, 0, NULL);
        RSF_ON(pG->room_no, post_flag[no]);
        r_no1++;
    }
}

void cR31CDoor::init(u32 no)
{
    Vec zero = { 0.0f, 0.0f, 0.0f };

    active = 0;
    obj = SmdGetObjPtr(no);
    if (obj) {
        this->no = no;
        obj->be_flag |= BE_MOVE;
        pos = obj->pos;
        switch (this->no) {
        case 0x78:
            dist = 3333.0f;
            door_flag = 0x6F;
            break;
        case 0x79:
            dist = 3000.0f;
            sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 2);
            door_flag = 0x71;
            break;
        case 0x7B:
            sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 4);
            eat = EatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 4);
            dist = 3583.0f;
            break;
        case 0x7C:
            sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 3);
            dist = -1100.0f;
            break;
        case 0x7D:
            dist = -1520.0f;
            break;
        case 0x7E:
            dist = -1060.0f;
            break;
        case 0x7F:
            sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 1);
            dist = -2700.0f;
            door_flag = 0x75;
            break;
        case 0x80:
            sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 5);
            dist = 2900.0f;
            break;
        case 0x6D:
            sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 8);
            dist = 3200.0f;
            break;
        }
        active = 1;
    }
}

static void (cR31CDoor::*door_func[3])() = { &cR31CDoor::wait, &cR31CDoor::open, &cR31CDoor::close };

void cR31CDoor::move()
{
    if (active) {
        (this->*door_func[r_no0])();
    }
}

void cR31CDoor::wait() {}

void cR31CDoor::open()
{
    int se_no = -1;

    switch (r_no1) {
    case 0:
        switch (no) {
        case 0x6D:
        case 0x79:
        case 0x7F:
        case 0x80:
            se_no = 5;
            break;
        case 0x7B:
            se_no = 0xD;
            break;
        case 0x78:
            se_no = 0xF;
            break;
        case 0x7D:
            se_no = 0x14;
            break;
        case 0x7E:
            se_no = 0x1D;
            break;
        case 0x7C:
            se_no = 0x21;
            break;
        }
        if (se_no != -1) {
            se = RoomSeCall(se_no, &obj->pos, 0, 0, NULL);
        }
        r_no1++;
        break;
    case 1:
        switch (no) {
        case 0x6D:
        case 0x79:
        case 0x80:
            obj->pos.y += 45.0f;
            if (obj->pos.y > pos.y + dist) {
                obj->pos.y = pos.y + dist;
                sat->offFlag(4);
                se_no = 6;
                r_no1++;
            }
            break;
        case 0x78:
            obj->pos.x += 60.0f;
            if (obj->pos.x > pos.x + dist) {
                obj->pos.x = pos.x + dist;
                r_no1++;
            }
            moveCard();
            break;
        case 0x7B:
            obj->pos.z += 60.0f;
            if (obj->pos.z > pos.z + dist) {
                obj->pos.z = pos.z + dist;
                sat->offFlag(4);
                eat->offFlag(4);
                r_no1++;
                se_no = 0xE;
            }
            break;
        case 0x7F:
            obj->pos.y -= 45.0f;
            if (obj->pos.y < pos.y + dist) {
                obj->pos.y = pos.y + dist;
                if (sat) {
                    sat->offFlag(4);
                }
                se_no = 6;
                r_no1++;
            }
            break;
        case 0x7C:
        case 0x7D:
        case 0x7E:
            obj->pos.y -= 30.0f;
            if (obj->pos.y < pos.y + dist) {
                obj->pos.y = pos.y + dist;
                if (sat) {
                    sat->offFlag(4);
                }
                r_no1++;
            }
            break;
        }
        if (se_no != -1) {
            RoomSeCall(se_no, &obj->pos, 0, 0, NULL);
        }
        break;
    case 2:
        if (door_flag) {
            Flg_on(pG->door_flag, door_flag);
        }
        status = STATUS_OPENED;
        r_no0 = 0;
        r_no1 = 0;
        break;
    }
}

void cR31CDoor::close()
{
    int se_no = -1;

    switch (r_no1) {
    case 0:
        switch (no) {
        case 0x6D:
        case 0x79:
        case 0x80:
            speed = -40.0f;
            sat->onFlag(4);
            se_no = 7;
            break;
        case 0x78:
            speed = 30.0f;
            break;
        case 0x7B:
            sat->onFlag(4);
            eat->onFlag(4);
            speed = -60.0f;
            se_no = 0xD;
            break;
        case 0x7C:
            se_no = 0x21;
        case 0x7D:
        case 0x7E:
            if (sat) {
                sat->onFlag(4);
            }
            speed = 30.0f;
            break;
        case 0x7F:
            sat->onFlag(4);
            se_no = 5;
            speed = 40.0f;
            break;
        }
        if (se_no != -1) {
            se = RoomSeCall(se_no, &obj->pos, 0, 0, NULL);
        }
        r_no1++;
        break;
    case 1:
        switch (no) {
        case 0x6D:
        case 0x79:
        case 0x80:
            obj->pos.y += speed;
            speed -= 20.0f;
            if (obj->pos.y < pos.y) {
                obj->pos.y = pos.y;
                r_no1++;
                timer = 5;
                se_no = 8;
            }
            break;
        case 0x78:
            obj->pos.x -= speed;
            if (obj->pos.x < pos.x) {
                obj->pos.x = pos.x;
                r_no1++;
                timer = 5;
            }
            moveCard();
            break;
        case 0x7B:
            obj->pos.z += speed;
            if (obj->pos.z < pos.z) {
                obj->pos.z = pos.z;
                r_no1++;
                timer = 5;
                se_no = 0xE;
            }
            break;
        case 0x7F:
            se_no = 6;
        case 0x7C:
        case 0x7D:
        case 0x7E:
            obj->pos.y += speed;
            if (obj->pos.y > pos.y) {
                obj->pos.y = pos.y;
                r_no1++;
                timer = 5;
            }
            break;
        }
        if (se_no != -1) {
            se = RoomSeCall(se_no, &obj->pos, 0, 0, NULL);
        }
        break;
    case 2:
        obj->pos.x = pos.x + fRand1_1() * 20.0f;
        obj->pos.y = pos.y + fRand0_1() * 20.0f;
        obj->pos.z = pos.z + fRand1_1() * 20.0f;
        if (timer) {
            timer--;
        } else {
            obj->pos = pos;
            timer = 30;
            r_no1++;
        }
        if (no == 0x78) {
            moveCard();
        }
        break;
    case 3:
        if (timer) {
            timer--;
        } else {
            if (door_flag) {
                Flg_off(pG->door_flag, door_flag);
            }
            status = STATUS_CLOSED;
            r_no0 = 0;
            r_no1 = 0;
        }
        break;
    }
}

void cR31CDoor::setOpen()
{
    if (active && status != STATUS_OPENED && r_no0 != 1) {
        status = STATUS_MOVE;
        r_no0 = 1;
        r_no1 = 0;
    }
}

void cR31CDoor::setClose()
{
    if (active && status != STATUS_CLOSED && r_no0 != 2) {
        status = STATUS_MOVE;
        r_no0 = 2;
        r_no1 = 0;
    }
}

int cR31CDoor::getStatus()
{
    if (active) {
        return status;
    }
    return -1;
}

void cR31CDoor::setOpened()
{
    if (active) {
        status = STATUS_OPENED;
        if (sat) {
            sat->offFlag(4);
        }
        if (eat) {
            eat->offFlag(4);
        }
        r_no0 = 0;
        r_no1 = 0;
        switch (no) {
        case 0x78:
            obj->pos.x = pos.x + dist;
            moveCard();
            break;
        case 0x6D:
        case 0x79:
        case 0x7C:
        case 0x7D:
        case 0x7E:
        case 0x7F:
        case 0x80:
            obj->pos.y = pos.y + dist;
            break;
        case 0x7B:
            obj->pos.z = pos.z + dist;
            break;
        }
        SndStop(se, 0);
        if (door_flag) {
            Flg_on(pG->door_flag, door_flag);
        }
    }
}

void cR31CDoor::setClosed()
{
    if (active) {
        status = STATUS_CLOSED;
        if (sat) {
            sat->onFlag(4);
        }
        if (eat) {
            eat->onFlag(4);
        }
        r_no0 = 0;
        r_no1 = 0;
        obj->pos = pos;
        if (no == 0x78) {
            moveCard();
        }
        SndStop(se, 0);
        if (door_flag) {
            Flg_off(pG->door_flag, door_flag);
        }
    }
}

void cR31CCountDown::countStart()
{
    Cckpt.startCountDown(3, 0, 0);
    Cckpt.getCountDown()->warnTime(0, 10, 0);
    setDisp(true);
    state = STATE_RUN;
    active = 1;
}

void cR31CCountDown::countEnd()
{
    Cckpt.stopCountDown();
    setDisp(false);
    state = STATE_NONE;
    active = 0;
}

void cR31CCountDown::setPause(bool on)
{
    if (on == true) {
        Cckpt.getCountDown()->flagOn(CountDown::FLAG_STOP);
        state = STATE_PAUSE;
    } else {
        Cckpt.getCountDown()->flagOff(CountDown::FLAG_STOP);
        state = STATE_RUN;
    }
}

void cR31CCountDown::setDisp(bool on)
{
    Cockpit* cockpit = &Cckpt;

    if (on) {
        cockpit->getCountDown()->frameIn();
    } else {
        cockpit->getCountDown()->frameOut();
    }
}

int cR31CCountDown::isTimeOut()
{
    if (active == 1) {
        return Cckpt.getCountDown()->isEnd();
    }
    return 0;
}
