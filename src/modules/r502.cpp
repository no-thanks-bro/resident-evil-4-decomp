#include "fade_white.h"
#include "new.h"
#include "flag_rsf.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "eff_sys.h"
#include "em10.h"
#include "em_hit.h"
#include "em_wrap.h"
#include "est.h"
#include "fade.h"
#include "game.h"
#include "read.h"
#include "geometry.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "player.h"
#include "ps2snd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "st5.h"
#include "vu0math.h"

#define EM_NUM 35

/* The height that the gate (object 200) moves, and the way of each half of the door behind the dial. */
#define GATE_HEIGHT 3300.0f
#define DOOR_WIDTH 220.0f

/* What the player puts into the big door, and what he finds first. */
#define ITEM_CREST 0x3C
#define ITEM_CREST_PART 0x76

/* The flags of the room that stay. */
enum {
    FLAG_CREST_SET = 2,
    FLAG_CREST = 3,
    FLAG_TAKEN = 4,
    FLAG_DIAL_DONE = 5,
    FLAG_GATE_SEEN = 7,
    FLAG_PART_TAKEN = 8,
    FLAG_FOUND = 9,
    FLAG_AMBUSH = 10,
    FLAG_GROUP_A = 11,
    FLAG_GROUP_B = 12,
    FLAG_AMBUSH_DONE = 13,
    FLAG_AGAIN_TAKEN = 14,
    FLAG_AGAIN_GROUP = 15,
    FLAG_AGAIN_LAST = 16,
    FLAG_DOOR_OPEN = 17
};

/* The flags until the next room; the numbers 0 to 6 are the lamps of the dial. */
enum {
    MFLAG_DIAL = 8,
    MFLAG_FOUND_END = 11,
    MFLAG_AGAIN_LAST = 12
};

struct R502_WORK {
    u8 bgm;                          /* 0x00: 1 = the music of the inner part plays */
    u8 field_0x01[7];                /* 0x01 */
    u8 eff_kind;                     /* 0x08 */
    u8 field_0x09[0xB];              /* 0x09 */
    float gate_y;                    /* 0x14 */
    cEmWrap em[EM_NUM];              /* 0x18 */
    int gate_se;                     /* 0x1BC */
    cEmHit* gate_hit;                /* 0x1C0 */
};

/* One of the seven places of the dial. */
struct R502_LAMP {
    u8 flag;                         /* 0x00 */
    u8 eff;                          /* 0x01 */
    u8 on;                           /* 0x02: has to shine at the end */
    u8 kind;                         /* 0x03: of the effect */
};

static R502_WORK* pWork;

static void targetTask();
static void crestTask();
static void gateEnd(int down);
static void gateMove(int down);
static void groupTaskA();
static void ambushTask();
static void ambushEnd();
static void takeTask();
void r502_initPuzzle(u32 dial_no, u32 door_no0, u32 door_no1, u32 mes);
static void turnDial(int num);
static void moveDoor(int close);
static void dialTask();
static void itemTask();
static void foundTask();
static void foundEvent();
static void foundEnd();
static void ambushSet();
static void mesTask();
static void groupTaskB();
static void bgmTask();
static void strTask();
static void scenarioTask();
static void deleteEm(u32 num);
static void gotoTask();
static int deleteFarEm(int num, int max, int mode, u32);
static void takeTaskAgain();
static void crestTaskAgain();
static void groupTaskAgain();
static void groupTaskAgainA();
static void groupTaskAgainB();
static void lastTaskAgain();
static void deleteFirstEm();
static void deleteEmFarSub(int no);
static void gateStart(int down);

/* The crest in the big door. */
inline void setCrestModel()
{
    cModel* item = SceAtItemModelPtr(0x96);
    if (item) {
        item->ang.y -= 1.178097f;
        item->light_info.flag = (item->light_info.flag & ~0x20) | 0x10;
        item->setNoSuspend(true);
        item->matUpdate();
    }
}

/* Something that lies behind the door of the dial. */
inline void setItemModel(u32 at)
{
    cModel* item = SceAtItemModelPtr(at);
    if (item) {
        item->ang.x -= 1.570796f;
        item->sca.x = item->sca.y = item->sca.z = 0.7f;
        item->setNoSuspend(true);
    }
}

