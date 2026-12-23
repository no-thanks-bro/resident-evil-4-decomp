/* Room 50f: the passage of r20c on the way back: a grating falls down, a gate opens with a key */
#include "flag_rsf.h"
#include "noname.h"
#include "EtcModel.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em_barred.h"
#include "em_door.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "room.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R50F_SAVE_FLAG {
    RSF_LID_OPEN = 0,                /* the lid over the keyhole */
    RSF_AMBUSH_DONE = 3,
    RSF_GATE_OPEN = 4,
    RSF_ONE_BY_ONE = 6,              /* the game is easy: the enemies come one at a time */
};

/* What holds until the player leaves. */
enum R50F_ROOM_FLAG {
    RMF_GRATING_DOWN = 0,
    RMF_TARGET_FRONT = 7,
};

enum { R50F_EM_MAX = 11, R50F_ACTIVE_MAX = 2, R50F_SAT_MAX = 1, R50F_DOOR_MAX = 1 };

enum { R50F_CLOSED = 0, R50F_OPENED = 1, R50F_MOVING = 4 };

/* A gate that goes up and down */
class cR50fDoor {
public:
    u8 mode;                         /* 0x00: the number in door_func */
    u8 step;                         /* 0x01 */
    cObj* obj;                       /* 0x04 */
    Vec org_pos;                     /* 0x10 */
    float org_ang_y;                 /* 0x20 */
    float height;                    /* 0x24: how far it opens */
    float speed;                     /* 0x28 */
    int se_id;                       /* 0x2C */
    int on;                          /* 0x30 */
    u32 smd_no;                      /* 0x34 */
    int status;                      /* 0x38 */
    u8 field_0x3c[0x14];             /* 0x3C */
    /* size 0x50 */

    void init(u32 no);
    void move();
    void wait();
    void open();
    void close();
    void setOpen();
    void setClose();
    void setOpened();
    void setClosed();
    int getStatus();
};

/* The passage with the grating is the one of r20c, on the way back. */
struct R50F_WORK {
    cEmWrap em[R50F_EM_MAX];         /* 0x00 */
    s32 active[R50F_ACTIVE_MAX];     /* 0x84: the numbers of those who attack */
    s32 active_num;                  /* 0x8C: how many have been sent */
    cSat* sat[R50F_SAT_MAX];         /* 0x90: of the grating */
    cSat* eat[R50F_SAT_MAX];         /* 0x94 */
    float grating_y;                 /* 0x98: where the grating and the two doors stand when they are down */
    float door_y[2];                 /* 0x9C */
    u8 field_0xa4[0xc];              /* 0xA4 */
    cR50fDoor door[R50F_DOOR_MAX];   /* 0xB0 */
};

static R50F_WORK* pWork;

static void initPlaces();
static void enemyBack();
static void gratingUp();
static void gratingDown(int is_lock);
static void ambush();
static void ambushEnd();
static cEmWrap* sendEnemy(int no);
static void sendTask();
static void keyholeTask();
static void keyTask();
static void keyEnd();
static void turnLid(int opened);
static void targetSet(int is_front);
static void strTask();

Vec pos203 = { 35700.0f, 3500.0f, 17000.0f };
Vec pos204 = { 34000.0f, 3500.0f, 10250.0f };
Vec pos210 = { 26700.0f, 3500.0f, 14400.0f };
Vec pos213 = { 30300.0f, 3500.0f, 18100.0f };
Vec pos217 = { 31890.0f, 3500.0f, 16622.0f };
Vec pos_plst = { 32000.0f, 3500.0f, 16100.0f };
Vec pos_pled = { 30380.0f, 3500.0f, 15900.0f };
Vec ang_plst = { 0.0f, 1.27f, 0.0f };
Vec ang_pled = { 0.0f, 1.27f, 0.0f };

/* In this order the enemies are sent */
static int send_order[6] = { 4, 9, 7, 5, 8, 6 };

#define GRATING_HEIGHT 4000.0f

