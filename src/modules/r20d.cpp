/* Room 20d: Ashley alone: the gratings with their handles, and the statue that opens the gate */
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "act_btn.h"
#include "atari.h"
#include "atari_info.h"
#include "cam_ctrl.h"
#include "cockpit.h"
#include "eff_sys.h"
#include "em.h"
#include "em_switch.h"
#include "em_torch.h"
#include "est.h"
#include "fade.h"
#include "game.h"
#include "global.h"
#include "id_sys.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "obj01.h"
#include "pad.h"
#include "pl_sub.h"
#include "pl_wep.h"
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
#include "vu0math.h"
#include "vu0rot.h"

/* What the game remembers of this room. */
enum R20D_SAVE_FLAG {
    RSF_FENCE_OPEN_0 = 0,
    RSF_FENCE_OPEN_1 = 1,
    RSF_GATE_OPEN = 2,
    RSF_ITEM_PUT = 3,
    RSF_BOX_OPEN = 4,
    RSF_DRAWER_OPEN_0 = 5,
    RSF_DRAWER_OPEN_1 = 6,
    RSF_DRAWER_OPEN_2 = 7,
    RSF_FENCE_OPEN_2 = 8
};

/* What holds until the player leaves. */
enum R20D_ROOM_FLAG {
    RMF_HANDLE_TURNS = 1
};

struct FENCE_DATA {
    int smd_no;                      /* 0x00 */
    float w;                         /* 0x04: its size */
    float d;                         /* 0x08 */
    float move_x;                    /* 0x0C: how far it goes when it opens */
    float move_y;                    /* 0x10 */
    float move_z;                    /* 0x14 */
};

/* A grating that a handle opens bit by bit. */
class cFence {
public:
    cObj* obj;                       /* 0x00 */
    cSat* sat;                       /* 0x04 */
    Vec pos;                         /* 0x10: where it is when it is closed */
    Vec add;                         /* 0x20: from there to where it is when it is open */
    float rate;                      /* 0x30: 0 = closed, 1 = open */

    void move(float rate_);
    void init(FENCE_DATA* data);
    float getRate() { return rate; }
};

/* A lantern that Ashley can throw at an enemy. */
class cLanternUnit {
public:
    enum STATE { STATE_WAIT, STATE_THROW, STATE_END };

    cEmTorch* em;                    /* 0x00 */
    cEm* target;                     /* 0x04 */
    int state;                       /* 0x08 */
    u32 step;                        /* 0x0C: of the throw */
    int is_alive;                    /* 0x10 */
    u32 eff_data;                    /* 0x14 */
    u32 motion[5];                   /* 0x18: of the player */

    void destroy();
    void check();
    cEm* getTargetPos(tagVec& pos);
    int checkTargetPoint(tagVec& pos);
    static void throwLantern(cLanternUnit* unit);
    void setThrowLantern(tagVec& pos);
};

/* All lanterns of the room. */
class cLantern {
public:
    cLanternUnit* unit;              /* 0x00 */
    u32 num;                         /* 0x04 */

    void initLantern(u32 eff_data, u32 motion0, u32 motion1, u32 motion2, u32 motion3, u32 motion4);
    static void checkLantern(cLantern* lantern);
};

enum { R20D_FENCE_MAX = 3 };

struct R20D_WORK {
    cLantern lantern;                /* 0x00 */
    u32 fence_num;                   /* 0x08 */
    cFence fence[R20D_FENCE_MAX];    /* 0x10 */
    cObj* handle[R20D_FENCE_MAX];    /* 0xD0: what opens them */
    cObj* statue;                    /* 0xDC */
    int is_turned;                   /* 0xE0: the statue */
    int field_0xe4;                  /* 0xE4 */
    int field_0xe8;                  /* 0xE8 */
};

struct CRAWL_DATA {
    Vec pos;                         /* 0x00 */
    float ang;                       /* 0x10 */
    float length;                    /* 0x14 */
    int cam_no;                      /* 0x18: -1 = the camera stays as it is */
};

static R20D_WORK* pWork;

static void strTask();
static void moveBoxDoor(int no, int at_once);
static void setOpenedBox(int no);
static void openBox(int no);
static void moveDrawer(u32 no, int at_once);
static void setDrawerOpen(int no);
static void openDrawer(int no);
static void changePlayer();
static void destroyEmTask();
static void switchTask(int is_open);
static void initHandle();
static void handleTask(u32 no);
static void openFence();
static void initFence();
static void dieDemo();
static void gateTask();
static void openGate();
static void itemTask();
static void turnStatue();
static void initStatue();
static void crawlTask(int no);

static FENCE_DATA fence_data[R20D_FENCE_MAX] = {
    { 0x18, 3000.0f, 300.0f, 0.0f, 2000.0f, 0.0f },
    { 0x29, 300.0f, 3000.0f, 0.0f, 2000.0f, 0.0f },
    { 0x2A, 300.0f, 2100.0f, 0.0f, 0.0f, 2000.0f },
};