void R502Init()
{
    pWork = (R502_WORK*)mem_calloc(sizeof(R502_WORK), NULL, 0, true, 13, 16);
    SceExec(20, (void*)bgmTask, NULL, 0, (SCE_PRIORITY)2, NULL);
    SceExec(20, (void*)strTask, NULL, 0, (SCE_PRIORITY)2, NULL);
    EmReadSearch(0x42, NULL, 0);
    SceAtSetEnable(0xA8, false);
    SceAtSetEnable(0xA9, false);
    SceAtSetEnable(0xAA, false);
    SceAtSetEnable(0xAB, false);
    SceAtSetEnable(0xAC, false);
    SceAtSetEnable(0x1E, false);
    r502_initPuzzle(0x31, 0x32, 0x33, 2);
    if (!RSF_CK(pG->room_no, FLAG_CREST_SET)) {
        SceAtDataSet_exec(4, (SCE_LEVEL)20, 0, (void*)crestTask, NULL, 1);
        SceAtSetEnable(0x18, false);
        SceAtSetEnable(0x96, false);
    } else {
        SceAtSetEnable(0x96, true);
        setCrestModel();
    }
    if (RSF_CK(pG->room_no, FLAG_PART_TAKEN)) {
        SceAtSetEnable(0xA, false);
        SceAtSetEnable(0x8C, true);
        cModel* item = SceAtItemModelPtr(0x8C);
        if (item) {
            item->setNoSuspend(true);
        }
    } else if (RSF_CK(pG->room_no, FLAG_DIAL_DONE)) {
        if (RSF_CK(pG->room_no, FLAG_DOOR_OPEN)) {
            SceAtDataSet_exec(0xA, (SCE_LEVEL)20, 0, (void*)takeTask, NULL, 1);
            SceAtPtr(0xA)->act_type = 0x28;
            float width = DOOR_WIDTH;
            cObj* door0 = SmdGetObjPtr(0x32);
            cObj* door1 = SmdGetObjPtr(0x33);
            door0->pos.x += width;
            door1->pos.x -= width;
        }
    } else {
        Flg_on(pG->item_flag, 116);
    }
    if (!RSF_CK(pG->room_no, FLAG_GROUP_A)) {
        SceAtDataSet_exec(0x1C, (SCE_LEVEL)20, 0, (void*)groupTaskA, NULL, 1);
    }
    SceAtDataSet_exec(2, (SCE_LEVEL)20, 0, (void*)ambushSet, NULL, 1);
    if (!RSF_CK(pG->room_no, FLAG_AMBUSH)) {
        SceAtSetEnable(0x1D, false);
    }
    SceAtDataSet_exec(0x1D, (SCE_LEVEL)20, 0, (void*)ambushTask, NULL, 1);
    SceAtSetEnable(2, false);
    SceAtSetEnable(0x14, false);
    SceAtDataSet_exec(1, (SCE_LEVEL)20, 0, (void*)mesTask, NULL, 1);
    if (!RSF_CK(pG->room_no, FLAG_GROUP_B)) {
        SceAtDataSet_exec(6, (SCE_LEVEL)20, 0, (void*)groupTaskB, NULL, 1);
    }
    SceAtSetEnable(0x1B, false);
    SceExec(20, (void*)gotoTask, NULL, 0, (SCE_PRIORITY)2, NULL);
    SceExec(20, (void*)targetTask, NULL, 0, (SCE_PRIORITY)2, NULL);
    SceExec(20, (void*)itemTask, NULL, 0, (SCE_PRIORITY)2, NULL);
    SceExec(20, (void*)scenarioTask, NULL, 0, (SCE_PRIORITY)2, NULL);
    SceAtSetActColor(4, (SCEAT_ACT_COL)1);
    SmdGetObjPtr(200)->be_flag &= ~2;
    SmdGetObjPtr(200)->pos.y -= GATE_HEIGHT;
    SceAtSetEnable(0x15, false);
    SceAtSetEnable(0x16, false);
    pWork->gate_y = SmdGetObjPtr(200)->pos.y;
    pWork->em[3].setEm(0x2D, -1, false, true, true);
    pWork->em[10].setEm(0x77, -1, false, true, true);
    pWork->em[11].setEm(0x91, -1, false, true, true);
    pWork->em[12].setEm(0x92, -1, false, true, true);
    pWork->em[31].setEm(0x57, -1, false, true, true);
    pWork->em[14].setEm(0x94, -1, false, true, true);
    pWork->em[15].setEm(0x95, -1, false, true, true);
    pWork->em[33].setEm(0x60, -1, false, true, true);
    pWork->em[32].setEm(0x5F, -1, false, true, true);
    pWork->em[22].setEm(0x9C, -1, false, true, true);
    pWork->em[23].setEm(0x9D, -1, false, true, true);
    pWork->em[24].setEm(0x9E, -1, false, true, true);
}

void R502Main()
{
}

/* A thing that sounds when it is hit, and that the camera then shows. */
static void targetTask()
{
    Vec pos = { 36794.0f, 24251.0f, -23146.0f };
    Vec ang = { 0.0f, -1.1920075f, 0.0f };
    cEmHit* hit = SetEmHit(DataAdr(pG->field_0x50, 8), DataAdr(pG->field_0x50, 9), &pos, &ang, 1);

    YarareInitCube(hit, 0.0f, 0.0f, 500.0f, 1000.0f, 3000.0f, 1000.0f, 0, 1);
    for (;;) {
        if (hit->ckStatus() == 1) {
            switch (hit->dmg_info.kind) {
            case 13:
            case 15:
            case 18:
            case 19:
                SndCall(6, 13, &pos, 0, 0, NULL);
                break;
            default:
                SndCall(6, 12, &pos, 0, 0, NULL);
                break;
            }
            SceEventStart(true);
            SceUpCut(1, 0x15, 0, (UP_CUT_ATTR)4);
            CamCtrl.Comeback(0);
            SceEventEnd(0);
        }
        SceSleep(1);
    }
}

/* The big door, as long as the crest is missing. */
static void crestTask()
{
    if (!SceCheckEventStart()) {
        SceExit();
    }
    SceUpCut(0, 0x16, 7, (UP_CUT_ATTR)4);
    SCF_ON(SCENARIO_FLAG_BB);
    if (ItemMgr.num(ITEM_CREST) == 1) {
        FadeOut(1, 0);
        SubScreenOpen((SS_OPEN_FLAG)0x80, (SS_ATTR_FLAG)1);
    }
    CamCtrl.Comeback(0);
    SceExit();
}

