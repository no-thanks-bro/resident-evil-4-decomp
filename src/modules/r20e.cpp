/* Room 20e: Ashley alone: the picture of nine stones, the levers with their gratings, the armours */
#include "new.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "atari_info.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "em_rack.h"
#include "em_wrap.h"
#include "esp_call.h"
#include "est.h"
#include "game.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "obj.h"
#include "pad.h"
#include "player.h"
#include "ps2snd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "st2.h"
#include "sub.h"
#include "vu0vec.h"

/* What the game remembers of this room. */
enum R20E_SAVE_FLAG {
    RSF_BOX_OPEN_0 = 0,
    RSF_BOX_OPEN_1 = 1,
    RSF_LID_OPEN = 2,
    RSF_PUZZLE_SOLVED = 3,
    RSF_PIECE_SET = 4,
    RSF_FENCE_OPEN_0 = 5,
    RSF_FENCE_OPEN_1 = 6,
    RSF_FENCE_OPEN_2 = 7
};

/* What holds until the player leaves. */
enum R20E_ROOM_FLAG {
    RMF_CANCEL = 0                   /* the player has skipped the scene */
};

/* A stone of the picture; it slides to its new place. */
class cPiece20e {
public:
    int r_no;                        /* 0x00: 0 = lies still, 1 = begins to slide, 2 = slides */
    int on;                          /* 0x04 */
    cObj* obj;                       /* 0x08 */
    Vec goal;                        /* 0x10 */
    Vec speed;                       /* 0x20 */
    int timer;                       /* 0x30 */

    void setOn()
    {
        on = 1;
        if (obj) {
            obj->be_flag |= BE_TRANS;
        }
    }
    void setOff()
    {
        on = 0;
        if (obj) {
            obj->be_flag &= ~BE_TRANS;
        }
    }
    void init(cObj* obj_)
    {
        obj = obj_;
        setOn();
        r_no = 0;
    }
    void setPos(Vec pos)
    {
        if (obj) {
            obj->pos = pos;
        }
    }
    void setGoal(Vec pos)
    {
        goal = pos;
        r_no = 1;
    }
    int move()
    {
        if (on && r_no) {
            switch (r_no) {
            case 1:
                timer = 4;
                PSVECSubtract(&goal, &obj->pos, &speed);
                PSVECScale(&speed, &speed, 0.25f);
                r_no++;
            case 2:
                PSVECAdd(&obj->pos, &speed, &obj->pos);
                timer--;
                if (timer <= 0) {
                    obj->pos = goal;
                    r_no = 0;
                }
                break;
            }
            return true;
        }
        return false;
    }
};

#define PUZZLE_SIZE 3
#define PIECE_NUM (PUZZLE_SIZE * PUZZLE_SIZE)

/* One of the nine places for the stones. */
class cPlace20e {
public:
    Vec pos;                         /* 0x00 */
    s8 piece;                        /* 0x10: the stone that lies here, -1 = none */

    s8 getPiece() { return piece; }
    void setPiece(int no) { piece = no; }
};

/* The picture of eight stones that are pushed about; the ninth completes it. */
class cPuzzle20e {
public:
    int x;                           /* 0x00: where the cursor is */
    int y;                           /* 0x04 */
    int last;                        /* 0x08: the stone that is missing */
    cObj* cursor;                    /* 0x0C */
    cPiece20e piece[PIECE_NUM];      /* 0x10 */
    cPlace20e place[PUZZLE_SIZE][PUZZLE_SIZE]; /* 0x250 */

    void init();
    void setEnd();
    int isEnd();
    int movePiece();
    void slide();
    int move();
    void showLast() { piece[last].setOn(); }
    void hideCursor()
    {
        if (cursor) {
            cursor->be_flag &= ~BE_TRANS;
        }
    }
};

struct FENCE_DATA {
    int smd_no;                      /* 0x00 */
    int at_no;                       /* 0x04 */
    int cam_no;                      /* 0x08 */
    int est_open;                    /* 0x0C */
    int est_close;                   /* 0x10 */
    int flag_no;                     /* 0x14: its number in the flags of the room */
};

/* A grating that goes up and down. */
class cFence20e {
public:
    cObj* obj;                       /* 0x00 */
    int is_open;                     /* 0x04 */
    int at_once;                     /* 0x08: without the movement */
    int is_move;                     /* 0x0C */
    float base_y;                    /* 0x10 */
    float speed;                     /* 0x14 */
    int at_no;                       /* 0x18 */
    int cam_no;                      /* 0x1C */
    int est_open;                    /* 0x20 */
    int est_close;                   /* 0x24 */
    int flag_no;                     /* 0x28 */

    void move();
    void set(bool open, bool at_once_);
    int check();
    int checkActive();
    int getCamNo();
    void init(FENCE_DATA* data);
};