/* The two ends of each low passage */
static const CRAWL_DATA crawl_data[10] = {
    { { -4491.0f, 0.0f, 8557.0f }, -PI / 2.0f, 1500.0f, 0x3F },
    { { -6274.0f, 0.0f, 8557.0f }, PI / 2.0f, 1500.0f, 0x38 },
    { { -3539.0f, 0.0f, 27204.0f }, -PI / 2.0f, 1500.0f, -1 },
    { { -5201.0f, 0.0f, 27447.0f }, PI / 2.0f, 1500.0f, -1 },
    { { -6273.0f, 0.0f, 13093.0f }, PI / 2.0f, 1500.0f, 0x3E },
    { { -4436.0f, 0.0f, 13093.0f }, -PI / 2.0f, 1500.0f, 0x3D },
    { { -10338.0f, 0.0f, 13459.0f }, 0.0f, 1500.0f, -1 },
    { { -10290.0f, 0.0f, 15281.0f }, PI, 1500.0f, -1 },
    { { -10165.0f, 0.0f, 10512.0f }, 0.0f, 1500.0f, -1 },
    { { -10242.0f, 0.0f, 12142.0f }, PI, 1500.0f, -1 },
};

/* The noise of the armor with each step */
inline void callArmorSe()
{
    if (pG->sub_costume == 2) {
        SndCall(1, 0x43, &pPL->pos, pPL->id, 0, NULL);
    }
}

void R20dInit()
{
    pWork = (R20D_WORK*)mem_calloc(sizeof(R20D_WORK), NULL, 0, true, 13, 16);
    if (pG->pl_type == 1) {
        pWork->lantern.initLantern(DataAdr(pG->room_data, 14), DataAdr(pG->room_data, 61), DataAdr(pG->room_data, 31),
                                   DataAdr(pG->room_data, 62), DataAdr(pG->room_data, 63), DataAdr(pG->room_data, 64));
        initFence();
        initHandle();
        SceExec(SCE_TASK_ANY, (void*)destroyEmTask, NULL, 0, SCE_PRIORITY_2, NULL);
        if (!RSF_CK(pG->room_no, RSF_FENCE_OPEN_0)) {
            SceExec(SCE_TASK_ANY, (void*)switchTask, NULL, 0, SCE_PRIORITY_2, NULL);
        } else {
            SceExec(SCE_TASK_ANY, (void*)switchTask, (void*)1, 0, SCE_PRIORITY_2, NULL);
        }
        SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)crawlTask, NULL, 1);
        SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)crawlTask, (void*)1, 1);
        SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)crawlTask, (void*)2, 1);
        SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)crawlTask, (void*)3, 1);
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)crawlTask, (void*)4, 1);
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)crawlTask, (void*)5, 1);
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)crawlTask, (void*)6, 1);
        SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)crawlTask, (void*)7, 1);
        SceAtDataSet_exec(0x1C, SCE_LEVEL_ANY, 0, (void*)crawlTask, (void*)8, 1);
        SceAtDataSet_exec(0x1D, SCE_LEVEL_ANY, 0, (void*)crawlTask, (void*)9, 1);
        SceAtDataSet_exec(0x10, SCE_LEVEL_ANY, 0, (void*)changePlayer, NULL, 1);
    } else {
        cObj* obj = SmdGetObjPtr(0x18);
        if (obj) {
            obj->be_flag |= BE_MOVE;
            obj->pos.y += 2100.0f;
        }
        initFence();
        pWork->fence[0].move(1.0f);
        pWork->fence[1].move(1.0f);
        pWork->fence[2].move(1.0f);
    }
    initStatue();
    SceSetItemEvent(0x14, 0x81, RSF_BOX_OPEN, 6, (void*)openBox, (void*)setOpenedBox, NULL, false);
    SceSetItemEvent(0x15, 0x80, RSF_DRAWER_OPEN_0, 5, (void*)openDrawer, (void*)setDrawerOpen, NULL, false);
    SceSetItemEvent(0x16, 0x83, RSF_DRAWER_OPEN_1, 7, (void*)openDrawer, (void*)setDrawerOpen, (void*)1, false);
    SceSetItemEvent(0x17, 0x86, RSF_DRAWER_OPEN_2, 8, (void*)openDrawer, (void*)setDrawerOpen, (void*)2, false);
    SceExec(SCE_TASK_ANY, (void*)strTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtSetActColor(0x1B, SCEAT_ACT_COL_GREEN);
    Flg_on(pG->door_flag, 83);
}

void R20dMain()
{
}

/* The music of a fight, until all enemies are dead */
static void strTask()
{
    while (SceCkFindPL(NULL) != 1) {
        SceSleep(1);
    }
    SndRoomStrStart(1, 3, true);
    while (SceCountEmAlive(0x10, 0x20) != 0) {
        SceSleep(1);
    }
    SndRoomStrStop(3);
    SceExit();
}

