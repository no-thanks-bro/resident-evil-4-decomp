/* Room 225: the wheel that opens the door, the wall with the key, and the lift that ends the chapter */
#include "fade_white.h"
#include "flag_rsf.h"
#include "act_btn.h"
#include "cam_ctrl.h"
#include "em_cloth.h"
#include "em_hit.h"
#include "est.h"
#include "game.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "model.h"
#include "motion.h"
#include "pad.h"
#include "pl_class.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "room_sub.h"
#include "rnd.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_obj.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "sub.h"

#define WHEEL_POWER_MAX 160

/* What the game remembers of this room. */
enum R225_SAVE_FLAG {
    RSF_DOOR_OPEN = 0,
    RSF_WALL_UP = 1,
    RSF_BACK_WAY_OPEN = 2,           /* the player has come from r21b */
    RSF_START_DONE = 3,
    RSF_CHAPTER_DONE = 4
};

/* What holds until the player leaves. */
enum R225_ROOM_FLAG {
    RMF_WHEEL_TURNS = 0,
    RMF_CANCEL_LOOK = 1              /* the player has skipped the scene */
};

struct R225_WORK {
    cObj* wheel;                     /* 0x00: the player turns it to open the door */
    cObj* key;                       /* 0x04: the thing that he puts into the wall */
};

static R225_WORK* pWork;

/* The big lift: down from room 226, and up to it */
static ElevatorParam elevator_arrive = {
    2, 0x15, { 0 }, { 0.0f, 0.0f, 0.0f }, { 80130.0f, 1500.0f, -22530.0f }, { 0.0f, -1.6f, 0.0f }, -1, 0xE, { 0 }, 0xF, { 0 },
    { -3300.0f, 5000.0f, 22200.0f }, { 0.0f, 3.14f, 0.0f }, 0x226
};
static ElevatorParam elevator_leave = {
    3, 0x15, { 0 }, { 0.0f, 0.0f, 0.0f }, { 80130.0f, 1500.0f, -22530.0f }, { 0.0f, -1.6f, 0.0f }, 8, 0xD, { 0 }, 0xF, { 0 },
    { -3300.0f, 5000.0f, 22200.0f }, { 0.0f, 3.14f, 0.0f }, 0x226
};

static void openDoor();
static void turnWheel();
static void openWall();
static void waitKey();
static void lookWall();
static void liftTask(int leave);
static void liftLeave();
static void endLook();
static void startLook();
void SceElevator_r225(ElevatorParam* param);