struct R20E_WORK {
    u8 field_0x00[0x20];             /* 0x00 */
    cPuzzle20e puzzle;               /* 0x20 */
    float door_y;                    /* 0x390 */
    u8 field_0x394[0xc];             /* 0x394 */
    cFence20e fence[3];              /* 0x3A0 */
    cEmRack* rack;                   /* 0x424 */
    u32 eff_id;                      /* 0x428 */
    u32 se;                          /* 0x42C */
};

struct CRAWL_DATA {
    Vec pos;                         /* 0x00 */
    float ang;                       /* 0x10 */
    float length;                    /* 0x14 */
    int field_0x18;                  /* 0x18: -1 */
};

static R20E_WORK* pWork;

static void getFenceNo(u32 no, int* open, int* close);
static void leverEventEnd(int no);
static void leverEvent(int no);
static void rackTask();
static void initFence();
static void crawlTask(int no);
static void moveDoorTask(int open, int at_once);
static void moveDoor(int open, int at_once);
static void openShelf(int at_once);
static void keyEvent();
static void setEmFind();
static void itemEventEnd();
static void itemEvent();
static void pieceEventEnd();
static void pieceTask();
static void lookPuzzle();
static void puzzleEvent();
static void initPuzzle();
static void moveLid(int no, int at_once);
static void setLidOpen(int no);
static void openLid(int no);
static void moveBoxDoor(int no, int at_once);
static void setOpenedBox(int no);
static void openBox(int no);

static FENCE_DATA fence_data[3] = {
    { 0x37, 0xE, 0x19, 7, 8, RSF_FENCE_OPEN_0 },
    { 0x38, 0xF, 0x17, 3, 4, RSF_FENCE_OPEN_1 },
    { 0x39, 0x10, 0x18, 5, 6, RSF_FENCE_OPEN_2 },
};

/* The two ends of the low passage */
static const CRAWL_DATA crawl_data[2] = {
    { { 16154.0f, 0.0f, 29417.0f }, PI, 1500.0f, -1 },
    { { 15967.0f, 0.0f, 27508.0f }, 0.0f, 1500.0f, -1 },
};
static const int piece_smd_no[PUZZLE_SIZE][PUZZLE_SIZE] = {
    { 0x17, 0x18, 0x19 },
    { 0x1A, 0x1B, 0x1C },
    { 0x1D, 0x1E, 0x1F },
};
static const s8 place_start[PUZZLE_SIZE][PUZZLE_SIZE] = { { 1, 4, 0 }, { 2, -1, 3 }, { 5, 7, 6 } };
static const s8 place_end[PUZZLE_SIZE][PUZZLE_SIZE] = { { 0, 3, 6 }, { 1, 4, 7 }, { 2, 5, -1 } };

/* The noise of the armor with each step */
inline void callArmorSe()
{
    if (pG->sub_costume == 2) {
        SndCall(1, 0x43, &pPL->pos, pPL->id, 0, NULL);
    }
}

void R20eInit()
{
    pWork = (R20E_WORK*)mem_calloc(sizeof(R20E_WORK), NULL, 0, true, 13, 16);
    initPuzzle();
    if (pG->pl_type == 1) {
        if (!SceAtItemFlgCk(0x80)) {
            SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)itemEvent, NULL, 1);
            SceAtSetEnable(0x80, true);
            cModel* model = SceAtItemModelPtr(0x80);
            model->light_info.flag |= 0x4;
            SceAtSetEnable(0x85, true);
            model = SceAtItemModelPtr(0x85);
            if (model) {
                Vec sca = { 0.55f, 0.55f, 0.55f };
                model->setSca(sca);
            }
            SceAtSetEnable(0x85, false);
        } else {
            openShelf(1);
            setEmFind();
            setLidOpen(1);
        }
        initFence();
    }
    SceSetItemEvent(2, 0x81, RSF_BOX_OPEN_0, 2, (void*)openBox, (void*)setOpenedBox, NULL, false);
    SceSetItemEvent(3, 0x83, RSF_BOX_OPEN_1, 3, (void*)openBox, (void*)setOpenedBox, (void*)1, false);
    SceSetItemEvent(4, 0x82, RSF_LID_OPEN, 4, (void*)openLid, (void*)setLidOpen, NULL, false);
    SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)crawlTask, NULL, 1);
    SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)crawlTask, (void*)1, 1);
    cObj* obj = SmdGetObjPtr(0x43);
    if (obj) {
        obj->be_flag &= ~BE_TRANS;
    }
    if (!SceAtItemFlgCk(0x89)) {
        SceAtSetEnable(0x89, true);
        cModel* model = SceAtItemModelPtr(0x89);
        model->setNoSuspend(1);
        model->light_info.flag |= 0x4;
    }
    if (getRoomEtcRack(8, &pWork->rack, 1)) {
        pWork->rack->setRange(0.0f, 1180.0f, 0.0f, 5000.0f);
    }
    if (pG->pl_type == 1) {
        EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 1, 2, 1, 0, NULL, NULL);
    }
    pWork->eff_id = EspPullCoreKind();
}