typedef void (cR50fDoor::*R50F_DOOR_FUNC)();
static R50F_DOOR_FUNC door_func[] = { &cR50fDoor::wait, &cR50fDoor::open, &cR50fDoor::close };

void R50fInit()
{
    cEmBarred* barred;
    int i;

    pWork = (R50F_WORK*)mem_calloc(sizeof(R50F_WORK), NULL, 0, true, 13, 16);
    initPlaces();
    EmReadSearch(GetEmIdFromList(0xCB), NULL, 0);
    targetSet(true);
    SmdSetTrans(9, 0);
    EstSet(NULL, -1, NULL, NULL, 1, 2, 1, 0, NULL, NULL);
    getRoomEtcBarred(0, &barred, 1);
    if (barred) {
        barred->setOpened();
    }
    cObj* obj = SmdGetObjPtr(6);
    if (obj) {
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };

        for (i = 0; i < R50F_SAT_MAX; i++) {
            pWork->sat[i] = NULL;
            pWork->eat[i] = NULL;
        }
        pWork->sat[0] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 1);
        pWork->eat[0] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 1);
        gratingUp();
        if (RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
            gratingDown(false);
            SceExec(SCE_TASK_ANY, (void*)enemyBack, NULL, 0, SCE_PRIORITY_2, NULL);
            SceExec(SCE_TASK_ANY, (void*)strTask, NULL, 0, SCE_PRIORITY_2, NULL);
        } else {
            SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)ambush, NULL, 1);
        }
        obj->matUpdate();
    }
    if (!RSF_CK(pG->room_no, RSF_GATE_OPEN)) {
        SceAtDataSet_exec(12, SCE_LEVEL_ANY, 0, (void*)keyholeTask, NULL, 1);
        if (RSF_CK(pG->room_no, RSF_LID_OPEN)) {
            SceExec(SCE_TASK_ANY, (void*)keyTask, NULL, 0, SCE_PRIORITY_2, NULL);
        } else {
            SceAtSetEnable(11, false);
        }
        SceAtSetEnable(2, false);
    } else {
        SceAtSetEnable(13, false);
    }
    if (RSF_CK(pG->room_no, RSF_LID_OPEN)) {
        turnLid(true);
    }
    pWork->door[0].init(0x15);
    if (RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
        if (!RSF_CK(pG->room_no, RSF_GATE_OPEN)) {
            pWork->door[0].setClosed();
            SmdSetTrans(0x17, 0);
        } else {
            pWork->door[0].setOpened();
        }
    } else {
        pWork->door[0].setOpened();
        SmdSetTrans(0x17, 0);
    }
    OpenBoxMain(OPEN_BOX_LID_Z_MINUS, true, 0x5B, 0x11, -1, -1);
}

void R50fMain()
{
    for (u32 i = 0; i < R50F_DOOR_MAX; i++) {
        pWork->door[i].move();
    }
}

static void initPlaces()
{
    SceAtSetEnable(10, false);
}

/* One enemy is there again when the player comes back later. */
static void enemyBack()
{
    cEmDoor* door0;
    cEmDoor* door1;

    SceSleep(1);
    pWork->em[4].setEm(0xD6, -1, false, true, true);
    sendEnemy(0);
    getRoomEtcDoor(13, &door0, 1);
    getRoomEtcDoor(14, &door1, 1);
    if (door0) {
        door0->setDowned(0);
    }
    if (door1) {
        door1->setDowned(0);
    }
    SceExit();
}

