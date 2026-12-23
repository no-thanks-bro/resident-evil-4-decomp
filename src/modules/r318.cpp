/* Room 318: the passage with the laser beams. */
#include "new.h"
#include "noname.h"
#include "flag_rsf.h"
#include "act_btn.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em_atck.h"
#include "esp.h"
#include "esp01.h"
#include "esp_sub.h"
#include "est.h"
#include "event.h"
#include "global.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "obj02.h"
#include "pad.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2snd.h"
#include "quake.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "st3.h"

/* What the game remembers of this room. */
enum R318_SAVE_FLAG {
    RSF_CLEARED = 0,                 /* all beams are behind him */
    RSF_TALK_DONE = 1,
};

/* What holds until the player leaves. */
enum R318_ROOM_FLAG {
    RMF_START_DONE = 0,
    RMF_DOORS_LOCKED = 1,
    RMF_LASER0_STARTED = 2,
    RMF_LASER1_STARTED = 3,
    RMF_LASER2_STARTED = 4,
    RMF_LASER3_STARTED = 5,
    RMF_SWITCH_DONE = 7,
    RMF_LASER_END = 12,
    RMF_LASER_MET = 13,              /* he was hit, or he has jumped */
    RMF_LASER_DRAWN = 14,
    RMF_ESCAPE_TIME = 15,            /* the time for the buttons runs */
    RMF_LASER0_GONE = 19,
    RMF_LASER1_GONE = 20,
    RMF_LASER2_GONE = 21,
    RMF_LASER3_GONE = 22,
    RMF_LASER4_GONE = 23,
    RMF_LAST_LASER_STARTED = 25,
    RMF_LASER_SHOWN = 26,            /* the first beams are there */
    RMF_AT_DOOR0 = 64,               /* the areas of the room set these three */
    RMF_AT_DOOR1 = 65,
    RMF_AT_DOOR2 = 66,
};

#define R318_DOOR_MAX 4
#define R318_LASER_MAX 15

/* A file of the room */
#define ROOM_FILE(no) ((void*)DataAdr(pG->room_data, no))

/* The two buttons of an escape, pressed together */
#define KEY_ESCAPE_A 0x400000
#define KEY_ESCAPE_B 0x800000
#define IS_ESCAPE_KEY()                                                                                                                 \
    (((Key.trg & KEY_ESCAPE_A) && (Key.on & KEY_ESCAPE_B)) || ((Key.on & KEY_ESCAPE_A) && (Key.trg & KEY_ESCAPE_B)))

/* A sliding door of two halves */
struct R318_DOOR {
    cObj* obj[2];                    /* 0x00 */
    float close_z[2];                /* 0x08: where they stand when it is closed */
    u8 is_open;                      /* 0x10: where it goes to */
    u8 is_opened;                    /* 0x11: where it stands */
    cSat* sat[2];                    /* 0x14 */
    cSat* eat[2];                    /* 0x1C */
};

struct R318_WORK {
    R318_DOOR door[R318_DOOR_MAX];   /* 0x00 */
    cObjScr* laser[R318_LASER_MAX];  /* 0x90 */
    Vec pl_pos;                      /* 0xD0: where the player stood before a scene */
    Vec pl_ang;                      /* 0xE0 */
    int field_0xf0;                  /* 0xF0 */
    int next_wait;                   /* 0xF4: until the second beams come */
    int escape_time;                 /* 0xF8: how long he has for the buttons */
    int escape_count;                /* 0xFC: how long he has been in the escape */
    u32 str;                         /* 0x100 */
    u32 laser_se;                    /* 0x104 */
    SCE_TASK* laser_task;            /* 0x108 */
};

static R318_WORK* pWork;

/* The lift: down from room 31a, and up to it */
static ElevatorParam elevator_arrive = {
    0, 3, { 0 }, { 0.0f, 0.0f, 0.0f }, { 27850.0f, 826.0f, 4380.0f }, { 0.0f, -1.48f, 0.0f }, 2, 2, { 0 }, 1, { 0 },
    { 3085.0f, 0.0f, -100.0f }, { 0.0f, 1.35f, 0.0f }, 0x31A
};
static ElevatorParam elevator_leave = {
    1, 3, { 0 }, { 0.0f, 0.0f, 0.0f }, { 27850.0f, 826.0f, 4380.0f }, { 0.0f, -1.48f, 0.0f }, 2, 0, { 0 }, 1, { 0 },
    { 3085.0f, 0.0f, -100.0f }, { 0.0f, 1.35f, 0.0f }, 0x31A
};

static void talkTask();
static void talkEnd();
void R318LaserCallBackFunc(cObjScr* obj);
static void setBeam(Vec from, Vec to, u8 r, u8 g, u8 b, u8 a, float len);
static void doorTask(int no);
static void initDoor(int no, int obj_no1, int obj_no0);
static void closeDoor(int no);
static void moveDoor(int no, int flag, int obj_no1, int obj_no0);
static void clearTask();
static void switchTask();
static void switchEnd();
static void startTask();
static void startEnd();
static void laserCtrlTask();
static void setLaserEffect(int num, int est, int core);
static void laserTask(int no);
static void stopLaser(int no);
static void escapeMove2(cPlayer* pl);
static void escapeMove3(cPlayer* pl);
static void escapeMove4(cPlayer* pl);
static void dieMove(cPlayer* pl);

inline void deleteEffect(u16 id, u8 core)
{
    EffectEspDelete(id, core, NULL, NULL);
    EffectEspgenDelete(id, core, NULL);
    EffectEfmDelete(id, core, NULL);
}