static void moveBoxDoor(int no, int at_once)
{
    cObj* left = NULL;
    cObj* right = NULL;
    float ang = 0.0f;

    switch (no) {
    case 0:
        left = SmdGetObjPtr(0x21);
        right = SmdGetObjPtr(0x22);
        ang = -2.22f;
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
            SndCall(6, 0x1A, NULL, 0, 0, NULL);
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
    moveBoxDoor(no, true);
    SceExit();
}

static void openBox(int no)
{
    moveBoxDoor(no, false);
}

/* Pulls out a drawer with the item that lies in it. */
static void moveDrawer(u32 no, int at_once)
{
    cObj* obj = NULL;
    cModel* item = NULL;
    Vec add = { 0.0f, 0.0f, 0.0f };

    switch (no) {
    case 0:
        obj = SmdGetObjPtr(0x23);
        item = SceAtItemModelPtr(0x80);
        add.x = 300.0f;
        break;
    case 1:
        obj = SmdGetObjPtr(0x25);
        item = SceAtItemModelPtr(0x83);
        add.x = -400.0f;
        break;
    case 2:
        obj = SmdGetObjPtr(0x28);
        item = SceAtItemModelPtr(0x86);
        add.z = 300.0f;
        break;
    default:
        SceExit();
        break;
    }
    if (obj) {
        obj->be_flag |= BE_MOVE;
        if (at_once == true) {
            PSVECAdd(&obj->pos, &add, &obj->pos);
            if (item) {
                PSVECAdd(&item->pos, &add, &item->pos);
            }
        } else {
            Vec speed;

            PSVECScale(&add, &speed, 1.0f / 30.0f);
            SndCall(6, 0x1B, NULL, 0, 0, NULL);
            for (int i = 0; i < 30; i++) {
                PSVECAdd(&obj->pos, &speed, &obj->pos);
                if (item) {
                    PSVECAdd(&item->pos, &speed, &item->pos);
                }
                SceSleep(1);
            }
        }
    }
}

static void setDrawerOpen(int no)
{
    moveDrawer(no, true);
    SceExit();
}

static void openDrawer(int no)
{
    moveDrawer(no, false);
}

/* Leaves the room; the second time Leon goes on alone. */
static void changePlayer()
{
    if (!Flg_ck(pG->door_flag, 10)) {
        SceAtExecute(0x10);
        Flg_on(pG->door_flag, 10);
    } else {
        SCF_ON(SCENARIO_FLAG_26);
        PlSelect(0);
        Cckpt.lifeMeterDisp(false);
        IdSys.dispSw(ID_LIFE_METER, false);
        IdSys.dispSw(ID_WEAPON, false);
        ItemMgr.roomInit();
        SceAtExecute(0x10);
    }
    SceExit();
}

static void destroyEmTask()
{
    SceSleep(1);
    if (Flg_ck(pG->item_flag, 17)) {
        SceDestroyEm(0x10, 0x20);
        SceExit();
    }
    SceExit();
}

/* The switch opens the first grating as long as it is pulled. */
static void switchTask(int is_open_)
{
    int is_open;
    cEmSwitch* sw;

    getRoomEtcSwitch(0xF, &sw, 1);
    if (!sw) {
        SceExit();
    }
    if (is_open_ == false) {
        sw->setClosed();
        is_open = false;
    } else {
        sw->setOpened();
        is_open = true;
    }
    for (;;) {
        float rate = pWork->fence[0].rate;
        if (!is_open) {
            if (rate != 0.0f) {
                is_open = true;
                sw->setOpen();
                if (RMF_CK(RMF_HANDLE_TURNS)) {
                    continue;
                }
            }
            if (sw->ckOpen() == 1) {
                SndCall(6, 0x24, NULL, 0, 0, NULL);
                is_open = true;
                for (;;) {
                    rate += 0.02f;
                    pWork->fence[0].move(rate);
                    if (rate >= 1.0f) {
                        SndCall(6, 0x25, NULL, 0, 0, NULL);
                        SceAtSetEnable(0, false);
                        pWork->fence[0].move(1.0f);
                        break;
                    }
                    if (sw->ckOpen() == 0) {
                        break;
                    }
                    SceSleep(1);
                }
            }
        } else {
            if (sw->ckOpen() == 0) {
                SndCall(6, 0x26, NULL, 0, 0, NULL);
                is_open = false;
                float speed = 0.0f;
                SceAtSetEnable(0, true);
                for (;;) {
                    pWork->fence[0].move(rate);
                    rate -= speed;
                    speed += 0.005f;
                    if (rate < 0.0f) {
                        SndCall(6, 0x27, NULL, 0, 0, NULL);
                        pWork->fence[0].move(0.0f);
                        break;
                    }
                    if (sw->ckOpen() == 1) {
                        break;
                    }
                    SceSleep(1);
                }
            }
        }
        SceSleep(1);
    }
}

static void initHandle()
{
    Vec ang = { 0.0f, PI / 2.0f, 0.0f };
    Vec pos0 = { -3147.0f, 1000.0f, 9699.0f };
    Vec pos1 = { -1630.0f, 1000.0f, 18360.0f };
    Vec pos2 = { -1630.0f, 1000.0f, 24914.0f };

    pWork->handle[0] = SetObjSmd(DataAdr(pG->room_data, 41), DataAdr(pG->room_data, 42), pos0, ang, 0x10, true);
    pWork->handle[1] = SetObjSmd(DataAdr(pG->room_data, 41), DataAdr(pG->room_data, 42), pos1, ang, 0x10, true);
    pWork->handle[2] = SetObjSmd(DataAdr(pG->room_data, 41), DataAdr(pG->room_data, 42), pos2, ang, 0x10, true);
    if (!RSF_CK(pG->room_no, RSF_FENCE_OPEN_0)) {
        SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)handleTask, NULL, 1);
    } else {
        pWork->fence[0].move(1.0f);
    }
    if (!RSF_CK(pG->room_no, RSF_FENCE_OPEN_1)) {
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)handleTask, (void*)1, 1);
    } else {
        pWork->fence[1].move(1.0f);
    }
    if (!RSF_CK(pG->room_no, RSF_FENCE_OPEN_2)) {
        SceAtDataSet_exec(0xE, SCE_LEVEL_ANY, 0, (void*)handleTask, (void*)2, 1);
    } else {
        pWork->fence[2].move(1.0f);
    }
}

