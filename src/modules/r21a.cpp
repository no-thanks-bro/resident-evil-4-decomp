/* Room 21a: the ceiling that comes down until four lamps are shot, and the key door */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "at_check.h"
#include "cam_ctrl.h"
#include "em_ctrl.h"
#include "em_door.h"
#include "em_hit.h"
#include "em_set.h"
#include "em_window.h"
#include "em_wrap.h"
#include "est.h"
#include "game.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "ps2snd.h"
#include "read.h"
#include "rnd.h"
#include "room.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"

#define LERP(start, end, frame, max) (((end) - (start)) * (frame) / (max) + (start))

/* What the game remembers of this room. */
enum R21A_SAVE_FLAG {
    RSF_KEY_DOOR_OPEN = 0,
    RSF_TRAP_DONE = 1,
    RSF_EM_5E_SET = 2,
    RSF_EM_69_SET = 3,
    RSF_BOX_OPEN_0 = 4,
    RSF_BOX_OPEN_1 = 5,
    RSF_EASY_EM_SET = 6,
    RSF_EM_77_SET = 7,
    RSF_EM_75_SET = 8,
    RSF_EM_73_SET = 9,
    RSF_EM_74_SET = 10,
    RSF_EM_76_SET = 11,
    RSF_EM_6F_SET = 12,
    RSF_EM_70_SET = 13,
    RSF_EM_71_SET = 14,
    RSF_EM_72_SET = 15,
    RSF_ALL_EM_SET = 16,
    RSF_EM_56_SET = 17
};

/* What holds until the player leaves. */
enum R21A_ROOM_FLAG {
    RMF_TRAP_STARTED = 0,
    RMF_LAMP_BROKEN_0 = 1,
    RMF_LAMP_BROKEN_1 = 2,
    RMF_LAMP_BROKEN_2 = 3,
    RMF_LAMP_BROKEN_3 = 4,
    RMF_EM_66_SET = 5,
    RMF_EM_67_SET = 6,
    RMF_BGM_STOP = 8
};

/* The objects of the scenery */
enum {
    OBJ_KEY_DOOR = 0x19,
    OBJ_CEILING = 0x3F,              /* with the spikes, it comes down */
    OBJ_EXIT_DOOR = 0x40,
    OBJ_SHUTTER = 0x41               /* closes behind the player */
};

/* The lamps of the ceiling */
#define LAMP_NUM 4

struct R21A_WORK {
    cEmPatrol patrol;                /* 0x000 */
    cEmWrap em[32];                  /* 0x220 */
    cEmHit* lamp[LAMP_NUM];          /* 0x3A0 */
    u32 snd_id;                      /* 0x3B0 */
    u32 str_id;                      /* 0x3B4 */
    int field_0x3b8;                 /* 0x3B8 */
    int time[32];                    /* 0x3BC: how long each of the enemies is dead */
};

/* A lamp of the ceiling: where it hangs, its effect whole and broken */
struct R21A_LAMP {
    int no;                          /* 0x00 */
    float x;                         /* 0x04 */
    float y;                         /* 0x08 */
    float z;                         /* 0x0C */
    float r;                         /* 0x10 */
    float h;                         /* 0x14 */
    int est;                         /* 0x18 */
    int est_break;                   /* 0x1C */
    int core_kind;                   /* 0x20 */
};

static R21A_WORK* pWork;

static R21A_LAMP lamp_tbl[LAMP_NUM] = {
    { 0, -2545.0f, -38.0f, 3534.0f, 500.0f, 0.0f, 3, 7, 5 },
    { 1, 2545.0f, -191.0f, 3534.0f, 500.0f, 0.0f, 1, 5, 3 },
    { 2, -2545.0f, -133.0f, -3534.0f, 500.0f, 0.0f, 2, 6, 4 },
    { 3, 2545.0f, -173.0f, -3534.0f, 500.0f, 0.0f, 0, 4, 2 }
};

static Vec patrol_pos[2] = { { -38800.0f, 4452.0f, 19400.0f }, { -37540.0f, 4452.0f, 15230.0f } };

