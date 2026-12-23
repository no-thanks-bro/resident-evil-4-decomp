/* Room 305: the shutter through which the enemies shoot */
#include "flag_rsf.h"
#include "atari.h"
#include "em10.h"
#include "em_wrap.h"
#include "global.h"
#include "main_mem.h"
#include "obj.h"
#include "ps2snd.h"
#include "rnd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R305_SAVE_FLAG {
    RSF_ROOM_LEFT = 0,
    RSF_SHUTTER_OPEN = 1,
    RSF_BOX0_OPEN = 2,
    RSF_BOX1_OPEN = 3,
    RSF_BOX2_OPEN = 4,
};

/* The shutter that the enemies behind it open to shoot */
class cR305Shutter {
public:
    enum STATUS { CLOSED, OPENED, STATUS_2, STATUS_3, MOVING };
    enum MODE { WAIT, OPEN, CLOSE };

    u8 mode;                         /* 0x00 */
    u8 step;                         /* 0x01 */
    cObj* obj;                       /* 0x04 */
    Vec pos;                         /* 0x10: closed */
    float height;                    /* 0x20: how far it goes up */
    float speed;                     /* 0x24 */
    int enable;                      /* 0x28 */
    cSat* sat;                       /* 0x2C */
    cSat* eat;                       /* 0x30 */
    int status;                      /* 0x34 */
    int time;                        /* 0x38 */
    u32 se_id;                       /* 0x3C */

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

struct R305_WORK {
    cEmWrap em[5];                   /* 0x00: those behind the shutter */
    Vec pos[5];                      /* 0x40: their places */
    Vec ang[5];                      /* 0x90 */
    cR305Shutter shutter;            /* 0xE0 */
    cSat* sat;                       /* 0x120 */
};

static R305_WORK* pWork;

static void emTask();
static void leaveRoom();
static void openBox(u32 no);
static void setOpenedBox(u32 no);
static void shutterTask();

void R305Init()
{
    pWork = (R305_WORK*)mem_calloc(sizeof(R305_WORK), NULL, 0, true, 13, 16);
    pWork->shutter.init();
    if (RSF_CK(pG->room_no, RSF_SHUTTER_OPEN)) {
        pWork->shutter.setOpened();
    } else {
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)shutterTask, NULL, 1);
    }
    if (RSF_CK(pG->room_no, RSF_ROOM_LEFT)) {
        setEm(0x47, 6, false, true, false);
        setEm(0x48, 6, false, true, false);
    } else {
        Vec zero = { 0.0f, 0.0f, 0.0f };
        pWork->sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 2);
        if (pWork->em[0].setEm(0x2A, 6, false, true, false)) {
            pWork->em[0].getPos(pWork->pos[0]);
            pWork->em[0].getAng(pWork->ang[0]);
        }
        if (pWork->em[1].setEm(0x2C, 6, false, true, false)) {
            pWork->em[1].getPos(pWork->pos[1]);
            pWork->em[1].getAng(pWork->ang[1]);
        }
        setEm(0xBC, 6, false, true, false);
        SceExec(SCE_TASK_ANY, (void*)emTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceAtSetDoorFunc(1, (void*)leaveRoom, NULL);
    SceSetItemEvent(6, 0x81, RSF_BOX0_OPEN, 1, (void*)openBox, (void*)setOpenedBox, (void*)0x14, false);
    SceSetItemEvent(7, 0x85, RSF_BOX1_OPEN, 2, (void*)openBox, (void*)setOpenedBox, (void*)0x16, false);
    SceSetItemEvent(8, 0x86, RSF_BOX2_OPEN, 3, (void*)openBox, (void*)setOpenedBox, (void*)0x17, false);
}

void R305Main()
{
    pWork->shutter.move();
}

/* When the first two are dead three others take their place. */
static void emTask()
{
    while (pWork->em[0].isActive() || pWork->em[1].isActive()) {
        SceSleep(1);
    }
    while (pWork->shutter.getStatus() != cR305Shutter::CLOSED) {
        SceSleep(1);
    }
    if (pWork->em[2].setEm(0x2B, 6, false, true, false)) {
        pWork->em[2].getPos(pWork->pos[2]);
        pWork->em[2].getAng(pWork->ang[2]);
    }
    if (pWork->em[3].setEm(0x46, 6, false, true, false)) {
        pWork->em[3].getPos(pWork->pos[3]);
        pWork->em[3].getAng(pWork->ang[3]);
    }
    if (pWork->em[4].setEm(0xC7, 6, false, true, false)) {
        pWork->em[4].getPos(pWork->pos[4]);
        pWork->em[4].getAng(pWork->ang[4]);
    }
    while (pWork->em[2].isActive() || pWork->em[3].isActive() || pWork->em[4].isActive()) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_SHUTTER_OPEN);
    SceExit();
}