/* The player turns a handle and opens its grating, the faster the quicker he presses the button. */
static void handleTask(u32 no)
{
    cObj* handle = NULL;
    int fence = 0;

    RMF_ON(RMF_HANDLE_TURNS);
    switch (no) {
    case 0:
        SceAtSetEnable(0, false);
        handle = pWork->handle[0];
        fence = 0;
        CamCtrl.CutCall(2);
        break;
    case 1:
        SceAtSetEnable(1, false);
        handle = pWork->handle[1];
        fence = 1;
        CamCtrl.CutCall(3);
        break;
    case 2:
        SceAtSetEnable(0xE, false);
        handle = pWork->handle[2];
        fence = 2;
        CamCtrl.CutCall(0xE);
        break;
    }
    float rate = pWork->fence[fence].getRate();
    pPL->beginEvent(0);
    handle->beginEvent(0);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 52), 3, 0, 5, DataAdr(pG->room_data, 53));
    handle->motionSet(DataAdr(pG->room_data, 43), 3, 0, 5, DataAdr(pG->room_data, 44));
    {
        Vec pos = { 427.81f, 0.0f, -563.42f };

        PSMTXMultVec(handle->mat, &pos, &pos);
        pos.y = pPL->pos.y;
        pPL->ang.y = handle->ang.y - PI / 2.0f;
        setPosAng(pPL, pos, pPL->ang);
    }
    pPL->be_flag |= BE_CLOTH_RESET;

    int power = 0;
    int speed_old = 0;
    int count = 0;
    u32 se0 = 0;
    u32 se1 = 0;
    u32 se2 = 0;
    u32 se3 = 0;
    u32 se4 = 0;
    u32 se5 = 0;

    for (;;) {
        if (!(PlGetStatus() & 0x20000) || (Key.trg & 0x40000000)) {
            break;
        }
        count++;
        if (count > 8) {
            count = 8;
            power -= 5;
            if (power < 0) {
                power = 0;
            }
        }
        int speed = power / 20;
        if (speed > 7) {
            speed = 7;
        }
        if (speed != speed_old) {
            u16* seq;
            u32 handle_seq;

            speed_old = speed;
            switch (speed) {
            case 0:
            default:
                seq = (u16*)DataAdr(pG->room_data, 53);
                handle_seq = DataAdr(pG->room_data, 44);
                break;
            case 1:
                seq = (u16*)DataAdr(pG->room_data, 54);
                handle_seq = DataAdr(pG->room_data, 45);
                break;
            case 2:
                seq = (u16*)DataAdr(pG->room_data, 55);
                handle_seq = DataAdr(pG->room_data, 46);
                break;
            case 3:
                seq = (u16*)DataAdr(pG->room_data, 56);
                handle_seq = DataAdr(pG->room_data, 47);
                break;
            case 4:
                seq = (u16*)DataAdr(pG->room_data, 57);
                handle_seq = DataAdr(pG->room_data, 48);
                break;
            case 5:
                seq = (u16*)DataAdr(pG->room_data, 58);
                handle_seq = DataAdr(pG->room_data, 49);
                break;
            case 6:
                seq = (u16*)DataAdr(pG->room_data, 59);
                handle_seq = DataAdr(pG->room_data, 50);
                break;
            case 7:
                seq = (u16*)DataAdr(pG->room_data, 60);
                handle_seq = DataAdr(pG->room_data, 51);
                break;
            }
            float frame_rate = pPL->motion.seq_frame / pPL->motion.seq_max_frame;
            u32 max = *seq;
            u32 frame = (u32)(max * frame_rate) + 1;
            if (frame >= max) {
                frame = 0;
            }
            pPL->cModel::motionSet(DataAdr(pG->room_data, 52), 3, frame, 5, (u32)seq);
            handle->motionSet(DataAdr(pG->room_data, 43), 3, frame, 5, handle_seq);
        }
        if (MotionCheckCrossFrame(&pPL->motion, 0.0f) == 1) {
            se0 = SndCall(6, 0x35, NULL, 0, 0, NULL);
            se1 = SndCall(6, 2, &pWork->fence[fence].obj->pos, 0, 0, NULL);
        }
        if (MotionCheckCrossFrame(&pPL->motion, 50.0f) == 1) {
            se2 = SndCall(6, 0x35, NULL, 0, 0, NULL);
            se3 = SndCall(6, 2, &pWork->fence[fence].obj->pos, 0, 0, NULL);
        }
        if (MotionCheckCrossFrame(&pPL->motion, 100.0f) == 1) {
            se4 = SndCall(6, 0x35, NULL, 0, 0, NULL);
            se5 = SndCall(6, 2, &pWork->fence[fence].obj->pos, 0, 0, NULL);
        }
        rate += (speed + 1) * 0.0005f;
        pWork->fence[fence].move(rate);
        if (rate >= 1.0f) {
            rate = 1.0f;
            pWork->fence[fence].move(rate);
            break;
        }
        if (Key.trg & 0x10000000000) {
            power += count;
            count = 0;
            if (power > 159) {
                power = 159;
            }
        }
        ActBtn.set(ACTION_TYPE_ROTATE, SCE_PRIORITY_5, NULL, NULL, 2, ActionButton::BTN_A_2, ACTION_FUNC_TYPE_CALL, NULL);
        SceSleep(1);
    }
    FadeIn(1, 5);
    pPL->endEvent(0);
    handle->motionPause();
    handle->endEvent(0);
    if (rate >= 1.0f) {
        if (se0) {
            SndStop(se0, 0);
        }
        if (se1) {
            SndStop(se1, 0);
        }
        if (se2) {
            SndStop(se2, 0);
        }
        if (se3) {
            SndStop(se3, 0);
        }
        if (se4) {
            SndStop(se4, 0);
        }
        if (se5) {
            SndStop(se5, 0);
        }
        SndCall(6, 3, &pWork->fence[fence].obj->pos, 0, 0, NULL);
    } else {
        switch (no) {
        case 0:
            SceAtSetEnable(0, true);
            break;
        case 1:
            SceAtSetEnable(1, true);
            break;
        case 2:
            SceAtSetEnable(0xE, true);
            break;
        }
    }
    RMF_OFF(RMF_HANDLE_TURNS);
    CamCtrl.Comeback(0);
    SceExit();
}