static void setOpenedBox(int item);
static void openBox(int item);
static void enemyTask();
static void lookKeyDoor();
static void openKeyDoor();
static void openKeyDoorEnd();
static void startTrap();
static void startTrapEnd();
static void crushTask(int speed);
static void ceilingTask();
static void stopTrap();
static void stopTrapEnd();
static void bgmTask();

/* The trap is over, or there is none: the door is closed and nobody comes through it. */
inline void setTrapEnd()
{
    cEmDoor* door;

    getRoomEtcDoor(5, &door, 1);
    if (door) {
        door->setCloseLock();
    }
    pWork->em[13].setPtr(0x64, -1, false);
    pWork->em[14].setPtr(0x65, -1, false);
    pWork->em[15].setPtr(0x66, -1, false);
    pWork->em[16].setPtr(0x67, -1, false);
    pWork->em[13].destroy();
    pWork->em[14].destroy();
    pWork->em[15].destroy();
    pWork->em[16].destroy();
}

void R21aInit()
{
    cEmWindow* window;

    pWork = (R21A_WORK*)mem_calloc(sizeof(R21A_WORK), NULL, 0, true, 13, 16);
    if (isEasy() == true) {
        RSF_ON(pG->room_no, RSF_TRAP_DONE);
    }
    EmReadSearch(GetEmIdFromList(0x64) & 0xFF, NULL, 0);
    SceSetItemEvent(0xA, 0x84, RSF_BOX_OPEN_1, 1, (void*)openBox, (void*)setOpenedBox, (void*)0x84, false);
    SceSetItemEvent(9, 0x85, RSF_BOX_OPEN_0, 2, (void*)openBox, (void*)setOpenedBox, (void*)0x85, false);
    SceSetItemEvent(9, 0x88, RSF_BOX_OPEN_0, 2, (void*)openBox, (void*)setOpenedBox, (void*)0x88, false);
    SceSetItemEvent(9, 0x89, RSF_BOX_OPEN_0, 2, (void*)openBox, (void*)setOpenedBox, (void*)0x89, false);
    if (getRoomEtcWindow(0x12, &window, 1)) {
        window->SetBreakModel();
        window->be_flag &= ~BE_TRANS;
    }
    if (!RSF_CK(pG->room_no, RSF_KEY_DOOR_OPEN)) {
        SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)lookKeyDoor, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)openKeyDoor, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        SceAtSetEnable(3, false);
        SmdSetTrans(OBJ_KEY_DOOR, 0);
    }
    if (!RSF_CK(pG->room_no, RSF_TRAP_DONE)) {
        SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)startTrap, NULL, 1);
        SceAtSetEnable(8, false);
        SmdSetTrans(OBJ_SHUTTER, 0);
        cObj* obj = SmdGetObjPtr(OBJ_CEILING);
        if (obj) {
            for (int i = 0; i < LAMP_NUM; i++) {
                cEmHit* lamp = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), NULL, NULL, 1);
                if (lamp) {
                    lamp->setParent((cEm*)obj, 0, 0);
                    YarareInit(lamp, lamp_tbl[i].x, lamp_tbl[i].y, lamp_tbl[i].z, lamp_tbl[i].r, lamp_tbl[i].h, 0, 1);
                    pWork->lamp[lamp_tbl[i].no] = lamp;
                }
            }
        }
    } else {
        SceAtSetEnable(6, false);
        SceAtSetEnable(4, false);
        SmdSetTrans(OBJ_EXIT_DOOR, 0);
        if (isEasy() == true) {
            if (!SCF_CK(SCENARIO_FLAG_5B)) {
                SceAtSetEnable(8, false);
                SmdSetTrans(OBJ_SHUTTER, 0);
            } else {
                setTrapEnd();
            }
        } else {
            setTrapEnd();
        }
    }
    SceExec(SCE_TASK_ANY, (void*)enemyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    pWork->field_0x3b8 = 0;
    for (int i = 0; i < 32; i++) {
        pWork->time[i] = 0;
    }
}

void R21aMain()
{
}