void R225Init()
{
    pWork = (R225_WORK*)mem_calloc(sizeof(R225_WORK), NULL, 0, true, 13, 16);
    if (!RSF_CK(pG->room_no, RSF_DOOR_OPEN)) {
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)turnWheel, NULL, 1);
        SceAtSetEnable(5, false);
        SceAtSetEnable(6, false);
        SceAtSetEnable(0xA, true);
    } else {
        SceAtSetEnable(5, true);
        SceAtSetEnable(6, true);
        SceAtSetEnable(0xA, false);
        SmdGetObjPtr(0x27)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0x27)->pos.x = 1393.0f;
    }
    if (!RSF_CK(pG->room_no, RSF_WALL_UP)) {
        SceAtDataSet_exec(0xC, SCE_LEVEL_ANY, 0, (void*)lookWall, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)waitKey, NULL, 0, SCE_PRIORITY_2, NULL);
        SceAtSetEnable(0xD, true);
    } else {
        SmdGetObjPtr(0x25)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0x25)->pos.y = 4579.0f;
        SceAtSetEnable(0xD, false);
    }
    if (pG->room_no_old == 0x21B) {
        RSF_ON(pG->room_no, RSF_BACK_WAY_OPEN);
    }
    if (RSF_CK(pG->room_no, RSF_BACK_WAY_OPEN)) {
        SmdGetObjPtr(0x28)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0x28)->pos.x = 71275.0f;
        SceAtSetEnable(9, true);
        SceAtSetEnable(8, true);
        SceAtSetEnable(0xB, false);
    } else {
        SceAtSetEnable(9, false);
        SceAtSetEnable(8, false);
        SceAtSetEnable(0xB, true);
    }
    SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)SceElevator_r225, &elevator_leave, 1);
    if (pG->room_no_old == 0x226) {
        if (!SYS_CK(SYSTEM_FLAG_0C) && !SYS_CK(SYSTEM_FLAG_17)) {
            SceExec(SCE_TASK_ANY, (void*)SceElevator_r225, &elevator_arrive, 0, SCE_PRIORITY_2, NULL);
        }
    }
    if (!SceAtItemFlgCk(0x89)) {
        cObj* lift = SmdGetObjPtr(0x2E);
        if (lift) {
            SceAtSetParent(0x11, lift, 0);
        }
        SceAtSetEnable(0x89, true);
        cModel* item = SceAtItemModelPtr(0x89);
        if (item) {
            item->setNoSuspend(1);
            item->light_info.flag |= 0x10;
        }
    }
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)liftLeave, NULL, 1);
    if (pG->room_no_old == 0x21D) {
        if (!SYS_CK(SYSTEM_FLAG_0C) && !SYS_CK(SYSTEM_FLAG_17)) {
            SceExec(SCE_TASK_ANY, (void*)liftTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
    }
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        SceAtDataSet_exec(0x10, SCE_LEVEL_ANY, 0, (void*)startLook, NULL, 1);
    }
    Vec pos;
    Vec ang;
    pos.x = 24535.0f;
    pos.y = 5550.0f;
    pos.z = -12411.0f;
    ang.x = 0.0f;
    ang.y = -2.65f;
    ang.z = 0.0f;
    cEmHit* beetle = SetEmHit(DataAdr(pG->room_data, 53), DataAdr(pG->room_data, 54), &pos, &ang, 2);
    if (beetle) {
        beetle->setBeetle(DataAdr(pG->room_data, 55), DataAdr(pG->room_data, 57), DataAdr(pG->room_data, 56));
    }
    SCF_ON(SCENARIO_FLAG_47);
}

void R225Main()
{
}

/* The rest of the way the door goes alone. */
static void openDoor()
{
    SceEventStart(false);
    CamCtrl.CutCall(7);
    SndCall(6, 5, NULL, 0, 0, NULL);
    SmdGetObjPtr(0x27)->be_flag |= BE_MOVE;
    while (SmdGetObjPtr(0x27)->pos.x < 1393.0f) {
        SceSleep(1);
        SmdGetObjPtr(0x27)->pos.x += 22.0f;
    }
    SmdGetObjPtr(0x27)->pos.x = 1393.0f;
    SceSleep(35);
    RSF_ON(pG->room_no, RSF_DOOR_OPEN);
    SceAtSetEnable(5, true);
    SceAtSetEnable(6, true);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
}