void cFence::move(float rate_)
{
    Vec now = add;

    PSVECScale(&now, &now, rate_);
    PSVECAdd(&pos, &now, &now);
    obj->pos = now;
    rate = rate_;
    Vec ang = { 0.0f, 0.0f, 0.0f };
    sat->setCoord(obj->pos, ang);
}

void cFence::init(FENCE_DATA* data)
{
    obj = SmdGetObjPtr(data->smd_no);
    obj->be_flag |= BE_MOVE;
    pos = obj->pos;
    add.x = data->move_x;
    add.y = data->move_y;
    add.z = data->move_z;
    rate = 0.0f;

    float w = data->w * 0.5f + 100.0f;
    float d = data->d * 0.5f + 100.0f;
    Vec ang = { 0.0f, 0.0f, 0.0f };
    Vec point[4] = {
        { -w, -1100.0f, -d },
        { w, -1100.0f, -d },
        { w, -1100.0f, d },
        { -w, -1100.0f, d },
    };
    sat = SatMgr.create(&obj->pos, &ang, point, 4100.0f, 0x800040, 0);
}

static void openFence()
{
    RSF_ON(pG->room_no, RSF_FENCE_OPEN_0);
    RSF_ON(pG->room_no, RSF_FENCE_OPEN_1);
    RSF_ON(pG->room_no, RSF_FENCE_OPEN_2);
    SceExit();
}

static void initFence()
{
    pWork->fence_num = R20D_FENCE_MAX;
    for (u32 i = 0; i < pWork->fence_num; i++) {
        pWork->fence[i].init(&fence_data[i]);
    }
    SceAtDataSet_exec(0x19, SCE_LEVEL_ANY, 0, (void*)openFence, NULL, 1);
}

static void dieDemo()
{
    DiedemoExec(0, 0);
    SceExit();
}

/* The gate goes up. */
static void gateTask()
{
    SceEventStart(false);
    pPL->setNoSuspend(1);
    setPosAng(pPL, 4161.0f, -1000.0f, 13197.0f, -1.388f);
    CamCtrl.CutCall(0xC);
    cObj* obj = SmdGetObjPtr(0x17);
    obj->be_flag |= BE_MOVE;
    const float speed = (4000.0f - obj->pos.y) / 90.0f;
    SndCall(6, 8, NULL, 0, 0, NULL);
    for (u32 i = 0; i < 90.0f; i++) {
        obj->pos.y += speed;
        SceSleep(1);
    }
    SndCall(6, 9, NULL, 0, 0, NULL);
    obj->pos.y = 4000.0f;
    SceAtSetEnable(0x11, false);
    SceAtSetEnable(0x18, false);
    CamCtrl.Comeback(0);
    pPL->setNoSuspend(0);
    SceEventEnd(0);
    SceExit();
}