static void setOpenedBox(int item)
{
    if (item == 0x84) {
        OpenBoxMain(OPEN_BOX_SLIDE_X_PLUS, true, 0xB, 0x27, -1, -1);
    }
    if (item == 0x85) {
        OpenBoxMain(OPEN_BOX_SLIDE_X_PLUS, true, 0xB, 0x42, -1, -1);
    }
    SceExit();
}

static void openBox(int item)
{
    if (item == 0x84) {
        EstSet(NULL, -1, NULL, NULL, 1, 0xF, 1, 0, NULL, NULL);
    } else {
        EstSet(NULL, -1, NULL, NULL, 1, 0x11, 1, 0, NULL, NULL);
    }
    if (item == 0x84) {
        OpenBoxMain(OPEN_BOX_SLIDE_X_PLUS, false, 0xB, 0x27, -1, -1);
    }
    if (item == 0x85) {
        OpenBoxMain(OPEN_BOX_SLIDE_X_PLUS, false, 0xB, 0x42, -1, -1);
    }
    if (item == 0x88) {
        OpenBoxMain(OPEN_BOX_SLIDE_X_PLUS, false, 0xB, 0x42, -1, -1);
    }
    if (item == 0x89) {
        OpenBoxMain(OPEN_BOX_SLIDE_X_PLUS, false, 0xB, 0x42, -1, -1);
    }
}

