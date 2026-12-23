/* Room 106: the way with the rock that rolls after the player, two doors with an item, the end of a chapter */
#include "new.h"
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "atari.h"
#include "eff_sys.h"
#include "em.h"
#include "em_door.h"
#include "em_hit.h"
#include "em_rack.h"
#include "em_rock.h"
#include "em_set.h"
#include "em_wrap.h"
#include "event.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "model.h"
#include "pl_sub.h"
#include "ps2snd.h"
#include "read.h"
#include "rnd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "st1.h"

/* What the game remembers of this room. */
enum R106_SAVE_FLAG {
    RSF_DOOR_OPEN_0 = 0,
    RSF_DOOR_OPEN_1 = 1,
    RSF_ROCK_ROLLED = 2
};

struct R106_WORK {
    u8 field_0x00[0x4];              /* 0x00 */
    int bgm;                         /* 0x04: 1 = the stream of the room plays */
    u8 field_0x08[0x4];              /* 0x08 */
    cObj* obj;                       /* 0x0C */
    cEmRock* rock;                   /* 0x10 */
};

static R106_WORK* pWork;

static void rockTask();
static void setRock();
static void emGotoTask0();
static void emGotoTask1();
static void moveDoor(int no, int opened);
static void doorOpened(int no);
static void doorOpen(int no);
static void bgmTask(int on);
static void setBgm(int on);
static void chapterEndTask();
static void shakeTask0(cParts* parts);
static void shakeTask1(cParts* parts);
static void shakeTask2(cParts* parts);
static void objTask();
void Evt_R106S00_Func(Event* evt, u32 no);
static void setAnimal();

static const AtEffInfo eff_info = {
    0, 1, 0xFF, 1, 0xF, 0, 0xB, 0, 0xC, 1, 0xE, 1, 0xE, 0, 0x36, 0xD6, 0
};

void R106Init()
{
    cEmDoor* door;
    cEmRack* rack;

    pWork = (R106_WORK*)mem_calloc(sizeof(R106_WORK), NULL, 0, true, 13, 16);
    SCF_ON(SCENARIO_FLAG_14);
    EvtMgr.SetFunc("evt_r106s00_func", (u32)Evt_R106S00_Func);
    EatMgr.registEffInfo((EAT_EFFECT_TYPE)4, &eff_info);
    if (getRoomEtcDoor(8, &door, 1)) {
        door->setLock(DataAdr(pG->room_data, 50), DataAdr(pG->room_data, 51), 0, 0);
    }
    SceSetItemEvent(6, 0x85, RSF_DOOR_OPEN_0, 6, (void*)doorOpen, (void*)doorOpened, (void*)0, false);
    SceSetItemEvent(7, 0x86, RSF_DOOR_OPEN_1, 7, (void*)doorOpen, (void*)doorOpened, (void*)1, false);
    if (!SCF_CK(SCENARIO_FLAG_0A)) {
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)chapterEndTask, NULL, 1);
        EmReadSearch(0x12, NULL, 0);
        EmReadSearch(0x29, NULL, 0);
        EmReadSearch(0x2A, NULL, 0);
        EmReadSearch(0x2E, NULL, 0);
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)bgmTask, (void*)1, 1);
        SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)bgmTask, (void*)0, 1);
        SceExec(SCE_TASK_ANY, (void*)objTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        SceAtSetEnable(14, false);
    }
    SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)emGotoTask0, NULL, 1);
    SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)emGotoTask1, NULL, 1);
    if (!RSF_CK(pG->room_no, RSF_ROCK_ROLLED)) {
        setRock();
    }
    setAnimal();
    if (getRoomEtcRack(0, &rack, 1)) {
        rack->setRange(0.0f, 1800.0f, 0.0f, 2200.0f);
    }
    Vec pos;
    Vec ang;
    pos.x = 33528.0f;
    pos.y = -7745.0f;
    pos.z = -10770.0f;
    ang.x = 0.0f;
    ang.y = 2.75f;
    ang.z = 0.0f;
    cEmHit* em = SetEmHit(DataAdr(pG->room_data, 54), DataAdr(pG->room_data, 55), &pos, &ang, 2);
    if (em) {
        em->setBeetle(DataAdr(pG->room_data, 56), DataAdr(pG->room_data, 58), DataAdr(pG->room_data, 57));
    }
}