/* The player turns the wheel, faster the quicker the button is pressed. */
static void turnWheel()
{
    RMF_ON(RMF_WHEEL_TURNS);
    int power = 0;
    int level_old = 0;
    int wait = 0;
    pWork->wheel = SmdGetObjPtr(0x16);
    pWork->wheel->be_flag |= BE_MOVE;
    pPL->beginEvent(0);
    PlSetHand(1, 0);
    pWork->wheel->beginEvent(0);
    CamCtrl.CutCall(5);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 31), 3, 0, 5, DataAdr(pG->room_data, 32));
    pWork->wheel->motionSet(DataAdr(pG->room_data, 42), 3, 0, 5, DataAdr(pG->room_data, 43));
    Vec pos = { 82071.0f, 1500.0f, -18900.0f };
    pos.y = pPL->pos.y;
    pPL->ang.y = pWork->wheel->ang.y - PI / 2;
    setPosAng(pPL, pos, pPL->ang);
    while (1) {
        CamCtrl.CutCall(5);
        if (MotionCheckCrossFrame(&pPL->motion, 0.0f) == 1 || MotionCheckCrossFrame(&pPL->motion, 50.0f) == 1 ||
            MotionCheckCrossFrame(&pPL->motion, 100.0f) == 1) {
            SndCall(6, 0x35, &pPL->pos, 0, 0, NULL);
            SndCall(6, 4, &pPL->pos, 0, 0, NULL);
        }
        if (!(PlGetStatus() & 0x20000)) {
            break;
        }
        if (Key.trg & 0x40000000) {
            break;
        }
        wait++;
        if (wait > 8) {
            wait = 8;
            power -= 5;
            if (power < 0) {
                power = 0;
            }
        }
        int level = power / 20;
        if (level > 7) {
            level = 7;
        }
        if (level != level_old) {
            u16* pl_seq;
            u32 seq;

            level_old = level;
            switch (level) {
            default:
            case 0:
                pl_seq = (u16*)DataAdr(pG->room_data, 32);
                seq = DataAdr(pG->room_data, 43);
                break;
            case 1:
                pl_seq = (u16*)DataAdr(pG->room_data, 33);
                seq = DataAdr(pG->room_data, 44);
                break;
            case 2:
                pl_seq = (u16*)DataAdr(pG->room_data, 34);
                seq = DataAdr(pG->room_data, 45);
                break;
            case 3:
                pl_seq = (u16*)DataAdr(pG->room_data, 35);
                seq = DataAdr(pG->room_data, 46);
                break;
            case 4:
                pl_seq = (u16*)DataAdr(pG->room_data, 36);
                seq = DataAdr(pG->room_data, 47);
                break;
            case 5:
                pl_seq = (u16*)DataAdr(pG->room_data, 37);
                seq = DataAdr(pG->room_data, 48);
                break;
            case 6:
                pl_seq = (u16*)DataAdr(pG->room_data, 38);
                seq = DataAdr(pG->room_data, 49);
                break;
            case 7:
                pl_seq = (u16*)DataAdr(pG->room_data, 39);
                seq = DataAdr(pG->room_data, 50);
                break;
            }
            float rate = pPL->motion.seq_frame / pPL->motion.seq_max_frame;
            u32 frame_max = *pl_seq;
            u32 frame = (u32)(frame_max * rate) + 1;
            if (frame >= frame_max) {
                frame = 0;
            }
            pPL->cModel::motionSet(DataAdr(pG->room_data, 31), 3, frame, 5, (u32)pl_seq);
            pWork->wheel->motionSet(DataAdr(pG->room_data, 42), 3, frame, 5, seq);
        }
        SmdGetObjPtr(0x27)->be_flag |= BE_MOVE;
        if (SmdGetObjPtr(0x27)->pos.x < 800.0f) {
            SmdGetObjPtr(0x27)->pos.x += (level + 1) * 1.2f;
        } else {
            openDoor();
            break;
        }
        if (Key.trg & 0x10000000000) {
            power += wait;
            wait = 0;
            if (power >= WHEEL_POWER_MAX) {
                power = WHEEL_POWER_MAX - 1;
            }
        }
        ActBtn.set(ACTION_TYPE_ROTATE, SCE_PRIORITY_5, NULL, NULL, 2, ActionButton::BTN_A_2, ACTION_FUNC_TYPE_CALL, NULL);
        SceSleep(1);
    }
    pWork->wheel->motionPause();
    PlSetHand(0, 0);
    pPL->endEvent(0);
    pWork->wheel->endEvent(0);
    if (!RSF_CK(pG->room_no, RSF_DOOR_OPEN)) {
        SceAtSetEnable(4, true);
    } else {
        SceAtSetEnable(4, false);
    }
    CamCtrl.Comeback(0);
    RMF_OFF(RMF_WHEEL_TURNS);
    SceExit();
}

/* The wall goes up with the key in it. */
static void openWall()
{
    Flg_on(pG->door_flag, 71);
    SceEventStart(false);
    CamCtrl.CutCall(9);
    SceSleep(15);
    Vec pos = { 78329.0f, 3145.0f, -22522.0f };
    Vec ang = { PI / 2, PI * 1.5f, 0.0f };
    pWork->key = SetObjSmd(DataAdr(pG->room_data, 51), DataAdr(pG->room_data, 52), pos, ang, 0x10, true);
    EstSet(NULL, -1, NULL, NULL, 1, 0, 1, 2, NULL, NULL);
    SndCall(6, 3, NULL, 0, 0, NULL);
    SceSleep(30);
    float speed = 0.0f;
    float speed_max = 50.0f;
    SndCall(6, 1, NULL, 0, 0, NULL);
    SmdGetObjPtr(0x25)->be_flag |= BE_MOVE;
    while (SmdGetObjPtr(0x25)->pos.y < 4579.0f) {
        speed += (speed_max - speed) * 0.1f;
        SmdGetObjPtr(0x25)->pos.y += speed;
        if (pWork->key) {
            pWork->key->pos.y += speed;
        }
        SceSleep(1);
    }
    SndCall(6, 2, NULL, 0, 0, NULL);
    SceSleep(25);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    EffectEspDelete(0, 2, NULL, NULL);
    EffectEspgenDelete(0, 2, NULL);
    EffectEfmDelete(0, 2, NULL);
    SceAtSetEnable(0xD, false);
    SceAtSetEnable(0xC, false);
}