/* Who comes when: the next ones when enough of the others are dead */
static void enemyTask()
{
    SceSleep(1);
    if (isEasy() == true) {
        pWork->em[1].setEm(0x54, -1, false, true, true);
        pWork->em[2].setEm(0x55, -1, false, true, true);
        pWork->em[5].setEm(0x59, -1, false, true, true);
        pWork->em[19].setEm(0x6B, -1, false, true, true);
        pWork->em[22].setEm(0x6E, -1, false, true, true);
        pWork->em[1].destroy();
        pWork->em[2].destroy();
        pWork->em[5].destroy();
        pWork->em[19].destroy();
        pWork->em[22].destroy();
    }
    pWork->em[0].setPtr(0x53, -1, false);
    pWork->em[1].setPtr(0x54, -1, false);
    pWork->em[2].setPtr(0x55, -1, false);
    pWork->em[3].setPtr(0x56, -1, false);
    pWork->em[4].setPtr(0x58, -1, false);
    pWork->em[5].setPtr(0x59, -1, false);
    pWork->em[6].setPtr(0x5B, -1, false);
    pWork->em[7].setPtr(0x5C, -1, false);
    pWork->patrol.SetPatrol(0x5B, patrol_pos, 2, 0, false);
    for (;;) {
        if (Flg_ck(pG->item_flag, 0x13)) {
            if (!RSF_CK(pG->room_no, RSF_EM_5E_SET)) {
                if (SceCountEmAlive(0x10, 0x20) < 6) {
                    RSF_ON(pG->room_no, RSF_EM_5E_SET);
                    pWork->em[8].setPtr(0x5E, -1, false);
                    pWork->em[9].setPtr(0x5F, -1, false);
                    pWork->em[10].setPtr(0x60, -1, false);
                }
            }
            RSF_ON(pG->room_no, RSF_EM_5E_SET);
            if (!RSF_CK(pG->room_no, RSF_ALL_EM_SET) && Flg_ck(pG->loop_flag, 1)) {
                if (SceCountEmAlive(0x10, 0x20) < 9) {
                    if (!RSF_CK(pG->room_no, RSF_EM_77_SET)) {
                        RSF_ON(pG->room_no, RSF_EM_77_SET);
                        pWork->em[23].setEm(0x77, -1, false, true, true);
                        pWork->em[23].setFindPL();
                    } else if (!RSF_CK(pG->room_no, RSF_EM_75_SET)) {
                        RSF_ON(pG->room_no, RSF_EM_75_SET);
                        pWork->em[24].setEm(0x75, -1, false, true, true);
                        pWork->em[24].setFindPL();
                    } else if (!RSF_CK(pG->room_no, RSF_EM_73_SET)) {
                        RSF_ON(pG->room_no, RSF_EM_73_SET);
                        pWork->em[25].setEm(0x73, -1, false, true, true);
                        pWork->em[25].setFindPL();
                    } else if (!RSF_CK(pG->room_no, RSF_EM_74_SET)) {
                        RSF_ON(pG->room_no, RSF_EM_74_SET);
                        pWork->em[26].setEm(0x74, -1, false, true, true);
                        pWork->em[26].setFindPL();
                    } else if (!RSF_CK(pG->room_no, RSF_EM_76_SET)) {
                        RSF_ON(pG->room_no, RSF_EM_76_SET);
                        pWork->em[27].setFindPL();
                        pWork->em[27].setEm(0x76, -1, false, true, true);
                    } else if (!RSF_CK(pG->room_no, RSF_EM_6F_SET)) {
                        RSF_ON(pG->room_no, RSF_EM_6F_SET);
                        pWork->em[28].setEm(0x6F, -1, false, true, true);
                        pWork->em[28].setFindPL();
                    } else if (!pWork->em[17].isActive() && !pWork->em[18].isActive() && !pWork->em[19].isActive()) {
                        if (!RSF_CK(pG->room_no, RSF_EM_70_SET)) {
                            RSF_ON(pG->room_no, RSF_EM_70_SET);
                            pWork->em[29].setEm(0x70, -1, false, true, true);
                            pWork->em[29].setFindPL();
                        } else if (!RSF_CK(pG->room_no, RSF_EM_71_SET)) {
                            RSF_ON(pG->room_no, RSF_EM_71_SET);
                            pWork->em[30].setEm(0x71, -1, false, true, true);
                            pWork->em[30].setFindPL();
                        } else if (!RSF_CK(pG->room_no, RSF_EM_72_SET)) {
                            RSF_ON(pG->room_no, RSF_EM_72_SET);
                            pWork->em[31].setEm(0x72, -1, false, true, true);
                            pWork->em[31].setFindPL();
                            RSF_ON(pG->room_no, RSF_ALL_EM_SET);
                        }
                    }
                }
            }
        }
        if (!RSF_CK(pG->room_no, RSF_EM_56_SET) && !Flg_ck(pG->loop_flag, 2)) {
            if (SceCountEmAlive(0x10, 0x20) < 8) {
                RSF_ON(pG->room_no, RSF_EM_56_SET);
                pWork->em[3].setEm(0x56, -1, false, true, true);
            }
        }
        if (RMF_CK(7) && !RSF_CK(pG->room_no, RSF_EM_69_SET)) {
            RSF_ON(pG->room_no, RSF_EM_69_SET);
            if (SceCountEmAlive(0x10, 0x20) < 7) {
                pWork->em[17].setPtr(0x69, -1, false);
                pWork->em[18].setPtr(0x6A, -1, false);
                pWork->em[19].setPtr(0x6B, -1, false);
            }
        }
        if (isEasy() == true && Flg_ck(pG->loop_flag, 0) && !RSF_CK(pG->room_no, RSF_EASY_EM_SET)) {
            RSF_ON(pG->room_no, RSF_EASY_EM_SET);
            pWork->em[13].setEm(0x64, -1, false, true, true);
            pWork->em[14].setEm(0x65, -1, false, true, true);
        }
        SceSleep(1);
    }
}

static void lookKeyDoor()
{
    if (RSF_CK(pG->room_no, RSF_KEY_DOOR_OPEN)) {
        SceExit();
    }
    if (ItemMgr.num(ITEM_KEY_TO_THE_MINE) == 0) {
        SceUpCut(1, -1, 8, UP_CUT_ATTR_CAMERA_STAYS);
        CamCtrl.Comeback(0);
        SceExit();
    } else {
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    }
    SceExit();
}