void R20eMain()
{
}

void cFence20e::move()
{
    if (obj && is_move) {
        if (is_open == true) {
            obj->pos.y += 50.0f;
            if (obj->pos.y > base_y + 2200.0f || at_once == true) {
                obj->pos.y = base_y + 2200.0f;
                SceAtSetEnable(at_no, false);
                is_move = false;
            }
        } else {
            speed += 20.0f;
            obj->pos.y -= speed;
            if (obj->pos.y < base_y || at_once == true) {
                obj->pos.y = base_y;
                is_move = false;
            }
        }
        at_once = false;
    }
}

void cFence20e::set(bool open, bool at_once_)
{
    at_once = at_once_;
    if (is_open != open) {
        is_open = open;
        is_move = true;
        speed = 0.0f;
        if (open == false) {
            SceAtSetEnable(at_no, true);
            RSF_OFF(pG->room_no, flag_no);
            EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, est_close, 1, pWork->eff_id, NULL, NULL);
        } else {
            RSF_ON(pG->room_no, flag_no);
            EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, est_open, 1, pWork->eff_id, NULL, NULL);
        }
    }
}

int cFence20e::check()
{
    return is_open;
}

int cFence20e::checkActive()
{
    return is_move;
}

int cFence20e::getCamNo()
{
    return cam_no;
}

void cFence20e::init(FENCE_DATA* data)
{
    obj = SmdGetObjPtr(data->smd_no);
    if (obj) {
        obj->be_flag |= BE_MOVE;
        is_open = false;
        is_move = false;
        base_y = obj->pos.y;
        at_no = data->at_no;
        cam_no = data->cam_no;
        at_once = false;
        flag_no = data->flag_no;
        est_open = data->est_open;
        est_close = data->est_close;
        if (RSF_CK(pG->room_no, flag_no)) {
            set(true, true);
        } else {
            set(false, true);
        }
        move();
    }
}

/* Which grating a lever opens and which one it closes */
static void getFenceNo(u32 no, int* open, int* close)
{
    switch (no) {
    case 0:
        *open = 0;
        *close = 2;
        break;
    case 1:
        *open = 1;
        *close = 2;
        break;
    case 2:
        *open = 2;
        *close = 0;
        break;
    }
}