static void openGate()
{
    SceExec(SCE_TASK_ANY, (void*)gateTask, NULL, 0, SCE_PRIORITY_2, NULL);
    RSF_ON(pG->room_no, RSF_GATE_OPEN);
    Flg_on(pG->door_flag, 63);
    SceAtSetEnable(0xD, false);
}

/* When the player uses the item, the statue gets it back. */
static void itemTask()
{
    while (ItemMgr.check(ITEM_SALAZAR_FAMILY_INSIGNIA) != 1) {
        SceSleep(1);
    }
    SceEventStart(false);
    RSF_ON(pG->room_no, RSF_ITEM_PUT);
    CamCtrl.CutCall(0x3C);
    SceSleep(20);
    SndCall(6, 4, NULL, 0, 0, NULL);
    SceAtSetEnable(0x85, true);
    SceMesSet(2, 0, 1, 100, mesBottom());
    SceEventEnd(0);
    SceExit();
}

/* The player turns the statue, which opens the gate. */
static void turnStatue()
{
    if (!RSF_CK(pG->room_no, RSF_ITEM_PUT)) {
        SceUpCut(1, 0x3C, -1, UP_CUT_ATTR_CAMERA_STAYS);
        if (ItemMgr.num(ITEM_SALAZAR_FAMILY_INSIGNIA) == 0) {
            CamCtrl.Comeback(0);
        } else {
            SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
        }
        SceExit();
    }
    SceMesSet(0, 0x200, 1, 100, mesBottom());
    switch (SceMesGetSelection()) {
    case 1:
        break;
    case -1:
    case 0:
    case 2:
        SceExit();
        break;
    }
    SceEventStart(false);
    pPL->setNoSuspend(1);

    Vec add = { 287.49002f, 0.0f, -544.75f };
    float pl_ang;
    float ang;

    SndCall(6, 5, NULL, 0, 0, NULL);
    if (pWork->is_turned == 0) {
        ang = -PI / 2.0f;
        pl_ang = ang;
    } else {
        ang = PI / 2.0f;
        pl_ang = ang;
        add.x = -add.x;
        add.z = -add.z;
    }
    pPL->cModel::motionSet(DataAdr(pG->room_data, 38), 0, 0, 1, 0);
    pWork->statue->motionSet(DataAdr(pG->room_data, 37), 0, 0, 1, 0);
    pWork->is_turned ^= 1;
    CamCtrl.CutCall(4);
    pPL->pos.x = pWork->statue->pos.x + add.x;
    pPL->pos.z = pWork->statue->pos.z + add.z;
    pPL->ang.y = pl_ang;
    pWork->statue->ang.y = ang;
    setPosAng(pPL, pPL->pos, pPL->ang);
    pPL->be_flag |= BE_CLOTH_RESET;
    SceSleep(30);
    while (MotionGetState(pPL) != 4) {
        SceSleep(1);
    }
    pPL->setNoSuspend(0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    openGate();
    SceExit();
}

static void initStatue()
{
    Vec pos = { 3926.0f, 0.0f, 13987.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };

    pWork->statue = SetObjSmd(DataAdr(pG->room_data, 35), DataAdr(pG->room_data, 36), pos, ang, 0x10, true);
    pWork->is_turned = 0;
    pWork->field_0xe4 = 0;
    pWork->field_0xe8 = 0;
    SceAtSetEnable(0x12, false);
    SceAtSetEnable(0x85, true);
    cModel* model = SceAtItemModelPtr(0x85);
    if (model) {
        model->setNoSuspend(1);
        model->light_info.flag &= ~0x20;
        model->light_info.flag |= 0x10;
    }
    if (!RSF_CK(pG->room_no, RSF_ITEM_PUT)) {
        SceAtSetEnable(0x85, false);
    }
    if (pG->pl_type == 1) {
        if (!RSF_CK(pG->room_no, RSF_GATE_OPEN)) {
            SceAtDataSet_exec(0xD, SCE_LEVEL_ANY, 0, (void*)turnStatue, NULL, 1);
            SceExec(SCE_TASK_ANY, (void*)itemTask, NULL, 0, SCE_PRIORITY_2, NULL);
            SceAtDataSet_exec(0x13, SCE_LEVEL_ANY, 0, (void*)dieDemo, NULL, 1);
            SceAtSetEnable(0x13, false);
        } else {
            SmdGetObjPtr(0x17)->pos.y = 4000.0f;
            SmdGetObjPtr(0x17)->be_flag |= BE_MOVE;
            SceAtSetEnable(0x11, false);
            SceAtSetEnable(0x18, false);
        }
    } else {
        SmdGetObjPtr(0x17)->pos.y = 4000.0f;
        SmdGetObjPtr(0x17)->be_flag |= BE_MOVE;
        SceAtSetEnable(0x11, false);
    }
}

/* Ashley creeps through a low passage. */
static void crawlTask(int no)
{
    cPlayer* pl = pPL;

    pl->beginAction();
    pPL->atari_info.offSca();
    pPL->atari_info.setPriority(cAtariInfo::PRIORITY_1);
    pPL->dmg_info.set(0, 0x80);
    const CRAWL_DATA* data = &crawl_data[no];
    if (data->cam_no >= 0) {
        CamCtrl.CutCall(data->cam_no);
    }
    pPL->cModel::motionSet(DataAdr(pG->room_data, 32), 10, 0, 0x201, 0);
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
    pPL->cModel::motionSet(DataAdr(pG->room_data, 33), 5, 0, 0x205, 0);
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
        pPL->cModel::motionSet(DataAdr(pG->room_data, 65), 10, 0, 0x201, 0);
    } else {
        pPL->cModel::motionSet(DataAdr(pG->room_data, 34), 10, 0, 0x201, 0);
    }
    while (MotionGetState(pPL) != 4) {
        SceSleep(1);
    }
    callArmorSe();
    CamCtrl.Comeback(0);
    pl->endAction(8);
    pPL->dmg_info.clear();
    pPL->atari_info.onSca();
    pPL->atari_info.setPriority(cAtariInfo::PRIORITY_0);
    SceExit();
}