/* The player used the key. */
static void openKeyDoor()
{
    if (RSF_CK(pG->room_no, RSF_KEY_DOOR_OPEN)) {
        SceExit();
    }
    while (ItemMgr.check(ITEM_KEY_TO_THE_MINE) != 1) {
        SceSleep(1);
    }
    SceEventStart(true);
    Flg_on(pG->door_flag, 0x48);
    RSF_ON(pG->room_no, RSF_KEY_DOOR_OPEN);
    SceAtSetEnable(5, false);
    cObj* obj = SmdGetObjPtr(OBJ_KEY_DOOR);
    if (obj) {
        SndCall(6, 7, &obj->pos, 0, 0, NULL);
    }
    SceMesSet(2, 0, 1, 100, mesBottom());
    pWork->snd_id = 0;
    SceSetEventCancel(true, (void*)openKeyDoorEnd, NULL, -1, true);
    CamCtrl.CutCall(3);
    obj = SmdGetObjPtr(OBJ_KEY_DOOR);
    if (obj) {
        EstSet(NULL, -1, NULL, NULL, 1, 0x10, 1, 0, NULL, NULL);
        pWork->snd_id = SndCall(6, 9, &obj->pos, 0, 0, NULL);
        for (int i = 0; i < 60; i++) {
            obj->setPos(LERP(-25321.0f, -23388.0f, i, 60), obj->pos.y, obj->pos.z);
            SceSleep(1);
        }
    }
    SceSleep(10);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    pWork->snd_id = 0;
    openKeyDoorEnd();
}

