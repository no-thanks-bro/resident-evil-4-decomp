/* Room 105: a house with a puzzle at the door, five boxes, the cesspit with a lid that a shot lets fall, the end of a
   chapter */
#include "noname.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "at_check.h"
#include "at_eff_info.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em_door.h"
#include "em_hit.h"
#include "em_item.h"
#include "em_window.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "pad.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "read.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "st1.h"

/* What the game remembers of this room. */
enum R105_SAVE_FLAG {
    RSF_PUZZLE_SOLVED = 0,
    RSF_EVENT_S00_DONE = 1,
    RSF_EVENT_S10_DONE = 2,
    RSF_LID_LIFTED = 3,
    RSF_LID_FALLEN = 4,
    RSF_ITEM_DIRTY = 5,
    RSF_BOX_OPEN_0 = 6,
    RSF_BOX_OPEN_1 = 7,
    RSF_BOX_OPEN_2 = 8,
    RSF_BOX_OPEN_3 = 9,
    RSF_BOX_OPEN_4 = 10,
    RSF_TERM_OPENED = 11,
    RSF_ITEM_TAKEN = 12
};

/* What holds until the player leaves. */
enum R105_ROOM_FLAG {
    RMF_EVENT_READY = 1,             /* the item is taken: the next step to the door starts the event */
    RMF_FOUND = 3,
    RMF_BGM_ON = 4,
    RMF_CESSPIT_ITEM_FOUND = 5,
    RMF_CESSPIT_ITEM_TAKEN = 6
};

/* A part of the ball in the locked door and how it is turned */
struct R105_PIECE {
    cObj* obj;                       /* 0x00 */
    Mtx mat __attribute__((aligned(16))); /* 0x10 */
    /* size 0x50 */
};

/* For copying a matrix as a whole */
struct MTX_COPY {
    u128 row[4];
};

/* The locked door: the ball in it has to be turned until the sign is right. */
struct R105_PUZZLE {
    u8 mes_on;                       /* 0x000 */
    s8 select;                       /* 0x001: 0 = nothing, 1 to 4 = a direction, else the end */
    int ang;                         /* 0x004: so far it is turned, in degrees */
    int count;                       /* 0x008: frames since the door opens */
    R105_PIECE piece[16];            /* 0x010 */
    int piece_num;                   /* 0x510 */
    /* size 0x520 */
};

struct R105_WORK {
    u8 step;                         /* 0x000: of the puzzle, number in puzzle_func */
    u8 step_sub;                     /* 0x001 */
    u32 snd_id;                      /* 0x004: the sound of the door */
    R105_PUZZLE puzzle;              /* 0x010 */
    cEmWrap em[16];                  /* 0x530 */
};

static R105_WORK* pWork;

static void setOpenedBox(int item);
static void openBox(int item);
static void itemTask();
static void puzzleTask();
static void puzzleStart();
static void puzzleTurn();
static int ckPuzzleEnd();
static void puzzleOpen();
static void puzzleEnd();
static void deleteDoor();
static void initPuzzle();
static void roundMtx(cObj* obj, Mtx m);
static void copyRot(Mtx dst, Mtx src);
static void eventTask();
static void openTermTask();
static void setOpenTerm();
static void setEnemy();
static void bgmTask();
static void emptyTask();
static void takeTask();
static void cesspitUpTask();
static void cesspitDownTask();
void r105_checkCesspit0();
void r105_checkCesspit1();
void r105_checkCesspit2();
static void cesspitTask();
void Evt_R105S00_Func(Event* evt, u32 no);
void Evt_R105S10_Func(Event* evt, u32 no);

static void (*puzzle_func[4])() = { puzzleStart, puzzleTurn, puzzleOpen, puzzleEnd };

static const AtEffInfo eff_info = {
    1, 1, 0x2C, 1, 0x2F, 1, 0x2E, 1, 0x2D, 1, 0x20, 1, 0x20, 1, 0x2B, 1, 0x2F
};