/* The scenes are made for a player who stands at 0. */
inline void savePlPos()
{
    pWork->pl_pos = pPL->pos;
    pWork->pl_ang = pPL->ang;
}

inline void clearPlPos()
{
    pPL->pos.x = 0.0f;
    pPL->pos.y = 0.0f;
    pPL->pos.z = 0.0f;
    pPL->ang.x = 0.0f;
    pPL->ang.y = 0.0f;
    pPL->ang.z = 0.0f;
}

inline void execLaser(int no)
{
    if (pWork->laser_task) {
        SceKill(pWork->laser_task);
        pWork->laser_task = NULL;
    }
    pWork->laser_task = SceExec(SCE_TASK_ANY, (void*)laserTask, (void*)no, 0, SCE_PRIORITY_2, NULL);
}

/* A beam has hit him. */
#define HIT_LASER()                                                                                                                     \
    RMF_ON(RMF_LASER_MET);                                                                                                              \
    VibSetData(DataAdr(pG->core_data, 7), 7, 1);                                                                                       \
    QuakeExec(0, 0, 5, 22.0f, 2);                                                                                                       \
    SetPlDamage(NULL, dieMove)

void R318Init()
{
    pWork = (R318_WORK*)mem_calloc(sizeof(R318_WORK), NULL, 0, true, 13, 16);
    SceAtSetEnable(10, false);
    SceAtSetEnable(11, false);
    SceAtSetEnable(15, false);
    if (!RSF_CK(pG->room_no, RSF_CLEARED)) {
        SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)startTask, NULL, 1);
        SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)switchTask, NULL, 1);
    }
    SceExec(SCE_TASK_ANY, (void*)doorTask, (void*)0, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)doorTask, (void*)1, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)doorTask, (void*)2, 0, SCE_PRIORITY_2, NULL);
    SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)SceElevator, &elevator_leave, 1);
    SceAtSetActColor(1, SCEAT_ACT_COL_GREEN);
    if (pG->room_no_old == 0x31A) {
        SceExec(SCE_TASK_ANY, (void*)SceElevator, &elevator_arrive, 0, SCE_PRIORITY_2, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_TALK_DONE)) {
        SceAtDataSet_exec(14, SCE_LEVEL_ANY, 0, (void*)talkTask, NULL, 1);
    }
    EstSet(NULL, -1, NULL, NULL, 1, 8, 0x2001, 5, NULL, NULL);

    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };

    for (int i = 0; i < R318_LASER_MAX; i++) {
        pWork->laser[i] = (cObjScr*)SetObjSmd(DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34), pos, ang, 0x10, true);
        cObjScr* obj = pWork->laser[i];
        if (obj) {
            obj->SetCallBack(R318LaserCallBackFunc);
            obj->be_flag |= BE_NO_CLIP;
            obj->setTrans(false);
            obj->light_info.flag = 4;
        }
    }
    pWork->str = 0xFFFFFFFF;
    pWork->laser_se = 0;
    pWork->laser_task = NULL;
}

void R318Main()
{
}

static void talkTask()
{
    cPlayer* pl = pPL;

    SceEventStart(false);
    pWork->str = SndStrReq(1, 0xEB, 0x80000003, 0, 0, 0.0f);
    savePlPos();
    SceSetEventCancel(true, (void*)talkEnd, NULL, -1, true);
    clearPlPos();
    pPL->atari_info.off();
    pPL->beginEvent(0);
    pPL->setNoSuspend(1);
    pl->wep->setTrans(false, 1);
    MotionSetCore(pPL, &pPL->motion, ROOM_FILE(135), NULL, 0, 0x201, 0);
    MotionMove(pPL, NULL);
    while (!MotionGetState(pPL)) {
        SceSleep(1);
    }
    SceMesCamSndSet(3, -1, -1, UP_CUT_ATTR_CAMERA_STAYS);
    pWork->str = SndStrPlayBlock(1, 0xEC, 0.0f);
    MotionSetCore(pPL, &pPL->motion, ROOM_FILE(136), NULL, 0, 0x201, 0);
    MotionMove(pPL, NULL);
    while (!MotionGetState(pPL)) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    talkEnd();
}

static void talkEnd()
{
    cPlayer* pl = pPL;

    pPL->pos.x = 19760.0f;
    pPL->pos.y = 448.0f;
    pPL->pos.z = 4375.0f;
    pPL->ang.x = 0.0f;
    pPL->ang.y = -1.57f;
    pPL->ang.z = 0.0f;
    MotionClear(pl, 0);
    pPL->setNoSuspend(0);
    pPL->endEvent(0);
    pPL->atari_info.on();
    pl->wep->setTrans(true, 0);
    SndStrReq(pWork->str, 8, 0, 0);
    SceEventEnd(0);
    SceExit();
}

/* Called when a laser is drawn: its beam goes from one end of the model to the other. */
void R318LaserCallBackFunc(cObjScr* obj)
{
    if (RMF_CK(RMF_LASER_DRAWN) && obj->isTrans() == true) {
        cParts* end[2];

        end[0] = GetPartsAddr(obj->parts, 2);
        end[1] = GetPartsAddr(obj->parts, 4);
        Vec from = end[0]->world;
        Vec to = end[1]->world;
        setBeam(from, to, 255, 255, 255, 255, 192000.0f);
    }
}

