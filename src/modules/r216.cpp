/* Room 216: the gate closes when the player takes the item, and three poles bring six enemies */
#include "flag_rsf.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "obj.h"
#include "ps2scheduler.h"
#include "ps2snd.h"
#include "rnd.h"
#include "room_sub.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

#define POLE_MAX 3

/* What the game remembers of this room. */
enum R216_SAVE_FLAG {
    RSF_BATTLE_DONE = 0
};

/* What holds until the player leaves. */
enum R216_ROOM_FLAG {
    RMF_CANCEL = 2,                  /* the player has skipped the scene */
    RMF_SECOND_SET = 3,
    RMF_CAMERA_DONE = 4
};

enum R216_STATUS { R216_CLOSED, R216_OPENED, R216_MOVING };

/* An enemy who stands in front of a pole and turns with it. */
struct R216_EM {
    cEmWrap em;                      /* 0x00 */
    int on;                          /* 0x0C: 1 = he fights */
    /* size 0x10 */
};

/* The gate */
class cR216Door {
public:
    u8 mode;                         /* 0x00 */
    u8 step;                         /* 0x01 */
    cObj* obj;                       /* 0x04 */
    Vec org_pos;                     /* 0x10 */
    float height;                    /* 0x20: how far it opens */
    float speed;                     /* 0x24 */
    int se_id;                       /* 0x28 */
    int on;                          /* 0x2C */
    int status;                      /* 0x30 */
    int timer;                       /* 0x34 */
    /* size 0x40 */

    void init();
    void move();
    void wait();
    void open();
    void close();
    void setOpen();
    void setClose();
    int getStatus();
    void setOpened();
    void setClosed();
};

/* A pole that turns half round and brings an enemy */
class cR216Pole {
public:
    u8 mode;                         /* 0x00 */
    u8 step;                         /* 0x01 */
    u8 no;                           /* 0x02 */
    cObj* obj[3];                    /* 0x04 */
    cEmWrap* em;                     /* 0x10 */
    Vec field_0x20;                  /* 0x20 */
    u8 field_0x30[0x4];              /* 0x30 */
    int se_id;                       /* 0x34 */
    int on;                          /* 0x38 */
    u8 field_0x3c[0x4];              /* 0x3C */
    int status;                      /* 0x40 */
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
    void setEm(cEmWrap* em);
};

struct R216_WORK {
    R216_EM em[13];                  /* 0x00 */
    cR216Door door;                  /* 0xD0 */
    cR216Pole pole[POLE_MAX];        /* 0x110 */
    SCE_TASK* cam_task;              /* 0x200 */
    /* size 0x210 */
};

static R216_WORK* pWork;

static int pole_obj[POLE_MAX][3] = { { 0x2F, 0x5B, 0x66 }, { 0x30, 0x5C, 0x65 }, { 0x31, 0x5A, 0x67 } };

/* For each pole the enemies of the three waves: their lines in the list, and their places in the work memory */
static int em_list_tbl[POLE_MAX][3] = { { 0xB9, 0xB4, 0xB7 }, { 0xB8, 0xB2, 0xB6 }, { 0xBA, 0xB3, 0xB5 } };
static int em_no_tbl[POLE_MAX][3] = { { 7, 2, 5 }, { 6, 0, 4 }, { 8, 1, 3 } };

static float pole_ang[POLE_MAX] = { PI, 0.0f, PI / 2 };

static void closeTask();
static void closeEventEnd();
static void cameraTask();
static void secondTask();
static void battleTask();
static void openTask();
static void openEventEnd();
static void areaTask(int no);

void R216Init()
{
    pWork = (R216_WORK*)mem_calloc(sizeof(R216_WORK), NULL, 0, true, 13, 16);
    pWork->door.init();
    pWork->pole[0].init(0);
    pWork->pole[1].init(1);
    pWork->pole[2].init(2);
    pWork->door.setOpened();
    if (RSF_CK(pG->room_no, RSF_BATTLE_DONE)) {
        pWork->pole[0].setOpened();
        pWork->pole[1].setOpened();
        pWork->pole[2].setOpened();
    } else {
        SceAtDataSet_exec(0x80, SCE_LEVEL_ANY, 0, (void*)closeTask, NULL, 1);
        pWork->em[12].em.setEm(0xE8, -1, false, true, true);
        SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)areaTask, (void*)1, 1);
        SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)areaTask, NULL, 1);
    }
}