static void openKeyDoorEnd()
{
    SceAtSetEnable(3, false);
    SmdSetTrans(OBJ_KEY_DOOR, 0);
    if (pWork->snd_id) {
        SndStop(pWork->snd_id, 0);
        pWork->snd_id = 0;
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    GameSave.save(pSaveData, -1);
    SceExit();
}

/* The shutter falls behind the player and the ceiling begins to come down. */
static void startTrap()
{
    cObj* obj = SmdGetObjPtr(OBJ_SHUTTER);

    if (RMF_CK(RMF_TRAP_STARTED)) {
        SceExit();
    }
    RMF_ON(RMF_TRAP_STARTED);
    Flg_off(pG->door_flag, 0x51);
    SceAtSetEnable(7, false);
    pWork->snd_id = 0;
    pWork->str_id = 0xFFFFFFFF;
    for (int i = 0; i < LAMP_NUM; i++) {
        if (obj) {
            EstSet(obj, -1, NULL, NULL, 1, lamp_tbl[i].est, 1, lamp_tbl[i].core_kind, NULL, NULL);
        }
    }
    SceEventStart(false);
    SceDestroyEm(0x10, 0x20);
    RMF_ON(RMF_BGM_STOP);
    SceSleep(2);
    SndRoomStrStop(6);
    pWork->str_id = SndStrReq(0, 0x20, 0x80000003, 0, 0, 0.0f);
    SceSetEventCancel(true, (void*)startTrapEnd, NULL, -1, true);
    CamCtrl.CutCall(4);
    EstSet(NULL, -1, NULL, NULL, 1, 0xC, 1, 0, NULL, NULL);
    SmdSetTrans(OBJ_SHUTTER, 1);
    if (obj) {
        SndCall(6, 5, &obj->pos, 0, 0, NULL);
        for (int i = 0; i < 10; i++) {
            obj->setPos(obj->pos.x, LERP(1503.0f, -858.0f, i, 10), obj->pos.z);
            SceSleep(1);
        }
        obj->setPos(obj->pos.x, -858.0f, obj->pos.z);
        SndCall(6, 6, &obj->pos, 0, 0, NULL);
        for (int i = 0; i < 10; i++) {
            obj->setAng(0.0f, fRand1_1() * PI / 180.0f, 0.0f);
            SceSleep(1);
        }
        obj->setAng(0.0f, 0.0f, 0.0f);
    }
    SceSleep(10);
    CamCtrl.CutCall(5);
    pWork->em[13].setEm(0x64, -1, false, true, true);
    pWork->em[13].setNoSuspend(true);
    pWork->em[14].setEm(0x65, -1, false, true, true);
    pWork->em[14].setNoSuspend(true);
    SceSleep(40);
    pWork->em[13].setNoSuspend(false);
    pWork->em[14].setNoSuspend(false);
    CamCtrl.CutCall(6);
    obj = SmdGetObjPtr(OBJ_CEILING);
    if (obj) {
        EstSet(NULL, -1, NULL, NULL, 1, 0xD, 1, 0, NULL, NULL);
        pWork->snd_id = SndCall(6, 0, &obj->pos, 0, 0, NULL);
        for (int i = 0; i < 10; i++) {
            obj->setAng(0.0f, fRand1_1() * PI / 180.0f, 0.0f);
            SceSleep(1);
        }
        obj->setAng(0.0f, 0.0f, 0.0f);
        SceSleep(20);
        for (int i = 0; i < 40; i++) {
            obj->setPos(obj->pos.x, obj->pos.y - 10.0f, obj->pos.z);
            SceSleep(1);
        }
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    startTrapEnd();
}

static void startTrapEnd()
{
    SceAtSetEnable(8, true);
    SmdSetTrans(OBJ_SHUTTER, 1);
    cObj* shutter = SmdGetObjPtr(OBJ_SHUTTER);
    if (shutter) {
        shutter->setAng(0.0f, 0.0f, 0.0f);
        shutter->setPos(shutter->pos.x, -858.0f, shutter->pos.z);
    }
    cObj* ceiling = SmdGetObjPtr(OBJ_CEILING);
    if (ceiling) {
        if (pWork->snd_id == 0) {
            pWork->snd_id = SndCall(6, 0, &ceiling->pos, 0, 0, NULL);
        }
        ceiling->setAng(0.0f, 0.0f, 0.0f);
        ceiling->setPos(ceiling->pos.x, 3095.0f, ceiling->pos.z);
    }
    cEmDoor* door;
    getRoomEtcDoor(5, &door, 1);
    if (door) {
        door->setCloseLock();
    }
    if (!pWork->em[13].isActive()) {
        pWork->em[13].setEm(0x64, -1, false, true, true);
        pWork->em[13].setNoSuspend(false);
    }
    if (!pWork->em[14].isActive()) {
        pWork->em[14].setEm(0x65, -1, false, true, true);
        pWork->em[14].setNoSuspend(false);
    }
    SceExec(SCE_TASK_ANY, (void*)ceilingTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceEventEnd(0);
    SceExit();
}

/* The ceiling reaches the ground: the end of the player. */
static void crushTask(int start_speed)
{
    cObj* obj = SmdGetObjPtr(OBJ_CEILING);

    if (obj == NULL) {
        SceExit();
    }
    float speed = start_speed + 20.0f;
    Vec cam_pos = { -29467.0f, 3027.0f, -24785.0f };
    Vec cam_target = { -31480.0f, 429.0f, -32174.0f };
    float cam_speed = 50.0f;
    SceEventStart(false);
    obj->setPos(obj->pos.x, 1500.0f, obj->pos.z);
    SndCall(6, 0xC, &obj->pos, 0, 0, NULL);
    for (;;) {
        SceCamMove(&cam_pos, &cam_target, cam_speed);
        speed += 10.0f;
        obj->setPos(obj->pos.x, obj->pos.y - speed, obj->pos.z);
        if (obj->pos.y <= -1500.0f) {
            break;
        }
        SceSleep(1);
    }
    EstSet(obj, -1, NULL, NULL, 1, 8, 1, 0, NULL, NULL);
    SndCall(6, 1, &obj->pos, 0, 0, NULL);
    for (int i = 0; i < 10; i++) {
        SceCamMove(&cam_pos, &cam_target, cam_speed);
        obj->setAng(fRand1_1() * PI / 180.0f * 2.0f, 0.0f, fRand1_1() * PI / 180.0f * 2.0f);
        SceSleep(1);
    }
    obj->setAng(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 60; i++) {
        SceCamMove(&cam_pos, &cam_target, cam_speed);
        SceSleep(1);
    }
    SPF_ON(STOP_FLAG_01);
    SceExit();
}

/* The ceiling comes down until the player has shot the four lamps. */
static void ceilingTask()
{
    cObj* obj = SmdGetObjPtr(OBJ_CEILING);
    int time = 0;

    if (obj == NULL) {
        SceExit();
    }
    float speed = 0.0f;
    u32 step = 0;
    EstSet(NULL, -1, NULL, NULL, 1, 0xB, 1, 6, NULL, NULL);
    for (;;) {
        switch (step) {
        case 0:
            time++;
            obj->setAng(0.0f, fRand1_1() * PI / 180.0f * 0.1f, 0.0f);
            if (time % 10 == 0) {
                EstSet(obj, -1, NULL, NULL, 1, 8, 1, 0, NULL, NULL);
            }
            obj->setPos(obj->pos.x, obj->pos.y + -3190.0f / 3600.0f, obj->pos.z);
            if (obj->pos.y <= 1500.0f) {
                EstSet(obj, -1, NULL, NULL, 1, 8, 1, 0, NULL, NULL);
                time = 0;
                speed = 0.0f;
                step++;
            }
            break;
        case 1:
            time++;
            obj->setAng(0.0f, fRand1_1() * PI / 180.0f * 0.3f, 0.0f);
            if (time % 5 == 0) {
                EstSet(obj, -1, NULL, NULL, 1, 8, 1, 0, NULL, NULL);
            }
            if (time > 30) {
                obj->setAng(0.0f, 0.0f, 0.0f);
                time = 0;
                speed = 0.0f;
                step++;
            }
            break;
        case 2:
            speed += 10.0f;
            obj->setPos(obj->pos.x, obj->pos.y - speed, obj->pos.z);
            if (obj->pos.y <= 1400.0f) {
                time = 0;
                speed = 0.0f;
                step++;
            }
            break;
        case 3:
            time++;
            if (time > 10) {
                time = 0;
                speed = 0.0f;
                step++;
            }
            break;
        case 4:
            speed += 10.0f;
            obj->setPos(obj->pos.x, obj->pos.y - speed, obj->pos.z);
            if (obj->pos.y <= 1100.0f) {
                time = 0;
                step++;
            }
            break;
        case 5:
            time++;
            if (time > 1) {
                time = 0;
                step++;
            }
            break;
        case 6:
            EffectEspDelete(1, 6, NULL, NULL);
            EffectEspgenDelete(1, 6, NULL);
            EffectEfmDelete(1, 6, NULL);
            speed += 10.0f;
            obj->setPos(obj->pos.x, obj->pos.y - speed, obj->pos.z);
            if (obj->pos.y <= 0.0f) {
                DiedemoExec(0x46, 0);
                SceExec(SCE_TASK_ANY, (void*)crushTask, (void*)(int)speed, 4, SCE_PRIORITY_2, NULL);
                SceExit();
            }
            break;
        }
        for (int i = 0; i < LAMP_NUM; i++) {
            cEmHit* lamp = pWork->lamp[lamp_tbl[i].no];
            if (lamp && lamp->ckStatus() == 1) {
                lamp->hp = 0;
                RMF_ON(i + RMF_LAMP_BROKEN_0);
                EffectEspDelete(1, lamp_tbl[i].core_kind, NULL, NULL);
                EffectEspgenDelete(1, lamp_tbl[i].core_kind, NULL);
                EffectEfmDelete(1, lamp_tbl[i].core_kind, NULL);
                if (obj) {
                    EstSet(obj, -1, NULL, NULL, 1, lamp_tbl[i].est_break, 1, 0, NULL, NULL);
                    Vec pos;
                    pos.x = lamp_tbl[i].x;
                    pos.y = lamp_tbl[i].y;
                    pos.z = lamp_tbl[i].z;
                    SndCall(6, 2, &pos, 0, 0, NULL);
                }
            }
        }
        if (RMF_CK(RMF_LAMP_BROKEN_0) && RMF_CK(RMF_LAMP_BROKEN_1) && RMF_CK(RMF_LAMP_BROKEN_2) && RMF_CK(RMF_LAMP_BROKEN_3)) {
            EffectEspDelete(1, 6, NULL, NULL);
            EffectEspgenDelete(1, 6, NULL);
            EffectEfmDelete(1, 6, NULL);
            SceExec(SCE_TASK_ANY, (void*)stopTrap, NULL, 0, SCE_PRIORITY_2, NULL);
            SceExit();
        }
        if (!pWork->em[13].isActive() && !RMF_CK(RMF_EM_66_SET)) {
            pWork->time[13]++;
            if (pWork->time[13] >= 450) {
                RMF_ON(RMF_EM_66_SET);
                pWork->em[15].setEm(0x66, -1, false, true, true);
                pWork->em[15].setNoSuspend(false);
            }
        }
        if (!pWork->em[14].isActive() && !RMF_CK(RMF_EM_67_SET)) {
            pWork->time[14]++;
            if (pWork->time[14] >= 450) {
                RMF_ON(RMF_EM_67_SET);
                pWork->em[16].setEm(0x67, -1, false, true, true);
                pWork->em[16].setNoSuspend(false);
            }
        }
        SceSleep(1);
    }
}

/* All lamps are broken: the ceiling stops and the door opens. */
static void stopTrap()
{
    if (RSF_CK(pG->room_no, RSF_TRAP_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_TRAP_DONE);
    Flg_on(pG->door_flag, 0x59);
    SceEventStart(true);
    SndStop(pWork->snd_id, 0);
    pWork->snd_id = 0;
    SceSetEventCancel(true, (void*)stopTrapEnd, NULL, -1, true);
    CamCtrl.CutCall(6);
    cObj* obj = SmdGetObjPtr(OBJ_CEILING);
    if (obj) {
        obj->setAng(0.0f, 0.0f, 0.0f);
        obj->setPos(obj->pos.x, 2000.0f, obj->pos.z);
        SndCall(6, 1, &obj->pos, 0, 0, NULL);
        for (int i = 0; i < 10; i++) {
            obj->setAng(0.0f, fRand1_1() * PI / 180.0f, 0.0f);
            SceSleep(1);
        }
        obj->setAng(0.0f, 0.0f, 0.0f);
    }
    if (pWork->str_id != 0xFFFFFFFF) {
        SndStrReq(pWork->str_id, 4, 1000, 0);
    }
    pWork->str_id = 0xFFFFFFFF;
    SceSleep(30);
    CamCtrl.CutCall(7);
    obj = SmdGetObjPtr(OBJ_EXIT_DOOR);
    if (obj) {
        EstSet(NULL, -1, NULL, NULL, 1, 0xE, 1, 0, NULL, NULL);
        pWork->snd_id = SndCall(6, 0xA, &obj->pos, 0, 0, NULL);
        for (int i = 0; i < 60; i++) {
            obj->setPos(LERP(-31648.0f, -29766.0f, i, 60), obj->pos.y, obj->pos.z);
            SceSleep(1);
        }
    }
    SceSleep(10);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    pWork->snd_id = 0;
    stopTrapEnd();
}

static void stopTrapEnd()
{
    cObj* ceiling = SmdGetObjPtr(OBJ_CEILING);
    if (ceiling) {
        ceiling->setAng(0.0f, 0.0f, 0.0f);
    }
    if (pWork->str_id != 0xFFFFFFFF) {
        SndStrReq(pWork->str_id, 8, 0, 0);
    }
    if (pWork->snd_id) {
        SndStop(pWork->snd_id, 0);
        pWork->snd_id = 0;
    }
    SceAtSetEnable(6, false);
    SceAtSetEnable(4, false);
    SmdSetTrans(OBJ_EXIT_DOOR, 0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The music of a fight, as long as an enemy knows where the player is */
static void bgmTask()
{
    int on = 0;

    for (;;) {
        if (RMF_CK(RMF_BGM_STOP)) {
            SceExit();
        }
        if (SceCkFindPL(NULL) == true) {
            if (on == 0) {
                SndRoomStrStart(1, 0, true);
                on = 1;
            }
        } else if (on == 1) {
            SndRoomStrStop(3);
            on = 0;
        }
        SceSleep(1);
    }
}
