/* Room 31b: the three blocks that fall down, with the boss who follows the player */
#include "fade_white.h"
#include "new.h"
#include "flag_rsf.h"
#include "noname.h"
#include "EtcModel.h"
#include "at_check.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "cockpit.h"
#include "em.h"
#include "em32.h"
#include "em_barred.h"
#include "em_door.h"
#include "em_hit.h"
#include "em_set.h"
#include "em_switch.h"
#include "em_wrap.h"
#include "espgen42.h"
#include "est.h"
#include "event.h"
#include "fade.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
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
#include "sub.h"
#include "vu0math.h"

/* What the game remembers of this room. */
enum R31B_SAVE_FLAG {
    RSF_LEVERS0_DONE = 0,            /* both levers of a block are pulled: its door can be opened */
    RSF_DOOR0_OPEN = 1,
    RSF_BLOCK0_FALLEN = 2,
    RSF_LEVERS1_DONE = 3,
    RSF_DOOR1_OPEN = 4,
    RSF_BLOCK1_FALLEN = 5,
    RSF_LEVERS2_DONE = 6,
    RSF_DOOR2_OPEN = 7,
    RSF_BLOCK2_FALLEN = 8,
    RSF_BOSS_DEAD = 11,
    RSF_BOSS_CAME = 12,
    RSF_GONDOLA_OVER = 13,           /* it stands at the other end */
    RSF_LEVER0_PULLED = 14,
    RSF_LEVER1_PULLED = 15,
    RSF_SHUTTER0_OPEN = 16,
    RSF_SHUTTER1_OPEN = 17,
    RSF_LEVER2_PULLED = 18,
    RSF_LEVER3_PULLED = 19,
    RSF_SHUTTER2_OPEN = 20,
    RSF_SHUTTER3_OPEN = 21,
    RSF_SHUTTER4_OPEN = 22,
    RSF_ESCAPED = 23,                /* the player has slipped out under the shutter */
    RSF_LEVER4_PULLED = 24,
    RSF_LEVER5_PULLED = 25,
    RSF_SHUTTER5_OPEN = 26,
    RSF_VOICE_HEARD = 27,
    RSF_GATE_SHUT = 28,
    RSF_SHUTTER_SEEN = 29,           /* how a shutter goes up is not shown again */
    RSF_BOSS_SEEN = 31,
};

/* What holds until the player leaves. */
enum R31B_ROOM_FLAG {
    RMF_TIME_UP = 0,
    RMF_CLOCK_RUNS = 1,
    RMF_CANCEL_DOOR = 2,
    RMF_DOOR_OPENS = 3,
    RMF_VOICE_HEARD = 27,            /* nothing sets it, only the saved one */
};

#define FLOOR_NUM 25
#define PANEL_NUM 6
#define SMD_NUM 125
#define GONDOLA_OBJ 0xA3
#define SHUTTER_UP 3000.0f
#define SHUTTER_DOWN 125.0f

struct R31B_WORK {
    cSat* sat[17];                   /* 0x000 */
    cSat* eat[17];                   /* 0x044 */
    Vec fall_pos[17];                /* 0x090: of the blocks before they fall */
    cEmWrap boss;                    /* 0x1A0 */
    cEmHit* target[6];                 /* 0x1AC: the switches of the shutters that the player shoots at */
    Vec shutter_pos;                 /* 0x1D0 */
    int lever_num;                   /* 0x1E0: how many levers of the block are pulled */
    u32 se;                          /* 0x1E4 */
    u32 str;                         /* 0x1E8 */
    cObj* rope;                      /* 0x1EC */
    /* size 0x1F0 */
};

static R31B_WORK* pWork;
cParts* pParts;                      /* nothing uses it */

Vec PlPos[3] = { { -10850.0f, 0.0f, 1000.0f }, { 8150.0f, 0.0f, 1000.0f }, { 26650.0f, 0.0f, 1000.0f } };

/* The parts of the three blocks that fall down, and how many each of them has. */
int FallSmdTblNum[4] = { 10, 12, 23, 0 };
int FallSmdTbl[4][31] = {
    { 0x11, 0x12, 0x14, 0x15, 0x13, 0xD5, 0xBA, 0xBB, 0xB8, 0xB9 },
    { 0x2F, 0x30, 0x32, 0x33, 0x31, 0xD6, 0xC0, 0xC1, 0xC6, 0xC3, 0xC5, 0xC8 },
    { 0x4D, 0x4E, 0x50, 0x51, 0x95, 0x4F, 0xD7, 0x93, 0x97, 0x98, 0xCB, 0xCC, 0xCD, 0xCE, 0xD3, 0xE9, 0xED, 0xF1, 0xF6,
      0xF7, 0xF8, 0xF9, 0xE1 },
};

/* The plates of the floor of each block. */
static int floor_tbl[4][FLOOR_NUM] = {
    { 0x1A, 0x19, 0x18, 0x17, 0x16, 0x1F, 0x1E, 0x1D, 0x1C, 0x1B, 0x24, 0x23, 0x22,
      0x21, 0x20, 0x29, 0x28, 0x27, 0x26, 0x25, 0x2E, 0x2D, 0x2C, 0x2B, 0x2A },
    { 0x38, 0x37, 0x36, 0x35, 0x34, 0x3D, 0x3C, 0x3B, 0x3A, 0x39, 0x42, 0x41, 0x40,
      0x3F, 0x3E, 0x47, 0x46, 0x45, 0x44, 0x43, 0x4C, 0x4B, 0x4A, 0x49, 0x48 },
    { 0x56, 0x55, 0x54, 0x53, 0x52, 0x5B, 0x5A, 0x59, 0x58, 0x57, 0x60, 0x5F, 0x5E,
      0x5D, 0x5C, 0x65, 0x64, 0x63, 0x62, 0x61, 0x6A, 0x69, 0x68, 0x67, 0x66 },
};

/* The walls of the last block, whole and broken. */
static int panel_tbl[PANEL_NUM] = { 0xCB, 0xCC, 0xCD, 0xCE, 0xD3, 0xE9 };
static int broken_panel_tbl[PANEL_NUM] = { 0xED, 0xF1, 0xF6, 0xF7, 0xF8, 0xF9 };

/* What is not drawn before the fight. */
static int hide_tbl[SMD_NUM] = {
    0x11, 0x12, 0x14, 0x15, 0x13, 0xD5, 0xBB, 0xB8, 0xB9, 0x2F, 0x30, 0x32, 0x33, 0x31, 0xD6, 0xC0, 0xC1, 0xC6,
    0xC3, 0xC5, 0xC8, 0x4D, 0x4E, 0x50, 0x51, 0x95, 0x4F, 0xD7, 0x93, 0x97, 0x98, 0xCB, 0xCC, 0xCD, 0xCE, 0xD3,
    0xE9, 0xED, 0xF1, 0xF6, 0xF7, 0xF8, 0xF9, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20,
    0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x34, 0x35, 0x36, 0x37,
    0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49,
    0x4A, 0x4B, 0x4C, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x60,
    0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0xBA, 0xBB, 0xC0, 0xC1, 0xC6, 0x93, 0x97,
};

/* The gondola: where it starts, where it ends, for both directions. */
Vec gondolaPos[2][2] = {
    { { 80250.0f, 10547.0f, -21375.0f }, { -8875.0f, 10547.0f, -21375.0f } },
    { { -8875.0f, 10547.0f, -21375.0f }, { 80250.0f, 10547.0f, -21375.0f } },
};
float plAng[2] = { 4.712389f, 1.5707964f };

static void bossTask();
static void messageTask();
static void messageCancel();
static void messageEnd();
static void leverTask(int no);
static void pullLever(int no, int flag, int need, int at, int cut);
static void leverEnd(int no);
static void pullLeverEnd(int no, int block, int flag, int door, int need, int next, int light, int kind, int eff);
static void shutterTask(int no);
static void openShutter(int no, int flag, int obj_no, int sat, int target_no, int target, int kind, int cut, u32 at);
static void shutterEnd(int no);
static void openShutterEnd(int no, int at, int obj_no, int sat);
static void clockTask(int no);
static void startClock(int no, int flag, int time);
static void doorTask(int no);
static void openDoor(int no, int flag, int open_flag, int at, int cut, int cut2, int light, int door0, int door1,
                     int eff);
static void doorEnd(int no);
static void openDoorEnd(int no, int next, int light, int door0, int door1, int sat);
static void fallTask(int no);
static void fallBlock(int no, int flag, int cut);
static void moveBlock(int no, float speed);
static void fallEnd(int no);
static void fallBlockEnd(int no, int obj_no, int sat, int flag);
static void deleteBlock(int no);
static void ropeTask();
static void ropeEnd();
static void shutterEscape();
static void shutterEscapeEnd();
static void bossLook();
static void bossLookEnd();
static void gateTask();
static void gateEnd();
static void bossDie();
static void bossDieEnd();
static void gondolaTask(int no);
static void gondolaEnd(int no);
static void createDoor(int no);
static void createDoorSat(int no, int obj_no, int sat);
static void createShutter(int block);
static void createShutterSat(int block, int obj_no, int sat, u8 type);
static void createTarget(int block, int obj_no, int target);
static void checkTarget(int no, int flag, int target);
static void setBossTask();
static void lightOn();
static void setLight(int no);
static void setFloor(int block, int no, int on);
static void setPanel(int no, int on);
void Evt_R31BS00_Func(Event* evt, u32);