void cLantern::initLantern(u32 eff_data, u32 motion0, u32 motion1, u32 motion2, u32 motion3, u32 motion4)
{
    void* em;
    u32 i;

    num = 0;
    for (i = 0; i < 0x40; i++) {
        if (getRoomEtc(i, ETCMODEL_TORCH_0B, &em, 0) == 1 || getRoomEtc(i, ETCMODEL_TORCH_10, &em, 0) == 1) {
            num++;
        }
    }
    unit = (cLanternUnit*)mem_alloc(num * sizeof(cLanternUnit), NULL, 0, true, 13, 16);
    num = 0;
    for (i = 0; i < 0x40; i++) {
        if (getRoomEtc(i, ETCMODEL_TORCH_0B, &em, 0) == 1 || getRoomEtc(i, ETCMODEL_TORCH_10, &em, 0) == 1) {
            unit[num].em = (cEmTorch*)em;
            unit[num].is_alive = true;
            unit[num].state = cLanternUnit::STATE_WAIT;
            unit[num].step = 0;
            unit[num].eff_data = eff_data;
            unit[num].motion[0] = motion0;
            unit[num].motion[1] = motion1;
            unit[num].motion[2] = motion2;
            unit[num].motion[3] = motion3;
            unit[num].motion[4] = motion4;
            num++;
        }
    }
    SceExec(SCE_TASK_ANY, (void*)checkLantern, this, 0, SCE_PRIORITY_2, NULL);
}

void cLantern::checkLantern(cLantern* lantern)
{
    for (;;) {
        for (u32 i = 0; i < lantern->num; i++) {
            if (lantern->unit[i].is_alive && lantern->unit[i].state != cLanternUnit::STATE_THROW) {
                switch (lantern->unit[i].state) {
                case cLanternUnit::STATE_WAIT:
                    lantern->unit[i].check();
                    break;
                case cLanternUnit::STATE_END:
                    lantern->unit[i].destroy();
                    break;
                }
            }
        }
        SceSleep(1);
    }
}

void cLanternUnit::destroy()
{
    if (em) {
        EmMgr.destroy(em);
    }
    em = NULL;
    is_alive = false;
}

/* Can the player take it? */
void cLanternUnit::check()
{
    Vec pos = em->pos;
    Vec pl_pos = pPL->pos;

    pos.y += 200.0f;
    if (pos.y <= pl_pos.y || pl_pos.y < pos.y - 2000.0f) {
        return;
    }
    pl_pos.y = pos.y;
    if (PSVECSquareDistance(&pl_pos, &pos) < 1000000.0f) {
        if (!EatMgr.hitCheck(pos, pl_pos, NULL, NULL, 0, 0)) {
            ActBtn.set(ACTION_TYPE_THROW, SCE_PRIORITY_5, (void*)throwLantern, this, 0, ActionButton::BTN_A,
                       ACTION_FUNC_TYPE_TASK, NULL);
        }
    }
}

/* Where to throw it: at an enemy, or straight on when there is none. */
cEm* cLanternUnit::getTargetPos(tagVec& pos)
{
    Vec eye = pPL->pos;

    eye.y += 1800.0f;
    cEm* target = SearchTargetEm(&eye, NULL, 4.0e8f);
    cEm* ret;
    if (!target) {
        Vec ang = { 0.0f, 0.0f, 0.0f };
        Vec front = { 0.0f, 0.0f, 10000.0f };
        Mtx mat;

        ang.y = LIMIT_ANGLE(GetXZAngleLocal(&pPL->pos, &em->pos, pPL->ang.y) + pPL->ang.y + PI);
        low_RotMatrix(mat, ang);
        TransMatrix(mat, pPL->pos);
        PSMTXMultVec(mat, &front, &pos);
        ret = NULL;
    } else {
        pos = target->pos;
        ret = target;
    }
    return ret;
}