static void waitKey()
{
    while (ItemMgr.check(ITEM_STONE_OF_SACRIFICE) != 1) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_WALL_UP);
    openWall();
    SceExit();
}

static void lookWall()
{
    SceUpCut(0, -1, 6, UP_CUT_ATTR_NONE);
    if (ItemMgr.num(ITEM_STONE_OF_SACRIFICE)) {
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    }
    SceExit();
}

/* The small lift between this room and room 21d. */
static void liftTask(int leave)
{
    cObj* lift = SmdGetObjPtr(0x2E);
    if (lift == NULL) {
        SceExit();
    }
    pPL->setNoSuspend(1);
    Vec move = { 0.0f, -3000.0f, 0.0f };
    cSceObj obj;
    obj.initMove1_pos(lift, 90, move, 10.0f, 0.0f);
    obj.setVibration(10, 10, 2.0f, 1.0f, 4.0f);
    obj.addChild(pPL);
    CLOTH_INFO* jacket = &leonJacket;
    jacket->flag |= 0x100;
    SceEventStart(false);
    DPF_ON(DISP_FLAG_06);
    SceSleep(1);
    if (leave == 1) {
        CamCtrl.CutCall(6);
        SndCall(6, 7, NULL, 0, 0, NULL);
        for (u32 i = 0; i < 90; i++) {
            obj.move();
            if (i == 60) {
                FadeOut(1, 30);
            }
            SceSleep(1);
        }
    } else {
        CamCtrl.CutCall(10);
        obj.setReverse(true);
        SndCall(6, 7, NULL, 0, 0, NULL);
        for (u32 i = 0; i < 90; i++) {
            obj.move();
            SceSleep(1);
        }
        SndCall(6, 8, NULL, 0, 0, NULL);
        SceSleep(15);
        CamCtrl.Comeback(0);
    }
    DPF_OFF(DISP_FLAG_06);
    SceEventEnd(0);
    jacket = &leonJacket;
    jacket->flag &= ~0x100;
    if (leave == 0) {
        SceExit();
    }
}

static void liftLeave()
{
    liftTask(1);
    SceAtExecute(0);
    SceExit();
}

static void endLook()
{
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    if (RMF_CK(RMF_CANCEL_LOOK)) {
        SndRoomStrStop(0);
    }
    SceExit();
}

static void startLook()
{
    RSF_ON(pG->room_no, RSF_START_DONE);
    SceEventStart(true);
    SndRoomStrStart(1, 0, true);
    SceSetEventCancel(true, (void*)endLook, NULL, RMF_CANCEL_LOOK, true);
    CamCtrl.CutCall(12);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endLook();
}