/* The grating and the two doors in it hang above the passage. */
static void gratingUp()
{
    cEmDoor* door0;
    cEmDoor* door1;
    cObj* grating = SmdGetObjPtr(6);

    getRoomEtcDoor(13, &door0, 1);
    getRoomEtcDoor(14, &door1, 1);
    if (grating) {
        pWork->grating_y = grating->pos.y;
        grating->setPos(grating->pos.x, grating->pos.y + GRATING_HEIGHT, grating->pos.z);
    }
    if (door0) {
        pWork->door_y[0] = door0->pos.y;
        door0->setPos(door0->pos.x, door0->pos.y + GRATING_HEIGHT, door0->pos.z);
        door0->motion.calc_pos = door0->pos;
    }
    if (door1) {
        pWork->door_y[1] = door1->pos.y;
        door1->setPos(door1->pos.x, door1->pos.y + GRATING_HEIGHT, door1->pos.z);
        door1->motion.calc_pos = door1->pos;
    }
    if (pWork->sat[0]) {
        pWork->sat[0]->flag &= ~0x4;
    }
    if (pWork->eat[0]) {
        pWork->eat[0]->flag &= ~0x4;
    }
}

static void gratingDown(int is_lock)
{
    cEmDoor* door0;
    cEmDoor* door1;

    if (RMF_CK(RMF_GRATING_DOWN)) {
        return;
    }
    RMF_ON(RMF_GRATING_DOWN);
    cObj* grating = SmdGetObjPtr(6);
    getRoomEtcDoor(13, &door0, 1);
    getRoomEtcDoor(14, &door1, 1);
    if (grating) {
        grating->setPos(grating->pos.x, pWork->grating_y, grating->pos.z);
    }
    if (door0) {
        door0->setPos(door0->pos.x, pWork->door_y[0], door0->pos.z);
        door0->motion.calc_pos = door0->pos;
    }
    if (door1) {
        door1->setPos(door1->pos.x, pWork->door_y[1], door1->pos.z);
        door1->motion.calc_pos = door1->pos;
    }
    if (is_lock == true) {
        if (door0) {
            door0->setLock(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), 0, 1);
        }
        if (door1) {
            door1->setLock(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), 0, 1);
        }
    }
    if (pWork->sat[0]) {
        pWork->sat[0]->flag |= 0x4;
    }
    if (pWork->eat[0]) {
        pWork->eat[0]->flag |= 0x4;
    }
}