void R216Main()
{
    pWork->door.move();
    pWork->pole[0].move();
    pWork->pole[1].move();
    pWork->pole[2].move();
}

/* The player takes the item: the gate closes and the first enemies come. */
static void closeTask()
{
    R216_EM* em;

    SceMesSet(0, 0, 1, 100, mesBottom());
    if (SceMesGetSelection() == 2) {
        SceExit();
    }
    SceAtDataReset(0x80);
    SceAtExecute(0x80);
    while (!SceAtItemFlgCk(0x80)) {
        SceSleep(1);
    }
    Flg_off(pG->door_flag, 86);
    SceEventStart(false);
    for (u32 i = 0; i < POLE_MAX; i++) {
        em = &pWork->em[em_no_tbl[i][0]];
        em->em.setEm(em_list_tbl[i][0], -1, false, true, true);
        pWork->pole[i].setEm(&em->em);
        em->em.setNoSuspend(true);
    }
    CamCtrl.CutCall(1);
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)closeEventEnd, NULL, RMF_CANCEL, true);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 6, 1, 5, NULL, NULL);
    pWork->door.setClose();
    while (pWork->door.getStatus() != R216_CLOSED) {
        SceSleep(1);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    RMF_OFF(RMF_CAMERA_DONE);
    pWork->cam_task = SceExec(SCE_TASK_ANY, (void*)cameraTask, NULL, 0, SCE_PRIORITY_2, NULL);
    pWork->pole[0].setOpen();
    pWork->pole[1].setOpen();
    pWork->pole[2].setOpen();
    while (pWork->pole[0].getStatus() != R216_OPENED) {
        SceSleep(1);
    }
    SceSleep(90);
    for (u32 i = 0; i < POLE_MAX; i++) {
        em = &pWork->em[em_no_tbl[i][0]];
        em->em.setFlag(1);
        em->on = 1;
    }
    while (!RMF_CK(RMF_CAMERA_DONE)) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    closeEventEnd();
}

static void closeEventEnd()
{
    if (RMF_CK(RMF_CANCEL)) {
        if (pWork->cam_task) {
            SceKill(pWork->cam_task);
        }
        for (u32 i = 0; i < POLE_MAX; i++) {
            pWork->pole[i].setOpened();
            R216_EM* em = &pWork->em[em_no_tbl[i][0]];
            em->em.setFlag(1);
            em->on = 1;
        }
        pWork->door.setClosed();
        EffectEspDelete(1, 5, NULL, NULL);
        EffectEspgenDelete(1, 5, NULL);
        EffectEfmDelete(1, 5, NULL);
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceExec(SCE_TASK_ANY, (void*)battleTask, NULL, 0, SCE_PRIORITY_2, NULL);
    pWork->em[6].em.setNoSuspend(false);
    pWork->em[7].em.setNoSuspend(false);
    pWork->em[8].em.setNoSuspend(false);
    SceEventEnd(0);
    SceExit();
}

/* Shows the poles one after the other. */
static void cameraTask()
{
    int cut[5] = { 3, 4, 5, 10, 6 };

    for (int i = 0; i < 5; i++) {
        CamCtrl.CutCall(cut[i]);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
    }
    RMF_ON(RMF_CAMERA_DONE);
    SceExit();
}

/* The poles turn back and bring the next three. */
static void secondTask()
{
    SceCTask()->task->attr &= ~0x2;
    pWork->pole[0].setClose();
    pWork->pole[1].setClose();
    pWork->pole[2].setClose();
    while (pWork->pole[0].getStatus() != R216_CLOSED) {
        SceSleep(1);
    }
    SceSleep(60);
    for (u32 i = 0; i < POLE_MAX; i++) {
        pWork->em[em_no_tbl[i][1]].em.setEm(em_list_tbl[i][1], -1, false, true, true);
        pWork->pole[i].setEm(&pWork->em[em_no_tbl[i][1]].em);
    }
    pWork->pole[0].setOpen();
    pWork->pole[1].setOpen();
    pWork->pole[2].setOpen();
    while (pWork->pole[0].getStatus() != R216_OPENED) {
        SceSleep(1);
    }
    SceSleep(15);
    for (u32 i = 0; i < POLE_MAX; i++) {
        R216_EM* em = &pWork->em[em_no_tbl[i][1]];
        em->em.setFlag(1);
        SceSleep(1);
        em->on = 1;
    }
    SceExit();
}

/* Counts the dead: after three the next ones come, after six the gate opens. */
static void battleTask()
{
    for (;;) {
        u8 dead = 0;
        for (u32 i = 0; i < 9; i++) {
            R216_EM* em = &pWork->em[i];
            if (em->em.isAlive() == true && em->on == true && !em->em.isActive()) {
                dead++;
            }
        }
        if (dead == 6) {
            SceExec(SCE_TASK_ANY, (void*)openTask, NULL, 0, SCE_PRIORITY_2, NULL);
            SceExit();
        } else if (dead == 3) {
            if (!RMF_CK(RMF_SECOND_SET)) {
                RMF_ON(RMF_SECOND_SET);
                SceExec(SCE_TASK_ANY, (void*)secondTask, NULL, 0, SCE_PRIORITY_2, NULL);
            }
        }
        SceSleep(1);
    }
}

static void openTask()
{
    SceSleep(30);
    Flg_on(pG->door_flag, 86);
    SceEventStart(false);
    CamCtrl.CutCall(1);
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)openEventEnd, NULL, -1, true);
    pWork->door.setOpen();
    while (pWork->door.getStatus() != R216_OPENED) {
        SceSleep(1);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    openEventEnd();
}