/* On which side of the lantern a place is: 0 = in front, 1, 2 = behind, 3, 4 = beside it */
int cLanternUnit::checkTargetPoint(tagVec& pos)
{
    float ang = LIMIT_ANGLE(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI) + pPL->ang.y);

    if (Front_check(&pPL->pos, ang, &pos, PI / 4.0f)) {
        return 0;
    }
    float side = LIMIT_ANGLE(ang + PI / 2.0f);
    if (Front_check(&pPL->pos, side, &pos, PI / 4.0f)) {
        return 3;
    }
    side = LIMIT_ANGLE(ang - PI / 2.0f);
    if (!Front_check(&pPL->pos, side, &pos, PI / 4.0f)) {
        side = LIMIT_ANGLE(ang + RAD(157.5f));
        return !Front_check(&pPL->pos, side, &pos, PI / 8.0f) ? 2 : 1;
    }
    return 4;
}

/* The player takes it, turns to the enemy and throws. */
void cLanternUnit::throwLantern(cLanternUnit* unit)
{
    Vec pos;
    Vec pos_old;
    float ang;
    int count;

    unit->state = STATE_THROW;
    unit->step = 0;
    pPL->beginEvent(0);
    pPL->atari_info.onSca();
    pPL->dmg_info.set(0, 0x80);
    unit->target = unit->getTargetPos(pos);
    pPL->cModel::motionSet(unit->motion[0], 10, 0, 1, 0);
    float add = 0.0f;
    unit->em->be_flag |= BE_MOVE;
    pos_old = pos;
    /* FAKE: some test that sets a number nobody reads stood here; what it tested and set is not known */
    if (unit->target) {
        ang = 1.0f;
    }
    ang = 0.0f;
    count = 0;
    for (;;) {
        if (!(PlGetStatus() & 0x20000) || MotionGetState(pPL) == 4) {
            break;
        }
        if (unit->target) {
            pos = unit->target->pos;
        }
        switch (unit->step) {
        case 0:
            ang = Muku(&pPL->pos, &unit->em->pos, pPL->ang.y, PI);
            pPL->ang.y = LIMIT_ANGLE(ang + pPL->ang.y);
            unit->step++;
        case 1:
            if (MotionCheckCrossFrame(&pPL->motion, 10.0f) == 1) {
                Vec em_pos = { -132.59999f, -245.22f, -174.37f };
                Vec em_ang = { 1.5118269f, -0.35282877f, -1.6762177f };

                unit->em->pos = em_pos;
                unit->em->ang = em_ang;
                unit->em->setParent(pPL, 10, 0);
                count = 0;
                unit->step++;
                float pl_ang = LIMIT_ANGLE(add + pPL->ang.y);
                ang = Muku(&pPL->pos, &pos, pl_ang, PI) / 15.0f;
                pos_old = pos;
            }
            break;
        case 2:
            pPL->ang.y = LIMIT_ANGLE(ang + pPL->ang.y);
            if (count == 15) {
                unit->step++;
            }
            count++;
            break;
        case 3:
            if (MotionCheckCrossFrame(&pPL->motion, 33.0f) == 1) {
                unit->setThrowLantern(pos);
                SndCall(1, 0xF, NULL, 0, 0, NULL);
                SndCall(1, 0x11, NULL, 0, 0, NULL);
                unit->state = STATE_END;
                unit->step++;
            }
            break;
        case 4:
            break;
        }
        if (unit->em) {
            unit->em->matUpdate();
        }
        SceSleep(1);
    }
    pPL->dmg_info.clear();
    pPL->endEvent(2);
    SceExit();
}

/* It flies to a place in a curve and burns there. */
void cLanternUnit::setThrowLantern(tagVec& target_pos)
{
    Vec pos;
    Vec ang;
    Vec speed;
    u32 tpl;

    pos.x = em->parts->mat[3][0];
    pos.y = em->parts->mat[3][1];
    pos.z = em->parts->mat[3][2];
    Matrix2AxisAngle(em->parts->mat, ang);
    u32 bin = GetEtcAddr(eff_data, "et1000.bin");
    EspGetEfmTplAddr(0xF, &tpl);
    float time = PSVECDistance(&pos, &target_pos) / 10.0f + 1.0f;
    CalcParabolaVector(speed, pos, target_pos, time);
    cObj* obj = SetObj01(bin, tpl, &pos, &ang, &speed, 20.0f, 50.0f, 0xD2, 5);
    Obj01SetEst(obj, 0, 0x10, 3, 1, 1, 0, 0x14, 0, 0);
    EstSet(obj, -1, NULL, NULL, 1, 0, 0, 0, obj, NULL);
}