static inline void setSatCoord(cObj* obj, int no)
{
    if (pWork->sat[no]) {
        pWork->sat[no]->setCoord(obj->pos, obj->ang);
    }
    if (pWork->eat[no]) {
        pWork->eat[no]->setCoord(obj->pos, obj->ang);
    }
}

static inline void satOn(cSat* sat)
{
    if (sat) {
        sat->onFlag(4);
    }
}

static inline void satOff(cSat* sat)
{
    if (sat) {
        sat->offFlag(4);
    }
}

static inline void deleteEffect(u16 id, u8 kind)
{
    EffectEspDelete(id, kind, NULL, NULL);
    EffectEspgenDelete(id, kind, NULL);
    EffectEfmDelete(id, kind, NULL);
}

void R31bInit()
{
    cEmSwitch* sw0;
    cEmSwitch* sw1;
    cEmBarred* barred;
    cObj* obj;

    pWork = (R31B_WORK*)mem_calloc(sizeof(R31B_WORK), NULL, 0, true, 13, 16);
    Espgen42SetNoWater(1);
    lightOn();
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    for (int i = 0; i < 17; i++) {
        pWork->sat[i] = NULL;
        pWork->eat[i] = NULL;
    }
    pWork->eat[13] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 4);
    pWork->eat[14] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 3);
    pWork->eat[15] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 2);
    pWork->eat[16] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 1);
    EmReadSearch(GetEmIdFromList(0x14), NULL, 0);
    if (!RSF_CK(pG->room_no, RSF_BOSS_CAME)) {
        int num = SMD_NUM;

        for (int i = 0; i < num; i++) {
            SmdSetTrans(hide_tbl[i], 0);
        }
    } else {
        SmdSetTrans(5, 0);
        SmdSetTrans(0x87, 0);
    }
    getRoomEtcSwitch(5, &sw0, 1);
    getRoomEtcSwitch(7, &sw1, 1);
    getRoomEtcBarred(9, &barred, 1);
    if (sw0 && sw1 && barred) {
        sw0->setBarred(barred);
        sw0->setConnectSwitch(sw1);
        sw1->setBarred(barred);
        sw1->setConnectSwitch(sw0);
        sw0->setClosed();
        sw1->setClosed();
        barred->setClosed();
    }
    getRoomEtcSwitch(6, &sw0, 1);
    getRoomEtcSwitch(8, &sw1, 1);
    getRoomEtcBarred(10, &barred, 1);
    if (sw0 && sw1 && barred) {
        sw0->setBarred(barred);
        sw0->setConnectSwitch(sw1);
        sw1->setBarred(barred);
        sw1->setConnectSwitch(sw0);
        sw0->setClosed();
        sw1->setClosed();
        barred->setClosed();
    }
    EvtMgr.SetFunc("evt_r31bs00_func", (u32)Evt_R31BS00_Func);
    createDoor(0);
    createDoor(1);
    createDoor(2);
    createDoor(3);
    if (!RSF_CK(pG->room_no, RSF_BLOCK0_FALLEN)) {
        createShutter(0);
        SceAtDataSet_exec(0x11, SCE_LEVEL_ANY, 0, (void*)leverTask, (void*)0, 1);
        SceAtDataSet_exec(0x12, SCE_LEVEL_ANY, 0, (void*)leverTask, (void*)1, 1);
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)doorTask, (void*)0, 1);
        EstSet(NULL, -1, NULL, NULL, 1, 6, 1, 4, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 0x12, 1, 0x50, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 0x13, 1, 0x51, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 0x18, 1, 0x5A, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 0x19, 1, 0x59, NULL, NULL);
    } else {
        setLight(3);
        deleteBlock(0);
    }
    if (!RSF_CK(pG->room_no, RSF_BLOCK1_FALLEN)) {
        int kind = 0x13;
        int target = 3;

        createShutter(1);
        SceAtDataSet_exec(0x15, SCE_LEVEL_ANY, 0, (void*)leverTask, (void*)2, 1);
        SceAtDataSet_exec(0x16, SCE_LEVEL_ANY, 0, (void*)leverTask, (void*)3, 1);
        SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)doorTask, (void*)1, 1);
        obj = SmdGetObjPtr(0xC1);
        if (obj) {
            int sat = 8;

            obj->setPos(obj->pos.x, SHUTTER_UP, obj->pos.z);
            setSatCoord(obj, sat);
        }
        LightMgr.offKind(kind);
        if (pWork->target[target]) {
            pWork->target[target]->hp = 0;
        }
        SceAtSetEnable(0x18, false);
        EstSet(NULL, -1, NULL, NULL, 1, 7, 1, 5, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 0x14, 1, 0x53, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 0x15, 1, 0x52, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 0x1A, 1, 0x5C, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 0x1B, 1, 0x5D, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 0x1D, 1, 0x5B, NULL, NULL);
    } else {
        setLight(5);
        deleteBlock(1);
    }
    if (!RSF_CK(pG->room_no, RSF_BLOCK2_FALLEN)) {
        createShutter(2);
        SceAtDataSet_exec(0x1C, SCE_LEVEL_ANY, 0, (void*)leverTask, (void*)4, 1);
        SceAtDataSet_exec(0x1D, SCE_LEVEL_ANY, 0, (void*)leverTask, (void*)5, 1);
        SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)doorTask, (void*)2, 1);
        SceAtDataSet_exec(0x22, SCE_LEVEL_ANY, 0, (void*)ropeTask, NULL, 1);
        obj = SmdGetObjPtr(0x93);
        if (obj) {
            int sat = 11;

            obj->setPos(obj->pos.x, SHUTTER_DOWN, obj->pos.z);
            setSatCoord(obj, sat);
        }
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };
        pWork->rope = SetObjSmd(DataAdr(pG->room_data, 39), DataAdr(pG->room_data, 40), pos, ang, 0x10, true);
        cObj* rope = pWork->rope;
        if (rope) {
            rope->be_flag |= BE_NO_CLIP;
            MotionSetCore(rope, &rope->motion, (void*)DataAdr(pG->room_data, 42), NULL, 0, 5, 0);
        }
        for (int i = 0; i < PANEL_NUM; i++) {
            setPanel(i, 1);
        }
        EstSet(NULL, -1, NULL, NULL, 1, 8, 1, 6, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 9, 1, 7, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 0x16, 1, 0x54, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 0x17, 1, 0x55, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 0x1C, 1, 0x5E, NULL, NULL);
    } else {
        deleteBlock(2);
        lightOn();
    }
    if (!RSF_CK(pG->room_no, RSF_BOSS_DEAD)) {
        cEmDoor* door;

        createShutter(3);
        SceAtDataSet_exec(0x23, SCE_LEVEL_ANY, 0, (void*)gateTask, NULL, 1);
        getRoomEtcDoor(4, &door, 1);
        if (door) {
            door->setCloseLock();
        }
    } else {
        cEmDoor* door;

        getRoomEtcDoor(4, &door, 1);
        if (door) {
            door->setNormal();
        }
        SceAtSetEnable(0x24, false);
    }
    obj = SmdGetObjPtr(0xEA);
    if (obj) {
        int sat = 12;

        obj->setPos(obj->pos.x, 7313.0f, obj->pos.z);
        setSatCoord(obj, sat);
    }
    Flg_on(pG->door_flag, 0x69);
    SceAtDataSet_exec(0xF, SCE_LEVEL_ANY, 0, (void*)gondolaTask, (void*)0, 1);
    SceAtDataSet_exec(0x10, SCE_LEVEL_ANY, 0, (void*)gondolaTask, (void*)1, 1);
    obj = SmdGetObjPtr(GONDOLA_OBJ);
    if (obj) {
        int no;

        if (RSF_CK(pG->room_no, RSF_GONDOLA_OVER)) {
            SceAtSetEnable(0xF, false);
            SceAtSetEnable(0x10, true);
            satOn(pWork->sat[3]);
            satOff(pWork->sat[4]);
            no = 1;
        } else {
            SceAtSetEnable(0xF, true);
            SceAtSetEnable(0x10, false);
            satOff(pWork->sat[3]);
            satOn(pWork->sat[4]);
            no = 0;
        }
        obj->setPos(gondolaPos[0][no].x, gondolaPos[0][no].y, gondolaPos[0][no].z);
        if (pWork->eat[16]) {
            pWork->eat[16]->setCoord(obj->pos, obj->ang);
        }
    }
    if (!RSF_CK(pG->room_no, RSF_BOSS_CAME)) {
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)bossTask, NULL, 1);
    } else {
        SceExec(SCE_TASK_ANY, (void*)setBossTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!RMF_CK(RMF_VOICE_HEARD)) {
        SceAtDataSet_exec(0x25, SCE_LEVEL_ANY, 0, (void*)messageTask, NULL, 1);
    }
    pWork->lever_num = 0;
    EstSet(NULL, -1, NULL, NULL, 1, 3, 0x2001, 3, NULL, NULL);
    pWork->str = 0xFFFFFFFF;
    {
        Vec pos;
        Vec ang;

        pos.x = 92385.0f;
        pos.y = 9383.0f;
        pos.z = -8372.0f;
        ang.x = 0.0f;
        ang.y = 1.57f;
        ang.z = 0.0f;
        cEmHit* hit = SetEmHit(DataAdr(pG->room_data, 46), DataAdr(pG->room_data, 47), &pos, &ang, 2);

        if (hit) {
            hit->setBeetle(DataAdr(pG->room_data, 48), DataAdr(pG->room_data, 50), DataAdr(pG->room_data, 49));
        }
    }
    if (isEnglishUS()) {
        SceAtSetEnable(0x84, false);
        SceAtSetEnable(0x86, false);
        SceAtSetEnable(0x87, false);
        SceAtSetEnable(0x88, false);
        SceAtSetEnable(0x89, false);
    } else {
        SceAtSetEnable(0x94, false);
        SceAtSetEnable(0x95, false);
    }
}