/* The gate stands up or down, also when the player leaves the scene out. */
static void gateEnd(int down)
{
    EffectEspDelete(1, 4, NULL, NULL);
    if (pWork->gate_se) {
        SndStop(pWork->gate_se, 0);
        pWork->gate_se = 0;
    }
    if (down == 0) {
        SmdGetObjPtr(200)->be_flag |= 2;
        SceAtSetEnable(0x14, true);
        Vec ang = SmdGetObjPtr(200)->ang;
        ang.y += 1.5707964f;
        ang.y = LIMIT_ANGLE(ang.y);
        pWork->gate_hit = SetEmHit(DataAdr(pG->field_0x50, 8), DataAdr(pG->field_0x50, 9), &SmdGetObjPtr(200)->pos, &ang, 1);
        if (pWork->gate_hit) {
            pWork->gate_hit->atari_info.init(0.0f, 0.0f, 0.0f, 300.0f, 1500.0f, 1500.0f, 1500.0f, 0, 2, 0);
            pWork->gate_hit->atari_info.setPriority((cAtariInfo::PRIORITY)3);
            pWork->gate_hit->atari_info.offSca();
        }
        SceAtSetEnable(0x1B, true);
        SceAtSetEnable(0x15, true);
        SceAtSetEnable(0x16, true);
        SmdGetObjPtr(200)->pos.y = pWork->gate_y + GATE_HEIGHT;
        SmdGetObjPtr(200)->matUpdate();
    } else {
        if (pWork->gate_hit) {
            EmMgr.destroy(pWork->gate_hit);
            pWork->gate_hit = NULL;
        }
        SceAtSetEnable(0x14, false);
        SceAtSetEnable(0x1B, false);
        SmdGetObjPtr(200)->pos.y = pWork->gate_y;
        SmdGetObjPtr(200)->matUpdate();
        SmdGetObjPtr(200)->be_flag &= ~2;
    }
    if (!RSF_CK(pG->room_no, FLAG_GATE_SEEN)) {
        Vec pos0 = { 44010.0f, 10780.0f, -25640.0f };
        Vec pos1 = { 42740.0f, 10800.0f, -25240.0f };

        pWork->em[17].setPos(pos0);
        pWork->em[21].setPos(pos1);
        pWork->em[17].setNoSuspend(false);
        pWork->em[21].setNoSuspend(false);
        cEm* em = pWork->em[17].getPtr();
        if (em) {
            em->atari_info.flag |= 0x300;
        }
        em = pWork->em[21].getPtr();
        if (em) {
            em->atari_info.flag |= 0x300;
        }
        ((cEm10*)pWork->em[17].getPtr())->wk.field_0x20 = pWork->em[17].getPtr()->pos;
        ((cEm10*)pWork->em[21].getPtr())->wk.field_0x20 = pWork->em[21].getPtr()->pos;
        RSF_ON(pG->room_no, FLAG_GATE_SEEN);
    }
    SPF_OFF(STOP_FLAG_03);
    EmMgr.endEvent(0);
    ObjMgr.endEvent(0);
    SceEventEnd(0);
    CamCtrl.Comeback(0);
    SceAtSetEnable(0xA, true);
    if (RSF_CK(pG->room_no, FLAG_PART_TAKEN)) {
        SceAtSetEnable(0xA, false);
    }
    SceExit();
}