static void leverEventEnd(int no)
{
    int open = 0;
    int close = 0;

    getFenceNo(no, &open, &close);
    pWork->fence[open].set(true, true);
    pWork->fence[open].move();
    pWork->fence[close].set(false, true);
    pWork->fence[close].move();
    EffectEspDelete(0, pWork->eff_id, NULL, NULL);
    EffectEspgenDelete(0, pWork->eff_id, NULL);
    EffectEfmDelete(0, pWork->eff_id, NULL);
    if (pWork->se) {
        SndStop(pWork->se, 0);
    }
    pPL->atari_info.onOba();
    pPL->setNoSuspend(0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* A lever opens one grating and closes another one. */
static void leverEvent(int no)
{
    SceMesSet(3, 0, 1, 100, mesBottom());
    switch (SceMesGetSelection()) {
    case 1:
        break;
    case -1:
    case 0:
    case 2:
        SceExit();
        break;
    }

    int open = 0;
    int close = 0;
    getFenceNo(no, &open, &close);
    SndCall(6, 2, NULL, 0, 0, NULL);
    SceEventStart(true);
    pPL->atari_info.offOba();
    pWork->se = 0;
    SceSetEventCancel(true, (void*)leverEventEnd, (void*)no, -1, true);
    pPL->setNoSuspend(1);
    if (pWork->fence[open].check() == false) {
        CamCtrl.CutCall(pWork->fence[open].getCamNo());
        SceSleep(15);
        pWork->se = SndCall(6, 3, NULL, 0, 0, NULL);
        pWork->fence[open].set(true, false);
        for (;;) {
            pWork->fence[open].move();
            if (!pWork->fence[open].checkActive()) {
                break;
            }
            SceSleep(1);
        }
        SndCall(6, 4, NULL, 0, 0, NULL);
        pWork->se = 0;
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        SceSleep(15);
        CamCtrl.Comeback(0);
    }
    if (pWork->fence[close].check() == true) {
        CamCtrl.CutCall(pWork->fence[close].getCamNo());
        if (no == 1 && pPL->pos.z < 25500.0f) {
            pPL->pos.z = 25500.0f;
            pPL->setPos(pPL->pos);
            pPL->be_flag |= BE_CLOTH_RESET;
        }
        SceSleep(15);
        pWork->se = SndCall(6, 5, NULL, 0, 0, NULL);
        pWork->fence[close].set(false, false);
        for (;;) {
            pWork->fence[close].move();
            if (!pWork->fence[close].checkActive()) {
                break;
            }
            SceSleep(1);
        }
        SndCall(6, 6, NULL, 0, 0, NULL);
        pWork->se = 0;
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        SceSleep(15);
        CamCtrl.Comeback(0);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    leverEventEnd(no);
}

/* The third lever can be reached when the shelf in front of it has been pushed away. */
static void rackTask()
{
    int is_free = false;

    SceAtSetEnable(0xB, false);
    SceSleep(1);
    for (;;) {
        if (is_free == false) {
            if (SceAtCheckHitModel(0x12, pWork->rack) == false) {
                SceAtSetEnable(0xB, true);
                is_free = true;
            }
        } else {
            if (SceAtCheckHitModel(0x12, pWork->rack) == true) {
                SceAtSetEnable(0xB, false);
                is_free = false;
            }
        }
        SceSleep(1);
    }
}

static void initFence()
{
    SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)leverEvent, NULL, 1);
    SceAtDataSet_exec(0xA, SCE_LEVEL_ANY, 0, (void*)leverEvent, (void*)1, 1);
    SceAtDataSet_exec(0xB, SCE_LEVEL_ANY, 0, (void*)leverEvent, (void*)2, 1);
    SceExec(SCE_TASK_ANY, (void*)rackTask, NULL, 0, SCE_PRIORITY_2, NULL);
    for (u32 i = 0; i < 3; i++) {
        pWork->fence[i].init(&fence_data[i]);
    }
}

/* The player crawls through the low passage. */
static void crawlTask(int no)
{
    cPlayer* pl = pPL;

    pl->beginAction();
    pPL->atari_info.offSca();
    pPL->atari_info.setPriority(cAtariInfo::PRIORITY_1);
    pPL->dmg_info.set(0, 0x80);
    const CRAWL_DATA* data = &crawl_data[no];
    pPL->cModel::motionSet(DataAdr(pG->room_data, 36), 10, 0, 0x201, 0);
    Vec add;
    PSVECSubtract(&data->pos, &pPL->pos, &add);
    PSVECScale(&add, &add, 0.1f);
    float ang = Muku2(pPL->ang.y, data->ang, PI) * 0.1f;
    for (u32 i = 0; i < 10; i++) {
        PSVECAdd(&pPL->pos, &add, &pPL->pos);
        pPL->ang.y += ang;
        setPosAng(pPL, pPL->pos, pPL->ang.y);
        SceSleep(1);
    }
    setPosAng(pPL, data->pos, data->ang);
    while (MotionGetState(pPL) != 4) {
        if (MotionCheckCrossFrame(&pPL->motion, 13.0f) == true) {
            callArmorSe();
        }
        SceSleep(1);
    }
    pPL->cModel::motionSet(DataAdr(pG->room_data, 37), 5, 0, 0x205, 0);
    float length = data->length * data->length;
    for (;;) {
        if (MotionCheckCrossFrame(&pPL->motion, 0.0f) == true) {
            SndCall(6, 0xE, NULL, 0, 0, NULL);
            callArmorSe();
        }
        if (MotionCheckCrossFrame(&pPL->motion, 10.0f) == true) {
            SndCall(6, 0xD, NULL, 0, 0, NULL);
            callArmorSe();
        }
        if (PSVECSquareDistance(&data->pos, &pPL->pos) > length) {
            break;
        }
        SceSleep(1);
    }
    if (pG->pl_costume == 2) {
        pPL->cModel::motionSet(DataAdr(pG->room_data, 39), 10, 0, 0x201, 0);
    } else {
        pPL->cModel::motionSet(DataAdr(pG->room_data, 38), 10, 0, 0x201, 0);
    }
    while (MotionGetState(pPL) != 4) {
        SceSleep(1);
    }
    callArmorSe();
    pl->endAction(8);
    pPL->dmg_info.clear();
    pPL->atari_info.onSca();
    pPL->atari_info.setPriority(cAtariInfo::PRIORITY_0);
    SceExit();
}

/* The same as moveDoor, as a task */
static void moveDoorTask(int open, int at_once)
{
    cObj* obj = SmdGetObjPtr(0x16);

    if (!obj) {
        SceExit();
    }
    obj->be_flag |= BE_MOVE;
    if (open == true) {
        Flg_on(pG->door_flag, 0x3E);
    } else {
        Flg_off(pG->door_flag, 0x3E);
    }
    if (at_once == true) {
        pWork->door_y = obj->pos.y;
        if (open == true) {
            SceAtSetEnable(5, false);
            obj->pos.y += 3000.0f;
        }
        SceExit();
    }
    if (open == true) {
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 0, 1, pWork->eff_id, NULL, NULL);
        pWork->se = SndCall(6, 0x24, NULL, 0, 0, NULL);
        for (u32 i = 0; i < 75; i++) {
            obj->pos.y += 40.0f;
            SceSleep(1);
        }
        obj->pos.y = pWork->door_y + 3000.0f;
        SndCall(6, 0x25, NULL, 0, 0, NULL);
        pWork->se = 0;
        SceAtSetEnable(5, false);
    } else {
        SceAtSetEnable(5, true);
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 9, 1, pWork->eff_id, NULL, NULL);
        SndCall(6, 0x26, NULL, 0, 0, NULL);
        float speed = 0.0f;
        for (;;) {
            obj->pos.y -= speed;
            speed += 15.0f;
            if (obj->pos.y < pWork->door_y) {
                obj->pos.y = pWork->door_y;
                break;
            }
            SceSleep(1);
        }
        SndCall(6, 0x27, NULL, 0, 0, NULL);
    }
    SceExit();
}