static void openEventEnd()
{
    if (RMF_CK(RMF_CANCEL)) {
        pWork->door.setOpened();
    }
    CamCtrl.Comeback(0);
    RSF_ON(pG->room_no, RSF_BATTLE_DONE);
    SceEventEnd(0);
    SceExit();
}

static void areaTask(int no)
{
    SceExit();
}

typedef void (cR216Pole::*R216_POLE_FUNC)();
static R216_POLE_FUNC pole_func[] = { &cR216Pole::wait, &cR216Pole::open, &cR216Pole::close };

typedef void (cR216Door::*R216_DOOR_FUNC)();
static R216_DOOR_FUNC door_func[] = { &cR216Door::wait, &cR216Door::open, &cR216Door::close };

void cR216Pole::init(u32 pole_no)
{
    no = pole_no;
    on = 1;
    for (u32 i = 0; i < 3; i++) {
        obj[i] = SmdGetObjPtr(pole_obj[no][i]);
        obj[i]->be_flag |= BE_MOVE;
    }
}

void cR216Pole::move()
{
    if (on) {
        (this->*pole_func[mode])();
    }
}

void cR216Pole::wait()
{
}

void cR216Pole::open()
{
    float speed = 0.03f;

    switch (step) {
    case 0:
        se_id = RoomSeCall(no * 2 + 1, &obj[0]->pos, 0, 0, obj[0]);
        step++;
    case 1:
        obj[0]->ang.y += speed;
        obj[1]->ang.y += speed;
        obj[2]->ang.y += speed;
        if (em) {
            em->setAng(0.0f, em->getAngY() + speed, 0.0f);
        }
        if (obj[0]->ang.y > 0.0f) {
            obj[0]->ang.y = 0.0f;
            obj[1]->ang.y = 0.0f;
            obj[2]->ang.y = 0.0f;
            se_id = RoomSeCall(no * 2 + 2, &obj[0]->pos, 0, 0, obj[0]);
            status = R216_OPENED;
            mode = 0;
            step = 0;
            em = NULL;
        }
        break;
    }
}

void cR216Pole::close()
{
    float speed = 0.03f;

    switch (step) {
    case 0:
        se_id = RoomSeCall(no * 2 + 1, &obj[0]->pos, 0, 0, obj[0]);
        step++;
    case 1:
        obj[0]->ang.y += speed;
        obj[1]->ang.y += speed;
        obj[2]->ang.y += speed;
        if (em) {
            em->setAng(0.0f, em->getAngY() + speed, 0.0f);
        }
        if (obj[0]->ang.y > PI) {
            obj[0]->ang.y = -PI;
            obj[1]->ang.y = -PI;
            obj[2]->ang.y = -PI;
            se_id = RoomSeCall(no * 2 + 2, &obj[0]->pos, 0, 0, obj[0]);
            status = R216_CLOSED;
            mode = 0;
            step = 0;
            em = NULL;
        }
        break;
    }
}

void cR216Pole::setOpen()
{
    if (on && status != R216_OPENED && mode != 1) {
        status = R216_MOVING;
        mode = 1;
        step = 0;
    }
}