/* The gate rises (0) or goes down (1); the first time two enemies come through it. */
static void gateMove(int down)
{
    SPF_ON(STOP_FLAG_03);
    SceEventStart(false);
    pWork->gate_se = 0;
    if (!RSF_CK(pG->room_no, FLAG_GATE_SEEN)) {
        for (int i = 0; i < EM_NUM; i++) {
            if (pWork->em[i].isActive() == true && pWork->em[i].ckFindPL()) {
                pWork->em[i].clearFindPL();
            }
        }
        CamCtrl.CutCall(0x13);
        pWork->em[17].setNoSuspend(true);
        pWork->em[21].setNoSuspend(true);
        EmSeCall(0x3A, &pWork->em[17].getPtr()->pos, 0x42, 0, 0, NULL);
        setPosAng(pPL, pPL->pos, 0.11f);
        SceSetEventCancel(true, (void*)gateEnd, (void*)down, -1, true);
        SceSleep(2);
        SceSleep(38);
    } else {
        CamCtrl.CutCall(0x14);
        SceSetEventCancel(true, (void*)gateEnd, (void*)down, -1, true);
    }
    switch (down) {
    case 0:
        SmdGetObjPtr(200)->be_flag |= 2;
        pWork->gate_se = RoomSeCall(0x24, NULL, 0, 0, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 0x11, 1, 4, NULL, NULL);
        for (int i = 0; i < 25; i++) {
            SmdGetObjPtr(200)->pos.y += GATE_HEIGHT / 25.0f;
            SmdGetObjPtr(200)->matUpdate();
            SceSleep(1);
        }
        pWork->gate_se = 0;
        RoomSeCall(0x25, NULL, 0, 0, NULL);
        break;
    case 1:
        pWork->gate_se = RoomSeCall(0x26, NULL, 0, 0, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 0x12, 1, 4, NULL, NULL);
        for (int i = 0; i < 25; i++) {
            SmdGetObjPtr(200)->pos.y -= GATE_HEIGHT / 25.0f;
            SmdGetObjPtr(200)->matUpdate();
            SceSleep(1);
        }
        pWork->gate_se = 0;
        RoomSeCall(0x27, NULL, 0, 0, NULL);
        break;
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    gateEnd(down);
}

static void groupTaskA()
{
    RSF_ON(pG->room_no, FLAG_GROUP_A);
    pWork->em[13].setEm(0x93, -1, true, true, true);
    SceSleep(1);
    pWork->em[18].setEm(0x98, -1, true, true, true);
    SceSleep(1);
    pWork->em[19].setEm(0x99, -1, true, true, true);
    SceExit();
}

/* Many enemies at once run to the player. */
static void ambushTask()
{
    if (RSF_CK(pG->room_no, FLAG_AMBUSH_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, FLAG_AMBUSH_DONE);
    while (!SceCheckEventStart()) {
        SceSleep(1);
    }
    pG->em_list[10].flag &= ~2;
    setEm(10, -1, false, true, true);
    SceEventStart(false);
    deleteEm(EM_NUM);
    pWork->em[27].setEm(0x5C, -1, false, true, true);
    pWork->em[28].setEm(0x5D, -1, false, true, true);
    pWork->em[29].setEm(0x5E, -1, false, true, true);
    pWork->em[30].setEm(0x4D, -1, false, true, true);
    pWork->em[25].setEm(0x5A, -1, false, true, true);
    pWork->em[26].setEm(0x5B, -1, false, true, true);
    pWork->em[27].setFindPL();
    pWork->em[28].setFindPL();
    pWork->em[29].setFindPL();
    pWork->em[30].setFindPL();
    pWork->em[25].setFindPL();
    pWork->em[26].setFindPL();
    pWork->em[27].setGoto(&pPL->pos, 12);
    pWork->em[28].setGoto(&pPL->pos, 12);
    pWork->em[30].setGoto(&pPL->pos, 12);
    pWork->em[27].setNoSuspend(true);
    pWork->em[28].setNoSuspend(true);
    pWork->em[29].setNoSuspend(true);
    pWork->em[30].setNoSuspend(true);
    pWork->em[25].setNoSuspend(true);
    pWork->em[26].setNoSuspend(true);
    pWork->em[29].setGoto(&pPL->pos, 8);
    CamCtrl.CutCall(0x19);
    SceSetEventCancel(true, (void*)ambushEnd, NULL, -1, true);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    ambushEnd();
}

static void ambushEnd()
{
    SceEventEnd(0);
    CamCtrl.Comeback(0);
    while (pWork->em[29].ckGoto() == 8) {
        SceSleep(1);
    }
    pWork->em[29].setGoto(&pPL->pos, 12);
    pWork->em[27].setNoSuspend(false);
    pWork->em[28].setNoSuspend(false);
    pWork->em[29].setNoSuspend(false);
    pWork->em[30].setNoSuspend(false);
    pWork->em[25].setNoSuspend(false);
    pWork->em[26].setNoSuspend(false);
    SceExit();
}

/* The player takes what lies behind the door of the dial. */
static void takeTask()
{
    /* The model as it has to be in the picture of the item. */
    cModel* item = SceAtItemModelPtr(0x82);
    item->ang.x += 1.570796f;
    item->sca.x = item->sca.y = item->sca.z = 1.0f;
    item->pos.x = item->pos.y = item->pos.z = 0.0f;
    SceAtExecute(0x82);
    SceAtSetEnable(0xA, false);
    SceAtDataSet_exec(0xA, (SCE_LEVEL)20, 0, (void*)dialTask, NULL, 1);
    SceAtPtr(0xA)->act_type = 1;
    gateStart(0);
    RSF_ON(pG->room_no, FLAG_TAKEN);
    SceExit();
}

#define LAMP_NUM 7

static R502_LAMP lamp[LAMP_NUM] = {
    { 0, 9, 1, 0 },
    { 1, 10, 0, 0 },
    { 2, 11, 1, 0 },
    { 3, 12, 1, 0 },
    { 4, 13, 0, 0 },
    { 5, 14, 0, 0 },
    { 6, 15, 0, 0 },
};
static u8 dial_no;
static u8 dial_mes;
static cModel* dial_obj;
static cModel* dial_door0;
static cModel* dial_door1;

void r502_initPuzzle(u32 obj_no, u32 door_no0, u32 door_no1, u32 mes)
{
    for (u32 i = 0; i < LAMP_NUM; i++) {
        lamp[i].kind = EspPullCoreKind();
    }
    dial_obj = SmdGetObjPtr(obj_no);
    dial_obj->be_flag |= 0x20;
    dial_door0 = SmdGetObjPtr(door_no0);
    dial_door1 = SmdGetObjPtr(door_no1);
    dial_door0->be_flag |= 0x20;
    dial_door1->be_flag |= 0x20;
    dial_mes = mes;
    u32 at = 0x82;
    if (RSF_CK(pG->room_no, FLAG_TAKEN)) {
        at = 0x8C;
    }
    SceAtSetEnable(at, true);
    setItemModel(at);
    SceAtDataSet_exec(0xA, (SCE_LEVEL)20, 0, (void*)dialTask, NULL, 1);
}

/* Turns the dial by some places; the lamp where it stops goes on or off. */
static void turnDial(int num)
{
    float ang = dial_no * (PI * 2.0f / LAMP_NUM);

    for (int i = 0; i < num; i++) {
        SndCall(6, 3, NULL, 0, 0, NULL);
        dial_no++;
        float end = dial_no * (PI * 2.0f / LAMP_NUM);
        for (;;) {
            dial_obj->parts->ang.y = -LIMIT_ANGLE(ang);
            ang += RAD(6.0f);
            if (end <= ang) {
                break;
            }
            SceSleep(1);
        }
        dial_obj->parts->ang.y = -LIMIT_ANGLE(end);
        SceSleep(2);
    }
    dial_no %= LAMP_NUM;
    Flg_rev(pG->room_flag, lamp[dial_no].flag);
    if (Flg_ck(pG->room_flag, lamp[dial_no].flag)) {
        EstSet(NULL, -1, NULL, NULL, 1, lamp[dial_no].eff, 1, lamp[dial_no].kind, NULL, NULL);
    } else {
        EffectEspDelete(0, lamp[dial_no].kind, NULL, NULL);
        EffectEspgenDelete(0, lamp[dial_no].kind, NULL);
        EffectEfmDelete(0, lamp[dial_no].kind, NULL);
    }
    SceSleep(15);
}

/* Opens (0) or closes (1) the door behind the dial. */
static void moveDoor(int close)
{
    float move = 0.0f;
    float x0 = dial_door0->pos.x;
    float x1 = dial_door1->pos.x;

    switch (close) {
    case 0:
        RSF_ON(pG->room_no, FLAG_DOOR_OPEN);
        SceSleep(15);
        SndCall(6, 4, NULL, 0, 0, NULL);
        for (;;) {
            move += 10.0f;
            dial_door0->pos.x = x0 + move;
            dial_door1->pos.x = x1 - move;
            if (move >= DOOR_WIDTH) {
                dial_door0->pos.x = x0 + DOOR_WIDTH;
                dial_door1->pos.x = x1 - DOOR_WIDTH;
                break;
            }
            SceSleep(1);
        }
        SceSleep(15);
        break;
    case 1:
        RSF_OFF(pG->room_no, FLAG_DOOR_OPEN);
        SceSleep(15);
        SndCall(6, 4, NULL, 0, 0, NULL);
        for (;;) {
            move += 10.0f;
            dial_door0->pos.x = x0 - move;
            dial_door1->pos.x = x1 + move;
            if (move >= DOOR_WIDTH) {
                dial_door0->pos.x = x0 - DOOR_WIDTH;
                dial_door1->pos.x = x1 + DOOR_WIDTH;
                break;
            }
            SceSleep(1);
        }
        SceSleep(15);
        break;
    }
}

static void dialTask()
{
    u32 i;

    if (!SceCheckEventStart()) {
        SceExit();
    }
    if (RSF_CK(pG->room_no, FLAG_TAKEN) && !RSF_CK(pG->room_no, FLAG_CREST)) {
        SceEventStart(true);
        CamCtrl.CutCall(5);
        SceSleep(1);
        SceMesSet(7, 0, 1, 100, mesBottom());
        RMF_OFF(MFLAG_DIAL);
        SceEventEnd(0);
        if (ItemMgr.num(ITEM_CREST) == 1 || ItemMgr.num(ITEM_CREST_PART) == 1) {
            FadeOut(1, 0);
            SubScreenOpen((SS_OPEN_FLAG)0x80, (SS_ATTR_FLAG)1);
        }
        CamCtrl.Comeback(0);
        SceExit();
    }
    SceEventStart(false);
    if (RSF_CK(pG->room_no, FLAG_DIAL_DONE)) {
        LightMgr.endEvent();
        CamCtrl.CutCall(5);
        moveDoor(0);
        SceAtDataSet_exec(0xA, (SCE_LEVEL)20, 0, (void*)takeTask, NULL, 1);
        SceAtPtr(0xA)->act_type = 0x28;
        CamCtrl.Comeback(0);
        SceEventEnd(0);
        SceExit();
    }
    LightMgr.endEvent();
    dial_no = 0;
    for (i = 0; i < LAMP_NUM; i++) {
        Flg_off(pG->room_flag, lamp[i].flag);
    }
    bool end = false;
    CamCtrl.CutCall(5);
    SceSleep(1);
    SceMesSet(dial_mes, 0x30, 1, 100, mesBottom());
    int select = 1;
    SceMesWait();
    do {
        SceMesSet(dial_mes + 1, 0x2B0, select, 100, mesBottom());
        SceMesWait();
        select = SceMesGetSelection();
        switch (select) {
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
        /* All lamps have to shine that belong to the picture, and no others. */
        bool done = true;
        for (i = 0; i < LAMP_NUM; i++) {
            if (!Flg_ck(pG->room_flag, lamp[i].flag) != (lamp[i].on == 0)) {
                done = false;
                break;
            }
        }
        if (done == true) {
            RSF_ON(pG->room_no, FLAG_DIAL_DONE);
            moveDoor(0);
            SceAtSetEnable(2, true);
            SceAtDataSet_exec(0xA, (SCE_LEVEL)20, 0, (void*)takeTask, NULL, 1);
            SceAtPtr(0xA)->act_type = 0x28;
            break;
        }
        SceSleep(1);
    } while (!end);
    dial_obj->parts->ang.y = 0.0f;
    dial_no = 0;
    for (i = 0; i < LAMP_NUM; i++) {
        EffectEspDelete(0, lamp[i].kind, NULL, NULL);
        EffectEspgenDelete(0, lamp[i].kind, NULL);
        EffectEfmDelete(0, lamp[i].kind, NULL);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The player has put the crest into the big door: it is open. */
inline void openBigDoor()
{
    Flg_on(pG->door_flag, 130);
    SceSleep(1);
    RSF_ON(pG->room_no, FLAG_CREST_SET);
    SceAtSetEnable(4, false);
    SceAtSetEnable(0x18, true);
    SceEventStart(true);
    CamCtrl.CutCall(0x16);
    SceSleep(20);
    SceAtSetEnable(0x96, true);
    setCrestModel();
    SndCall(6, 8, NULL, 0, 0, NULL);
    SceMesSet(8, 0, 1, 100, mesBottom());
    CamCtrl.Comeback(0);
    SceEventEnd(0);
}

/* The same height as mesBottom().
   FAKE: the pointer is set twice; only then the messages of itemTask do not share the address in one register */
inline int mesHeight()
{
    MessageControl* control = &cMes;
    Message* mes = NULL;

    mes = control->mes;
    return 336 - mes->getLineSpace() - mes->getHeight() - 1;
}

/* Waits until the player lays one of the two things behind the dial's door, or the crest into the big door. */
static void itemTask()
{
    for (;;) {
        int crest = ItemMgr.check(ITEM_CREST);
        int part = ItemMgr.check(ITEM_CREST_PART);

        if (crest == 1 && RSF_CK(pG->room_no, FLAG_CREST)) {
            openBigDoor();
            break;
        } else if (crest == 1) {
            SceEventStart(true);
            LightMgr.endEvent();
            RMF_ON(MFLAG_DIAL);
            SPF_ON(STOP_FLAG_03);
            SPF_ON(STOP_FLAG_02);
            SceAtSetEnable(0xA, false);
            CamCtrl.CutCall(5);
            SceSleep(20);
            RoomSeCall(8, NULL, 0, 0, NULL);
            u32 room_no = pG->room_no;
            RSF_OFF(room_no, FLAG_TAKEN);
            Flg_off(pG->item_flag, 115);
            SceAtSetEnable(0x82, true);
            SceAtSetEnable(0x15, false);
            SceAtSetEnable(0x16, false);
            setItemModel(0x82);
            SceSleep(1);
            SceMesSet(11, 0x20, 1, 100, mesHeight());
            SceMesWait();
            moveDoor(1);
            CamCtrl.Comeback(0);
            SPF_OFF(STOP_FLAG_03);
            SPF_OFF(STOP_FLAG_02);
            SceEventEnd(0);
            gateStart(1);
        } else if (part == 1) {
            SceEventStart(true);
            LightMgr.endEvent();
            RMF_ON(MFLAG_DIAL);
            RSF_ON(pG->room_no, FLAG_CREST);
            SPF_ON(STOP_FLAG_03);
            SPF_ON(STOP_FLAG_02);
            SceAtSetEnable(0xA, false);
            RSF_ON(pG->room_no, FLAG_PART_TAKEN);
            CamCtrl.CutCall(5);
            SceSleep(20);
            RoomSeCall(9, NULL, 0, 0, NULL);
            Flg_off(pG->item_flag, 116);
            SceAtSetEnable(0x8C, true);
            SceAtSetEnable(0x15, false);
            SceAtSetEnable(0x16, false);
            cModel* item = SceAtItemModelPtr(0x8C);
            if (item) {
                item->setNoSuspend(true);
            }
            SceSleep(1);
            SceMesSet(10, 0x20, 1, 100, mesHeight());
            SPF_ON(STOP_FLAG_02);
            SceMesWait();
            moveDoor(1);
            CamCtrl.Comeback(0);
            SPF_OFF(STOP_FLAG_03);
            SPF_OFF(STOP_FLAG_02);
            SceEventEnd(0);
            gateStart(1);
            if (!RSF_CK(pG->room_no, FLAG_AMBUSH)) {
                RSF_ON(pG->room_no, FLAG_AMBUSH);
                SceAtSetEnable(0x1D, true);
                GameSave.save(pSaveData, -1);
            }
        }
        SceSleep(1);
    }
    SceExit();
}


/* When the third enemy of the group sees the player, the two others know it too. */
static void foundTask()
{
    int found = 0;

    if (RSF_CK(pG->room_no, FLAG_FOUND)) {
        SceExit();
    }
    SceSleep(30);
    for (;;) {
        if (!pWork->em[20].isActive()) {
            break;
        }
        if (pWork->em[20].ckFindPL()) {
            if (found == 0) {
                if (!Flg_ck(pG->field_0x1d0, 0)) {
                    found = 1;
                    RSF_ON(pG->room_no, FLAG_FOUND);
                } else {
                    found = 1;
                    RSF_ON(pG->room_no, FLAG_FOUND);
                    if (pWork->em[20].getPtr()->r_no[0] == 1 || pWork->em[20].getPtr()->r_no[1] == 14) {
                        SceExec(20, (void*)foundEvent, NULL, 0, (SCE_PRIORITY)2, NULL);
                        while (!RMF_CK(MFLAG_FOUND_END)) {
                            SceSleep(1);
                        }
                    }
                }
                pWork->em[6].setFindPL();
                pWork->em[7].setFindPL();
            } else {
                break;
            }
        } else if (pWork->em[20].getPtr()->r_no[0] != 1 || pWork->em[20].getPtr()->r_no[1] != 0) {
            RSF_ON(pG->room_no, FLAG_FOUND);
            pWork->em[6].setFindPL();
            pWork->em[7].setFindPL();
            break;
        }
        SceSleep(1);
    }
    SceExit();
}

static void foundEvent()
{
    SceEventStart(true);
    LightMgr.endEvent();
    cModel* item = SceAtItemModelPtr(0x85);
    if (item) {
        item->setNoSuspend(true);
        EstSet(item, -1, NULL, NULL, 0, 0x2D, 0xC01, pWork->eff_kind, NULL, NULL);
    }
    pWork->em[20].setNoSuspend(true);
    pWork->em[6].setNoSuspend(true);
    pWork->em[7].setNoSuspend(true);
    CamCtrl.CutCall(0x17);
    EstSet(NULL, -1, NULL, NULL, 1, 0x14, 1, 0, NULL, NULL);
    SceSetEventCancel(true, (void*)foundEnd, NULL, -1, true);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    foundEnd();
}

static void foundEnd()
{
    cModel* item = SceAtItemModelPtr(0x85);

    CamCtrl.Comeback(0);
    pWork->em[20].setNoSuspend(false);
    pWork->em[6].setNoSuspend(false);
    pWork->em[7].setNoSuspend(false);
    if (item) {
        item->setNoSuspend(false);
    }
    SceEventEnd(0);
    RMF_ON(MFLAG_FOUND_END);
    SceExit();
}

static void ambushSet()
{
    if (RSF_CK(pG->room_no, FLAG_AMBUSH)) {
        SceExit();
    }
    pWork->em[14].setEm(0x94, -1, false, true, true);
    SceSleep(1);
    pWork->em[15].setEm(0x95, -1, false, true, true);
    if (!pWork->em[14].isActive()) {
        pWork->em[5].setEm(0x35, -1, false, true, true);
    }
    SceSleep(1);
    if (!pWork->em[15].isActive()) {
        pWork->em[4].setEm(0x33, -1, false, true, true);
    }
    SceExit();
}

static void mesTask()
{
    if (!SceCheckEventStart()) {
        SceExit();
    }
    SndCall(6, 5, NULL, 0, 0, NULL);
    SceMesSet(6, 0, 1, 100, mesBottom());
    SceExit();
}

static void groupTaskB()
{
    RSF_ON(pG->room_no, FLAG_GROUP_B);
    deleteFarEm(6, EM_NUM, 1, 0);
    pWork->em[20].setEm(0x9A, -1, false, true, true);
    SceSleep(1);
    pWork->em[6].setEm(0x55, -1, false, true, true);
    SceSleep(1);
    pWork->em[7].setEm(0x56, -1, false, true, true);
    SceSleep(2);
    SceExec(20, (void*)foundTask, NULL, 0, (SCE_PRIORITY)2, NULL);
    SceExit();
}

/* The music changes between the two parts of the room. */
static void bgmTask()
{
    SceSleep(1);
    pWork->bgm = 1;
    SndRoomBgmStart(0, 1);
    SndRoomBgmStart(1, 0);
    SceSleep(1);
    for (;;) {
        if (SceAtHitCheck(5) == 1) {
            if (pWork->bgm == 0) {
                pWork->bgm = 1;
                SndRoomBgmVolReset(1, 2000);
                SndRoomBgmVolSet(0, 1, 2000);
            }
        } else {
            if (pWork->bgm == 1) {
                pWork->bgm = 0;
                SndRoomBgmVolReset(0, 2000);
                SndRoomBgmVolSet(1, 1, 2000);
            }
        }
        SceSleep(1);
    }
}

/* Music as long as there are enemies. */
static void strTask()
{
    for (;;) {
        while (!SceCkFindPL(NULL)) {
            SceSleep(1);
        }
        SndRoomStrStart(1, 3, true);
        while (SceCountEmAlive(0x40, 0x4F)) {
            SceSleep(1);
        }
        SndRoomStrStop(3);
        SceSleep(90);
    }
}

/* How far the player has come with the two things. */
static void scenarioTask()
{
    int step = 0;

    for (;;) {
        if (step == 0) {
            if (Flg_ck(pG->item_flag, 114)) {
                SCF_ON(SCENARIO_FLAG_BC);
                step = 1;
            }
        } else if (step == 1) {
            if (RSF_CK(pG->room_no, FLAG_CREST) && Flg_ck(pG->item_flag, 115)) {
                SCF_ON(SCENARIO_FLAG_BD);
                step = 2;
            }
        } else {
            SceExit();
        }
        SceSleep(1);
    }
}

/* Takes the enemies of the room away for good. */
static void deleteEm(u32 num)
{
    for (u32 i = 0; i < num; i++) {
        if (pWork->em[i].isActive() && pWork->em[i].getPtr()->id != 0x3B) {
            SetEmDie(pWork->em[i].getPtr()->list_no);
            pWork->em[i].destroy();
        }
    }
}

static void gotoTask()
{
    while (pWork->em[33].isActive()) {
        if (pWork->em[33].ckFindPL()) {
            SceSleep(75);
            pWork->em[3].setGoto(&pPL->pos, 11);
            break;
        }
        SceSleep(1);
    }
    SceExit();
}

/* Takes the enemies that are farthest from the player away for good until num are left; mode 1: only those that nobody sees. */
static int deleteFarEm(int num, int max, int mode, u32)
{
    cEmWrap* wrap = pWork->em;
    int count = SceCountEmAliveGanado();

    if (num >= count) {
        return 0;
    }
    int rest = count - num;
    int i;
    for (i = 0; i < rest; i++) {
        u32 far = 0xFFFFFFFF;
        float far_dis = 0.0f;
        for (int j = 0; j < max; j++) {
            if (wrap[j].isActive() != true) {
                continue;
            }
            if (wrap[j].getType() == 0x16 || wrap[j].getType() == 2 || wrap[j].getType() == 5 || wrap[j].getType() == 6 ||
                wrap[j].getType() == 0xA || wrap[j].getType() == 0xD) {
                continue;
            }
            if (wrap[j].getPtr()->id == 0x4B || wrap[j].getPtr()->id == 0x4E || wrap[j].getPtr()->id == 0x3B) {
                continue;
            }
            if (j == 6) {
                continue;
            }
            if (j == 7) {
                continue;
            }
            cEm* em = wrap[j].getPtr();
            if (em != NULL && (em->field_0x4ac & 0x10000000)) {
                continue;
            }
            float dis = SQ_DIST(&wrap[j].getPtr()->pos, &pPL->pos);
            if (dis > 3000.0f && dis > far_dis) {
                if (mode == 1) {
                    static float radius = 1000.0f;
                    tagGEOM_HEXAHEDRON* view = CameraViewFrustumPtr(&pG->camera);
                    tagGEOM_SPHERE ball;
                    ball.pos = wrap[j].getPtr()->pos;
                    ball.pos.y += radius;
                    ball.radius = radius;
                    if (collision_sphere_hexahedron(&ball, view) == true) {
                        continue;
                    }
                }
                far_dis = dis;
                far = j;
            }
        }
        if (far == 0xFFFFFFFF) {
            return i;
        }
        SetEmDie(wrap[far].getPtr()->list_no);
        wrap[far].destroy();
    }
    return i;
}

/* The enemies that stand in the room from the start: their places in the work memory, and their numbers in the list. */
int FS_WP[4] = { 10, 3, 33, 12 };
int FS_NO[4] = { 0x77, 0x2D, 0x60, 0x92 };

/* The start of the room for a second visit. Nothing calls it. */
static void initAgain()
{
    float width = DOOR_WIDTH;

    EspDataLoad(DataAdr(pG->room_data, 31), 0xCE, (ESP_DATALOAD_FLG)0);
    SceAtSetEnable(0x1E, false);
    SceAtSetEnable(0x85, false);
    SceAtSetEnable(0x83, false);
    SceAtSetEnable(0x15, false);
    SceAtSetEnable(0x16, false);
    if (!RSF_CK(pG->room_no, FLAG_GROUP_B)) {
        SceAtDataSet_exec(6, (SCE_LEVEL)20, 0, (void*)groupTaskAgainB, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, FLAG_GROUP_A)) {
        SceAtDataSet_exec(0x1C, (SCE_LEVEL)20, 0, (void*)groupTaskAgainA, NULL, 1);
    }
    SceAtDataSet_exec(0x22, (SCE_LEVEL)20, 0, (void*)groupTaskAgain, NULL, 1);
    SceExec(20, (void*)lastTaskAgain, NULL, 0, (SCE_PRIORITY)2, NULL);
    SmdGetObjPtr(200)->be_flag &= ~2;
    SmdGetObjPtr(200)->pos.y -= GATE_HEIGHT;
    SceAtSetEnable(0x14, false);
    SceAtSetEnable(0x1B, false);
    SceExec(20, (void*)targetTask, NULL, 0, (SCE_PRIORITY)2, NULL);
    SceExec(20, (void*)scenarioTask, NULL, 0, (SCE_PRIORITY)2, NULL);
    SceAtSetEnable(0x8C, false);
    SceAtPtr(0xA)->act_type = 0x28;
    SceAtDataSet_exec(0xA, (SCE_LEVEL)20, 0, (void*)takeTaskAgain, NULL, 1);
    SmdGetObjPtr(0x32)->pos.x += width;
    SmdGetObjPtr(0x33)->pos.x -= width;
    SmdGetObjPtr(0x32)->be_flag |= 0x20;
    SmdGetObjPtr(0x33)->be_flag |= 0x20;
    SceExec(20, (void*)crestTaskAgain, NULL, 0, (SCE_PRIORITY)2, NULL);
    SceAtSetActColor(4, (SCEAT_ACT_COL)1);
    if (!RSF_CK(pG->room_no, FLAG_CREST_SET)) {
        SceAtDataSet_exec(4, (SCE_LEVEL)20, 0, (void*)crestTask, NULL, 1);
        SceAtSetEnable(0x18, false);
        SceAtSetEnable(0x96, false);
        SceAtSetEnable(0x82, true);
        cModel* item = SceAtItemModelPtr(0x82);
        if (item) {
            item->ang.x -= 1.570796f;
            item->sca.x = item->sca.y = item->sca.z = 0.7f;
            item->setNoSuspend(true);
        } else {
            SceAtSetEnable(0xA, false);
        }
    } else {
        SceAtSetEnable(0xA, false);
        SceAtSetEnable(0x96, true);
        setCrestModel();
    }
    SceAtDataSet_exec(0x21, (SCE_LEVEL)20, 0, (void*)ambushTask, NULL, 1);
    SceAtSetEnable(0x21, false);
    SceAtDataSet_exec(1, (SCE_LEVEL)20, 0, (void*)mesTask, NULL, 1);
    pWork->em[FS_WP[0]].setEm(FS_NO[0], -1, false, true, true);
    pWork->em[FS_WP[1]].setEm(FS_NO[1], -1, false, true, true);
    pWork->em[FS_WP[2]].setEm(FS_NO[2], -1, false, true, true);
    pWork->em[FS_WP[3]].setEm(FS_NO[3], -1, false, true, true);
    pWork->em[1].setEm(10, -1, false, true, true);
}

static void takeTaskAgain()
{
    /* The model as it has to be in the picture of the item. */
    cModel* item = SceAtItemModelPtr(0x82);
    item->ang.x += 1.570796f;
    item->sca.x = item->sca.y = item->sca.z = 1.0f;
    item->pos.x = item->pos.y = item->pos.z = 0.0f;
    SceAtExecute(0x82);
    SceAtSetEnable(0xA, false);
    SceAtSetEnable(0x21, true);
    RSF_ON(pG->room_no, FLAG_AGAIN_TAKEN);
    if (!pWork->em[1].isActive()) {
        pWork->em[1].destroy();
        pG->em_list[10].flag = 0;
        pWork->em[1].setEm(10, -1, false, false, true);
    }
    SceExit();
}

static void crestTaskAgain()
{
    for (;;) {
        if (ItemMgr.check(ITEM_CREST) == 1) {
            openBigDoor();
            break;
        }
        SceSleep(1);
    }
    SceExit();
}

static void groupTaskAgain()
{
    u32 num = 0;

    if (RSF_CK(pG->room_no, FLAG_AGAIN_GROUP)) {
        SceExit();
    }
    RSF_ON(pG->room_no, FLAG_AGAIN_GROUP);
    if (pWork->em[29].isActive()) {
        num++;
    }
    if (pWork->em[6].isActive()) {
        num++;
    }
    if (pWork->em[7].isActive()) {
        num++;
    }
    if (num < 2 && !pWork->em[8].isActive()) {
        pWork->em[13].setEm(0x93, -1, false, true, true);
        SceSleep(1);
    }
    if (!pWork->em[18].isActive()) {
        pWork->em[19].setEm(0x99, -1, false, true, true);
        SceSleep(1);
    }
    if (!pWork->em[20].isActive()) {
        pWork->em[16].setEm(0x96, -1, false, true, true);
    }
    SceExit();
}

static void groupTaskAgainA()
{
    RSF_ON(pG->room_no, FLAG_GROUP_A);
    pWork->em[17].setEm(0x97, -1, false, true, true);
    pWork->em[17].setFindPL();
    SceExit();
}

static void groupTaskAgainB()
{
    SceExec(20, (void*)deleteFirstEm, NULL, 0, (SCE_PRIORITY)2, NULL);
    pWork->em[6].setEm(0x55, -1, false, true, true);
    SceSleep(1);
    pWork->em[7].setEm(0x56, -1, false, true, true);
    SceSleep(1);
    pWork->em[8].setEm(0x75, -1, false, true, true);
    SceSleep(1);
    pWork->em[18].setEm(0x98, -1, false, true, true);
    SceSleep(1);
    pWork->em[20].setEm(0x9A, -1, false, true, true);
    SceExit();
}

static void lastTaskAgain()
{
    if (RSF_CK(pG->room_no, FLAG_AGAIN_LAST)) {
        SceExit();
    }
    while (!RMF_CK(MFLAG_AGAIN_LAST)) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, FLAG_AGAIN_LAST);
    pWork->em[34].setEm(11, -1, false, true, true);
    SceSleep(1);
    pWork->em[21].setEm(0x9B, -1, false, true, true);
    SceExit();
}

/* The enemies of the start go as soon as the player is far away and does not see them. */
static void deleteFirstEm()
{
    int rest;

    do {
        rest = 0;
        SceSleep(1);
        for (int i = 0; i < 4; i++) {
            if (pWork->em[FS_WP[i]].isActive()) {
                rest = 1;
                deleteEmFarSub(FS_WP[i]);
            }
        }
    } while (rest == 1);
    SceExit();
}

static void deleteEmFarSub(int no)
{
    cEmWrap* em = &pWork->em[no];

    if (em->isActive() && em->isAlive()) {
        if (SQ_DIST(&em->getPtr()->pos, &pPL->pos) > 3000.0f) {
            static float radius = 1000.0f;
            tagGEOM_HEXAHEDRON* view = CameraViewFrustumPtr(&pG->camera);
            tagGEOM_SPHERE ball;
            ball.pos = em->getPtr()->pos;
            ball.pos.y += radius;
            ball.radius = radius;
            if (collision_sphere_hexahedron(&ball, view) != true) {
                SetEmDie(em->getPtr()->list_no);
                em->destroy();
            }
        }
    }
}

/* Starts the scene of the gate: up (0) or down (1). */
static void gateStart(int down)
{
    EmMgr.beginEvent(0);
    ObjMgr.beginEvent(0);
    DPF_OFF(DISP_FLAG_00);
    DPF_OFF(DISP_FLAG_03);
    EffectEventDelete();
    if (!RSF_CK(pG->room_no, FLAG_GATE_SEEN)) {
        Vec pos0 = { 44010.0f, 10780.0f, -25640.0f };
        Vec pos1 = { 42740.0f, 10800.0f, -25240.0f };

        CamCtrl.CutCall(0x13);
        pWork->em[17].setEm(0x97, -1, false, true, true);
        pWork->em[21].setEm(0x9B, -1, false, true, true);
        cEm* em = pWork->em[17].getPtr();
        if (em) {
            em->atari_info.flag &= ~0x300;
        }
        em = pWork->em[21].getPtr();
        if (em) {
            em->atari_info.flag &= ~0x300;
        }
        pWork->em[17].setGoto(&pos0, 12);
        pWork->em[21].setGoto(&pos1, 12);
    } else {
        CamCtrl.CutCall(0x14);
    }
    SceExec(20, (void*)gateMove, (void*)down, 0, (SCE_PRIORITY)2, NULL);
}