/* The big door behind the picture */
static void moveDoor(int open, int at_once)
{
    cObj* obj = SmdGetObjPtr(0x16);

    if (!obj) {
        return;
    }
    obj->be_flag |= BE_MOVE;
    if (open == true) {
        Flg_on(pG->door_flag, 0x3E);
    } else {
        Flg_off(pG->door_flag, 0x3E);
    }
    if (at_once == true) {
        pWork->door_y = obj->pos.y;
        if (open == true) {
            SceAtSetEnable(5, false);
            obj->pos.y += 3000.0f;
        }
        SceExit();
        return;
    }
    if (open == true) {
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 0, 1, pWork->eff_id, NULL, NULL);
        pWork->se = SndCall(6, 0x24, NULL, 0, 0, NULL);
        for (u32 i = 0; i < 75; i++) {
            obj->pos.y += 40.0f;
            SceSleep(1);
        }
        obj->pos.y = pWork->door_y + 3000.0f;
        SndCall(6, 0x25, NULL, 0, 0, NULL);
        SceAtSetEnable(5, false);
    } else {
        SceAtSetEnable(5, true);
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 9, 1, pWork->eff_id, NULL, NULL);
        pWork->se = SndCall(6, 0x26, NULL, 0, 0, NULL);
        float speed = 0.0f;
        for (;;) {
            obj->pos.y -= speed;
            speed += 15.0f;
            if (obj->pos.y < pWork->door_y) {
                obj->pos.y = pWork->door_y;
                break;
            }
            SceSleep(1);
        }
        SndCall(6, 0x27, NULL, 0, 0, NULL);
    }
    if (pWork->se) {
        SndStop(pWork->se, 0);
        pWork->se = 0;
    }
}

static void openShelf(int at_once)
{
    cObj* left = SmdGetObjPtr(0x23);
    cObj* right = SmdGetObjPtr(0x24);

    if (left && right) {
        left->be_flag |= BE_MOVE;
        right->be_flag |= BE_MOVE;
        if (at_once != true) {
            EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 1, 1, pWork->eff_id, NULL, NULL);
            pWork->se = SndCall(6, 7, NULL, 0, 0, NULL);
            for (u32 i = 0; i < 90; i++) {
                left->parts->ang.y += RAD(2.0f);
                right->parts->ang.y += RAD(2.0f);
                SceSleep(1);
            }
        }
        left->parts->ang.y = PI;
        right->parts->ang.y = PI;
    }
}

/* The box with the key opens; when it is taken the door goes up and the armors come. */
static void keyEvent()
{
    SceAtSetEnable(6, false);
    SceAtSetEnable(0x85, true);
    cModel* model = SceAtItemModelPtr(0x85);
    if (model) {
        model->setNoSuspend(1);
    }
    SceEventStart(false);
    LightMgr.onKind(0x7F);
    CamCtrl.CutCall(7);
    openLid(1);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    while (!SceAtItemFlgCk(0x85)) {
        SceSleep(1);
    }
    SceExec(SCE_TASK_ANY, (void*)moveDoorTask, (void*)1, 0, SCE_PRIORITY_2, NULL);

    cEmWrap em0;
    cEmWrap em1;
    cEmWrap em2;
    cEmWrap em3;
    cEmWrap em4;
    em0.setPtr(0xBB, 3, false);
    em1.setPtr(0xBC, 3, false);
    em0.destroy();
    em1.destroy();
    em2.setEm(0xC1, 3, false, true, true);
    em3.setEm(0xC2, 3, false, true, true);
    em4.setEm(0xB2, 3, false, true, true);
    setEmFind();
    GameSave.save(pSaveData, -1);
    SceExit();
}