void cR216Pole::setClose()
{
    if (on && status != R216_CLOSED && mode != 2) {
        status = R216_MOVING;
        mode = 2;
        step = 0;
    }
}

void cR216Pole::setOpened()
{
    if (on) {
        status = R216_OPENED;
        mode = 0;
        step = 0;
        obj[0]->ang.y = 0.0f;
        obj[1]->ang.y = 0.0f;
        obj[2]->ang.y = 0.0f;
        if (em) {
            em->setAng(0.0f, pole_ang[no] + PI, 0.0f);
        }
        SndStop(se_id, 0);
    }
}

void cR216Pole::setClosed()
{
    if (on) {
        status = R216_CLOSED;
        mode = 0;
        step = 0;
        obj[0]->ang.y = -PI;
        obj[1]->ang.y = -PI;
        obj[2]->ang.y = -PI;
        SndStop(se_id, 0);
        if (em) {
            em->setAng(0.0f, pole_ang[no], 0.0f);
        }
    }
}

int cR216Pole::getStatus()
{
    if (on) {
        return status;
    }
    return -1;
}

void cR216Pole::setEm(cEmWrap* wrap)
{
    em = wrap;
    setPosAng(wrap, obj[0]->pos.x, 91.5f, obj[0]->pos.z, pole_ang[no]);
}

void cR216Door::init()
{
    on = 0;
    obj = SmdGetObjPtr(0xA);
    if (obj) {
        obj->be_flag |= BE_MOVE;
        org_pos = obj->pos;
        height = 2400.0f;
        mode = 0;
        on = 1;
    }
}

void cR216Door::move()
{
    if (on) {
        (this->*door_func[mode])();
    }
}

void cR216Door::wait()
{
}

void cR216Door::open()
{
    switch (step) {
    case 0:
        se_id = RoomSeCall(0x24, &obj->pos, 0, 0, obj);
        SmdGetObjPtr(0xB)->be_flag &= ~BE_TRANS;
        step++;
    case 1:
        obj->pos.y += 22.0f;
        if (obj->pos.y > org_pos.y + height) {
            obj->pos.y = org_pos.y + height;
            SceAtSetEnable(1, false);
            se_id = RoomSeCall(0x25, &obj->pos, 0, 0, obj);
            status = R216_OPENED;
            mode = 0;
        }
        break;
    }
}

void cR216Door::close()
{
    switch (step) {
    case 0:
        se_id = RoomSeCall(0x26, &obj->pos, 0, 0, obj);
        SceAtSetEnable(1, true);
        speed = -20.0f;
        step++;
    case 1:
        obj->pos.y += speed;
        speed -= 5.0f;
        if (obj->pos.y < org_pos.y) {
            obj->pos.y = org_pos.y;
            step++;
            timer = 5;
            se_id = RoomSeCall(0x27, &obj->pos, 0, 0, obj);
            SmdGetObjPtr(0xB)->be_flag |= BE_TRANS;
        }
        break;
    case 2:
        obj->pos.x = org_pos.x + fRand1_1() * 20.0f;
        obj->pos.y = org_pos.y + fRand0_1() * 20.0f;
        obj->pos.z = org_pos.z + fRand1_1() * 20.0f;
        if (timer) {
            timer--;
        } else {
            obj->pos = org_pos;
            status = R216_CLOSED;
            mode = 0;
        }
        break;
    }
}

void cR216Door::setOpen()
{
    if (on && status != R216_OPENED && mode != 1) {
        status = R216_MOVING;
        mode = 1;
        step = 0;
    }
}

void cR216Door::setClose()
{
    if (on && status != R216_CLOSED && mode != 2) {
        status = R216_MOVING;
        mode = 2;
        step = 0;
    }
}

int cR216Door::getStatus()
{
    if (on) {
        return status;
    }
    return -1;
}

void cR216Door::setOpened()
{
    if (on) {
        status = R216_OPENED;
        obj->pos.y = org_pos.y + height;
        SceAtSetEnable(1, false);
        SmdGetObjPtr(0xB)->be_flag &= ~BE_TRANS;
        mode = 0;
        step = 0;
        SndStop(se_id, 0);
    }
}

void cR216Door::setClosed()
{
    if (on) {
        status = R216_CLOSED;
        obj->pos.y = org_pos.y;
        SceAtSetEnable(1, true);
        SmdGetObjPtr(0xB)->be_flag |= BE_TRANS;
        mode = 0;
        step = 0;
        SndStop(se_id, 0);
    }
}