/* The beam: three sprites */
static void setBeam(Vec from, Vec to, u8 r, u8 g, u8 b, u8 a, float len)
{
    Vec speed;
    cEsp* esp;

    for (u32 i = 0; i < 3; i++) {
        if (EspEstSetSelect(1, 10, i, &esp, 1)) {
            ((cEsp01*)esp)->work.pos = from;
            esp->pos = from;
            PSVECSubtract(&to, &from, &speed);
            esp->speed = speed;
            esp->r = r * esp->r;
            esp->g = g * esp->g;
            esp->b = b * esp->b;
            esp->a = a * esp->a;
            esp->r *= 1.0f / 255.0f;
            esp->g *= 1.0f / 255.0f;
            esp->b *= 1.0f / 255.0f;
            esp->a *= 1.0f / 255.0f;
            esp->flag2 |= 0x40;
        }
    }
}

static void doorTask(int no)
{
    if (no == 0) {
        moveDoor(0, RMF_AT_DOOR0, 12, 13);
    }
    if (no == 1) {
        moveDoor(1, RMF_AT_DOOR1, 14, 15);
    }
    if (no == 2) {
        moveDoor(2, RMF_AT_DOOR2, 17, 16);
    }
    SceExit();
}

static void initDoor(int no, int obj_no1, int obj_no0)
{
    R318_DOOR* door = &pWork->door[no];
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };

    door->obj[0] = SmdGetObjPtr(obj_no0);
    door->obj[1] = SmdGetObjPtr(obj_no1);
    if (door->obj[0] && door->obj[1]) {
        door->obj[0]->setMove(true);
        door->obj[1]->setMove(true);
        door->close_z[0] = door->obj[0]->pos.z;
        door->close_z[1] = door->obj[1]->pos.z;

        Vec vtx0[4] = {
            { -100.0f, 0.0f, 0.0f }, { 100.0f, 0.0f, 0.0f }, { 100.0f, 0.0f, 1500.0f }, { -100.0f, 0.0f, 1500.0f }
        };
        Vec vtx1[4] = {
            { -100.0f, 0.0f, -1500.0f }, { 100.0f, 0.0f, -1500.0f }, { 100.0f, 0.0f, 0.0f }, { -100.0f, 0.0f, 0.0f }
        };

        float height = 3000.0f;

        pos.x = door->obj[0]->pos.x;
        pos.y = door->obj[0]->pos.y;
        pos.z = door->obj[0]->pos.z;
        door->sat[0] = SatMgr.create(&pos, &ang, vtx0, height, 0x40, 0);
        door->sat[1] = SatMgr.create(&pos, &ang, vtx1, height, 0x40, 0);
        door->eat[0] = EatMgr.create(&pos, &ang, vtx0, height, 0x40, 0);
        door->eat[1] = EatMgr.create(&pos, &ang, vtx1, height, 0x40, 0);
    }
}

inline void setDoorSat(R318_DOOR* door)
{
    if (door->sat[0]) {
        door->sat[0]->setCoord(door->obj[0]->pos, door->obj[0]->ang);
    }
    if (door->sat[1]) {
        door->sat[1]->setCoord(door->obj[1]->pos, door->obj[1]->ang);
    }
    if (door->eat[0]) {
        door->eat[0]->setCoord(door->obj[0]->pos, door->obj[0]->ang);
    }
    if (door->eat[1]) {
        door->eat[1]->setCoord(door->obj[1]->pos, door->obj[1]->ang);
    }
}

static void closeDoor(int no)
{
    R318_DOOR* door = &pWork->door[no];

    if (door->obj[0] && door->obj[1]) {
        door->is_open = 0;
        door->is_opened = 0;
        door->obj[0]->setPos(door->obj[0]->pos.x, door->obj[0]->pos.y, door->close_z[0]);
        door->obj[1]->setPos(door->obj[1]->pos.x, door->obj[1]->pos.y, door->close_z[1]);
        setDoorSat(door);
    }
}

/* Opens the door while its flag is on, that is while somebody stands in front of it. */
static void moveDoor(int no, int flag, int obj_no1, int obj_no0)
{
    R318_DOOR* door = &pWork->door[no];

    initDoor(no, obj_no1, obj_no0);
    closeDoor(no);
    if (door->obj[0] && door->obj[1]) {
        for (;;) {
            SceSleep(1);
            if (RMF_CK(RMF_DOORS_LOCKED)) {
                continue;
            }
            if (RMF_CK(flag)) {
                if (door->is_open == 0) {
                    door->is_opened = 0;
                    door->is_open = 1;
                    SndCall(6, 4, &door->obj[0]->pos, 0, 0, NULL);
                }
                if (door->is_opened == 1) {
                    continue;
                }
                door->obj[0]->pos.z += 100.0f;
                door->obj[1]->pos.z -= 100.0f;
                if (door->obj[0]->pos.z >= door->close_z[0] + 1700.0f) {
                    door->obj[0]->pos.z = door->close_z[0] + 1700.0f;
                    door->obj[1]->pos.z = door->close_z[1] - 1700.0f;
                    door->is_opened = 1;
                }
            } else {
                if (door->is_open == 1) {
                    door->is_opened = 1;
                    door->is_open = 0;
                    SndCall(6, 4, &door->obj[0]->pos, 0, 0, NULL);
                }
                if (door->is_opened == 0) {
                    continue;
                }
                door->obj[0]->pos.z -= 100.0f;
                door->obj[1]->pos.z += 100.0f;
                if (door->obj[0]->pos.z <= door->close_z[0]) {
                    door->obj[0]->pos.z = door->close_z[0];
                    door->obj[1]->pos.z = door->close_z[1];
                    door->is_opened = 0;
                }
            }
            door->obj[0]->setPos(door->obj[0]->pos.x, door->obj[0]->pos.y, door->obj[0]->pos.z);
            door->obj[1]->setPos(door->obj[1]->pos.x, door->obj[1]->pos.y, door->obj[1]->pos.z);
            setDoorSat(door);
        }
    }
}