static void setEmFind()
{
    cEmWrap em0;
    cEmWrap em1;
    cEmWrap em2;
    cEmWrap em3;
    cEmWrap em4;
    cEmWrap em5;
    cEmWrap em6;

    em0.setPtr(0xBD, 3, false);
    em1.setPtr(0xBE, 3, false);
    em2.setPtr(0xBF, 3, false);
    em3.setPtr(0xC0, 3, false);
    em4.setPtr(0xC1, 3, false);
    em5.setPtr(0xC2, 3, false);
    em6.setPtr(0xB2, 3, false);
    em1.setFlag(1);
    SceAtSetEnable(0x13, false);
    if (pG->level >= 5) {
        em0.setFlag(1);
        em2.setFlag(1);
        em3.setFlag(1);
        SceAtSetEnable(0x14, false);
        SceAtSetEnable(0x15, false);
        SceAtSetEnable(0x16, false);
    }
    em0.setBeFlag(BE_NO_ITEM, true);
    em1.setBeFlag(BE_NO_ITEM, true);
    em2.setBeFlag(BE_NO_ITEM, true);
    em3.setBeFlag(BE_NO_ITEM, true);
    em4.setBeFlag(BE_NO_ITEM, true);
    em5.setBeFlag(BE_NO_ITEM, true);
    em6.setBeFlag(BE_NO_ITEM, true);
}

static void itemEventEnd()
{
    if (pWork->se) {
        SndStop(pWork->se, 0);
        pWork->se = 0;
    }
    if (RMF_CK(RMF_CANCEL)) {
        EffectEspDelete(0, pWork->eff_id, NULL, NULL);
        EffectEspgenDelete(0, pWork->eff_id, NULL);
        EffectEfmDelete(0, pWork->eff_id, NULL);
        if (pWork->se) {
            SndStop(pWork->se, 0);
        }
        cObj* left = SmdGetObjPtr(0x23);
        cObj* right = SmdGetObjPtr(0x24);
        if (left) {
            left->be_flag |= BE_MOVE;
            left->parts->ang.y = PI;
        }
        if (right) {
            right->be_flag |= BE_MOVE;
            right->parts->ang.y = PI;
        }
        cObj* door = SmdGetObjPtr(0x16);
        if (door) {
            door->pos.y = pWork->door_y;
        }
        SceAtSetEnable(5, true);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceAtSetEnable(6, true);
    SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)keyEvent, NULL, 1);
    SceExit();
}

/* The item is taken: the shelf turns, and the door falls down. */
static void itemEvent()
{
    SceAtSetEnable(6, false);
    cModel* model = SceAtItemModelPtr(0x80);
    if (model) {
        model->setNoSuspend(1);
    }
    SceEventStart(false);
    LightMgr.onKind(0x7F);
    CamCtrl.CutCall(7);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceEventEnd(0);
    SceAtExecute(0x80);
    while (!SceAtItemFlgCk(0x80)) {
        SceSleep(1);
    }
    SceEventStart(false);
    CamCtrl.CutCall(7);
    pWork->se = 0;
    SceSetEventCancel(true, (void*)itemEventEnd, NULL, RMF_CANCEL, true);
    SceSleep(15);
    openShelf(0);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSleep(15);
    CamCtrl.CutCall(0x1A);
    moveDoor(0, 0);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    itemEventEnd();
}