/* The grating falls behind the player, and the enemies come out. */
static void ambush()
{
    cEmDoor* door0;
    cEmDoor* door1;
    cObj* grating = SmdGetObjPtr(6);
    int i;

    getRoomEtcDoor(13, &door0, 1);
    getRoomEtcDoor(14, &door1, 1);
    if (RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_AMBUSH_DONE);
    SceAtSetEnable(3, false);
    if (pG->rank < 4 || isEasy() == true) {
        RSF_ON(pG->room_no, RSF_ONE_BY_ONE);
    }
    SceDestroyEm(0x10, 0x20);
    EmListSetAlive(0xD1, false);
    EmListSetAlive(0xDF, false);
    EmListSetAlive(0xE0, false);
    EmListSetAlive(0xE3, false);
    EmListSetAlive(0xE4, false);
    pWork->em[1].setEm(0xCC, -1, false, true, true);
    pWork->em[0].setEm(0xCB, -1, false, true, true);
    pWork->em[3].setEm(0xD5, -1, false, true, true);
    pWork->em[2].setEm(0xD2, -1, false, true, true);
    pWork->em[4].setEm(0xD6, -1, false, true, true);
    pWork->em[5].setEm(0xD7, -1, false, true, true);
    pWork->em[6].setEm(0xD8, -1, false, true, true);
    pWork->em[7].setEm(0xD9, -1, false, true, true);
    pWork->em[8].setEm(0xDA, -1, false, true, true);
    pWork->em[9].setEm(0xEE, -1, false, true, true);
    pWork->em[10].setEm(0xEF, -1, false, true, true);
    SndRoomStrStop(3);
    SndBgmTblSet(0x50F, 1);
    SndRoomStrStart(1, 0, true);
    SndSeStopDoor();
    SndBlkStop(0);
    SndBlkStop(1);
    SceExec(SCE_TASK_ANY, (void*)strTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceEventStart(false);
    SceSetEventCancel(true, (void*)ambushEnd, NULL, -1, true);
    CamCtrl.CutCall(6);
    EstSet(NULL, -1, NULL, NULL, 1, 0, 1, 0, NULL, NULL);
    pPL->beginEvent(0);
    pPL->setNoSuspend(1);
    pPL->setPos(pos_plst);
    pPL->setAng(ang_plst);
    MotionSetCore(pPL, &pPL->motion, (void*)DataAdr(pG->room_data, 33), NULL, 0, 1, 0);
    SndCall(6, 0, &pPL->pos, 0, 0, NULL);
    for (i = 0; i < 20; i++) {
        if (grating) {
            grating->setPos(grating->pos.x, pWork->grating_y + GRATING_HEIGHT - i * GRATING_HEIGHT / 20.0f, grating->pos.z);
        }
        if (door0) {
            door0->setPos(door0->pos.x, pWork->door_y[0] + GRATING_HEIGHT - i * GRATING_HEIGHT / 20.0f, door0->pos.z);
            door0->motion.calc_pos = door0->pos;
        }
        if (door1) {
            door1->setPos(door1->pos.x, pWork->door_y[1] + GRATING_HEIGHT - i * GRATING_HEIGHT / 20.0f, door1->pos.z);
            door1->motion.calc_pos = door1->pos;
        }
        SceSleep(1);
    }
    SndCall(6, 1, &pPL->pos, 0, 0, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    pPL->setPos(pos_pled);
    pPL->setAng(ang_pled);
    MotionSetCore(pPL, &pPL->motion, (void*)PlData(51), NULL, 0, 4, 0);
    gratingDown(true);
    CamCtrl.CutCall(16);
    pWork->door[0].setClose();
    while (pWork->door[0].getStatus() != R50F_CLOSED) {
        SceSleep(1);
    }
    CamCtrl.CutCall(7);
    pWork->em[1].setGoto(&pos204, 1);
    pWork->em[1].setNoSuspend(true);
    pWork->em[0].setGoto(&pos203, 1);
    pWork->em[0].setNoSuspend(true);
    SceSleep(50);
    CamCtrl.CutCall(8);
    pWork->em[2].setGoto(&pos210, 1);
    pWork->em[2].setNoSuspend(true);
    pWork->em[3].setGoto(&pos213, 1);
    pWork->em[3].setNoSuspend(true);
    SceSleep(50);
    CamCtrl.CutCall(9);
    pWork->active_num = 0;
    int num = R50F_ACTIVE_MAX;
    if (RSF_CK(pG->room_no, RSF_ONE_BY_ONE)) {
        num = 1;
    }
    for (i = 0; i < num; i++) {
        sendEnemy(i)->setNoSuspend(true);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    ambushEnd();
}

static void ambushEnd()
{
    pWork->door[0].setClosed();
    gratingDown(true);
    SndCall(6, 8, &pPL->pos, 0, 0, NULL);
    pPL->setPos(pos_pled);
    pPL->setAng(ang_pled);
    pWork->em[1].setNoSuspend(false);
    pWork->em[0].setNoSuspend(false);
    pWork->em[3].setNoSuspend(false);
    pWork->em[2].setNoSuspend(false);
    pWork->em[4].setNoSuspend(false);
    pWork->em[5].setNoSuspend(false);
    pWork->em[6].setNoSuspend(false);
    pWork->em[7].setNoSuspend(false);
    pWork->em[8].setNoSuspend(false);
    pWork->em[9].setNoSuspend(false);
    pWork->em[10].setNoSuspend(false);
    pWork->em[1].setGoto(&pos204, 1);
    pWork->em[0].setGoto(&pos203, 1);
    pWork->em[3].setGoto(&pos213, 1);
    pWork->em[2].setGoto(&pos210, 1);
    pWork->active_num = 0;
    int num = R50F_ACTIVE_MAX;
    if (RSF_CK(pG->room_no, RSF_ONE_BY_ONE)) {
        num = 1;
    }
    for (int i = 0; i < num; i++) {
        sendEnemy(i);
    }
    if (!RSF_CK(pG->room_no, RSF_ONE_BY_ONE)) {
        SceExec(SCE_TASK_ANY, (void*)sendTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceEventEnd(0);
    SceExit();
}

/* The next enemy goes for the player. */
static cEmWrap* sendEnemy(int no)
{
    int em_no = send_order[pWork->active_num];
    cEmWrap* em = &pWork->em[em_no];

    if (em) {
        em->setFlag(1);
    }
    pWork->active[no] = em_no;
    pWork->active_num++;
    return em;
}

/* Twelve seconds after one of the two has died, the next one is sent. */
static void sendTask()
{
    SceSleep(1);

    int num = R50F_ACTIVE_MAX;
    for (;;) {
        int is_all = true;
        int no = 0;
        int i;

        do {
            i = 0;
            do {
                if (!pWork->em[pWork->active[i]].isActive()) {
                    is_all = false;
                    no = i;
                    break;
                }
                i++;
            } while (i < num);
            SceSleep(1);
        } while (is_all);
        for (i = 0; i < 360; i++) {
            SceSleep(1);
        }
        sendEnemy(no);
        if (pWork->active_num >= 6) {
            SceExit();
        }
        SceSleep(1);
    }
}

/* The lid over the keyhole is opened first; then the key can be used. */
static void keyholeTask()
{
    SceEventStart(false);
    CamCtrl.CutCall(17);
    SceSleep(1);
    if (!RSF_CK(pG->room_no, RSF_LID_OPEN)) {
        SCF_ON(SCENARIO_FLAG_C7);
        SceMesSet(4, 0, 1, 100, mesBottom());
        turnLid(false);
        SceAtSetEnable(11, true);
        SceExec(SCE_TASK_ANY, (void*)keyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceMesSet(5, 0, 1, 100, mesBottom());
    if (RSF_CK(pG->room_no, RSF_LID_OPEN)) {
        if (ItemMgr.num(ITEM_HOURGLASS)) {
            SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
        }
    } else {
        RSF_ON(pG->room_no, RSF_LID_OPEN);
    }
    SceEventEnd(0);
    SceExit();
}

/* The key is used: the gate opens. */
static void keyTask()
{
    while (ItemMgr.check(ITEM_HOURGLASS) != 1) {
        SceSleep(1);
    }
    SceEventStart(false);
    CamCtrl.CutCall(17);
    SceSleep(3);
    SmdSetTrans(0x17, 1);
    SndCall(6, 6, NULL, 0, 0, NULL);
    SceSleep(3);
    RSF_ON(pG->room_no, RSF_GATE_OPEN);
    Flg_on(pG->door_flag, 132);
    SceAtSetEnable(12, false);
    SceAtSetEnable(2, true);
    SceAtSetEnable(13, false);
    SceMesSet(6, 0, 1, 100, mesBottom());
    CamCtrl.CutCall(16);
    pWork->door[0].setOpen();
    SceSetEventCancel(true, (void*)keyEnd, NULL, -1, true);
    SceSleep(100);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    keyEnd();
    SceExit();
}

static void keyEnd()
{
    SCF_ON(SCENARIO_FLAG_C9);
    pWork->door[0].setOpened();
    SceEventEnd(0);
    SceExit();
}

void cR50fDoor::init(u32 no)
{
    on = 0;
    smd_no = no;
    obj = SmdGetObjPtr(no);
    if (obj) {
        obj->be_flag |= BE_MOVE;
        org_pos = obj->pos;
        org_ang_y = obj->ang.y;
        height = 0.0f;
        if (smd_no == 0x15) {
            height = 2700.0f;
        }
        mode = 0;
        on = 1;
    }
}

void cR50fDoor::move()
{
    if (on) {
        (this->*door_func[mode])();
    }
}

void cR50fDoor::wait()
{
}

void cR50fDoor::open()
{
    int se = -1;

    switch (step) {
    case 0:
        if (smd_no == 0x15) {
            se = 0x24;
        }
        if (se != -1) {
            se_id = RoomSeCall(se, &obj->pos, 0, 0, obj);
        }
        step++;
    case 1:
        if (smd_no == 0x15) {
            obj->pos.y += 40.0f;
            if (obj->pos.y > org_pos.y + height) {
                obj->pos.y = org_pos.y + height;
                step++;
            }
        }
        break;
    case 2:
        se = -1;
        if (smd_no == 0x15) {
            se = 0x25;
        }
        if (se != -1) {
            se_id = RoomSeCall(se, &obj->pos, 0, 0, obj);
        }
        obj->pos = org_pos;
        obj->pos.y += height;
        status = R50F_OPENED;
        mode = 0;
        step = 0;
        break;
    }
}

void cR50fDoor::close()
{
    int se = -1;

    switch (step) {
    case 0:
        if (smd_no == 0x15) {
            speed = -40.0f;
            se = 0x26;
        }
        if (se != -1) {
            se_id = RoomSeCall(se, &obj->pos, 0, 0, obj);
        }
        step++;
    case 1:
        if (smd_no == 0x15) {
            speed -= 10.0f;
            obj->pos.y += speed;
            if (obj->pos.y < org_pos.y) {
                obj->pos.y = org_pos.y;
                step++;
            }
        }
        break;
    case 2:
        se = -1;
        if (smd_no == 0x15) {
            se = 0x27;
        }
        if (se != -1) {
            se_id = RoomSeCall(se, &obj->pos, 0, 0, obj);
        }
        status = R50F_CLOSED;
        mode = 0;
        step = 0;
        break;
    }
}

void cR50fDoor::setOpen()
{
    if (on && status != R50F_OPENED && mode != 1) {
        status = R50F_MOVING;
        mode = 1;
        step = 0;
    }
}

void cR50fDoor::setClose()
{
    if (on && status != R50F_CLOSED && mode != 2) {
        status = R50F_MOVING;
        mode = 2;
        step = 0;
    }
}

void cR50fDoor::setOpened()
{
    if (on) {
        status = R50F_OPENED;
        mode = 0;
        step = 0;
        obj->pos.y = org_pos.y + height;
        SndStop(se_id, 0);
    }
}

void cR50fDoor::setClosed()
{
    if (on) {
        status = R50F_CLOSED;
        mode = 0;
        step = 0;
        obj->pos.y = org_pos.y;
        SndStop(se_id, 0);
    }
}

int cR50fDoor::getStatus()
{
    if (on) {
        return status;
    }
    return -1;
}

/* The lid over the keyhole */
static void turnLid(int opened)
{
    cObj* obj = SmdGetObjPtr(0x16);

    if (obj) {
        obj->be_flag |= BE_MOVE;
    }
    if (!opened) {
        SndCall(6, 7, &obj->pos, 0, 0, NULL);
        for (int i = 0; i < 30; i++) {
            if (obj) {
                obj->ang.z += -1.55f / 30.0f;
            }
            SceSleep(1);
        }
    } else {
        if (obj) {
            obj->ang.z += -1.55f;
        }
    }
}

/* The target of the first visit: its board and its post */
static void targetSet(int is_front)
{
    cObj* board = SmdGetObjPtr(7);
    cObj* post = SmdGetObjPtr(9);

    if (board && post) {
        if (is_front == 1) {
            board->setAng(board->ang.x, board->ang.y, 0.0f);
            post->setAng(post->ang.x, post->ang.y, 0.0f);
            RMF_ON(RMF_TARGET_FRONT);
            SceAtSetEnable(9, false);
        } else {
            board->setAng(board->ang.x, board->ang.y, PI);
            post->setAng(post->ang.x, post->ang.y, PI);
            RMF_OFF(RMF_TARGET_FRONT);
        }
    }
}

/* The music plays as long as an enemy sees the player. */
static void strTask()
{
    int is_play = 0;

    for (;;) {
        if (SceCkFindPL(NULL) == 1) {
            if (is_play == 0) {
                SndRoomStrStart(1, 0, true);
                is_play = 1;
            }
        } else if (is_play == 1) {
            SndRoomStrStop(3);
            is_play = 0;
        }
        SceSleep(1);
    }
}