void R31bMain()
{
    if (RSF_CK(pG->room_no, RSF_BOSS_DEAD)) {
        return;
    }
    if (RSF_CK(pG->room_no, RSF_BOSS_CAME)) {
        if (!RSF_CK(pG->room_no, RSF_BLOCK0_FALLEN)) {
            checkTarget(0, RSF_SHUTTER0_OPEN, 0);
            checkTarget(1, RSF_SHUTTER1_OPEN, 1);
        }
        if (!RSF_CK(pG->room_no, RSF_BLOCK1_FALLEN)) {
            checkTarget(2, RSF_SHUTTER2_OPEN, 2);
            checkTarget(3, RSF_SHUTTER3_OPEN, 3);
            checkTarget(4, RSF_SHUTTER4_OPEN, 4);
        }
        if (!RSF_CK(pG->room_no, RSF_BLOCK2_FALLEN)) {
            checkTarget(5, RSF_SHUTTER5_OPEN, 5);
        }
        cEm32* em = (cEm32*)pWork->boss.getPtr();
        if (em) {
            u32 no = em->getBreakNo();

            if (no != 0xFF) {
                u8 block = no / FLOOR_NUM;
                u8 floor = no % FLOOR_NUM;

                setFloor(block, floor, 0);
            }
            no = em->getBreakNo2();
            if (no != 0xFF) {
                setPanel(no, 0);
            }
            if (!RSF_CK(pG->room_no, RSF_ESCAPED) && Flg_ck(pG->loop_flag, 0)) {
                SceExec(SCE_TASK_ANY, (void*)shutterEscape, NULL, 0, SCE_PRIORITY_2, NULL);
            }
            if (!RSF_CK(pG->room_no, RSF_BOSS_DEAD) && RSF_CK(pG->room_no, RSF_GATE_SHUT) && em->hp <= 0) {
                SceExec(SCE_TASK_ANY, (void*)bossDie, NULL, 0, SCE_PRIORITY_2, NULL);
            }
        }
    }
}

/* The boss comes. */
static void bossTask()
{
    if (RSF_CK(pG->room_no, RSF_BOSS_CAME)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_BOSS_CAME);
    SceAtSetEnable(4, false);
    SceEventStart(false);
    EvtMgr.EvtPosSet(-21730.0f, 0.0f, 3800.0f, 2.81f);
    EvtMgr.EvtReadExec("event/evd/r31bs00.evd", 0, 0);
    setLight(1);
    Vec pos = { -21730.0f, 0.0f, 3800.0f };
    Vec ang = { 0.0f, 2.81f, 0.0f };
    pPL->setPos(pos);
    pPL->setAng(ang);
    SceEventEnd(0);
    SCF_ON(SCENARIO_FLAG_51);
    GamePointBossReset();
    pWork->boss.setEm(0x14, -1, false, true, true);
    cEm* em = pWork->boss.getPtr();
    if (em) {
        Cckpt.life_meter.boss = em;
    }
    EstSet(NULL, -1, NULL, NULL, 1, 3, 0x2001, 3, NULL, NULL);
    if (pG->pl_costume != 4) {
        EstSet(pPL, -1, NULL, NULL, 3, 0x2A, 1, 0xF, NULL, NULL);
    }
    EstSet(pPL, -1, NULL, NULL, 3, 0x2B, 1, 0xF, NULL, NULL);
    int num = SMD_NUM;
    for (int i = 0; i < num; i++) {
        SmdSetTrans(hide_tbl[i], 1);
    }
    SmdSetTrans(5, 0);
    SmdSetTrans(0x87, 0);
    SceExit();
}

/* A voice, and a look at the place. */
static void messageTask()
{
    if (RSF_CK(pG->room_no, RSF_VOICE_HEARD)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_VOICE_HEARD);
    SceAtSetEnable(0x25, false);
    SceEventStart(true);
    SceSetEventCancel(true, (void*)messageCancel, NULL, -1, true);
    pWork->str = SndStrReq(0, 0x2E, 0x80000003, 0, 0, 0.0f);
    CamCtrl.CutCall(0x28);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    messageEnd();
}

static void messageCancel()
{
    FadeOut(0, 0);
    if (pWork->str != 0xFFFFFFFF) {
        SndStrStopBlock(pWork->str);
        pWork->str = 0xFFFFFFFF;
    }
    FadeIn(0, 10);
    messageEnd();
}