static void pieceEventEnd()
{
    if (pWork->se) {
        SndStop(pWork->se, 0);
        pWork->se = 0;
    }
    if (RMF_CK(RMF_CANCEL)) {
        EffectEspDelete(0, pWork->eff_id, NULL, NULL);
        EffectEspgenDelete(0, pWork->eff_id, NULL);
        EffectEfmDelete(0, pWork->eff_id, NULL);
        if (pWork->se) {
            SndStop(pWork->se, 0);
        }
        SceAtSetEnable(5, false);
        cObj* door = SmdGetObjPtr(0x16);
        if (door) {
            door->pos.y = pWork->door_y + 3000.0f;
        }
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The last stone is put in: the picture is complete and the door opens. */
static void pieceTask()
{
    SceAtSetEnable(0xD, true);
    while (ItemMgr.check(0x1D) != true) {
        SceSleep(1);
    }
    SceEventStart(false);
    RSF_ON(pG->room_no, RSF_PIECE_SET);
    SceAtSetEnable(5, false);
    SceAtSetEnable(1, false);
    SceAtSetEnable(0x11, false);
    CamCtrl.CutCall(5);
    SceSleep(30);
    SceMesSet(2, 0x30, 1, 100, mesBottom());
    SndCall(6, 1, NULL, 0, 0, NULL);
    pWork->puzzle.showLast();
    SceSleep(30);
    SceMesWait();
    pWork->se = 0;
    SceSetEventCancel(true, (void*)pieceEventEnd, NULL, RMF_CANCEL, true);
    CamCtrl.CutCall(6);
    moveDoor(1, 0);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    pieceEventEnd();
}

static void lookPuzzle()
{
    if (!ItemMgr.num(0x1D)) {
        SceUpCut(1, 5, -1, UP_CUT_ATTR_NONE);
    } else {
        SceEventStart(false);
        CamCtrl.CutCall(5);
        SceSleep(20);
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
        SceEventEnd(0);
    }
    SceExit();
}

inline int cPuzzle20e::isEnd()
{
    for (int i = 0; i < PUZZLE_SIZE; i++) {
        for (int j = 0; j < PUZZLE_SIZE; j++) {
            if (place[j][i].getPiece() != place_end[j][i]) {
                return false;
            }
        }
    }
    return true;
}

inline int cPuzzle20e::movePiece()
{
    int ret;

    for (int i = 0; i < PIECE_NUM; i++) {
        ret = piece[i].move();
    }
    return ret;
}

/* Pushes the stone under the cursor, and those between it and the gap, towards the gap. */
inline void cPuzzle20e::slide()
{
    for (int i = 0; i < PUZZLE_SIZE; i++) {
        if (place[i][y].getPiece() == -1) {
            SndCall(6, 0, NULL, 0, 0, NULL);
            if (i < x) {
                for (int j = i + 1; j <= x; j++) {
                    int no = place[j][y].getPiece();
                    piece[no].setGoal(place[j - 1][y].pos);
                    place[j - 1][y].setPiece(no);
                    place[j][y].setPiece(-1);
                }
            } else {
                for (int j = i - 1; j >= x; j--) {
                    int no = place[j][y].getPiece();
                    piece[no].setGoal(place[j + 1][y].pos);
                    place[j + 1][y].setPiece(no);
                    place[j][y].setPiece(-1);
                }
            }
            return;
        }
    }
    for (int i = 0; i < PUZZLE_SIZE; i++) {
        if (place[x][i].getPiece() == -1) {
            SndCall(6, 0, NULL, 0, 0, NULL);
            if (i < y) {
                for (int j = i + 1; j <= y; j++) {
                    int no = place[x][j].getPiece();
                    piece[no].setGoal(place[x][j - 1].pos);
                    place[x][j - 1].setPiece(no);
                    place[x][j].setPiece(-1);
                }
            } else {
                for (int j = i - 1; j >= y; j--) {
                    int no = place[x][j].getPiece();
                    piece[no].setGoal(place[x][j + 1].pos);
                    place[x][j + 1].setPiece(no);
                    place[x][j].setPiece(-1);
                }
            }
            return;
        }
    }
}

#define LIMIT(value, max) ((value) < 0 ? 0 : (value) > (max) ? (max) : (value))

inline int cPuzzle20e::move()
{
    if (isEnd() == true) {
        return true;
    }
    if (Key.rep & 0x4000000) {
        x++;
    }
    if (Key.rep & 0x8000000) {
        x--;
    }
    if (Key.rep & 0x2000000) {
        y++;
    }
    if (Key.rep & 0x1000000) {
        y--;
    }
    x = LIMIT(x, PUZZLE_SIZE - 1);
    y = LIMIT(y, PUZZLE_SIZE - 1);
    if (cursor) {
        Vec pos = place[x][y].pos;
        pos.y += 20.0f;
        cursor->pos = pos;
        cursor->be_flag |= BE_TRANS;
    }
    if (movePiece()) {
        return false;
    }
    if (Key.trg & 0x80000000) {
        if (place[x][y].getPiece() != -1) {
            slide();
        }
    }
    return false;
}

/* The player pushes the stones until the picture is right. */
static void puzzleEvent()
{
    SceEventStart(false);
    CamCtrl.CutCall(5);
    SceSleep(1);

    int is_end = false;
    SceMesSet(0, 0x200, 1, 100, mesBottom());
    switch (SceMesGetSelection()) {
    case 0:
    case 1:
        break;
    case -1:
    case 2:
        is_end = true;
        break;
    }
    while (!is_end) {
        if (pWork->puzzle.move() == true) {
            pWork->puzzle.hideCursor();
            for (int i = 0; i < 30; i++) {
                pWork->puzzle.movePiece();
                SceSleep(1);
            }
            RSF_ON(pG->room_no, RSF_PUZZLE_SOLVED);
            SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)lookPuzzle, NULL, 1);
            SceExec(SCE_TASK_ANY, (void*)pieceTask, NULL, 0, SCE_PRIORITY_2, NULL);
            SceMesSet(1, 0, 1, 100, mesBottom());
            break;
        }
        if (Key.trg & 0x40000000) {
            pWork->puzzle.hideCursor();
            break;
        }
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

inline void cPuzzle20e::setEnd()
{
    int i;
    int j;

    for (i = 0; i < PUZZLE_SIZE; i++) {
        for (j = 0; j < PUZZLE_SIZE; j++) {
            int no = place_end[j][i];
            place[j][i].setPiece(no);
            if (no != -1) {
                piece[no].setPos(place[j][i].pos);
            }
        }
    }
}

inline void cPuzzle20e::init()
{
    int i;
    int j;
    int no = 0;

    for (i = 0; i < PUZZLE_SIZE; i++) {
        for (j = 0; j < PUZZLE_SIZE; j++, no++) {
            cObj* obj = SmdGetObjPtr(piece_smd_no[j][i]);
            if (obj) {
                obj->be_flag |= BE_MOVE;
                place[j][i].pos = obj->pos;
                piece[no].init(obj);
            }
        }
    }
    cursor = SmdGetObjPtr(0x48);
    if (cursor) {
        cursor->be_flag |= BE_MOVE;
        cursor->be_flag &= ~BE_TRANS;
        cursor->z_mask = 2;
    }
    last = no - 1;
    piece[last].setOff();
    x = PUZZLE_SIZE - 1;
    y = PUZZLE_SIZE - 1;
    place[PUZZLE_SIZE - 1][PUZZLE_SIZE - 1].setPiece(-1);
    for (i = 0; i < PUZZLE_SIZE; i++) {
        for (j = 0; j < PUZZLE_SIZE; j++) {
            int piece_no = place_start[j][i];
            place[j][i].setPiece(piece_no);
            if (piece_no != -1) {
                piece[piece_no].setPos(place[j][i].pos);
            }
        }
    }
}

static void initPuzzle()
{
    pWork->puzzle.init();
    if (!RSF_CK(pG->room_no, RSF_PUZZLE_SOLVED)) {
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)puzzleEvent, NULL, 1);
        SceAtSetEnable(0xD, false);
        moveDoor(0, 1);
    } else {
        pWork->puzzle.setEnd();
        if (!RSF_CK(pG->room_no, RSF_PIECE_SET)) {
            SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)lookPuzzle, NULL, 1);
            SceExec(SCE_TASK_ANY, (void*)pieceTask, NULL, 0, SCE_PRIORITY_2, NULL);
            moveDoor(0, 1);
        } else {
            pWork->puzzle.showLast();
            moveDoor(1, 1);
            SceAtSetEnable(0x11, false);
        }
    }
}