/* The item has fallen into the cesspit: from now on it is the dirty one, with the model of place 0x9B. */
inline void setDirtyItem(SCE_AT_DATA* at)
{
    at->item.id = 0x8A;
    SCE_AT_DATA* at2 = SceAtPtr(0x9B);
    if (at2->item.model && at->item.model) {
        at2->item.model->pos = at->item.model->pos;
        at2->item.model->ang = at->item.model->ang;
        at->item.model->be_flag &= ~BE_TRANS;
        at->item.model = at2->item.model;
    }
}

void R105Init()
{
    cEmWindow* broken;
    cEmWindow* window;
    cEmDoor* door;

    pWork = (R105_WORK*)mem_calloc(sizeof(R105_WORK), NULL, 0, true, 13, 16);
    EvtMgr.SetFunc("evt_r105s00_func", (u32)Evt_R105S00_Func);
    EvtMgr.SetFunc("evt_r105s10_func", (u32)Evt_R105S10_Func);
    EvtMgr.SetFunc("evt_r105s99_func", (u32)Evt_R105S10_Func);
    SceSetItemEvent(10, 0x92, RSF_BOX_OPEN_0, 8, (void*)openBox, (void*)setOpenedBox, (void*)0x92, false);
    SceSetItemEvent(11, 0x93, RSF_BOX_OPEN_1, 6, (void*)openBox, (void*)setOpenedBox, (void*)0x93, false);
    SceSetItemEvent(13, 0x94, RSF_BOX_OPEN_2, 9, (void*)openBox, (void*)setOpenedBox, (void*)0x94, false);
    SceSetItemEvent(14, 0x88, RSF_BOX_OPEN_3, 11, (void*)openBox, (void*)setOpenedBox, (void*)0x88, false);
    SceSetItemEvent(15, 0x8B, RSF_BOX_OPEN_4, 10, (void*)openBox, (void*)setOpenedBox, (void*)0x8B, false);
    if (!RSF_CK(pG->room_no, RSF_ITEM_TAKEN)) {
        SceAtDataSet_exec(0x1A, SCE_LEVEL_ANY, 0, (void*)itemTask, NULL, 1);
    }
    SceExec(SCE_TASK_ANY, (void*)emptyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    EatMgr.registEffInfo(EAT_EFFECT_TYPE_4, &eff_info);
    if (!Flg_ck(pG->door_flag, 6)) {
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)takeTask, NULL, 1);
    } else {
        SmdSetTrans(0x23, 0);
    }
    if (!RSF_CK(pG->room_no, RSF_PUZZLE_SOLVED)) {
        initPuzzle();
        SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)puzzleTask, NULL, 1);
        cObj* obj = SmdGetObjPtr(0x22);
        if (obj) {
            obj->overlay_kind = 1;
            obj->field_0x15f = 2;
        }
    } else {
        deleteDoor();
        SceAtSetEnable(6, false);
    }
    if (!RSF_CK(pG->room_no, RSF_EVENT_S10_DONE)) {
        if (RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
            EvtMgr.EvtReadMram("event/evd/r105s10.evd", 0, NULL, EventMgr::EvtReadBlockType_0, 0);
        }
        SceAtSetEnable(0x17, false);
    } else {
        if (getRoomEtcWindow(5, &broken, 1) != 0) {
            broken->SetBreakModel();
        }
        SceAtSetEnable(0x17, true);
    }
    if (!RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        EmReadSearch(GetEmIdFromList(0x64), NULL, 0);
        EvtMgr.EvtReadMram("event/evd/r105s00.evd", 0, NULL, EventMgr::EvtReadBlockType_0, 0);
    } else {
        setEnemy();
        if (!RSF_CK(pG->room_no, RSF_TERM_OPENED)) {
            SceExec(SCE_TASK_ANY, (void*)openTermTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
    }
    if (getRoomEtcWindow(5, &window, 1) != 0) {
        window->SetEnableDamage(false);
        window->SetEnableFence(false, cEmWindow::ENABLE_FENCE_ALL);
    }
    SceAtSetEnable(8, false);
    if (getRoomEtcDoor(1, &door, 1) != 0) {
        door->light_info.flag = 4;
    }
    SceExec(SCE_TASK_ANY, (void*)cesspitTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

void R105Main()
{
    cEmDoor* door;

    getRoomEtcDoor(1, &door, 1);
    if (Flg_ck(pG->item_flag, 2) && !RMF_CK(RMF_EVENT_READY)) {
        RMF_ON(RMF_EVENT_READY);
        if (!RSF_CK(pG->room_no, RSF_EVENT_S00_DONE) || !RSF_CK(pG->room_no, RSF_EVENT_S10_DONE)) {
            SceAtSetEnable(8, true);
            SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)eventTask, NULL, 1);
            if (door) {
                door->setCloseLock();
            }
        }
    }
}

static void setOpenedBox(int item)
{
    if (item == 0x92) {
        OpenBoxMain(OPEN_BOX_DOORS, true, 0x19, 0x2B, 0x2C, -1);
    }
    if (item == 0x94) {
        OpenBoxMain(OPEN_BOX_DOORS, true, 0x1A, 0x35, 0x36, -1);
    }
    if (item == 0x8B) {
        OpenBoxMain(OPEN_BOX_DOORS, true, 0x1A, 0x37, 0x38, -1);
    }
    if (item == 0x88) {
        OpenBoxMain(OPEN_BOX_LID90_X_PLUS, true, 0x18, 0x39, -1, -1);
    }
    if (item == 0x93) {
        OpenBoxMain(OPEN_BOX_SLIDE_X_MINUS, true, 0x1B, 0x3B, -1, 0x93);
    }
    SceExit();
}

static void openBox(int item)
{
    if (item == 0x92) {
        OpenBoxMain(OPEN_BOX_DOORS, false, 0x19, 0x2B, 0x2C, -1);
    }
    if (item == 0x94) {
        OpenBoxMain(OPEN_BOX_DOORS, false, 0x1A, 0x35, 0x36, -1);
    }
    if (item == 0x8B) {
        OpenBoxMain(OPEN_BOX_DOORS, false, 0x1A, 0x37, 0x38, -1);
    }
    if (item == 0x88) {
        OpenBoxMain(OPEN_BOX_LID90_X_PLUS, false, 0x18, 0x39, -1, -1);
    }
    if (item == 0x93) {
        OpenBoxMain(OPEN_BOX_SLIDE_X_MINUS, false, 0x1B, 0x3B, -1, 0x93);
    }
}

static void itemTask()
{
    if (RSF_CK(pG->room_no, RSF_ITEM_TAKEN)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_ITEM_TAKEN);
    SceEventStart(true);
    cModel* item = SceAtItemModelPtr(0x8E);
    if (item) {
        item->setNoSuspend(true);
    }
    SceAtSetEnable(0x1A, false);
    CamCtrl.CutCall(16);
    while (CamCtrl.IsMotionEnd() == 0) {
        SceSleep(1);
    }
    SceAtSetEnable(0x8E, true);
    SceAtExecute(0x8E);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The locked door */
static void puzzleTask()
{
    pWork->step = 0;
    pWork->step_sub = 0;
    for (;;) {
        puzzle_func[pWork->step]();
        SceSleep(1);
    }
}

static void puzzleStart()
{
    R105_PUZZLE* puzzle = &pWork->puzzle;

    SceEventStart(false);
    puzzle->mes_on = 0;
    puzzle->select = 1;
    CamCtrl.CutCall(1);
    while (CamCtrl.IsMotionEnd() == 0) {
        SceSleep(1);
    }
    SceMesSet(1, 0x20, 1, 100, mesBottom());
    pWork->step = 1;
    pWork->step_sub = 0;
}

static void puzzleTurn()
{
    R105_PUZZLE* puzzle = &pWork->puzzle;

    switch (pWork->step_sub) {
    case 0:
        if (puzzle->mes_on == 0) {
            SceMesSet(2, 0x220, puzzle->select, 100, mesBottom());
        } else {
            SceMesSet(2, 0x2A0, puzzle->select, 100, mesBottom());
        }
        puzzle->mes_on = 1;
        puzzle->select = SceMesGetSelection();
        switch (puzzle->select) {
        case 1:
        case 2:
        case 3:
        case 4:
            puzzle->ang = 0;
            if (puzzle->piece[0].obj) {
                SndCall(6, 4, &puzzle->piece[0].obj->pos, 0, 0, NULL);
            }
            pWork->step_sub = 1;
            break;
        case -1:
        case 5:
        case 6:
            pWork->step = 3;
            pWork->step_sub = 0;
            break;
        case 0:
            break;
        }
        break;
    case 1: {
        Mtx rot;

        puzzle->ang += 4;
        if (puzzle->ang >= 90) {
            puzzle->ang = 90;
        }
        PSMTXIdentity(rot);
        switch (puzzle->select) {
        case 1:
            PSMTXRotRad(rot, 'x', puzzle->ang * 0.017453292f);
            break;
        case 2:
            PSMTXRotRad(rot, 'x', -puzzle->ang * 0.017453292f);
            break;
        case 3:
            PSMTXRotRad(rot, 'y', -puzzle->ang * 0.017453292f);
            break;
        case 4:
            PSMTXRotRad(rot, 'y', puzzle->ang * 0.017453292f);
            break;
        }
        for (int i = 0; i < puzzle->piece_num; i++) {
            cObj* obj = puzzle->piece[i].obj;
            Mtx& org = puzzle->piece[i].mat;

            if (obj) {
                Mtx mat;

                PSMTXConcat(rot, org, mat);
                copyRot(obj->local_mat, mat);
                *(MTX_COPY*)obj->mat = *(MTX_COPY*)obj->local_mat;
                if (obj->parts) {
                    obj->partsMatCalc();
                    obj->partsWorldCalc();
                }
            }
        }
        if (puzzle->ang >= 90) {
            cObj* obj = puzzle->piece[0].obj;

            if (obj) {
                Mtx& org = puzzle->piece[0].mat;
                Mtx& mat = obj->local_mat;

                roundMtx(obj, mat);
                copyRot(org, mat);
            }
            if (ckPuzzleEnd()) {
                if (puzzle->piece[0].obj) {
                    SndCall(6, 5, &puzzle->piece[0].obj->pos, 0, 0, NULL);
                }
                SceMesSet(3, 0x20, 1, 100, mesBottom());
                pWork->step = 2;
                pWork->step_sub = 0;
            } else {
                pWork->step_sub = 0;
            }
        }
        break;
    }
    }
}

/* Does the piece lie right? It looks the same when it is turned by half a turn. */
static int ckPuzzleEnd()
{
    R105_PUZZLE* puzzle = &pWork->puzzle;
    Vec x = { 1.0f, 0.0f, 0.0f };
    Vec y = { 0.0f, 1.0f, 0.0f };
    Vec z = { 0.0f, 0.0f, 1.0f };
    Mtx mat;

    if (puzzle->piece[0].obj) {
        copyRot(mat, puzzle->piece[0].obj->mat);
    }
    PSMTXMultVec(mat, &x, &x);
    PSMTXMultVec(mat, &y, &y);
    PSMTXMultVec(mat, &z, &z);
    if (x.x > 0.5f && x.y < 0.5f && x.z < 0.5f && y.x < 0.5f && y.y > 0.5f && y.z < 0.5f && z.x < 0.5f && z.y < 0.5f &&
        z.z > 0.5f) {
        return 1;
    }
    if (x.x < -0.5f && x.y < 0.5f && x.z < 0.5f && y.x < 0.5f && y.y > 0.5f && y.z < 0.5f && z.x < 0.5f && z.y < 0.5f &&
        z.z < -0.5f) {
        return 1;
    }
    return 0;
}

static void puzzleOpen()
{
    R105_PUZZLE* puzzle = &pWork->puzzle;
    cObj* obj[4];
    cObj* o;

    obj[0] = SmdGetObjPtr(0x20);
    obj[1] = SmdGetObjPtr(0x21);
    obj[2] = SmdGetObjPtr(0x22);
    obj[3] = SmdGetObjPtr(0x32);
    switch (pWork->step_sub) {
    case 0:
        CamCtrl.CutCall(5);
        o = obj[0];
        if (o) {
            pWork->snd_id = SndCall(6, 3, &o->pos, 0, 0, NULL);
        }
        SmdSetTrans(0x22, 0);
        puzzle->count = 0;
        pWork->step_sub++;
        break;
    case 1:
        for (int i = 0; i < 4; i++) {
            o = obj[i];
            if (o) {
                o->pos.x -= 22.222221f;
                o->matUpdate();
            }
        }
        if (Key.trg & 0x20000000) {
            CamCtrl.Comeback(0);
            SndStop(pWork->snd_id, 0);
            puzzle->count = 90;
            SubScreenWait(20);
        }
        puzzle->count++;
        if (puzzle->count > 90) {
            deleteDoor();
            SceAtSetEnable(6, false);
            RSF_ON(pG->room_no, RSF_PUZZLE_SOLVED);
            pWork->step_sub++;
        }
        break;
    case 2:
        while (CamCtrl.IsMotionEnd() == 0) {
            SceSleep(1);
        }
        pWork->step = 3;
        pWork->step_sub = 0;
        break;
    }
}

static void puzzleEnd()
{
    SceEventEnd(0);
    SceExit();
}

static void deleteDoor()
{
    SmdSetTrans(0x20, 0);
    SmdSetTrans(0x21, 0);
    SmdSetTrans(0x22, 0);
    SmdSetTrans(0x32, 0);
    SceAtSetEnable(7, false);
}

static void initPuzzle()
{
    R105_PUZZLE* puzzle = &pWork->puzzle;
    Mtx rot;

    puzzle->piece[0].obj = SmdGetObjPtr(0x21);
    puzzle->piece[1].obj = SmdGetObjPtr(0x22);
    puzzle->piece_num = 1;
    for (int i = 0; i < puzzle->piece_num; i++) {
        cObj* obj = puzzle->piece[i].obj;

        if (obj) {
            Mtx& mat = puzzle->piece[i].mat;

            PSMTXIdentity(mat);
            PSMTXRotRad(rot, 'y', 1.5707964f);
            PSMTXConcat(rot, mat, mat);
            PSMTXRotRad(rot, 'x', -1.5707964f);
            PSMTXConcat(rot, mat, mat);
            copyRot(obj->local_mat, mat);
            *(MTX_COPY*)obj->mat = *(MTX_COPY*)obj->local_mat;
            if (obj->parts) {
                obj->partsMatCalc();
                obj->partsWorldCalc();
            }
        }
    }
}

/* To the nearest of -1, 0 and 1 */
#define ROUND_AXIS(x) \
    if ((x) > 0.5f) { \
        (x) = 1.0f; \
    } else if ((x) < -0.5f) { \
        (x) = -1.0f; \
    } else { \
        (x) = 0.0f; \
    }

/* Makes a rotation that is nearly by quarter turns an exact one. */
static void roundMtx(cObj* obj, Mtx m)
{
    ROUND_AXIS(m[0][0]);
    ROUND_AXIS(m[0][1]);
    ROUND_AXIS(m[0][2]);
    ROUND_AXIS(m[1][0]);
    ROUND_AXIS(m[1][1]);
    ROUND_AXIS(m[1][2]);
    ROUND_AXIS(m[2][0]);
    ROUND_AXIS(m[2][1]);
    ROUND_AXIS(m[2][2]);
}

/* Copies the rotation, not the place. */
static void copyRot(Mtx dst, Mtx src)
{
    dst[0][0] = src[0][0];
    dst[0][1] = src[0][1];
    dst[0][2] = src[0][2];
    dst[1][0] = src[1][0];
    dst[1][1] = src[1][1];
    dst[1][2] = src[1][2];
    dst[2][0] = src[2][0];
    dst[2][1] = src[2][1];
    dst[2][2] = src[2][2];
}

static void eventTask()
{
    SceEventStart(false);
    if (!RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        RSF_ON(pG->room_no, RSF_EVENT_S00_DONE);
        SndRoomStrStop(0);
        EvtMgr.EvtReadExec("event/evd/r105s00.evd", 0, 0x10);
        EvtMgr.EvtPosSet(5847.85f, 6344.18f, 2087.89f, -0.78303f);
        STA_OFF(STATUS_FLAG_73);
        SYS_ON(SYSTEM_FLAG_15);
        SceSleep(2);
        setEnemy();
    } else {
        cEmDoor* door;

        RSF_ON(pG->room_no, RSF_EVENT_S10_DONE);
        RMF_OFF(RMF_BGM_ON);
        SndRoomStrStop(0);
        EvtMgr.EvtReadExec("event/evd/r105s10.evd", 0, 0);
        EvtMgr.EvtPosSet(12251.7f, 6343.68f, 4464.2f, 0.76757f);
        SceAtSetEnable(8, false);
        getRoomEtcDoor(1, &door, 1);
        if (door) {
            door->setNormal();
        }
    }
    SYS_OFF(SYSTEM_FLAG_15);
    SceEventEnd(0);
    if (!RSF_CK(pG->room_no, RSF_TERM_OPENED)) {
        SceSetChapterEnd(CHAPTER_1_2, -1);
        setOpenTerm();
    }
    SceExit();
}

static void openTermTask()
{
    RSF_ON(pG->room_no, RSF_TERM_OPENED);
    OpeSetOpenTerm((OpeMdtNo)5, 0, 6630.0f, 6344.0f, 2664.0f, -0.58f);
    SceExit();
}

static void setOpenTerm()
{
    RSF_ON(pG->room_no, RSF_TERM_OPENED);
    OpeSetOpenTerm((OpeMdtNo)5, 0, 6630.0f, 6344.0f, 2664.0f, -0.58f);
}

static void setEnemy()
{
    pWork->em[0].setEm(0x64, -1, false, true, true);
    pWork->em[1].setEm(0x65, -1, false, true, true);
    pWork->em[2].setEm(0x66, -1, false, true, true);
    pWork->em[4].setEm(0x68, -1, false, true, true);
    pWork->em[5].setEm(0x69, -1, false, true, true);
    pWork->em[7].setEm(0x6B, -1, false, true, true);
    pWork->em[8].setEm(0x6C, -1, false, true, true);
    pWork->em[9].setEm(0x6D, -1, false, true, true);
    pWork->em[10].setEm(0x6E, -1, false, true, true);
    pWork->em[11].setEm(0x59, -1, false, true, true);
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

static void bgmTask()
{
    RMF_OFF(RMF_BGM_ON);
    for (;;) {
        if (SceCkFindPL(NULL) == 1) {
            RMF_ON(RMF_FOUND);
        } else {
            RMF_OFF(RMF_FOUND);
        }
        if (STA_CK(STATUS_FLAG_13)) {
            RMF_OFF(RMF_FOUND);
        }
        if (RMF_CK(RMF_FOUND)) {
            if (!RMF_CK(RMF_BGM_ON)) {
                RMF_ON(RMF_BGM_ON);
                SndStrReq(0, 2, 0x80000003, 0, 0, 0.0f);
                SceSleep(30);
            }
        } else {
            if (RMF_CK(RMF_BGM_ON)) {
                RMF_OFF(RMF_BGM_ON);
                SndStrReq(0, 2, 4, 600, 0, 0.0f);
                SceSleep(30);
            }
        }
        SceSleep(1);
    }
}

static void emptyTask()
{
    SceExit();
}

static void takeTask()
{
    SceEventStart(true);
    CamCtrl.CutCall(13);
    SceSleep(15);
    SmdSetTrans(0x23, 0);
    SceAtDataReset(1);
    SndCall(6, 0xB, NULL, 0, 0, NULL);
    SceMesSet(0, 0, 1, 100, mesBottom());
    Flg_on(pG->door_flag, 6);
    Flg_on(pG->door_flag, 24);
    CamCtrl.Comeback(0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

void Evt_R105S00_Func(Event* evt, u32 no)
{
}

void Evt_R105S10_Func(Event* evt, u32 no)
{
    if (evt->func_no == EVT_FUNC_END) {
        cEmWindow* window;

        if (getRoomEtcWindow(5, &window, 1) != 0) {
            window->SetBreakModel();
        }
        SceAtSetEnable(0x17, true);
    }
}

/* The player lifts the lid again. */
static void cesspitUpTask()
{
    RSF_ON(pG->room_no, RSF_LID_LIFTED);
    cObj* obj = SmdGetObjPtr(0x30);
    SndCall(6, 0x5F, &obj->pos, 0, 0, NULL);
    float speed = 0.06981317f;
    for (;;) {
        obj->parts->ang.z -= speed;
        if (obj->parts->ang.z < -0.72999996f) {
            obj->parts->ang.z = -0.72999996f;
            break;
        }
        SceSleep(1);
    }
    SceAtSetEnable(9, true);
    SceExit();
}

/* A shot breaks what holds the lid: it falls and closes the cesspit. */
static void cesspitDownTask()
{
    cObj* stay = SmdGetObjPtr(0x31);
    cObj* lid = SmdGetObjPtr(0x30);

    stay->be_flag |= BE_MOVE;
    lid->be_flag |= BE_MOVE;
    cEmHit* hit = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &stay->pos, &stay->ang, 0);
    YarareInitCube(hit, 0.0f, 0.0f, 50.0f, 100.0f, 2000.0f, 100.0f, 0, 1);
    do {
        if (hit->ckStatus() == 1) {
            break;
        }
        SceSleep(1);
    } while (1);
    EstSet(NULL, -1, NULL, NULL, 1, 0x10, 0, 0, NULL, NULL);
    SndCall(6, 0x5D, &stay->pos, 0, 0, NULL);
    stay->be_flag &= ~BE_TRANS;
    SceAtSetEnable(0x11, true);
    RSF_ON(pG->room_no, RSF_LID_FALLEN);
    float speed = 0.0f;
    do {
        lid->parts->ang.z += speed;
        if (lid->parts->ang.z > 0.69f) {
            lid->parts->ang.z = 0.69f;
            break;
        }
        speed += 0.017453292f;
        SceSleep(1);
    } while (1);
    SndCall(6, 0x5E, &lid->pos, 0, 0, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0x11, 0, 0, NULL, NULL);
    RSF_ON(pG->room_no, RSF_LID_FALLEN);
    lid->parts->ang.z -= 0.06981317f;
    SceSleep(1);
    lid->parts->ang.z -= 0.02617994f;
    SceSleep(1);
    lid->parts->ang.z += 0.02617994f;
    SceSleep(1);
    lid->parts->ang.z += 0.06981317f;
    SceSleep(1);
    SceExit();
}

/* As long as the lid is open */
void r105_checkCesspit0()
{
    SCE_AT_DATA* at = SceAtPtr(0x8D);

    while (!RSF_CK(pG->room_no, RSF_LID_FALLEN)) {
        if (!RSF_CK(pG->room_no, RSF_ITEM_DIRTY) && SceAtItemFindFlgCk(0x8D) == 1) {
            RSF_ON(pG->room_no, RSF_ITEM_DIRTY);
            setDirtyItem(at);
        }
        SceSleep(1);
    }
    ((SCE_AT_DATA_ITEM_EX*)&at->item)->se_no = 0x5B;
    SceAtSetEnable(0x11, true);
    if (RSF_CK(pG->room_no, RSF_ITEM_DIRTY)) {
        SceAtSetEnable(0x8D, false);
    }
    SceAtDataSet_exec(12, SCE_LEVEL_ANY, 0, (void*)cesspitUpTask, NULL, 1);
    SceAtSetEnable(9, false);
    r105_checkCesspit1();
}

/* As long as the lid lies on the cesspit: an item that falls now stays clean. */
void r105_checkCesspit1()
{
    SCE_AT_DATA* at = SceAtPtr(0x8D);

    while (!RSF_CK(pG->room_no, RSF_LID_LIFTED)) {
        if (!RSF_CK(pG->room_no, RSF_ITEM_DIRTY)) {
            if (!RMF_CK(RMF_CESSPIT_ITEM_FOUND)) {
                cEmItem* item = (cEmItem*)SceAtPtr(0x8D)->item.model;

                if (item && item->ckStatus() == 3) {
                    SceAtSetEnable(12, false);
                }
                if (SceAtItemFindFlgCk(0x8D) == 1) {
                    SceAtSetEnable(12, false);
                    RMF_ON(RMF_CESSPIT_ITEM_FOUND);
                }
            } else if (!RMF_CK(RMF_CESSPIT_ITEM_TAKEN)) {
                if (SceAtItemFlgCk(0x8D) == 1) {
                    SceAtSetEnable(12, true);
                    RMF_ON(RMF_CESSPIT_ITEM_TAKEN);
                }
            }
        }
        SceSleep(1);
    }
    ((SCE_AT_DATA_ITEM_EX*)&at->item)->se_no = 0x5A;
    SceAtSetEnable(0x11, false);
    SceAtSetEnable(12, false);
    if (SceAtItemFlgCk(0x8D) == 1) {
        SceExit();
    }
    if (RSF_CK(pG->room_no, RSF_ITEM_DIRTY)) {
        at->item.flag |= 0x10;
        at->item.model->pos.y += 10.0f;
        SceAtSetEnable(0x8D, true);
    }
    r105_checkCesspit2();
}

/* The lid has been lifted. */
void r105_checkCesspit2()
{
    SCE_AT_DATA* at = SceAtPtr(0x8D);

    for (;;) {
        if (!RSF_CK(pG->room_no, RSF_ITEM_DIRTY) && SceAtItemFindFlgCk(0x8D) == 1) {
            RSF_ON(pG->room_no, RSF_ITEM_DIRTY);
            setDirtyItem(at);
            break;
        }
        SceSleep(1);
    }
    SceExit();
}

static void cesspitTask()
{
    SCE_AT_DATA* at = SceAtPtr(0x8D);

    SceAtSetEnable(0x9B, true);
    SmdGetObjPtr(0x30)->be_flag |= BE_MOVE;
    if (!RSF_CK(pG->room_no, RSF_LID_FALLEN)) {
        SceExec(SCE_TASK_ANY, (void*)cesspitDownTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceExec(SCE_TASK_ANY, (void*)r105_checkCesspit0, NULL, 0, SCE_PRIORITY_2, NULL);
        SceAtSetEnable(0x11, false);
        SceAtSetEnable(0x8D, true);
    } else {
        SmdGetObjPtr(0x31)->be_flag &= ~BE_TRANS;
        if (!RSF_CK(pG->room_no, RSF_LID_LIFTED)) {
            SmdGetObjPtr(0x30)->parts->ang.z = 0.69f;
            SceAtDataSet_exec(12, SCE_LEVEL_ANY, 0, (void*)cesspitUpTask, NULL, 1);
            SceAtSetEnable(9, false);
            if (RSF_CK(pG->room_no, RSF_ITEM_DIRTY)) {
                SceAtSetEnable(0x8D, true);
                SceAtSetEnable(0x8D, false);
                SceAtSetEnable(0x11, true);
            } else if (SceAtItemFindFlgCk(0x8D) == 1) {
                SceAtSetEnable(0x11, true);
                SceAtSetEnable(0x8D, true);
            } else {
                SceAtSetEnable(0x11, true);
            }
            SceExec(SCE_TASK_ANY, (void*)r105_checkCesspit1, NULL, 0, SCE_PRIORITY_2, NULL);
        } else {
            SmdGetObjPtr(0x30)->parts->ang.z = -0.72999996f;
            SceAtSetEnable(0x11, false);
            if (SceAtItemFlgCk(0x8D) == 0) {
                SceExec(SCE_TASK_ANY, (void*)r105_checkCesspit2, NULL, 0, SCE_PRIORITY_2, NULL);
            }
        }
    }
    SceSleep(1);
    if (RSF_CK(pG->room_no, RSF_ITEM_DIRTY)) {
        setDirtyItem(at);
    }
    SceExit();
}