/* All beams are behind him: the way on opens. */
static void clearTask()
{
    if (RSF_CK(pG->room_no, RSF_CLEARED)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_CLEARED);
    SceEventStart(false);
    CamCtrl.CutCall(4);
    for (int i = 0; i < 30; i++) {
        SceSleep(1);
    }
    deleteEffect(0x2001, 5);
    EstSet(NULL, -1, NULL, NULL, 1, 8, 0x2001, 5, NULL, NULL);
    SndCall(6, 7, &pPL->pos, 0, 0, NULL);
    SndCall(6, 8, NULL, 0, 0, NULL);
    SceMesSet(1, 0x20, 1, 100, mesBottom());
    Flg_on(pG->door_flag, 120);
    Flg_on(pG->door_flag, 121);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    RMF_OFF(RMF_DOORS_LOCKED);
    SceAtSetEnable(15, false);
    SceAtSetEnable(9, false);
    SceAtSetEnable(10, false);
    SceAtSetEnable(11, false);
    SceEventEnd(0);
    SceExit();
}

/* The switch at the end of the passage: the last beams come. */
static void switchTask()
{
    cObjScr* obj;

    SndCall(6, 6, &pPL->pos, 0, 0, NULL);
    if (RMF_CK(RMF_SWITCH_DONE)) {
        if (RMF_CK(RMF_LAST_LASER_STARTED)) {
            SceExit();
        }
        RMF_ON(RMF_LAST_LASER_STARTED);

        void* mot[R318_LASER_MAX] = {
            ROOM_FILE(66), ROOM_FILE(67), ROOM_FILE(68), ROOM_FILE(69), ROOM_FILE(70), ROOM_FILE(71), ROOM_FILE(72), ROOM_FILE(73),
            ROOM_FILE(74), ROOM_FILE(75), ROOM_FILE(76), ROOM_FILE(77), ROOM_FILE(78), ROOM_FILE(79), ROOM_FILE(80)
        };
        int num = R318_LASER_MAX;

        for (int i = 0; i < num; i++) {
            obj = pWork->laser[i];
            if (obj) {
                MotionSetCore(obj, &obj->motion, mot[i], NULL, 0, 0, FcvGetMaxFrame(mot[i]) - 20);
            }
        }
        SceExit();
    }
    if (!RMF_CK(RMF_SWITCH_DONE)) {
        RMF_ON(RMF_SWITCH_DONE);
        SceUpCut(2, 4, -1, UP_CUT_ATTR_CAMERA_STAYS);
        CamCtrl.Comeback(0);

        void* pl_mot = ROOM_FILE(97);
        void* mot[R318_LASER_MAX] = {
            ROOM_FILE(82), ROOM_FILE(83), ROOM_FILE(84), ROOM_FILE(85), ROOM_FILE(86), ROOM_FILE(87), ROOM_FILE(88), ROOM_FILE(89),
            ROOM_FILE(90), ROOM_FILE(91), ROOM_FILE(92), ROOM_FILE(93), ROOM_FILE(94), ROOM_FILE(95), ROOM_FILE(96)
        };
        int num = R318_LASER_MAX;

        savePlPos();
        clearPlPos();
        pPL->atari_info.off();
        pPL->beginEvent(0);
        pPL->setNoSuspend(1);
        MotionSetCore(pPL, &pPL->motion, pl_mot, NULL, 0, 0x201, 0);
        EstSet(pPL, -1, NULL, NULL, 1, 12, 0x2001, 6, NULL, NULL);
        MotionMove(pPL, NULL);
        for (int i = 0; i < num; i++) {
            obj = pWork->laser[i];
            if (obj) {
                MotionSetCore(obj, &obj->motion, mot[i], NULL, 0, 0, 0);
                obj->setTrans(true);
            }
        }
        deleteEffect(1, 4);
        setLaserEffect(num, 0, 2);
        SndCall(6, 3, NULL, 0, 0, NULL);
        pWork->field_0xf0 = 0;
        while (!MotionGetState(pPL)) {
            pPL->dmg_info.time = 5;
            SceSleep(1);
        }
        SceSetEventCancel(false, NULL, NULL, -1, true);
        switchEnd();
    }
    SceExit();
}

static void switchEnd()
{
    pPL->atari_info.on();
    pPL->setNoSuspend(0);
    pPL->endEvent(0);
    pPL->pos.x = pWork->pl_pos.x;
    pPL->pos.y = pWork->pl_pos.y;
    pPL->pos.z = pWork->pl_pos.z;
    pPL->ang.x = pWork->pl_ang.x;
    pPL->ang.y = pWork->pl_ang.y;
    pPL->ang.z = pWork->pl_ang.z;
    deleteEffect(0x2001, 6);
    pPL->setAng(0.0f, -1.5707964f, 0.0f);
    execLaser(4);
    SceExit();
}