static void leaveRoom()
{
    RSF_ON(pG->room_no, RSF_ROOM_LEFT);
}

static void openBox(u32 no)
{
    switch (no) {
    case 0x14:
        OpenBoxMain(OPEN_BOX_DOORS, false, 2, 0x14, 0x15, -1);
        break;
    case 0x17:
        OpenBoxMain(OPEN_BOX_SLIDE_X_PLUS, false, 1, no, -1, 0x86);
        break;
    case 0x16:
        OpenBoxMain(OPEN_BOX_SLIDE_Z_MINUS, false, 1, no, -1, 0x85);
        break;
    }
}

static void setOpenedBox(u32 no)
{
    switch (no) {
    case 0x14:
        OpenBoxMain(OPEN_BOX_DOORS, true, 2, 0x14, 0x15, -1);
        break;
    case 0x17:
        OpenBoxMain(OPEN_BOX_SLIDE_X_PLUS, true, 1, no, -1, 0x86);
        break;
    case 0x16:
        OpenBoxMain(OPEN_BOX_SLIDE_Z_MINUS, true, 1, no, -1, 0x85);
        break;
    }
    SceExit();
}

/* Opens and closes the shutter while there are enemies behind it. */
static void shutterTask()
{
    int wait = 0;
    u32 open_time = 0;
    u32 step = 0;
    int em_no[] = { 0, 1, 2, 3, 4 };
    cEm10* em;

    pWork->shutter.setOpen();
    do {
        switch (step) {
        case 0:
            switch (pWork->shutter.getStatus()) {
            case cR305Shutter::OPENED:
                if (pWork->em[0].isActive()) {
                    em = (cEm10*)pWork->em[0].getPtr();
                    if (em->ckR305BomberEnable() == 1) {
                        pWork->em[0].setFlag(1);
                        open_time = 40;
                    }
                }
                if (pWork->em[1].isActive()) {
                    em = (cEm10*)pWork->em[1].getPtr();
                    if (em->ckR305BomberEnable() == 1) {
                        pWork->em[1].setFlag(1);
                        open_time = 40;
                    }
                }
                if (pWork->em[2].isActive()) {
                    if (pWork->em[2].ckBowgunFire() == 1) {
                        open_time = 40;
                    }
                }
                if (pWork->em[3].isActive()) {
                    if (pWork->em[3].ckBowgunFire() == 1) {
                        open_time = 40;
                    }
                }
                if (pWork->em[4].isActive()) {
                    if (pWork->em[4].ckBowgunFire() == 1) {
                        open_time = 40;
                    }
                }
                break;
            case cR305Shutter::CLOSED:
                if (SceAtHitCheck(2) == 0) {
                    for (int i = 0; i < 5; i++) {
                        if (pWork->em[em_no[i]].isActive()) {
                            pWork->em[em_no[i]].setPos(pWork->pos[em_no[i]]);
                            pWork->em[em_no[i]].setAng(pWork->ang[em_no[i]]);
                        }
                    }
                    pWork->shutter.setOpen();
                }
                break;
            }
            if (open_time) {
                step++;
            }
            break;
        case 1:
            if (open_time) {
                open_time--;
            } else {
                pWork->shutter.setClose();
                wait = (u8)(Rnd() % 30) + 180;
                step++;
            }
            break;
        case 2:
            if (wait) {
                wait--;
            } else {
                step = 0;
            }
            break;
        }
        if (SceAtHitCheck(2)) {
            if (open_time == 0) {
                pWork->shutter.setClose();
            } else if (open_time > 30) {
                open_time = 30;
            }
        }
        SceSleep(1);
    } while (!RSF_CK(pG->room_no, RSF_SHUTTER_OPEN));
    pWork->shutter.setOpen();
    SatMgr.destroy(pWork->sat);
    SceExit();
}