/* As SceElevator; the first ride up ends the chapter. */
void SceElevator_r225(ElevatorParam* param)
{
    cPlayer* pl = pPL;
    cObj* obj = SmdGetObjPtr(param->obj_no);
    float speed;

    if (obj == NULL) {
        SceExit();
    }
    float speed_max = 100.0f;
    float speed_min = 10.0f;
    float accel = 2.0f;
    bool fade = false;
    float dist = CalcStopDist(speed_max, accel);
    float start = dist + 4000.0f;
    SceEventStart(false);
    obj->setNoSuspend(1);
    obj->setPos(param->pos);
    pPL->setNoSuspend(1);
    pPL->beginEvent(0);
    pPL->setPos(param->pl_pos);
    pPL->setAng(param->pl_ang);
    pPL->be_flag &= ~BE_FOOT_SHADOW;
    if (param->cut_no != -1) {
        CamCtrl.CutCall(param->cut_no);
    }
    if (param->type == 1 || param->type == 3) {
        speed = 0.0f;
        SndCall(6, param->se_move, &obj->pos, 0, 0, NULL);
        for (int i = 0; i < 10; i++) {
            obj->setPos(param->pos);
            pPL->setPos(param->pl_pos);
            obj->setPos(obj->pos.x, obj->pos.y + fRand1_1() * 10.0f, obj->pos.z);
            pPL->setPos(pPL->pos.x, pPL->pos.y + fRand1_1() * 10.0f, pPL->pos.z);
            SceSleep(1);
        }
        obj->setPos(param->pos);
        pPL->setPos(param->pl_pos);
        while (1) {
            speed += accel;
            if (speed > speed_max) {
                speed = speed_max;
            }
            float add;
            if (param->type == 1) {
                add = -speed;
            } else {
                add = speed;
            }
            obj->setPos(obj->pos.x, obj->pos.y + add, obj->pos.z);
            pPL->setPos(pPL->pos.x, pPL->pos.y + add, pPL->pos.z);
            if (!fade) {
                if (speed >= speed_max) {
                    FadeOut(2, 30);
                    fade = true;
                }
            } else if (!FadeCheck(2)) {
                break;
            }
            SceSleep(1);
        }
        if (!RSF_CK(pG->room_no, RSF_CHAPTER_DONE)) {
            RSF_ON(pG->room_no, RSF_CHAPTER_DONE);
            SceEventEnd(0);
            SndSeStopDoor();
            SndBlkStop(3);
            SndBlkStop(4);
            SceSetChapterEnd(CHAPTER_4_3, 1);
            while (1) {
                SceSleep(1);
            }
        }
        SceAtExecRoomJump(param->next_room, param->next_pos, param->next_ang, 0, DOOR_EFF_FADE);
    }
    if (param->type == 0 || param->type == 2) {
        speed = speed_max;
        STA_OFF(STATUS_FLAG_23);
        float add = start;
        if (param->type == 0) {
            add = -add;
        }
        obj->setPos(obj->pos.x, obj->pos.y + add, obj->pos.z);
        pPL->setPos(pl->pos.x, pPL->pos.y + add, pl->pos.z);
        CamCtrl.Comeback(0);
        FadeIn(2, 30);
        int se = SndCall(6, param->se_move, &obj->pos, 0, 0, NULL);
        while (1) {
            if (__builtin_fabsf(param->pos.y - obj->pos.y) < dist) {
                speed -= accel;
                if (speed < speed_min) {
                    speed = speed_min;
                }
            }
            float add = speed;
            if (param->type != 0) {
                add = -add;
            }
            obj->setPos(obj->pos.x, obj->pos.y + add, obj->pos.z);
            pPL->setPos(pPL->pos.x, pPL->pos.y + add, pPL->pos.z);
            Vec move = { 0.0f, add, 0.0f };
            pG->camera_move = move;
            bool end = false;
            if (param->type == 0 && obj->pos.y >= param->pos.y) {
                end = true;
            }
            if (param->type == 2 && obj->pos.y <= param->pos.y) {
                end = true;
            }
            if (end) {
                if (se) {
                    SndStop(se, 0);
                }
                SndCall(6, param->se_stop, &obj->pos, 0, 0, NULL);
                obj->setPos(param->pos);
                pPL->setPos(param->pl_pos);
                pPL->setAng(param->pl_ang);
                break;
            }
            SceSleep(1);
        }
        for (int i = 0; i < 10; i++) {
            obj->setPos(param->pos);
            pPL->setPos(param->pl_pos);
            obj->setPos(obj->pos.x, obj->pos.y + fRand1_1() * 10.0f, obj->pos.z);
            pPL->setPos(pPL->pos.x, pPL->pos.y + fRand1_1() * 10.0f, pPL->pos.z);
            SceSleep(1);
        }
        obj->setPos(param->pos);
        pPL->setPos(param->pl_pos);
    }
    pPL->be_flag |= BE_FOOT_SHADOW;
    SceEventEnd(0);
    SceExit();
}