/* He comes in: the door closes behind him and the first beams appear. */
static void startTask()
{
    if (RMF_CK(RMF_START_DONE)) {
        SceExit();
    }
    RMF_ON(RMF_START_DONE);
    RMF_ON(RMF_DOORS_LOCKED);
    Flg_off(pG->door_flag, 120);
    SceAtSetEnable(8, false);
    RMF_OFF(RMF_LASER_SHOWN);
    SceEventStart(false);
    SceSetEventCancel(true, (void*)startEnd, NULL, -1, true);
    pPL->beginEvent(0);
    pPL->setNoSuspend(1);
    pPL->setPos(-17700.0f, -1.0f, 4428.0f);
    pPL->setAng(0.0f, 1.57f, 0.0f);
    CamCtrl.CutCall(3);

    R318_DOOR* door = &pWork->door[0];

    if (!door->obj[0]) {
        SceExit();
    }
    if (!door->obj[1]) {
        SceExit();
    }
    for (;;) {
        door->obj[0]->pos.z -= 100.0f;
        door->obj[1]->pos.z += 100.0f;
        if (door->obj[0]->pos.z <= door->close_z[0]) {
            door->obj[0]->pos.z = door->close_z[0];
            door->obj[1]->pos.z = door->close_z[1];
            break;
        }
        SceSleep(1);
    }
    closeDoor(0);
    deleteEffect(0x2001, 5);
    EstSet(NULL, -1, NULL, NULL, 1, 9, 0x2001, 5, NULL, NULL);

    void* mot[3] = { ROOM_FILE(132), ROOM_FILE(133), ROOM_FILE(134) };
    int num = 3;

    for (int i = 0; i < num; i++) {
        cObjScr* obj = pWork->laser[i];

        if (obj) {
            MotionSetCore(obj, &obj->motion, mot[i], NULL, 0, 0, 0);
            obj->setTrans(true);
        }
    }
    RMF_ON(RMF_LASER_SHOWN);
    setLaserEffect(num, 0, 2);
    SndCall(6, 3, NULL, 0, 0, NULL);

    cObjScr* laser = pWork->laser[0];

    if (laser) {
        while (!MotionGetState(laser)) {
            SceSleep(1);
        }
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    startEnd();
}

/* Also when the scene is skipped: then the beams have not been started yet. */
static void startEnd()
{
    SceExec(SCE_TASK_ANY, (void*)laserCtrlTask, NULL, 0, SCE_PRIORITY_2, NULL);
    closeDoor(0);
    deleteEffect(0x2001, 2);
    if (!RMF_CK(RMF_LASER_SHOWN)) {
        /* not used */
        void* mot[3] = { ROOM_FILE(132), ROOM_FILE(133), ROOM_FILE(134) };

        RMF_ON(RMF_LASER_SHOWN);
        setLaserEffect(3, 0, 2);
        SndCall(6, 3, NULL, 0, 0, NULL);
    }
    deleteEffect(0x2001, 5);
    EstSet(NULL, -1, NULL, NULL, 1, 9, 0x2001, 5, NULL, NULL);
    SceAtSetEnable(10, true);
    SceAtSetEnable(11, true);
    pPL->setNoSuspend(0);
    pPL->endEvent(0);
    SceEventEnd(0);
    SceExit();
}

/* Starts the beams of a stretch when he gets there. */
static void laserCtrlTask()
{
    while (!RSF_CK(pG->room_no, RSF_CLEARED)) {
        if (Flg_ck(pG->loop_flag, 3) && !RMF_CK(RMF_LASER0_STARTED)) {
            RMF_ON(RMF_LASER0_STARTED);
            execLaser(0);
        }
        if (Flg_ck(pG->loop_flag, 4) && !RMF_CK(RMF_LASER1_STARTED)) {
            RMF_ON(RMF_LASER1_STARTED);
            stopLaser(0);
            execLaser(1);
        }
        if (Flg_ck(pG->loop_flag, 5) && !RMF_CK(RMF_LASER2_STARTED)) {
            RMF_ON(RMF_LASER2_STARTED);
            stopLaser(1);
            execLaser(2);
        }
        if (Flg_ck(pG->loop_flag, 6) && RMF_CK(RMF_LASER2_GONE) && !RMF_CK(RMF_LASER3_STARTED)) {
            RMF_ON(RMF_LASER3_STARTED);
            execLaser(3);
        }
        SceSleep(1);
    }
    SceExit();
}

static void setLaserEffect(int num, int est, int core)
{
    for (int i = 0; i < num; i++) {
        cObjScr* obj = pWork->laser[i];

        if (obj) {
            if (est == 0) {
                RMF_ON(RMF_LASER_DRAWN);
            }
            if (est == 2) {
                pWork->laser_se = SndCall(6, 12, &obj->pos, 0, 0, NULL);
            }
            EstSet(obj, -1, NULL, NULL, 1, est, 1, core, NULL, NULL);
        }
    }
}

/* The beams of one stretch */
static void laserTask(int no)
{
    cObjScr* obj;
    Vec hit_pos;
    Vec hit_nml;
    void* start_mot1[5] = { ROOM_FILE(127), ROOM_FILE(128), ROOM_FILE(129), ROOM_FILE(130), ROOM_FILE(131) };
    int start_num0 = 0;
    int start_num1 = 5;
    /* Only the second stretch has beams that appear first; the other places are filled with the table itself. */
    void* start_mot[5] = { start_mot1, start_mot1, start_mot, start_mot, start_mot };
    int start_num[5] = { start_num0, start_num1, start_num0, start_num0, start_num0 };
    void* mot0[3] = { ROOM_FILE(98), ROOM_FILE(99), ROOM_FILE(100) };
    void* mot1[5] = { ROOM_FILE(35), ROOM_FILE(36), ROOM_FILE(37), ROOM_FILE(38), ROOM_FILE(39) };
    void* mot2[5] = { ROOM_FILE(40), ROOM_FILE(41), ROOM_FILE(42), ROOM_FILE(43), ROOM_FILE(44) };
    void* mot3[8] = {
        ROOM_FILE(101), ROOM_FILE(102), ROOM_FILE(103), ROOM_FILE(104), ROOM_FILE(105), ROOM_FILE(106), ROOM_FILE(107), ROOM_FILE(108)
    };
    void* mot4[R318_LASER_MAX] = {
        ROOM_FILE(66), ROOM_FILE(67), ROOM_FILE(68), ROOM_FILE(69), ROOM_FILE(70), ROOM_FILE(71), ROOM_FILE(72), ROOM_FILE(73),
        ROOM_FILE(74), ROOM_FILE(75), ROOM_FILE(76), ROOM_FILE(77), ROOM_FILE(78), ROOM_FILE(79), ROOM_FILE(80)
    };
    int num0 = 3;
    int num1 = 5;
    int num2 = 5;
    int num3 = 8;
    int num4 = R318_LASER_MAX;
    void* laser_mot[5] = { mot0, mot1, mot2, mot3, mot4 };
    int laser_num[5] = { num0, num1, num2, num3, num4 };
    float escape_range[5] = { 2000.0f, 2000.0f, 4000.0f, 1700.0f, 8000.0f };
    float hit_range[5] = { 100.0f, 100.0f, 100.0f, 2500.0f, 1000.0f };
    void** s_mot = (void**)start_mot[no];
    int s_num = start_num[no];
    void** l_mot = (void**)laser_mot[no];
    int l_num = laser_num[no];
    int is_start;
    int is_effect;
    int type;
    int mot_flag;

    RMF_OFF(RMF_LASER_END);
    RMF_OFF(RMF_LASER_MET);
    RMF_OFF(RMF_ESCAPE_TIME);
    pWork->next_wait = 0;
    pWork->field_0xf0 = 0;
    pWork->escape_time = 0;
    switch (no) {
    case 0:
        is_start = 0;
        is_effect = 0;
        type = 2;
        mot_flag = 4;
        break;
    case 1:
        is_start = 1;
        is_effect = 1;
        type = 2;
        mot_flag = 4;
        break;
    case 3:
        is_start = 0;
        is_effect = 1;
        type = 1;
        mot_flag = 0;
        break;
    case 4:
        is_start = 0;
        is_effect = 0;
        type = 0;
        mot_flag = 0;
        pWork->field_0xf0 = 0x100;
        break;
    case 2:
        is_start = 0;
        is_effect = 1;
        type = 0;
        mot_flag = 0;
        break;
    default:
        is_start = 0;
        is_effect = 1;
        type = 0;
        mot_flag = 0;
        break;
    }

    int est = 0;

    if (is_effect == 1) {
        int core = 2;

        if (no == 3) {
            est = 2;
            core = 4;
        } else {
            SndCall(6, 3, NULL, 0, 0, NULL);
        }
        deleteEffect(1, 4);
        setLaserEffect(l_num, est, core);
    }
    if (is_start == 1) {
        for (int i = 0; i < s_num; i++) {
            obj = pWork->laser[i];

            if (obj) {
                MotionSetCore(obj, &obj->motion, s_mot[i], NULL, 0, mot_flag, 0);
                obj->setTrans(true);
            }
        }
        obj = pWork->laser[0];
        while (!MotionGetState(obj)) {
            SceSleep(1);
        }
    }
    for (int i = 0; i < l_num; i++) {
        obj = pWork->laser[i];
        if (obj) {
            MotionSetCore(obj, &obj->motion, l_mot[i], NULL, 0, mot_flag, 0);
            obj->setTrans(true);
        }
    }
    SceSleep(1);
    while (!RMF_CK(RMF_LASER_END)) {
        if (!RMF_CK(RMF_LASER_MET)) {
            /* Beams that he walks past */
            if (type == 2) {
                for (int i = 0; i < l_num; i++) {
                    obj = pWork->laser[i];

                    if (obj) {
                        cParts* from = obj->getPartsPtr(2);
                        cParts* to = obj->getPartsPtr(4);

                        if (from && to && EmAtkLineHitCk(&from->world, &to->world, &hit_pos, &hit_nml, NULL)) {
                            HIT_LASER();
                        }
                    }
                }
            }
            /* Beams that stop in front of him, and come on when he waits too long */
            if (type == 1) {
                obj = pWork->laser[0];

                if (obj) {
                    cParts* parts = obj->getPartsPtr(2);

                    if (parts) {
                        if (fabsf(parts->world.x - pPL->pos.x) <= escape_range[no]) {
                            if (!RMF_CK(RMF_ESCAPE_TIME)) {
                                pWork->escape_time = 60;
                                if (pG->rank < 4) {
                                    pWork->escape_time = 90;
                                }
                                if (pG->rank >= 4 && pG->rank <= 6) {
                                    pWork->escape_time = 80;
                                }
                                if (pG->rank >= 7 && pG->rank <= 9) {
                                    pWork->escape_time = 70;
                                }
                                if (pG->rank >= 10) {
                                    pWork->escape_time = 60;
                                }
                                RMF_ON(RMF_ESCAPE_TIME);
                            }
                            ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_5, NULL, NULL, 2, ActionButton::BTN_L_R, ACTION_FUNC_TYPE_TASK, NULL);
                            if (IS_ESCAPE_KEY()) {
                                RMF_ON(RMF_LASER_MET);
                                SetPlDamage(NULL, escapeMove3);
                            }
                        }
                        if (RMF_CK(RMF_ESCAPE_TIME)) {
                            pWork->escape_time--;
                            if (pWork->escape_time <= 0 || fabsf(parts->world.x - pPL->pos.x) >= escape_range[no]) {
                                if (pWork->laser_se) {
                                    SndStop(pWork->laser_se, 0);
                                    pWork->laser_se = 0;
                                }
                                deleteEffect(1, 4);
                                setLaserEffect(l_num, 0, 2);
                                SndCall(6, 3, NULL, 0, 0, NULL);
                                HIT_LASER();
                            }
                        }
                    }
                }
            }
            /* Beams that come towards him */
            if (type == 0) {
                obj = pWork->laser[0];

                if (obj) {
                    cParts* parts = obj->getPartsPtr(2);

                    if (parts) {
                        float range = escape_range[no];

                        if (pG->rank < 4) {
                            range *= 1.6f;
                        }
                        if (pG->rank >= 4 && pG->rank <= 6) {
                            range *= 1.4f;
                        }
                        if (pG->rank >= 7 && pG->rank <= 9) {
                            range *= 1.2f;
                        }
                        if (fabsf(parts->world.x - pPL->pos.x) <= range) {
                            ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_5, NULL, NULL, 2, ActionButton::BTN_L_R, ACTION_FUNC_TYPE_TASK, NULL);
                            if (IS_ESCAPE_KEY()) {
                                RMF_ON(RMF_LASER_MET);
                                switch (no) {
                                case 2:
                                    SetPlDamage(NULL, escapeMove2);
                                    break;
                                case 4:
                                    SetPlDamage(NULL, escapeMove4);
                                    break;
                                }
                            }
                        }
                        if (fabsf(parts->world.x - pPL->pos.x) <= hit_range[no]) {
                            HIT_LASER();
                        } else if (no == 2) {
                            if (parts->world.x < pPL->pos.x) {
                                HIT_LASER();
                            }
                        }
                    }
                    if (no != 4 && MotionGetState(obj)) {
                        RMF_ON(RMF_LASER_END);
                        stopLaser(no);
                    }
                }
            }
        }
        SceSleep(1);
    }
    pWork->laser_task = NULL;
    SceExit();
}