void R106Main()
{
}

/* The rock does not come again once it has rolled. */
static void rockTask()
{
    for (;;) {
        if (pWork->rock && (pWork->rock->em_flag & 1)) {
            RSF_ON(pG->room_no, RSF_ROCK_ROLLED);
        }
        SceSleep(1);
    }
}

static void setRock()
{
    Vec pos;
    Vec ang;
    u32 tpl;

    pos.x = 19880.0f;
    pos.y = 6030.0f;
    pos.z = -1540.0f;
    ang.x = 0.0f;
    ang.y = 1.813549f;
    ang.z = 0.0f;
    EspDataLoad(DataAdr(pG->room_data, 46), 0xCC, ESP_DATALOAD_FLG_0);
    if (!EspGetEfmTplAddr(0x20, &tpl)) {
        return;
    }
    cEmRock* rock = SetRock(DataAdr(pG->room_data, 32), tpl, &pos, &ang, 1);
    pWork->rock = rock;
    if (rock) {
        u32 mot[16];

        mot[0] = DataAdr(pG->room_data, 33);
        mot[1] = DataAdr(pG->room_data, 34);
        mot[2] = DataAdr(pG->room_data, 35);
        mot[3] = DataAdr(pG->room_data, 36);
        mot[4] = DataAdr(pG->room_data, 37);
        mot[5] = DataAdr(pG->room_data, 38);
        mot[6] = DataAdr(pG->room_data, 39);
        mot[7] = DataAdr(pG->room_data, 40);
        mot[8] = DataAdr(pG->room_data, 41);
        mot[9] = DataAdr(pG->room_data, 42);
        mot[10] = DataAdr(pG->room_data, 43);
        mot[11] = DataAdr(pG->room_data, 44);
        mot[12] = DataAdr(pG->room_data, 45);
        mot[13] = DataAdr(pG->room_data, 47);
        mot[14] = DataAdr(pG->room_data, 48);
        mot[15] = DataAdr(pG->room_data, 49);
        rock->setPlMotion(mot);
        rock->setScale(4.2f);
    }
    {
        EM_LIST list;

        list.id = 0x12;
        list.type = 3;
        list.set_no = 0x1C;
        list.em_flag = 0;
        list.pos_x = 1933;
        list.pos_y = 403;
        list.pos_z = -483;
        list.ang_x = 0;
        list.ang_y = 455;
        list.ang_z = 0;
        list.hp = 0;
        list.guard_r = 1;
        list.character = 1;
        EmSetEvent(&list);
        list.id = 0x12;
        list.type = 1;
        list.set_no = 0x1C;
        list.em_flag = 0;
        list.pos_x = 2074;
        list.pos_y = 403;
        list.pos_z = -472;
        list.ang_x = 0;
        list.ang_y = -2002;
        list.ang_z = 0;
        list.hp = 0;
        list.guard_r = 1;
        list.character = 1;
        EmSetEvent(&list);
        list.id = 0x12;
        list.type = 0;
        list.set_no = 0x1C;
        list.em_flag = 0;
        list.pos_x = 1772;
        list.pos_y = 410;
        list.pos_z = -450;
        list.ang_x = 0;
        list.ang_y = 2457;
        list.ang_z = 0;
        list.hp = 0;
        list.guard_r = 1;
        list.character = 1;
        EmSetEvent(&list);
    }
    SceExec(SCE_TASK_ANY, (void*)rockTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

static void emGotoTask0()
{
    Vec pos = { 118015.0f, -7720.0f, -18544.0f };
    cEmWrap em;

    em.setPtr(0x8F, -1, false);
    em.setGoto(&pos, 1);
    SceExit();
}

static void emGotoTask1()
{
    Vec pos = { 120200.0f, -7720.0f, -23730.0f };
    cEmWrap em;

    em.setPtr(0x8C, -1, false);
    em.setGoto(&pos, 1);
    while (em.ckGoto()) {
        SceSleep(1);
    }
    Vec ang;
    ang.x = 0.0f;
    ang.y = 1.305f;
    ang.z = 0.0f;
    em.setAng(ang);
    SceExit();
}

/* The two wings of a door */
static void moveDoor(int no, int opened)
{
    cObj* right = NULL;
    cObj* left = NULL;

    switch (no) {
    case 0:
        left = SmdGetObjPtr(0x29);
        right = SmdGetObjPtr(0x2A);
        break;
    case 1:
        left = SmdGetObjPtr(0x2B);
        right = SmdGetObjPtr(0x2C);
        break;
    }
    if (left && right) {
        left->be_flag |= BE_MOVE;
        right->be_flag |= BE_MOVE;
        if (opened == 1) {
            left->parts->ang.y = RAD(-110.0f);
            right->parts->ang.y = RAD(110.0f);
        } else {
            SndCall(6, 0x1A, NULL, 0, 0, NULL);
            for (int i = 0; i < 30; i++) {
                if (left) {
                    left->parts->ang.y += RAD(-110.0f) / 30.0f;
                }
                if (right) {
                    right->parts->ang.y += RAD(110.0f) / 30.0f;
                }
                SceSleep(1);
            }
        }
    }
}

static void doorOpened(int no)
{
    moveDoor(no, 1);
    SceExit();
}

static void doorOpen(int no)
{
    moveDoor(no, 0);
}

static void bgmTask(int on)
{
    setBgm(on);
    SceExit();
}

static void setBgm(int on)
{
    if (on == 1) {
        if (pWork->bgm == 0) {
            pWork->bgm = 1;
            SndRoomStrStart(1, 3, true);
        }
    } else {
        if (pWork->bgm == 1) {
            pWork->bgm = 0;
            SndRoomStrStop(3);
        }
    }
}

static void chapterEndTask()
{
    SCF_ON(SCENARIO_FLAG_0A);
    SCF_ON(SCENARIO_FLAG_15);
    SceEventStart(false);
    SYS_ON(SYSTEM_FLAG_15);
    SndRoomStrStop(3);
    EmMgr.destroyAll();
    SceSleep(2);
    EmReadInit();
    EvtMgr.EvtReadExec("event/evd/r106s00.evd", 0, 0x10);
    EvtMgr.EvtPosSet(157938.0f, -9244.99f, -43587.7f, 0.50596f);
    PlSetCostume();
    SceEventEnd(0);
    SceSetChapterEnd((CHAPTER_NO)0, 3);
    SceExit();
}

static void shakeTask0(cParts* parts)
{
    const float max = fRand0_1() * RAD(0.9f) + RAD(0.4f);
    const float speed = fRand0_1() * RAD(0.5f) + RAD(0.25f);

    for (;;) {
        parts->ang.x += speed;
        if (parts->ang.x > max) {
            parts->ang.x = max;
            break;
        }
        SceSleep(1);
    }
    for (;;) {
        parts->ang.x -= speed;
        if (parts->ang.x < 0.0f) {
            parts->ang.x = 0.0f;
            break;
        }
        SceSleep(1);
    }
    SceExit();
}

static void shakeTask1(cParts* parts)
{
    const float max = fRand0_1() * RAD(2.0f) + RAD(2.0f);

    for (;;) {
        parts->ang.y += RAD(1.5f);
        if (parts->ang.y > max) {
            parts->ang.y = max;
            break;
        }
        SceSleep(1);
    }
    for (;;) {
        parts->ang.y -= RAD(1.5f);
        if (parts->ang.y < 0.0f) {
            parts->ang.y = 0.0f;
            break;
        }
        SceSleep(1);
    }
    SceExit();
}

static void shakeTask2(cParts* parts)
{
    const float min = fRand0_1() * RAD(4.0f) - RAD(4.0f);

    for (;;) {
        parts->ang.y -= RAD(3.0f);
        if (parts->ang.y < min) {
            parts->ang.y = min;
            break;
        }
        SceSleep(1);
    }
    for (;;) {
        parts->ang.y += RAD(3.0f);
        if (parts->ang.y > 0.0f) {
            parts->ang.y = 0.0f;
            break;
        }
        SceSleep(1);
    }
    SceExit();
}

/* Something in the room that shakes from time to time */
static void objTask()
{
    Vec pos = { 158202.0f, -9297.0f, -43582.0f };
    Vec ang = { 0.0f, RAD(-90.0f), 0.0f };
    cObj* obj = SetObjSmd(DataAdr(pG->room_data, 52), DataAdr(pG->room_data, 53), pos, ang, 0x10, true);

    if (!obj) {
        SceExit();
    }
    pWork->obj = obj;
    pWork->obj->be_flag |= BE_NO_CLIP;
    cParts* parts0 = GetPartsAddr(obj->parts, 0);
    cParts* parts2 = GetPartsAddr(obj->parts, 2);
    cParts* parts1 = GetPartsAddr(obj->parts, 1);
    int wait = 0;
    while (!SCF_CK(SCENARIO_FLAG_0A)) {
        if (wait <= 0) {
            Vec se_pos = { 157059.0f, -9245.0f, -43597.0f };

            SndCall(6, 4, &se_pos, 0, 0, NULL);
            SceExec(SCE_TASK_ANY, (void*)shakeTask0, parts0, 0, SCE_PRIORITY_2, NULL);
            SceExec(SCE_TASK_ANY, (void*)shakeTask1, parts2, 0, SCE_PRIORITY_2, NULL);
            SceExec(SCE_TASK_ANY, (void*)shakeTask2, parts1, 0, SCE_PRIORITY_2, NULL);
            wait = (u8)(Rnd() >> 2) + 5;
        }
        wait--;
        SceSleep(1);
    }
    SceExit();
}

void Evt_R106S00_Func(Event* evt, u32 no)
{
}

static void setAnimal()
{
    EM_LIST list;

    list.ang_x = 0;
    list.ang_z = 0;
    list.id = 0x29;
    list.pos_x = 7772;
    list.pos_y = -574;
    list.pos_z = -2608;
    list.ang_y = -7918;
    list.type = 0;
    list.set_no = 1;
    list.em_flag = 0;
    list.character = 0;
    list.hp = 10;
    list.guard_r = 11;
    EmSetEvent(&list);
    list.id = 0x29;
    list.pos_x = 7723;
    list.pos_y = -574;
    list.pos_z = -2608;
    list.ang_y = -7918;
    list.type = 0;
    list.set_no = 1;
    list.em_flag = 0;
    list.character = 0;
    list.hp = 10;
    list.guard_r = 10;
    EmSetEvent(&list);
    list.id = 0x29;
    list.pos_x = 7902;
    list.pos_y = -574;
    list.pos_z = -2611;
    list.ang_y = -7918;
    list.type = 0;
    list.set_no = 1;
    list.em_flag = 0;
    list.character = 0;
    list.hp = 10;
    list.guard_r = 11;
    EmSetEvent(&list);
    list.id = 0x2E;
    list.pos_x = 11412;
    list.pos_y = -825;
    list.pos_z = -3360;
    list.ang_y = -3549;
    list.type = 1;
    list.set_no = 0;
    list.em_flag = 0;
    list.character = 0;
    list.hp = 1000;
    list.guard_r = 0;
    EmSetEvent(&list);
    list.id = 0x2E;
    list.pos_x = 11111;
    list.pos_y = -658;
    list.pos_z = -3526;
    list.ang_y = 15291;
    list.type = 0;
    list.set_no = 1;
    list.em_flag = 0;
    list.character = 0;
    list.hp = 1000;
    list.guard_r = 0;
    EmSetEvent(&list);
    list.id = 0x2E;
    list.pos_x = 10919;
    list.pos_y = -656;
    list.pos_z = -3286;
    list.ang_y = -9648;
    list.type = 1;
    list.set_no = 1;
    list.em_flag = 0;
    list.character = 0;
    list.hp = 1000;
    list.guard_r = 0;
    EmSetEvent(&list);
}