void cR305Shutter::init()
{
    Vec zero = { 0.0f, 0.0f, 0.0f };

    enable = false;
    obj = SmdGetObjPtr(2);
    if (obj) {
        obj->be_flag |= BE_MOVE;
        pos = obj->pos;
        height = 2700.0f;
        sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 1);
        eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &zero, &zero, 1);
        SceAtSetEnable(4, true);
        enable = true;
    }
}

void cR305Shutter::move()
{
    static void (cR305Shutter::*func[])() = { &cR305Shutter::wait, &cR305Shutter::open, &cR305Shutter::close };

    if (enable) {
        (this->*func[mode])();
    }
}

void cR305Shutter::wait()
{
}

void cR305Shutter::open()
{
    switch (step) {
    case 0:
        SndStop(se_id, 0);
        se_id = RoomSeCall(3, &obj->pos, 0, 0, obj);
        step++;
    case 1:
        obj->pos.y += 200.0f;
        if (obj->pos.y > pos.y + height) {
            obj->pos.y = pos.y + height;
            sat->offFlag(4);
            eat->offFlag(4);
            SceAtSetEnable(4, false);
            step++;
            time = 5;
            se_id = RoomSeCall(4, &obj->pos, 0, 0, obj);
        }
        break;
    case 2:
        obj->pos.x = pos.x + fRand1_1() * 20.0f;
        obj->pos.y = pos.y + height + fRand0_1() * 20.0f;
        obj->pos.z = pos.z + fRand1_1() * 20.0f;
        if (time) {
            time--;
        } else {
            obj->pos = pos;
            obj->pos.y += height;
            status = OPENED;
            mode = WAIT;
        }
        break;
    }
}

void cR305Shutter::close()
{
    switch (step) {
    case 0:
        sat->onFlag(4);
        eat->onFlag(4);
        SceAtSetEnable(4, true);
        speed = -40.0f;
        SndStop(se_id, 0);
        se_id = RoomSeCall(5, &obj->pos, 0, 0, obj);
        step++;
    case 1:
        obj->pos.y += speed;
        speed -= 40.0f;
        if (obj->pos.y < pos.y) {
            obj->pos.y = pos.y;
            step++;
            time = 5;
            se_id = RoomSeCall(6, &obj->pos, 0, 0, obj);
        }
        break;
    case 2:
        obj->pos.x = pos.x + fRand1_1() * 20.0f;
        obj->pos.y = pos.y + fRand0_1() * 20.0f;
        obj->pos.z = pos.z + fRand1_1() * 20.0f;
        if (time) {
            time--;
        } else {
            obj->pos = pos;
            time = 30;
            step++;
        }
        break;
    case 3:
        if (time) {
            time--;
        } else {
            status = CLOSED;
            mode = WAIT;
        }
        break;
    }
}

void cR305Shutter::setOpen()
{
    if (!enable) {
        return;
    }
    if (status == STATUS_2) {
        return;
    }
    if (status == STATUS_3) {
        return;
    }
    if (status == OPENED) {
        return;
    }
    if (mode == OPEN) {
        return;
    }
    status = MOVING;
    mode = OPEN;
    step = 0;
}

void cR305Shutter::setClose()
{
    if (!enable) {
        return;
    }
    if (status == STATUS_2) {
        return;
    }
    if (status == STATUS_3) {
        return;
    }
    if (status == CLOSED) {
        return;
    }
    if (mode == CLOSE) {
        return;
    }
    status = MOVING;
    mode = CLOSE;
    step = 0;
}

int cR305Shutter::getStatus()
{
    if (enable) {
        return status;
    }
    return -1;
}

void cR305Shutter::setOpened()
{
    if (enable) {
        status = OPENED;
        obj->pos.y = pos.y + height;
        sat->offFlag(4);
        eat->offFlag(4);
        SceAtSetEnable(4, false);
        mode = WAIT;
        step = 0;
        SndStop(se_id, 0);
    }
}

void cR305Shutter::setClosed()
{
    if (enable) {
        status = CLOSED;
        obj->pos.y = pos.y;
        sat->onFlag(4);
        eat->onFlag(4);
        SceAtSetEnable(4, true);
        mode = WAIT;
        step = 0;
        SndStop(se_id, 0);
    }
}