/* The beams of a stretch go out. */
static void stopLaser(int no)
{
    for (int i = 0; i < R318_LASER_MAX; i++) {
        cObjScr* obj = pWork->laser[i];

        if (obj) {
            obj->setTrans(false);
            if (no != 4) {
                cParts* end[2];
                Vec from_ang;
                Vec to_ang;

                end[0] = GetPartsAddr(obj->parts, 2);
                end[1] = GetPartsAddr(obj->parts, 4);
                Matrix2AxisAngle(end[0]->mat, from_ang);
                Matrix2AxisAngle(end[1]->mat, to_ang);
                if (end[0]->world.x != 0.0f) {
                    EstSet(NULL, -1, &end[0]->world, &from_ang, 1, 6, 0x801, 0, NULL, NULL);
                    EstSet(NULL, -1, &end[1]->world, &to_ang, 1, 7, 0x801, 0, NULL, NULL);
                }
            }
        }
    }
    switch (no) {
    case 0:
        RMF_ON(RMF_LASER0_GONE);
        break;
    case 1:
        RMF_ON(RMF_LASER1_GONE);
        break;
    case 2:
        RMF_ON(RMF_LASER2_GONE);
        break;
    case 3:
        RMF_ON(RMF_LASER3_GONE);
        break;
    case 4:
        RMF_ON(RMF_LASER4_GONE);
        break;
    }
    deleteEffect(1, 2);
    RMF_OFF(RMF_LASER_DRAWN);
    RMF_ON(RMF_LASER_END);
    if (no == 4) {
        SceExec(SCE_TASK_ANY, (void*)clearTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
}

inline void endEscape(int no)
{
    RMF_ON(RMF_LASER_END);
    stopLaser(no);
    pPL->atari_info.on();
    SPF_OFF(STOP_FLAG_00);
    deleteEffect(0x2001, 6);
    EndPlDamage();
}

/* His ways through the beams */
static void escapeMove2(cPlayer* pl)
{
    void* pl_mot = ROOM_FILE(50);
    void* mot[5] = { ROOM_FILE(45), ROOM_FILE(46), ROOM_FILE(47), ROOM_FILE(48), ROOM_FILE(49) };
    int num = 5;

    switch (pl->r_no[2]) {
    case 0:
        savePlPos();
        clearPlPos();
        pPL->atari_info.off();
        KeyStop(0x540EFCF1000);
        MotionSetCore(pl, &pl->motion, pl_mot, NULL, 0, 0x201, 0);
        EstSet(pPL, -1, NULL, NULL, 1, 11, 0x2001, 6, NULL, NULL);
        pWork->str = SndStrPlayBlock(1, 0xC3, 0.0f);
        for (int i = 0; i < num; i++) {
            cObjScr* obj = pWork->laser[i];

            if (obj) {
                MotionSetCore(obj, &obj->motion, mot[i], NULL, 0, 0, 0);
            }
        }
        pl->r_no[2]++;
    case 1:
        pl->dmg_info.time = 120;
        if (MotionMove(pl, NULL)) {
            endEscape(2);
        }
        break;
    }
}

static void escapeMove3(cPlayer* pl)
{
    void* pl_mot0 = ROOM_FILE(117);
    void* mot0[8] = {
        ROOM_FILE(109), ROOM_FILE(110), ROOM_FILE(111), ROOM_FILE(112), ROOM_FILE(113), ROOM_FILE(114), ROOM_FILE(115), ROOM_FILE(116)
    };
    int num0 = 8;
    void* pl_mot1 = ROOM_FILE(126);
    void* mot1[8] = {
        ROOM_FILE(118), ROOM_FILE(119), ROOM_FILE(120), ROOM_FILE(121), ROOM_FILE(122), ROOM_FILE(123), ROOM_FILE(124), ROOM_FILE(125)
    };
    int num1 = 8;

    switch (pl->r_no[2]) {
    case 0:
        savePlPos();
        clearPlPos();
        pPL->atari_info.off();
        KeyStop(0x540EFCF1000);
        MotionSetCore(pl, &pl->motion, pl_mot0, NULL, 0, 0x201, 0);
        EstSet(pPL, -1, NULL, NULL, 1, 13, 0x2001, 6, NULL, NULL);
        pWork->str = SndStrPlayBlock(1, 0xC4, 0.0f);
        for (int i = 0; i < num0; i++) {
            cObjScr* obj = pWork->laser[i];

            if (obj) {
                MotionSetCore(obj, &obj->motion, mot0[i], NULL, 0, 0, 0);
            }
        }
        pWork->next_wait = 0;
        pWork->escape_count = 0;
        pl->r_no[2]++;
    case 1:
        if (pWork->next_wait < 10) {
            pWork->next_wait++;
        }
        if (pWork->next_wait == 10) {
            pWork->next_wait = 11;
            if (pWork->laser_se) {
                SndStop(pWork->laser_se, 0);
                pWork->laser_se = 0;
            }
            deleteEffect(1, 4);
            setLaserEffect(num0, 0, 2);
            SndCall(6, 3, NULL, 0, 0, NULL);
        }
        pl->dmg_info.time = 120;
        pWork->escape_count++;
        if (pWork->escape_count > 32) {
            ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_5, NULL, NULL, 2, ActionButton::BTN_L_R, ACTION_FUNC_TYPE_TASK, NULL);
            if (IS_ESCAPE_KEY()) {
                pl->r_no[2]++;
                break;
            }
        }
        if (MotionMove(pl, NULL) || pWork->escape_count > 62) {
            HIT_LASER();
        }
        break;
    case 2:
        clearPlPos();
        MotionSetCore(pl, &pl->motion, pl_mot1, NULL, 0, 0x201, 0);
        EstSet(pPL, -1, NULL, NULL, 1, 15, 0x2001, 6, NULL, NULL);
        pWork->str = SndStrPlayBlock(1, 0xC5, 0.0f);
        for (int i = 0; i < num1; i++) {
            cObjScr* obj = pWork->laser[i];

            if (obj) {
                MotionSetCore(obj, &obj->motion, mot1[i], NULL, 0, 0, 0);
            }
        }
        pWork->escape_count = 0;
        pl->r_no[2]++;
    case 3:
        pl->dmg_info.time = 120;
        if (MotionMove(pl, NULL)) {
            endEscape(3);
        }
        break;
    }
}

static void escapeMove4(cPlayer* pl)
{
    void* pl_mot = ROOM_FILE(81);
    void* mot[R318_LASER_MAX] = {
        ROOM_FILE(51), ROOM_FILE(52), ROOM_FILE(53), ROOM_FILE(54), ROOM_FILE(55), ROOM_FILE(56), ROOM_FILE(57), ROOM_FILE(58),
        ROOM_FILE(59), ROOM_FILE(60), ROOM_FILE(61), ROOM_FILE(62), ROOM_FILE(63), ROOM_FILE(64), ROOM_FILE(65)
    };
    int num = R318_LASER_MAX;

    switch (pl->r_no[2]) {
    case 0:
        savePlPos();
        clearPlPos();
        pPL->atari_info.off();
        KeyStop(0x540EFCF1000);
        MotionSetCore(pl, &pl->motion, pl_mot, NULL, 0, 0x201, 0);
        EstSet(pPL, -1, NULL, NULL, 1, 13, 0x2001, 6, NULL, NULL);
        pWork->str = SndStrPlayBlock(1, 0xC6, 0.0f);
        for (int i = 0; i < num; i++) {
            cObjScr* obj = pWork->laser[i];

            if (obj) {
                MotionSetCore(obj, &obj->motion, mot[i], NULL, 0, 0, 0);
            }
        }
        pl->r_no[2]++;
    case 1:
        pl->dmg_info.time = 120;
        if (MotionMove(pl, NULL)) {
            endEscape(4);
        }
        break;
    }
}

static void dieMove(cPlayer* pl)
{
    cModel* model = pl;

    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, ROOM_FILE(31), NULL, 3, 0x201, 0);
        EstSet(pl, -1, NULL, NULL, 1, 3, 1, 0, NULL, NULL);
        SndCall(6, 5, NULL, 0, 0, NULL);
        pG->pl_life = 0;
        PlSetDamageSe(10);
        pl->r_no[2]++;
    case 1:
        if (model->motion.seq_frame > 19.7f && model->motion.seq_frame < 20.3f) {
            SndCall(5, 5, NULL, 0, 0, NULL);
        }
        if (model->motion.seq_frame > 22.7f && model->motion.seq_frame < 23.3f) {
            PlSetDamageSe(13);
        }
        MotionMove(pl, NULL);
        break;
    }
}