static void messageEnd()
{
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The levers: two in each block. */
static void leverTask(int no)
{
    if (no == 0) {
        pullLever(0, RSF_LEVER0_PULLED, 2, 0x11, 2);
    }
    if (no == 1) {
        pullLever(1, RSF_LEVER1_PULLED, 2, 0x12, 0x11);
    }
    if (no == 2) {
        pullLever(2, RSF_LEVER2_PULLED, 2, 0x15, 0x19);
    }
    if (no == 3) {
        pullLever(3, RSF_LEVER3_PULLED, 2, 0x16, 0x18);
    }
    if (no == 4) {
        pullLever(4, RSF_LEVER4_PULLED, 2, 0x1C, 0x1B);
    }
    if (no == 5) {
        pullLever(5, RSF_LEVER5_PULLED, 2, 0x1D, 0x1D);
    }
}

static void pullLever(int no, int flag, int need, int at, int cut)
{
    if (RSF_CK(pG->room_no, flag)) {
        SceExit();
    }
    RSF_ON(pG->room_no, flag);
    SceAtSetEnable(at, false);
    pWork->lever_num++;
    SceEventStart(true);
    SceSetEventCancel(true, (void*)leverEnd, (void*)no, -1, true);
    pWork->se = 0;
    if (cut != -1) {
        CamCtrl.CutCall(cut);
    }
    SndCall(6, 3, &pPL->pos, 0, 0, NULL);
    if (pWork->lever_num >= need) {
        SceMesSet(1, 0x20, 1, 100, mesBottom());
        SndCall(6, 2, &pPL->pos, 0, 0, NULL);
        SceMesSet(6, 0x20, 1, 100, mesBottom());
    } else {
        SceMesSet(0, 0x20, 1, 100, mesBottom());
    }
    if (no == 4) {
        CamCtrl.CutCall(0xF);
        cObj* obj = SmdGetObjPtr(0x93);
        if (obj) {
            pWork->se = SndCall(6, 4, &obj->pos, 0, 0, NULL);
            for (int i = 0; i < 30; i++) {
                obj->setPos(obj->pos.x, i * (SHUTTER_UP - SHUTTER_DOWN) / 30.0f + SHUTTER_DOWN, obj->pos.z);
                SceSleep(1);
            }
            SndCall(6, 5, &obj->pos, 0, 0, NULL);
            pWork->se = 0;
        }
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    leverEnd(no);
}

static void leverEnd(int no)
{
    if (no == 0) {
        pullLeverEnd(0, 0, RSF_LEVERS0_DONE, 0x65, 2, 3, 2, 0xD, 4);
    }
    if (no == 1) {
        pullLeverEnd(1, 0, RSF_LEVERS0_DONE, 0x65, 2, 3, 2, 0xC, 4);
    }
    if (no == 2) {
        pullLeverEnd(2, 1, RSF_LEVERS1_DONE, 0x66, 2, 3, 4, 0x10, 5);
    }
    if (no == 3) {
        pullLeverEnd(3, 1, RSF_LEVERS1_DONE, 0x66, 2, 3, 4, 0x11, 5);
    }
    if (no == 4) {
        pullLeverEnd(4, 2, RSF_LEVERS2_DONE, 0x67, 2, 3, 6, 0x1A, 6);
    }
    if (no == 5) {
        pullLeverEnd(5, 2, RSF_LEVERS2_DONE, 0x67, 2, 3, 6, 0x15, 6);
    }
}

/* With the last lever of a block its door can be opened, and the clock runs. */
static void pullLeverEnd(int no, int block, int flag, int door, int need, int next, int light, int kind, int eff)
{
    bool all = false;

    LightMgr.offKind(kind);
    if (pWork->lever_num >= need) {
        pWork->lever_num = 0;
        all = true;
        RSF_ON(pG->room_no, flag);
        Flg_on(pG->door_flag, door);
        setLight(light);
        deleteEffect(1, eff);
        EstSet(NULL, -1, NULL, NULL, 1, block + 0xE, 1, block + 0x56, NULL, NULL);
        SceExec(SCE_TASK_ANY, (void*)clockTask, (void*)block, 0, SCE_PRIORITY_2, NULL);
    }
    deleteEffect(1, no + 0x50);
    cEm32* em = (cEm32*)pWork->boss.getPtr();
    if (em) {
        em->setNext(next);
    }
    if (no == 4) {
        cObj* obj = SmdGetObjPtr(0x93);
        if (obj) {
            int sat = 11;

            obj->setPos(obj->pos.x, SHUTTER_UP, obj->pos.z);
            setSatCoord(obj, sat);
            if (pWork->se) {
                SndCall(6, 5, &obj->pos, 0, 0, NULL);
                pWork->se = 0;
            }
        }
        SceExec(SCE_TASK_ANY, (void*)bossLook, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (block == 2 && all) {
        lightOn();
        LightMgr.update(0x21, -1);
        STA_ON(STATUS_FLAG_49);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* A shutter goes up when the player has shot at its switch. */
static void shutterTask(int no)
{
    if (no == 0) {
        openShutter(0, RSF_SHUTTER0_OPEN, 0xBA, 5, 0xB8, 0, 0xE, 0x12, 0x13);
    }
    if (no == 1) {
        openShutter(1, RSF_SHUTTER1_OPEN, 0xBB, 6, 0xB9, 1, 0xF, 0x13, 0x14);
    }
    if (no == 2) {
        openShutter(2, RSF_SHUTTER2_OPEN, 0xC0, 7, 0xC3, 2, 0x12, 0x17, 0x17);
    }
    if (no == 3) {
        openShutter(3, RSF_SHUTTER3_OPEN, 0xC1, 8, 0xC5, 3, 0x13, 0x15, 0x18);
    }
    if (no == 4) {
        openShutter(4, RSF_SHUTTER4_OPEN, 0xC6, 9, 0xC8, 4, 0x14, 0x16, 0x19);
    }
    if (no == 5) {
        openShutter(5, RSF_SHUTTER5_OPEN, 0x97, 10, 0x98, 5, 0x16, 0x1C, 0x1E);
    }
}

static void openShutter(int no, int flag, int obj_no, int sat, int target_no, int target, int kind, int cut, u32 at)
{
    cObj* obj;

    RSF_ON(pG->room_no, RSF_SHUTTER_SEEN);
    if (RSF_CK(pG->room_no, flag)) {
        SceExit();
    }
    RSF_ON(pG->room_no, flag);
    LightMgr.offKind(kind);
    SmdSetTrans(target_no, 0);
    SceAtSetEnable(at, false);
    deleteEffect(1, no + 0x59);
    obj = SmdGetObjPtr(target_no);
    if (obj) {
        Vec ang = obj->ang;

        ang.y += 3.1415927f;
        ang.y = LIMIT_ANGLE(ang.y);
        EstSet(NULL, -1, &obj->pos, &ang, 1, 2, 1, 2, NULL, NULL);
    }
    pWork->se = 0;
    if (pWork->target[target]) {
        pWork->target[target]->hp = 0;
    }
    if (!RSF_CK(pG->room_no, RSF_SHUTTER_SEEN)) {
        SceEventStart(true);
        SceSetEventCancel(true, (void*)shutterEnd, (void*)no, -1, true);
    }
    if (!RSF_CK(pG->room_no, RSF_SHUTTER_SEEN) && cut != -1) {
        CamCtrl.CutCall(cut);
    }
    obj = SmdGetObjPtr(obj_no);
    if (obj) {
        pWork->se = SndCall(6, 4, &obj->pos, 0, 0, NULL);
        for (int i = 0; i < 30; i++) {
            obj->setPos(obj->pos.x, i * (SHUTTER_UP - SHUTTER_DOWN) / 30.0f + SHUTTER_DOWN, obj->pos.z);
            setSatCoord(obj, sat);
            SceSleep(1);
        }
        SndCall(6, 5, &obj->pos, 0, 0, NULL);
        pWork->se = 0;
    }
    if (!RSF_CK(pG->room_no, RSF_SHUTTER_SEEN)) {
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
    }
    if (!RSF_CK(pG->room_no, RSF_SHUTTER_SEEN)) {
        SceSetEventCancel(false, NULL, NULL, -1, true);
    }
    shutterEnd(no);
}

static void shutterEnd(int no)
{
    if (no == 0) {
        openShutterEnd(0, 0x13, 0xBA, 5);
    }
    if (no == 1) {
        openShutterEnd(1, 0x14, 0xBB, 6);
    }
    if (no == 2) {
        openShutterEnd(2, 0x17, 0xC0, 7);
    }
    if (no == 3) {
        openShutterEnd(3, 0x18, 0xC1, 8);
    }
    if (no == 4) {
        openShutterEnd(4, 0x19, 0xC6, 9);
    }
    if (no == 5) {
        openShutterEnd(5, 0x1E, 0x97, 10);
    }
}

static void openShutterEnd(int no, int at, int obj_no, int sat)
{
    cObj* obj = SmdGetObjPtr(obj_no);

    if (obj) {
        obj->setPos(obj->pos.x, SHUTTER_UP, obj->pos.z);
        setSatCoord(obj, sat);
        if (pWork->se) {
            SndCall(6, 5, &obj->pos, 0, 0, NULL);
            pWork->se = 0;
        }
    }
    SceAtSetEnable(at, false);
    if (!RSF_CK(pG->room_no, RSF_SHUTTER_SEEN)) {
        CamCtrl.Comeback(0);
        SceEventEnd(0);
    }
    SceExit();
}

static void clockTask(int no)
{
    if (no == 0) {
        startClock(0, 2, 900);
    }
    if (no == 1) {
        startClock(1, 5, 900);
    }
    if (no == 2) {
        startClock(2, 8, 900);
    }
}

/* 30 seconds until the block falls. */
static void startClock(int no, int flag, int time)
{
    RMF_ON(RMF_CLOCK_RUNS);
    Cckpt.getCountDown()->frameIn();
    Cckpt.startCountDown(0, 30, 0);
    Cckpt.getCountDown()->warnTime(0, 10, 0);
    for (int i = 0;; i++) {
        if (!RMF_CK(RMF_CLOCK_RUNS)) {
            Cckpt.stopCountDown();
            Cckpt.getCountDown()->frameOut();
            break;
        }
        if (Cckpt.getCountDown()->isEnd() == true && !RMF_CK(RMF_DOOR_OPENS)) {
            RMF_ON(RMF_TIME_UP);
            SceExec(SCE_TASK_ANY, (void*)fallTask, (void*)no, 0, SCE_PRIORITY_2, NULL);
            break;
        }
        if (i % 90 == 0) {
            SndCall(6, 10, NULL, 0, 0, NULL);
        }
        SceSleep(1);
    }
    SceExit();
}

static void doorTask(int no)
{
    if (no == 0) {
        openDoor(0, RSF_LEVERS0_DONE, RSF_DOOR0_OPEN, 3, 3, 0x24, 3, 0x13, 0xD5, 4);
    }
    if (no == 1) {
        openDoor(1, RSF_LEVERS1_DONE, RSF_DOOR1_OPEN, 6, 8, 0x25, 5, 0x31, 0xD6, 5);
    }
    if (no == 2) {
        openDoor(2, RSF_LEVERS2_DONE, RSF_DOOR2_OPEN, 8, 0xA, 0xA, 7, 0x4F, 0xD7, 5);
    }
}

/* The door out of a block. */
static void openDoor(int no, int flag, int open_flag, int at, int cut, int cut2, int light, int door0, int door1,
                     int eff)
{
    if (RSF_CK(pG->room_no, flag)) {
        if (RMF_CK(RMF_TIME_UP)) {
            SceExit();
        }
        if (RSF_CK(pG->room_no, open_flag)) {
            SceExit();
        }
        RSF_ON(pG->room_no, open_flag);
        SceAtSetEnable(at, false);
        if (no != 2) {
            RMF_OFF(RMF_CLOCK_RUNS);
        }
        SceEventStart(false);
        RMF_ON(RMF_DOOR_OPENS);
        pWork->se = 0;
        RMF_OFF(RMF_CANCEL_DOOR);
        SceSetEventCancel(true, (void*)doorEnd, (void*)no, RMF_CANCEL_DOOR, true);
        if (cut != -1) {
            CamCtrl.CutCall(cut);
        }
        cObj* obj0 = SmdGetObjPtr(door0);
        cObj* obj1 = SmdGetObjPtr(door1);
        if (obj0 && obj1) {
            pWork->se = SndCall(6, 9, &obj0->pos, 0, 0, NULL);
            for (int i = 0; i < 60; i++) {
                float z = i * -4000.0f / 60.0f + 1277.0f;

                obj0->setPos(obj0->pos.x, obj0->pos.y, z);
                obj1->setPos(obj1->pos.x, obj1->pos.y, z);
                SceSleep(1);
            }
        }
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        deleteEffect(1, no + 0x56);
        if (no == 1) {
            deleteEffect(1, 0x5C);
        }
        if (no == 2) {
            if (cut != -1) {
                CamCtrl.CutCall(0x23);
            }
            cObj* rope = pWork->rope;
            if (rope) {
                SndCall(6, 0x12, &rope->pos, 0, 0, NULL);
                rope->setNoSuspend(1);
                rope->setPos(0.0f, 0.0f, 0.0f);
                rope->setAng(0.0f, 0.0f, 0.0f);
                MotionSetCore(rope, &rope->motion, (void*)DataAdr(pG->room_data, 44), NULL, 0, 1, 0);
            }
            for (int i = 0; i < 120; i++) {
                SceSleep(1);
            }
        } else {
            if (cut2 != -1) {
                CamCtrl.CutCall(cut2);
            }
            EstSet(NULL, -1, NULL, NULL, 1, eff, 0x2001, 0, NULL, NULL);
            pPL->beginEvent(0);
            pPL->setNoSuspend(1);
            Vec pos[3] = { { -10850.0f, 0.0f, 1500.0f }, { 8150.0f, 0.0f, 1500.0f }, { 26650.0f, 0.0f, 1500.0f } };
            pPL->setPos(pos[no]);
            pPL->setAng(0.0f, 1.5f, 0.0f);
            SndCall(6, 0xF, NULL, 0, 0, NULL);
            for (int i = 0; CamCtrl.IsMotionEnd() != true; i++) {
                if (i >= 15) {
                    moveBlock(no, 500.0f);
                }
                SceSleep(1);
            }
            pPL->setNoSuspend(0);
        }
        SceSetEventCancel(false, NULL, NULL, -1, true);
        doorEnd(no);
    } else {
        cObj* obj = SmdGetObjPtr(door0);

        if (obj) {
            SndCall(6, 1, &obj->pos, 0, 0, NULL);
        }
        SceMesSet(3, 0, 1, 100, mesBottom());
        SceSleep(1);
        SceExit();
    }
}

static void doorEnd(int no)
{
    if (pWork->se) {
        SndStop(pWork->se, 0);
    }
    if (no == 0) {
        openDoorEnd(0, 0, 3, 0x13, 0xD5, 0);
    }
    if (no == 1) {
        openDoorEnd(1, 1, 5, 0x31, 0xD6, 1);
    }
    if (no == 2) {
        openDoorEnd(2, 2, 7, 0x4F, 0xD7, 2);
    }
}

static void openDoorEnd(int no, int next, int light, int door0, int door1, int sat)
{
    cObj* obj0 = SmdGetObjPtr(door0);
    cObj* obj1 = SmdGetObjPtr(door1);

    if (obj0 && obj1) {
        obj0->setPos(obj0->pos.x, obj0->pos.y, -2723.0f);
        obj1->setPos(obj1->pos.x, obj1->pos.y, -2723.0f);
        setSatCoord(obj0, sat);
    }
    setLight(light);
    RMF_OFF(RMF_DOOR_OPENS);
    deleteEffect(1, no + 0x56);
    if (no == 1) {
        deleteEffect(1, 0x5C);
    }
    if (no != 2) {
        cEm32* em = (cEm32*)pWork->boss.getPtr();
        if (em) {
            em->setNext(next);
        }
        if (RMF_CK(RMF_CANCEL_DOOR)) {
            fallEnd(no);
            return;
        }
        SceExec(SCE_TASK_ANY, (void*)fallTask, (void*)no, 0, SCE_PRIORITY_2, NULL);
    }
    pPL->setNoSuspend(0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void fallTask(int no)
{
    if (no == 0) {
        fallBlock(0, RSF_BLOCK0_FALLEN, 0xB);
    }
    if (no == 1) {
        fallBlock(1, RSF_BLOCK1_FALLEN, 0xC);
    }
    if (no == 2) {
        fallBlock(2, RSF_BLOCK2_FALLEN, 0xD);
    }
}

/* A block falls down; when the time is up, with the player on it. */
static void fallBlock(int no, int flag, int cut)
{
    if (RSF_CK(pG->room_no, flag)) {
        SceExit();
    }
    RSF_ON(pG->room_no, flag);
    SceEventStart(false);
    if (RMF_CK(RMF_TIME_UP)) {
        SndCall(6, 0x10, NULL, 0, 0, NULL);
        pPL->beginEvent(0);
        pPL->setNoSuspend(1);
        pPL->atari_info.off();
        Vec pos[3] = { { -14000.0f, 0.0f, 0.0f }, { 5000.0f, 0.0f, 0.0f }, { 23500.0f, 0.0f, 0.0f } };
        Vec ang = { 0.0f, 0.0f, 0.0f };
        pPL->setPos(pos[no]);
        pPL->setAng(ang);
        MotionSetCore(pPL, &pPL->motion, (void*)DataAdr(pG->room_data, 36), NULL, 0, 0x201, 0);
        while (!MotionGetState(pPL)) {
            SceSleep(1);
        }
        pPL->setNoSuspend(0);
        deleteEffect(1, no + 0x56);
        SndCall(6, 0xF, NULL, 0, 0, NULL);
    } else {
        SceSetEventCancel(true, (void*)fallEnd, (void*)no, -1, true);
    }
    if (cut != -1) {
        CamCtrl.CutCall(cut);
    }
    while (CamCtrl.IsMotionEnd() != true) {
        moveBlock(no, 900.0f);
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    fallEnd(no);
}

static void moveBlock(int no, float speed)
{
    int num = FallSmdTblNum[no];

    for (int i = 0; i < num; i++) {
        cObj* obj = SmdGetGroupObjPtr(FallSmdTbl[no][i]);

        do {
            obj->setPos(obj->pos.x, obj->pos.y - speed, obj->pos.z);
            obj = SmdGetGroupNext(obj);
        } while (obj);
    }
    num = FLOOR_NUM;
    for (int i = 0; i < num; i++) {
        cObj* obj = SmdGetGroupObjPtr(floor_tbl[no][i]);

        do {
            obj->setPos(obj->pos.x, obj->pos.y - speed, obj->pos.z);
            obj = SmdGetGroupNext(obj);
        } while (obj);
    }
}

static void fallEnd(int no)
{
    if (no == 0) {
        fallBlockEnd(0, 0x13, 0, 2);
    }
    if (no == 1) {
        fallBlockEnd(1, 0x31, 1, 5);
    }
    if (no == 2) {
        fallBlockEnd(2, 0x4F, 2, 8);
    }
}

static void fallBlockEnd(int no, int obj_no, int sat, int flag)
{
    RSF_ON(pG->room_no, flag);
    deleteBlock(no);
    cObj* obj = SmdGetObjPtr(obj_no);
    if (obj) {
        if (pWork->sat[sat]) {
            pWork->sat[sat]->setCoord(pWork->fall_pos[sat], obj->ang);
        }
        if (pWork->eat[sat]) {
            pWork->eat[sat]->setCoord(pWork->fall_pos[sat], obj->ang);
        }
    }
    if (RMF_CK(RMF_TIME_UP)) {
        pPL->atari_info.on();
        DiedemoExec(0, 0);
        SceExit();
        return;
    }
    pPL->setPos(PlPos[no]);
    pPL->setAng(0.0f, 1.5f, 0.0f);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The block is not there any more. */
static void deleteBlock(int no)
{
    int num = FallSmdTblNum[no];

    for (int i = 0; i < num; i++) {
        SmdSetTrans(FallSmdTbl[no][i], 0);
    }
    num = FLOOR_NUM;
    for (int i = 0; i < num; i++) {
        SmdSetTrans(floor_tbl[no][i], 0);
    }
    if (no == 0) {
        satOff(pWork->eat[13]);
        satOff(pWork->eat[0]);
        satOff(pWork->eat[5]);
        satOff(pWork->eat[6]);
        SceAtSetEnable(0x8A, false);
        SceAtSetEnable(0x8D, false);
    }
    if (no == 1) {
        satOff(pWork->eat[14]);
        satOff(pWork->eat[1]);
        satOff(pWork->eat[7]);
        satOff(pWork->eat[8]);
        satOff(pWork->eat[9]);
        SceAtSetEnable(0x8C, false);
        SceAtSetEnable(0x8E, false);
    }
    if (no == 2) {
        satOff(pWork->eat[15]);
        satOff(pWork->eat[2]);
        satOff(pWork->eat[10]);
        satOff(pWork->eat[11]);
        satOff(pWork->eat[12]);
    }
}

/* The player leaves the last block on the rope; it falls with the boss. */
static void ropeTask()
{
    int no = 2;

    if (RSF_CK(pG->room_no, RSF_BLOCK2_FALLEN)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_BLOCK2_FALLEN);
    SceAtSetEnable(0x22, false);
    RMF_OFF(RMF_CLOCK_RUNS);
    STA_ON(STATUS_FLAG_46);
    SceEventStart(false);
    SYS_ON(SYSTEM_FLAG_15);
    pWork->str = SndStrPlayBlock(1, 0x34, 0.0f);
    SYS_OFF(SYSTEM_FLAG_15);
    SceSetEventCancel(true, (void*)ropeEnd, NULL, -1, true);
    cEm32* em = (cEm32*)pWork->boss.getPtr();
    if (em) {
        em->setNext(2);
        em->setNoSuspend(1);
        em->setPos(0.0f, 0.0f, 0.0f);
        em->setAng(0.0f, 0.0f, 0.0f);
    }
    cObj* rope = pWork->rope;
    if (rope) {
        rope->setNoSuspend(1);
        rope->setPos(0.0f, 0.0f, 0.0f);
        rope->setAng(0.0f, 0.0f, 0.0f);
        MotionSetCore(rope, &rope->motion, (void*)DataAdr(pG->room_data, 41), NULL, 0, 1, 0);
    }
    pPL->beginEvent(0);
    pPL->setNoSuspend(1);
    pPL->setPos(0.0f, 0.0f, 0.0f);
    pPL->setAng(0.0f, 0.0f, 0.0f);
    MotionSetCore(pPL, &pPL->motion, (void*)DataAdr(pG->room_data, 37), NULL, 0, 0x201, 0);
    EstSet(NULL, -1, NULL, NULL, 1, 0xA, 0x2001, 8, NULL, NULL);
    SmdSetTrans(0x4D, 0);
    SmdSetTrans(0x95, 0);
    SmdSetTrans(0x98, 0);
    int num = FallSmdTblNum[no];
    for (int i = 0; i < num; i++) {
        cObj* obj = SmdGetGroupObjPtr(FallSmdTbl[no][i]);

        while (obj) {
            MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 38), NULL, 0, 0x201, 0);
            obj->be_flag |= BE_MOVE;
            obj = SmdGetGroupNext(obj);
        }
    }
    num = FLOOR_NUM;
    for (int i = 0; i < num; i++) {
        SmdSetTrans(floor_tbl[no][i], 0);
    }
    num = PANEL_NUM;
    for (int i = 0; i < num; i++) {
        SmdSetTrans(panel_tbl[i], 0);
        SmdSetTrans(broken_panel_tbl[i], 0);
    }
    int count = 0;
    while (!MotionGetState(pPL)) {
        if (count == 250) {
            FadeOut(2, 30);
            SndRoomStrStop(3);
        }
        count++;
        SceSleep(1);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    for (int i = 0; i < 20; i++) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    ropeEnd();
}

static void ropeEnd()
{
    int no = 2;

    SndStrReq(pWork->str, 8, 0, 0);
    deleteBlock(2);
    SndRoomStrStop(3);
    pPL->motionSet(pPL->mot_tbl[0], pPL->mot_tbl[1], pPL->mot_tbl[95], pPL->mot_tbl[96], 0, 0, 0);
    MotionMove(pPL, NULL);
    pPL->setNoSuspend(0);
    pPL->setPos(37120.0f, 4265.0f, -1500.0f);
    pPL->setAng(0.0f, 0.72f, 0.0f);
    cEm* em = pWork->boss.getPtr();
    if (em) {
        em->be_flag &= ~BE_TRANS;
        em->setNoSuspend(0);
    }
    cObj* rope = pWork->rope;
    if (rope) {
        MotionSetCore(rope, &rope->motion, (void*)DataAdr(pG->room_data, 45), NULL, 0, 1, 0);
    }
    int num = FallSmdTblNum[no];
    for (int i = 0; i < num; i++) {
        SmdSetTrans(FallSmdTbl[no][i], 0);
    }
    num = FLOOR_NUM;
    for (int i = 0; i < num; i++) {
        SmdSetTrans(floor_tbl[no][i], 0);
    }
    deleteEffect(0x2001, 8);
    lightOn();
    STA_OFF(STATUS_FLAG_49);
    FadeIn(2, 40);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    GameSave.save(pSaveData, -1);
    SceExit();
}

/* The player slips out under the shutter. */
static void shutterEscape()
{
    int flag = RSF_ESCAPED;
    int kind = 0x13;

    if (RSF_CK(pG->room_no, flag)) {
        SceExit();
    }
    RSF_ON(pG->room_no, flag);
    STA_ON(STATUS_FLAG_46);
    SceEventStart(false);
    LightMgr.onKind(kind);
    pWork->boss.setFlag(1);
    pWork->boss.setNoSuspend(true);
    pPL->beginEvent(0);
    pPL->setNoSuspend(1);
    pPL->setAng(0.0f, 3.1415927f, 0.0f);
    MotionSetCore(pPL, &pPL->motion, (void*)DataAdr(pG->room_data, 34), NULL, 0, 0x201, 0);
    pPL->setPos(-2357.5f, pPL->pos.y, -36.0f);
    Vec zero = { 0.0f, 0.0f, 0.0f };
    cObj* obj = SmdGetObjPtr(0xC1);
    if (obj) {
        SndCall(6, 0xE, &pPL->pos, 0, 0, NULL);
        pWork->shutter_pos = obj->pos;
        obj->setPos(zero);
        obj->be_flag |= BE_MOVE;
        MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 35), NULL, 0, 1, 0);
    }
    SceSetEventCancel(true, (void*)shutterEscapeEnd, NULL, -1, true);
    while (!MotionGetState(pPL)) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    shutterEscapeEnd();
}

static void shutterEscapeEnd()
{
    int sat = 8;

    if (pWork->target[3]) {
        pWork->target[3]->hp = 1;
    }
    SceAtSetEnable(0x18, true);
    cObj* obj = SmdGetObjPtr(0xC1);
    if (obj) {
        obj->setPos(pWork->shutter_pos.x, SHUTTER_DOWN, pWork->shutter_pos.z);
        setSatCoord(obj, sat);
        MotionClear(obj, 1);
    }
    pWork->boss.setNoSuspend(false);
    cEm32* em = (cEm32*)pWork->boss.getPtr();
    if (em) {
        em->setNext(6);
    }
    pPL->setNoSuspend(0);
    pPL->setPos(-1450.0f, 0.0f, 113.0f);
    pPL->setAng(0.0f, -0.48f, 0.0f);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    SceExit();
}

/* The boss on the other side of the shutter. */
static void bossLook()
{
    int flag = RSF_BOSS_SEEN;

    if (RSF_CK(pG->room_no, flag)) {
        SceExit();
    }
    RSF_ON(pG->room_no, flag);
    STA_ON(STATUS_FLAG_46);
    SceEventStart(false);
    CamCtrl.CutCall(0x22);
    pWork->boss.setFlag(1);
    pWork->boss.setNoSuspend(true);
    pPL->beginEvent(0);
    pPL->setNoSuspend(1);
    pPL->setPos(12696.0f, 0.0f, 7280.0f);
    pPL->setAng(0.0f, -2.4f, 0.0f);
    SceSetEventCancel(true, (void*)bossLookEnd, NULL, -1, true);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    bossLookEnd();
}

static void bossLookEnd()
{
    pWork->boss.setNoSuspend(false);
    cEm32* em = (cEm32*)pWork->boss.getPtr();
    if (em) {
        em->setNext(7);
    }
    pPL->setNoSuspend(0);
    pPL->endEvent(0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    SceExit();
}

/* The boss is back, and the gate closes behind the player. */
static void gateTask()
{
    int flag = RSF_GATE_SHUT;

    if (RSF_CK(pG->room_no, flag)) {
        SceExit();
    }
    RSF_ON(pG->room_no, flag);
    Flg_off(pG->door_flag, 0x69);
    STA_ON(STATUS_FLAG_46);
    SceEventStart(false);
    STA_ON(STATUS_FLAG_49);
    SYS_ON(SYSTEM_FLAG_15);
    SndRoomStrStart(1, 0, true);
    pWork->str = SndStrPlayBlock(1, 0x35, 0.0f);
    pPL->beginEvent(0);
    pPL->setNoSuspend(1);
    pPL->setPos(0.0f, 0.0f, 0.0f);
    pPL->setAng(0.0f, 0.0f, 0.0f);
    MotionSetCore(pPL, &pPL->motion, (void*)DataAdr(pG->room_data, 43), NULL, 0, 0x201, 0);
    cEm32* em = (cEm32*)pWork->boss.getPtr();
    if (em) {
        em->setNext(4);
        em->be_flag |= BE_TRANS;
    }
    pWork->boss.setFlag(1);
    pWork->boss.setNoSuspend(true);
    if (pPL) {
        EstSet(pPL, -1, NULL, NULL, 1, 0xB, 0x2001, 8, NULL, NULL);
    }
    if (em) {
        EstSet(em, -1, NULL, NULL, 1, 0xC, 0x2001, 8, NULL, NULL);
    }
    SceSleep(1);
    SYS_OFF(SYSTEM_FLAG_15);
    SceSetEventCancel(true, (void*)gateEnd, NULL, -1, true);
    for (int i = 0; i < 293; i++) {
        SceSleep(1);
    }
    cObj* obj = SmdGetObjPtr(0xEA);
    if (obj) {
        pWork->se = SndCall(6, 4, &obj->pos, 0, 0, NULL);
        for (int i = 0; i < 10; i++) {
            obj->setPos(obj->pos.x, i * -3000.0f / 10.0f + 7313.0f, obj->pos.z);
            SceSleep(1);
        }
        obj->setPos(obj->pos.x, 4313.0f, obj->pos.z);
        SndCall(6, 5, &obj->pos, 0, 0, NULL);
        pWork->se = 0;
    }
    while (!MotionGetState(pPL)) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    gateEnd();
}

static void gateEnd()
{
    SndStrReq(pWork->str, 8, 0, 0);
    deleteEffect(0x2001, 8);
    cObj* obj = SmdGetObjPtr(0xEA);
    if (obj) {
        int sat = 12;

        obj->setPos(obj->pos.x, 4313.0f, obj->pos.z);
        setSatCoord(obj, sat);
        if (pWork->se) {
            SndCall(6, 5, &obj->pos, 0, 0, NULL);
            pWork->se = 0;
        }
    }
    MotionClear(pPL, 0);
    MotionMove(pPL, NULL);
    pPL->setNoSuspend(0);
    pPL->setPos(54117.0f, 4266.0f, 13190.0f);
    pPL->setAng(0.0f, -2.147f, 0.0f);
    cEm32* em = (cEm32*)pWork->boss.getPtr();
    if (em) {
        em->setNext(5);
    }
    pWork->boss.setNoSuspend(false);
    STA_OFF(STATUS_FLAG_49);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    SceExit();
}

/* The boss is dead, the gate opens. */
static void bossDie()
{
    int flag = RSF_BOSS_DEAD;

    if (RSF_CK(pG->room_no, flag)) {
        SceExit();
    }
    RSF_ON(pG->room_no, flag);
    STA_ON(STATUS_FLAG_46);
    SceEventStart(false);
    SndRoomStrStop(3);
    pWork->boss.setNoSuspend(true);
    cEm32* em = (cEm32*)pWork->boss.getPtr();
    if (em) {
        while (!em->ckDie()) {
            SceSleep(1);
        }
    }
    CamCtrl.CutCall(0x1E);
    cObj* obj = SmdGetObjPtr(0xEA);
    if (obj) {
        pWork->se = SndCall(6, 4, &obj->pos, 0, 0, NULL);
        for (int i = 0; i < 60; i++) {
            obj->setPos(obj->pos.x, i * 3000.0f / 60.0f + 4313.0f, obj->pos.z);
            SceSleep(1);
        }
        obj->setPos(obj->pos.x, 7313.0f, obj->pos.z);
        SndCall(6, 5, &obj->pos, 0, 0, NULL);
        pWork->se = 0;
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    bossDieEnd();
}

static void bossDieEnd()
{
    cObj* obj = SmdGetObjPtr(0xEA);
    cEmDoor* door;

    if (obj) {
        int sat = 12;

        obj->setPos(obj->pos.x, 7313.0f, obj->pos.z);
        setSatCoord(obj, sat);
        if (pWork->se) {
            SndCall(6, 5, &obj->pos, 0, 0, NULL);
            pWork->se = 0;
        }
    }
    pWork->boss.setNoSuspend(false);
    getRoomEtcDoor(4, &door, 1);
    if (door) {
        door->setNormal();
    }
    SceAtSetEnable(0x24, false);
    Flg_on(pG->door_flag, 0x69);
    pPL->setPos(55080.0f, 4266.0f, 13710.0f);
    pPL->setAng(0.0f, -2.718f, 0.0f);
    pPL->matUpdate();
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    SceExit();
}

/* The gondola swings when it starts and when it stops. */
static void gondolaTask(int no)
{
    float speed_max = 100.0f;
    float speed_min = 10.0f;
    float accel = 2.0f;
    cObj* obj = SmdGetObjPtr(GONDOLA_OBJ);

    if (obj) {
        if (no == 0) {
            RSF_ON(pG->room_no, RSF_GONDOLA_OVER);
            SceAtSetEnable(0xF, false);
            SceAtSetEnable(0x10, true);
        } else {
            RSF_OFF(pG->room_no, RSF_GONDOLA_OVER);
            SceAtSetEnable(0xF, true);
            SceAtSetEnable(0x10, false);
        }
        SceEventStart(false);
        SceSetEventCancel(true, (void*)gondolaEnd, (void*)no, -1, true);
        pWork->se = 0;
        obj->setNoSuspend(1);
        obj->setPos(gondolaPos[0][no]);
        pPL->setNoSuspend(1);
        pPL->beginEvent(0);
        obj->setPos(gondolaPos[0][no].x, gondolaPos[0][no].y, gondolaPos[0][no].z);
        pPL->setPos(obj->pos.x, pPL->pos.y, obj->pos.z);
        pPL->setAng(pPL->ang.x, plAng[no], pPL->ang.z);
        float speed = 0.0f;
        bool is_fade = false;
        if (no == 0) {
            CamCtrl.CutCall(0x1F);
        } else {
            CamCtrl.CutCall(0x20);
        }
        pWork->se = SndCall(6, 0xB, &obj->pos, 0, 0, NULL);
        {
            float swing = 1.0f;
            float sub = 0.2f;

            for (int i = 0; i < 10; i++) {
                swing -= sub;
                if (swing < 0.1f) {
                    swing = 0.1f;
                }
                obj->setAng(obj->ang.x, obj->ang.y, fRand1_1() * swing * 3.1415927f / 180.0f);
                SceSleep(1);
            }
        }
        obj->setAng(0.0f, 0.0f, 0.0f);
        for (int i = 0;; i++) {
            speed += accel;
            if (speed > speed_max) {
                speed = speed_max;
            }
            if (no == 0) {
                obj->setPos(obj->pos.x - speed, obj->pos.y, obj->pos.z);
                pPL->setPos(obj->pos.x, pPL->pos.y, obj->pos.z);
            } else {
                obj->setPos(obj->pos.x + speed, obj->pos.y, obj->pos.z);
                pPL->setPos(obj->pos.x, pPL->pos.y, obj->pos.z);
            }
            if (!is_fade) {
                if (i == 90) {
                    FadeOut(2, 30);
                    is_fade = true;
                }
            } else if (!FadeCheck(2)) {
                break;
            }
            SceSleep(1);
        }
        obj->setNoSuspend(1);
        obj->setPos(gondolaPos[1][no]);
        pPL->setNoSuspend(1);
        pPL->beginEvent(0);
        float stop_dist = CalcStopDist(speed, accel);
        float dist = stop_dist + 4000.0f;
        if (no != 0) {
            dist = 0.0f - dist;
        }
        obj->setPos(gondolaPos[1][no].x + dist, gondolaPos[1][no].y, gondolaPos[1][no].z);
        pPL->setPos(obj->pos.x, pPL->pos.y, obj->pos.z);
        speed = speed_max;
        CamCtrl.Comeback(0);
        FadeIn(2, 30);
        for (;;) {
            if (fabsf(gondolaPos[1][no].x - obj->pos.x) < stop_dist) {
                speed -= accel;
                if (speed < speed_min) {
                    speed = speed_min;
                }
            }
            if (no == 0) {
                obj->setPos(obj->pos.x - speed, obj->pos.y, obj->pos.z);
                pPL->setPos(obj->pos.x, pPL->pos.y, obj->pos.z);
                if (obj->pos.x <= gondolaPos[1][0].x) {
                    break;
                }
                Vec v = { -speed, 0.0f, 0.0f };
                pG->camera_move = v;
            } else {
                obj->setPos(obj->pos.x + speed, obj->pos.y, obj->pos.z);
                pPL->setPos(obj->pos.x, pPL->pos.y, obj->pos.z);
                if (obj->pos.x >= gondolaPos[1][no].x) {
                    break;
                }
                Vec v = { speed, 0.0f, 0.0f };
                pG->camera_move = v;
            }
            SceSleep(1);
        }
        SndCall(6, 0xC, &obj->pos, 0, 0, NULL);
        pWork->se = 0;
        {
            float swing = 1.0f;
            float sub = 0.2f;

            for (int i = 0; i < 10; i++) {
                swing -= sub;
                if (swing < 0.1f) {
                    swing = 0.1f;
                }
                obj->setAng(obj->ang.x, obj->ang.y, fRand1_1() * swing * 3.1415927f / 180.0f);
                SceSleep(1);
            }
        }
        obj->setAng(0.0f, 0.0f, 0.0f);
        SceSetEventCancel(false, NULL, NULL, -1, true);
        gondolaEnd(no);
    }
}

static void gondolaEnd(int no)
{
    cObj* obj = SmdGetObjPtr(GONDOLA_OBJ);

    FadeKill((FADE_NO)2);
    if (obj) {
        obj->setPos(gondolaPos[1][no].x, gondolaPos[1][no].y, gondolaPos[1][no].z);
        obj->setAng(0.0f, 0.0f, 0.0f);
        pPL->setPos(obj->pos.x, pPL->pos.y, obj->pos.z);
        pPL->setAng(pPL->ang.x, plAng[no], pPL->ang.z);
        if (pWork->eat[16]) {
            pWork->eat[16]->setCoord(obj->pos, obj->ang);
        }
        if (pWork->se) {
            SndCall(6, 0xC, &obj->pos, 0, 0, NULL);
            pWork->se = 0;
        }
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void createDoor(int no)
{
    if (no == 0) {
        createDoorSat(0, 0x13, 0);
    }
    if (no == 1) {
        createDoorSat(1, 0x31, 1);
    }
    if (no == 2) {
        createDoorSat(2, 0x4F, 2);
    }
}

static void createDoorSat(int no, int obj_no, int sat)
{
    Vec vtx[4] = {
        { -130.0f, 0.0f, -2000.0f }, { 130.0f, 0.0f, -2000.0f }, { 130.0f, 0.0f, 2000.0f }, { -130.0f, 0.0f, 2000.0f }
    };
    float height = 5000.0f;
    cObj* obj = SmdGetObjPtr(obj_no);

    if (obj) {
        pWork->sat[sat] = SatMgr.create(&obj->pos, &obj->ang, vtx, height, 0, 0x100);
        pWork->eat[sat] = EatMgr.create(&obj->pos, &obj->ang, vtx, height, 0x40, 0x100);
        pWork->fall_pos[sat] = obj->pos;
    }
}

static void createShutter(int block)
{
    if (block == 0) {
        createShutterSat(0, 0xBA, 5, 0);
        createShutterSat(0, 0xBB, 6, 0);
        createTarget(0, 0xB8, 0);
        createTarget(0, 0xB9, 1);
    }
    if (block == 1) {
        createShutterSat(1, 0xC0, 7, 0);
        createShutterSat(1, 0xC1, 8, 1);
        createShutterSat(1, 0xC6, 9, 4);
        createTarget(1, 0xC3, 2);
        createTarget(1, 0xC5, 3);
        createTarget(1, 0xC8, 4);
    }
    if (block == 2) {
        createShutterSat(2, 0x97, 10, 0);
        createShutterSat(2, 0x93, 11, 3);
        createTarget(2, 0x98, 5);
    }
    if (block == 3) {
        createShutterSat(3, 0xEA, 12, 2);
    }
}

static void createShutterSat(int block, int obj_no, int sat, u8 type)
{
    Vec vtx0[4] = {
        { -1700.0f, 0.0f, -100.0f }, { 1700.0f, 0.0f, -100.0f }, { 1700.0f, 0.0f, 100.0f }, { -1700.0f, 0.0f, 100.0f }
    };
    Vec vtx1[4] = {
        { -100.0f, 0.0f, -1700.0f }, { 100.0f, 0.0f, -1700.0f }, { 100.0f, 0.0f, 1700.0f }, { -100.0f, 0.0f, 1700.0f }
    };
    Vec vtx2[4] = {
        { -2200.0f, 0.0f, -100.0f }, { 2200.0f, 0.0f, -100.0f }, { 2200.0f, 0.0f, 100.0f }, { -2200.0f, 0.0f, 100.0f }
    };
    Vec vtx3[4] = {
        { -1275.0f, 0.0f, -100.0f }, { 1375.0f, 0.0f, -100.0f }, { 1375.0f, 0.0f, 100.0f }, { -1375.0f, 0.0f, 100.0f }
    };
    Vec vtx4[4] = {
        { -1325.0f, 0.0f, -100.0f }, { 1325.0f, 0.0f, -100.0f }, { 1325.0f, 0.0f, 100.0f }, { -1325.0f, 0.0f, 100.0f }
    };
    float height = 0.0f;
    Vec* vtx = NULL;

    switch (type) {
    case 0:
        vtx = vtx0;
        height = 2500.0f;
        break;
    case 1:
        vtx = vtx1;
        height = 2500.0f;
        break;
    case 2:
        vtx = vtx2;
        height = 3500.0f;
        break;
    case 3:
        vtx = vtx3;
        height = 2500.0f;
        break;
    case 4:
        vtx = vtx4;
        height = 2500.0f;
        break;
    }
    cObj* obj = SmdGetObjPtr(obj_no);
    if (obj) {
        pWork->sat[sat] = SatMgr.create(&obj->pos, &obj->ang, vtx, height, 0, 0x100);
        pWork->eat[sat] = EatMgr.create(&obj->pos, &obj->ang, vtx, height, 0x40, 0x100);
    }
}

static void createTarget(int block, int obj_no, int target)
{
    cObj* obj = SmdGetObjPtr(obj_no);

    if (obj) {
        pWork->target[target] =
            SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &obj->pos, &obj->ang, 1);
        if (pWork->target[target]) {
            YarareInitCube(pWork->target[target], 0.0f, -400.0f, -150.0f, 300.0f, 800.0f, 150.0f, 0, 1);
        }
    }
}

static void checkTarget(int no, int flag, int target)
{
    if (!RSF_CK(pG->room_no, flag) && pWork->target[target] && pWork->target[target]->ckStatus() == 1) {
        SndCall(6, 8, &pWork->target[target]->pos, 0, 0, NULL);
        SceExec(SCE_TASK_ANY, (void*)shutterTask, (void*)no, 0, SCE_PRIORITY_2, NULL);
    }
}

static void setBossTask()
{
    SceSleep(1);
    pWork->boss.setEm(0x14, -1, false, true, true);
    cEm32* em = (cEm32*)pWork->boss.getPtr();
    if (em) {
        em->setNext(4);
        Cckpt.life_meter.boss = em;
    }
    SceExit();
}

static void lightOn()
{
    for (int i = 0; i < 27; i++) {
        LightMgr.onKind(i);
    }
}

/* The lights that are off, by how far the player has come. */
static void setLight(int no)
{
    lightOn();
    switch (no) {
    case 1:
        LightMgr.offKind(7);
        LightMgr.offKind(8);
        LightMgr.offKind(9);
        break;
    case 2:
        LightMgr.offKind(2);
        LightMgr.offKind(8);
        LightMgr.offKind(9);
        LightMgr.offKind(0xE);
        LightMgr.offKind(0xF);
        LightMgr.offKind(0xD);
        LightMgr.offKind(0xC);
        break;
    case 3:
        LightMgr.offKind(2);
        LightMgr.offKind(7);
        LightMgr.offKind(8);
        LightMgr.offKind(9);
        LightMgr.offKind(0xC);
        LightMgr.offKind(0xD);
        LightMgr.offKind(0xE);
        LightMgr.offKind(0xF);
        break;
    case 4:
        LightMgr.offKind(2);
        LightMgr.offKind(3);
        LightMgr.offKind(7);
        LightMgr.offKind(9);
        LightMgr.offKind(0xC);
        LightMgr.offKind(0xD);
        LightMgr.offKind(0xE);
        LightMgr.offKind(0xF);
        LightMgr.offKind(0x12);
        LightMgr.offKind(0x13);
        LightMgr.offKind(0x14);
        LightMgr.offKind(0x10);
        LightMgr.offKind(0x11);
        break;
    case 5:
        LightMgr.offKind(2);
        LightMgr.offKind(3);
        LightMgr.offKind(7);
        LightMgr.offKind(8);
        LightMgr.offKind(9);
        LightMgr.offKind(0xC);
        LightMgr.offKind(0xD);
        LightMgr.offKind(0xE);
        LightMgr.offKind(0xF);
        LightMgr.offKind(0x10);
        LightMgr.offKind(0x11);
        LightMgr.offKind(0x12);
        LightMgr.offKind(0x13);
        LightMgr.offKind(0x14);
        break;
    case 6:
        LightMgr.offKind(2);
        LightMgr.offKind(3);
        LightMgr.offKind(4);
        LightMgr.offKind(7);
        LightMgr.offKind(8);
        LightMgr.offKind(0xC);
        LightMgr.offKind(0xD);
        LightMgr.offKind(0xE);
        LightMgr.offKind(0xF);
        LightMgr.offKind(0x10);
        LightMgr.offKind(0x11);
        LightMgr.offKind(0x12);
        LightMgr.offKind(0x13);
        LightMgr.offKind(0x14);
        LightMgr.offKind(0x16);
        LightMgr.offKind(0x1A);
        LightMgr.offKind(0x15);
        break;
    case 7:
        LightMgr.offKind(2);
        LightMgr.offKind(3);
        LightMgr.offKind(4);
        LightMgr.offKind(7);
        LightMgr.offKind(8);
        LightMgr.offKind(9);
        LightMgr.offKind(0xC);
        LightMgr.offKind(0xD);
        LightMgr.offKind(0xE);
        LightMgr.offKind(0xF);
        LightMgr.offKind(0x10);
        LightMgr.offKind(0x11);
        LightMgr.offKind(0x12);
        LightMgr.offKind(0x13);
        LightMgr.offKind(0x14);
        LightMgr.offKind(0x15);
        LightMgr.offKind(0x16);
        LightMgr.offKind(0x1A);
        break;
    case 8:
        LightMgr.offKind(2);
        LightMgr.offKind(3);
        LightMgr.offKind(4);
        LightMgr.offKind(5);
        LightMgr.offKind(7);
        LightMgr.offKind(8);
        LightMgr.offKind(9);
        LightMgr.offKind(0xC);
        LightMgr.offKind(0xD);
        LightMgr.offKind(0xE);
        LightMgr.offKind(0xF);
        LightMgr.offKind(0x10);
        LightMgr.offKind(0x11);
        LightMgr.offKind(0x12);
        LightMgr.offKind(0x13);
        LightMgr.offKind(0x14);
        LightMgr.offKind(0x15);
        LightMgr.offKind(0x16);
        LightMgr.offKind(0x17);
        LightMgr.offKind(0x18);
        LightMgr.offKind(0x19);
        LightMgr.offKind(0x1A);
        break;
    }
}

static void setFloor(int block, int no, int on)
{
    if (block < 3 && no < FLOOR_NUM) {
        SmdSetTrans(floor_tbl[block][no], on);
    }
}

static void setPanel(int no, int on)
{
    if (no < PANEL_NUM) {
        if (on == 1) {
            SmdSetTrans(panel_tbl[no], 1);
            SmdSetTrans(broken_panel_tbl[no], 0);
        } else {
            SmdSetTrans(panel_tbl[no], 0);
            SmdSetTrans(broken_panel_tbl[no], 1);
        }
    }
}

void Evt_R31BS00_Func(Event* evt, u32)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        deleteEffect(0x2001, 3);
        SmdSetTrans(0x82, 0);
        SmdSetTrans(0x6B, 1);
        SmdSetTrans(0xF4, 0);
        break;
    case EVT_FUNC_MOVE:
        break;
    case EVT_FUNC_END:
        SmdSetTrans(0x82, 1);
        SmdSetTrans(0x6B, 0);
        SmdSetTrans(0xF4, 1);
        break;
    }
}