static void moveLid(int no, int at_once)
{
    cObj* obj = NULL;
    Vec ang = { 0.0f, 0.0f, 0.0f };

    switch (no) {
    case 0:
        obj = SmdGetObjPtr(0xF);
        ang.z = -1.7f;
        break;
    case 1:
        obj = SmdGetObjPtr(0x24);
        ang.x = -1.3f;
        break;
    default:
        SceExit();
        break;
    }
    if (obj) {
        obj->be_flag |= BE_MOVE;
        if (at_once == true) {
            PSVECAdd(&obj->parts->ang, &ang, &obj->parts->ang);
        } else {
            Vec add;

            PSVECScale(&ang, &add, 1.0f / 30.0f);
            SndCall(6, 0x5B, NULL, 0, 0, NULL);
            for (int i = 0; i < 30; i++) {
                PSVECAdd(&obj->parts->ang, &add, &obj->parts->ang);
                SceSleep(1);
            }
        }
    }
}

static void setLidOpen(int no)
{
    moveLid(no, 1);
    SceExit();
}

static void openLid(int no)
{
    moveLid(no, 0);
}

static void moveBoxDoor(int no, int at_once)
{
    cObj* left = NULL;
    cObj* right = NULL;
    float ang = 0.0f;

    switch (no) {
    case 0:
        left = SmdGetObjPtr(0x13);
        right = SmdGetObjPtr(0x12);
        ang = 2.22f;
        break;
    case 1:
        left = SmdGetObjPtr(0x14);
        right = SmdGetObjPtr(0x15);
        ang = 2.22f;
        break;
    default:
        SceExit();
        break;
    }
    if (left && right) {
        left->be_flag |= BE_MOVE;
        right->be_flag |= BE_MOVE;
        if (at_once == true) {
            left->parts->ang.y = ang;
            right->parts->ang.y = -ang;
        } else {
            ang /= 30.0f;
            SndCall(6, 0x19, NULL, 0, 0, NULL);
            for (int i = 0; i < 30; i++) {
                left->parts->ang.y += ang;
                right->parts->ang.y -= ang;
                SceSleep(1);
            }
        }
    }
}

static void setOpenedBox(int no)
{
    moveBoxDoor(no, 1);
    SceExit();
}

static void openBox(int no)
{
    moveBoxDoor(no, 0);
}
