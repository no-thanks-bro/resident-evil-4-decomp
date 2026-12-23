/* Room 51e: two minutes to get out before the island blows up */
#include "noname.h"
#include "new.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "cam_ctrl.h"
#include "card.h"
#include "cdataswap.h"
#include "cockpit.h"
#include "dvd.h"
#include "em.h"
#include "em_atck.h"
#include "em_hit.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "eye_of_ada.h"
#include "fade.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main.h"
#include "main_mem.h"
#include "main_sub.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "option.h"
#include "pad.h"
#include "player.h"
#include "ps2scheduler.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "read.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "se_at.h"
#include "st5.h"

/* What the game remembers of this room. */
enum R51E_SAVE_FLAG {
    RSF_CANCEL_END = 10,
};

/* What holds until the player leaves. */
enum R51E_ROOM_FLAG {
    RMF_CANCEL_TIME_OUT = 1,
};

#define SOURCE_FILE "D:/ps2/Bio4/Prog/r51e.cpp"

#define EM_NUM 18
#define HIT_NUM 5

/* The two minutes that the player has. */
class cR51ECountDown {
public:
    int active;                      /* 0x00 */
    int mode;                        /* 0x04: 0 = off, 1 = it runs, 2 = it stands still */

    void countStart();
    void countEnd();
    void setPause(bool pause);
    void setDisp(bool on);
    bool isTimeOut();
};

struct R51E_WORK {
    cEmWrap em[EM_NUM];              /* 0x00 */
    cR51ECountDown count_down;       /* 0xD8 */
    cObj* boss;                      /* 0xE0 */
    cObj* boss_sub;                  /* 0xE4: moves with a part of the boss */
    cObj* man;                       /* 0xE8: who fights with it */
    cObj* man_sub;                   /* 0xEC */
    cEmHit* hit[HIT_NUM];            /* 0xF0: where the boss can be shot */
    int str_id;                      /* 0x104 */
};

static void startTask();
static void endTask();
static void jumpTask();
static void countTask();
static void countStartTask();
static void timeOutTask();
static void timeOutEnd();
static void atCountStart();
static void atEnemy0();
static void atEnemy1();
static void atEnemy2();
static void atEnemy3();
static void atEnemy4();
static void atEnemy5();
static void bossTask();
static void Evt_R61ES10_Func(Event* evt, u32 arg);
static void ending();

static R51E_WORK* pWork;

void R51eInit()
{
    pWork = (R51E_WORK*)mem_calloc(sizeof(R51E_WORK), NULL, 0, true, 13, 16);
    WireSetMot((WireIdEnum)7, DataAdr(pG->room_data, 70), DataAdr(pG->room_data, 66), DataAdr(pG->room_data, 71), DataAdr(pG->room_data, 67),
               DataAdr(pG->room_data, 72), DataAdr(pG->room_data, 68), DataAdr(pG->room_data, 73), DataAdr(pG->room_data, 69));
    WireSetMot((WireIdEnum)8, DataAdr(pG->room_data, 74), DataAdr(pG->room_data, 75), 0, 0, 0, 0, 0, 0);
    EmReadSearch(GetEmIdFromList(98), NULL, 0);
    SceAtDataSet_exec(20, SCE_LEVEL_ANY, 0, (void*)atCountStart, NULL, 1);
    SceAtDataSet_exec(21, SCE_LEVEL_ANY, 0, (void*)atEnemy0, NULL, 1);
    SceAtDataSet_exec(22, SCE_LEVEL_ANY, 0, (void*)atEnemy1, NULL, 1);
    SceAtDataSet_exec(23, SCE_LEVEL_ANY, 0, (void*)atEnemy2, NULL, 1);
    SceAtDataSet_exec(24, SCE_LEVEL_ANY, 0, (void*)atEnemy3, NULL, 1);
    SceAtDataSet_exec(25, SCE_LEVEL_ANY, 0, (void*)atEnemy4, NULL, 1);
    SceAtDataSet_exec(26, SCE_LEVEL_ANY, 0, (void*)atEnemy5, NULL, 1);
    SceExec(SCE_TASK_ANY, (void*)startTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtDataSet_exec(145, SCE_LEVEL_ANY, 0, (void*)endTask, NULL, 1);
    SceAtDataSet_exec(27, SCE_LEVEL_ANY, 0, (void*)jumpTask, NULL, 1);
    EvtMgr.SetFunc("evt_r61es10_func", (u32)Evt_R61ES10_Func);
    SeAtSetOnOff(0, 0);
    SeAtSetOnOff(1, 0);
    SeAtSetOnOff(2, 0);
    SeAtSetOnOff(3, 0);
    SeAtSetOnOff(4, 0);
    SeAtSetOnOff(5, 0);
    SeAtSetOnOff(6, 0);
    SeAtSetOnOff(7, 0);
    SeAtSetOnOff(8, 0);
}

void R51eMain()
{
}

static void startTask()
{
    if (!SYS_CK(SYSTEM_FLAG_19)) {
        SceSleep(1);
        EvtMgr.EvtReadExec("event/evd/r51es00.evd", 0, 0);
    }
    SceExec(SCE_TASK_ANY, (void*)bossTask, NULL, 0, SCE_PRIORITY_2, NULL);
    EstSet(pPL, -1, NULL, NULL, 1, 9, 1, 4, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 10, 1, 4, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 12, 1, 5, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 26, 1, 3, NULL, NULL);
    SndRoomStrStart(1, 0, true);
    SndRoomBgmStart(0, 0);
    SceExit();
}

/* The player got out in time. */
static void endTask()
{
    SndRoomStrStop(3);
    SeAtSetOnOff(0, 0);
    SeAtSetOnOff(1, 0);
    SeAtSetOnOff(2, 0);
    SeAtSetOnOff(3, 0);
    SeAtSetOnOff(4, 0);
    SeAtSetOnOff(5, 0);
    SeAtSetOnOff(6, 0);
    SeAtSetOnOff(7, 0);
    SeAtSetOnOff(8, 0);
    pWork->count_down.countEnd();
    SndRoomBgmStop(0, 3);
    EvtMgr.EvtReadExec("event/evd/r51es10.evd", 0, 0);
    if (!RSF_CK(pG->room_no, RSF_CANCEL_END)) {
        STA_OFF(STATUS_FLAG_73);
        Sofdec.Initialize("movie/r332s41.sfd", 0x2000);
        SceSleep(1);
        if (Sofdec.isCancel()) {
            RSF_ON(pG->room_no, RSF_CANCEL_END);
        }
    }
    if (!RSF_CK(pG->room_no, RSF_CANCEL_END)) {
        EvtMgr.EvtReadExec("event/evd/r51es20.evd", 0, 0);
    }
    STA_ON(STATUS_FLAG_73);
    SetGameTime();
    SceExec(SCE_TASK_ANY, (void*)ending, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void jumpTask()
{
    Vec pos;

    SceEventStart(false);
    STA_ON(STATUS_FLAG_4E);
    pPL->beginEvent(0);
    pPL->setNoSuspend(true);
    pos.x = -71831.47f;
    pos.y = 26282.19f;
    pos.z = 71039.39f;
    pPL->setPos(pos);
    pPL->setAng(0.0f, PI / 2.0f, 0.0f);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 106), 0, 0, 1, 0);
    int count = 0;
    while (MotionGetState(pPL) != 4) {
        if (count == 36) {
            SndCall(5, 20, &pPL->pos, 0, 0, pPL);
        }
        count++;
        SceSleep(1);
    }
    pPL->setNoSuspend(false);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_4E);
    SceExit();
}

static void countTask()
{
    SceCTask()->task->attr &= ~0x2;
    pWork->count_down.countStart();
    for (;;) {
        if (pWork->count_down.isTimeOut() == true) {
            pWork->count_down.countEnd();
            SndEventStrStop(0);
            SceExec(SCE_TASK_ANY, (void*)timeOutTask, NULL, 0, SCE_PRIORITY_2, NULL);
            STA_OFF(STATUS_FLAG_4E);
            SceExit();
            break;
        }
        SceSleep(1);
    }
}

static void countStartTask()
{
    while (!SceCheckEventStart()) {
        SceSleep(1);
    }
    SceEventStart(false);
    SeAtSetOnOff(0, 1);
    SeAtSetOnOff(1, 1);
    SeAtSetOnOff(2, 1);
    SeAtSetOnOff(3, 1);
    SeAtSetOnOff(4, 1);
    SeAtSetOnOff(5, 1);
    SeAtSetOnOff(6, 1);
    SeAtSetOnOff(7, 1);
    SeAtSetOnOff(8, 1);
    EstSet(NULL, -1, NULL, NULL, 1, 23, 1, 3, NULL, NULL);
    CamCtrl.CutCall(15);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(16);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSleep(15);
    SceEventEnd(0);
    SceExec(SCE_TASK_ANY, (void*)countTask, NULL, 0, SCE_PRIORITY_2, NULL);
    pWork->em[1].setEm(98, -1, true, true, true);
    pWork->em[2].setEm(99, -1, true, true, true);
    SceExit();
}

/* The island blows up. */
static void timeOutTask()
{
    SceEventStart(false);
    SmdSetTrans(0x49, 0);
    SmdSetTrans(0x5A, 0);
    SmdSetTrans(0x5C, 0);
    SmdSetTrans(0x62, 0);
    SmdSetTrans(0x6D, 0);
    SmdSetTrans(0x6F, 0);
    SmdSetTrans(0x72, 0);
    SmdSetTrans(0x75, 0);
    SmdSetTrans(0x76, 0);
    SmdSetTrans(0x7C, 0);
    SmdSetTrans(0x7D, 0);
    SeAtSetOnOff(0, 0);
    SeAtSetOnOff(1, 0);
    SeAtSetOnOff(2, 0);
    SeAtSetOnOff(3, 0);
    SeAtSetOnOff(4, 0);
    SeAtSetOnOff(5, 0);
    SeAtSetOnOff(6, 0);
    SeAtSetOnOff(7, 0);
    SeAtSetOnOff(8, 0);
    CamCtrl.CutCall(13);
    EffectEspDelete(1, 3, NULL, NULL);
    EffectEspgenDelete(1, 3, NULL);
    EffectEfmDelete(1, 3, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 22, 1, 2, NULL, NULL);
    pWork->str_id = SndStrReq(1, 0x118, 0x80000003, 0, 0, 0.0f);
    RMF_OFF(RMF_CANCEL_TIME_OUT);
    SceSetEventCancel(true, (void*)timeOutEnd, NULL, RMF_CANCEL_TIME_OUT, true);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    timeOutEnd();
    SceExit();
}

static void timeOutEnd()
{
    if (RMF_CK(RMF_CANCEL_TIME_OUT)) {
        EffectEspDelete(1, 2, NULL, NULL);
        EffectEspgenDelete(1, 2, NULL);
        EffectEfmDelete(1, 2, NULL);
        SndStop(pWork->str_id, 0);
    }
    pPL->be_flag &= ~BE_TRANS;
    DiedemoExec(0, 0);
    SceExit();
}

static void atCountStart()
{
    SceExec(SCE_TASK_ANY, (void*)countStartTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void atEnemy0()
{
    pWork->em[4].setEm(102, -1, true, true, true);
    pWork->em[6].setEm(108, -1, true, true, true);
    SceExit();
}

static void atEnemy1()
{
    pWork->em[8].setEm(110, -1, true, true, true);
    SceExit();
}

static void atEnemy2()
{
    pWork->em[1].destroy();
    pWork->em[2].destroy();
    pWork->em[4].destroy();
    pWork->em[6].destroy();
    pWork->em[8].destroy();
    pWork->em[10].setEm(112, -1, true, true, true);
    pWork->em[11].setEm(113, -1, true, true, true);
    pWork->em[12].setEm(114, -1, true, true, true);
    pWork->em[13].setEm(115, -1, true, true, true);
    pWork->em[15].setEm(117, -1, true, true, true);
    SceExit();
}

static void atEnemy3()
{
    EmFarDelete(4, (EM_WRAP_NO)EM_NUM, 1, pWork->em);
    if (SceCountEmAlive(0x10, 0x20) < 5) {
        pWork->em[16].setEm(118, -1, true, true, true);
    }
    SceExit();
}

static void atEnemy4()
{
    EmFarDelete(4, (EM_WRAP_NO)EM_NUM, 1, pWork->em);
    if (SceCountEmAlive(0x10, 0x20) < 5) {
        pWork->em[0].setEm(4, -1, true, true, true);
        pWork->em[0].getPtr()->setRno(1, 0x43, 0, 0);
    }
    SceExit();
}

static void atEnemy5()
{
    EmFarDelete(4, (EM_WRAP_NO)EM_NUM, 1, pWork->em);
    if (SceCountEmAlive(0x10, 0x20) < 5) {
        pWork->em[17].setEm(119, -1, true, true, true);
        pWork->em[17].getPtr()->setRno(1, 0x43, 0, 0);
    }
    SceExit();
}

void cR51ECountDown::countStart()
{
    CountDown* timer = Cckpt.getCountDown();

    timer->flagOn(CountDown::FLAG_USE);
    timer->initTime(2, 0, 0);
    timer->warnTime(0, 10, 0);
    setDisp(true);
    mode = 1;
    active = 1;
}

void cR51ECountDown::countEnd()
{
    CountDown* timer = Cckpt.getCountDown();

    timer->flagOff(CountDown::FLAG_USE);
    timer->frameOut();
    setDisp(false);
    mode = 0;
    active = 0;
}

void cR51ECountDown::setPause(bool pause)
{
    if (pause == true) {
        Cckpt.getCountDown()->flagOn(CountDown::FLAG_STOP);
        mode = 2;
    } else {
        Cckpt.getCountDown()->flagOff(CountDown::FLAG_STOP);
        mode = 1;
    }
}

void cR51ECountDown::setDisp(bool on)
{
    Cockpit* cockpit = &Cckpt;

    if (on) {
        cockpit->getCountDown()->frameIn();
    } else {
        cockpit->getCountDown()->frameOut();
    }
}

bool cR51ECountDown::isTimeOut()
{
    if (active == 1) {
        return Cckpt.getCountDown()->isEnd();
    }
    return false;
}

struct R51E_HIT_TBL {
    u32 parts;                       /* 0x00 */
    float x;                         /* 0x04 */
    float y;                         /* 0x08 */
    float z;                         /* 0x0C */
    float r;                         /* 0x10 */
    float h;                         /* 0x14 */
};

/* The fight in the background. */
static void bossTask()
{
    Vec boss_pos = { -51500.0f, 17311.0f, 75300.0f };
    Vec boss_ang = { 0.0f, 3.14f, 0.0f };
    Vec man_pos = { -53500.0f, 17311.0f, 71800.0f };
    Vec man_ang = { 0.0f, 0.0f, 0.0f };
    cModelInfo* info;

    pWork->boss = SetObjSmd(DataAdr(pG->room_data, 76), DataAdr(pG->room_data, 77), boss_pos, boss_ang, 0x10, true);
    if (pWork->boss == NULL) {
        SceExit();
    }
    info = ModInfoMgr.create(DataAdr(pG->room_data, 78), DataAdr(pG->room_data, 79));
    if (info == NULL) {
        SceExit();
    }
    pWork->boss->addModel(info);
    info = ModInfoMgr.create(DataAdr(pG->room_data, 80), DataAdr(pG->room_data, 82));
    if (info == NULL) {
        SceExit();
    }
    pWork->boss->addModel(info);
    info = ModInfoMgr.create(DataAdr(pG->room_data, 81), DataAdr(pG->room_data, 82));
    if (info == NULL) {
        SceExit();
    }
    pWork->boss->addModel(info);
    pWork->boss->be_flag |= BE_NO_CLIP;
    pWork->boss->light_info.flag = 2;
    pWork->boss->be_flag |= BE_FOOT_SHADOW;
    pWork->boss->setNoSuspend(false);
    {
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };

        pWork->boss_sub = SetObjSmd(DataAdr(pG->room_data, 83), DataAdr(pG->room_data, 84), pos, ang, 0x10, true);
    }
    if (pWork->boss_sub == NULL) {
        SceExit();
    }
    pWork->boss_sub->be_flag |= BE_NO_CLIP;
    pWork->boss_sub->light_info.flag = 2;
    pWork->boss_sub->be_flag |= BE_FOOT_SHADOW;
    pWork->boss_sub->setNoSuspend(false);
    pWork->boss_sub->atari_info.off();
    pWork->boss_sub->parts->parent = pWork->boss->getPartsPtr(10);
    R51E_HIT_TBL hit_tbl[HIT_NUM] = {
        { 1, 0.0f, -30.0f, 0.0f, 200.0f, 100.0f },
        { 2, 0.0f, 0.0f, 0.0f, 210.0f, 130.0f },
        { 4, 0.0f, 0.0f, 0.0f, 120.0f, 80.0f },
        { 18, -20.0f, -300.0f, 0.0f, 170.0f, 300.0f },
        { 22, 20.0f, -300.0f, 0.0f, 170.0f, 300.0f },
    };
    for (int i = 0; i < HIT_NUM; i++) {
        pWork->hit[i] = NULL;
        cEmHit* hit = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), NULL, NULL, 1);
        if (hit) {
            hit->setParent((cEm*)pWork->boss, hit_tbl[i].parts, 0);
            YarareInit(hit, hit_tbl[i].x, hit_tbl[i].y, hit_tbl[i].z, hit_tbl[i].r, hit_tbl[i].h, 0, 1);
            pWork->hit[i] = hit;
        }
    }
    pWork->man = SetObjSmd(DataAdr(pG->room_data, 94), DataAdr(pG->room_data, 97), man_pos, man_ang, 0x10, true);
    if (pWork->man == NULL) {
        SceExit();
    }
    info = ModInfoMgr.create(DataAdr(pG->room_data, 96), DataAdr(pG->room_data, 97));
    if (info == NULL) {
        SceExit();
    }
    pWork->man->addModel(info);
    pWork->man->be_flag |= BE_NO_CLIP;
    pWork->man->light_info.flag = 2;
    pWork->man->be_flag |= BE_FOOT_SHADOW;
    pWork->man->setNoSuspend(false);
    {
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };

        pWork->man_sub = SetObjSmd(DataAdr(pG->room_data, 95), DataAdr(pG->room_data, 97), pos, ang, 0x10, true);
    }
    if (pWork->man == NULL) {
        SceExit();
    }
    pWork->man_sub->be_flag |= BE_NO_CLIP;
    pWork->man_sub->light_info.flag = 2;
    pWork->man_sub->be_flag |= BE_FOOT_SHADOW;
    pWork->man_sub->setNoSuspend(false);
    pWork->man_sub->parts->parent = pWork->man->getPartsPtr(1);
    pWork->man_sub->parts->next_parts->parent = pWork->man->getPartsPtr(1);
    pWork->boss->motionSet(DataAdr(pG->room_data, 85), 0, 0, 4, 0);
    pWork->boss_sub->motionSet(DataAdr(pG->room_data, 92), 10, 0, 1, 0);
    pWork->man->motionSet(DataAdr(pG->room_data, 98), 0, 0, 4, 0);
    pWork->man_sub->motionSet(DataAdr(pG->room_data, 99), 10, 0, 1, 0);

    u32 boss_state = 0;
    u32 boss_step = 0;
    u32 man_state = 0;
    u32 man_step = 0;
    bool side = true;
    for (;;) {
        if (boss_state < 2) {
            for (int i = 0; i < HIT_NUM; i++) {
                cEmHit* hit = pWork->hit[i];

                if (hit && hit->ckStatus() == 1) {
                    EmDmBloodSet2(hit, 0, 1, 0, 0, 0);
                    boss_state = 4;
                    boss_step = 0;
                }
            }
        }
        switch (boss_state) {
        case 0:
            switch (boss_step) {
            case 0:
                pWork->boss->motionSet(DataAdr(pG->room_data, 85), 3, 0, 4, 0);
                boss_step++;
                break;
            case 1:
                if (man_state == 0) {
                    if (Rnd() % 10 < 5) {
                        boss_state = 1;
                        boss_step = 0;
                    } else {
                        man_state = 1;
                        man_step = 0;
                        boss_step++;
                    }
                }
                break;
            }
            break;
        case 1:
            switch (boss_step) {
            case 0:
                pWork->boss->motionSet(DataAdr(pG->room_data, 86), 3, 0, 0, 0);
                boss_step++;
                break;
            case 1:
                if (pWork->boss->motion.end_state & 4) {
                    pWork->boss->motionSet(DataAdr(pG->room_data, 87), 3, 0, 4, 0);
                    boss_step++;
                }
                break;
            case 2:
                pWork->boss->motionSet(DataAdr(pG->room_data, 88), 3, 0, 0, 0);
                SndCall(6, 0, &pWork->boss->parts->world, 0, 0, NULL);
                EstSet(pWork->boss_sub, -1, NULL, NULL, 1, 27, 0, 10, NULL, NULL);
                man_state = 2;
                man_step = 0;
                if ((Rnd() & 1) == 0) {
                    boss_step = 1;
                    break;
                }
                boss_step++;
                break;
            case 3:
                if (pWork->boss->motion.end_state & 4) {
                    pWork->boss->motionSet(DataAdr(pG->room_data, 87), 3, 0, 4, 0);
                    boss_step++;
                }
                break;
            case 4:
                pWork->boss->motionSet(DataAdr(pG->room_data, 89), 3, 3, 0, 0);
                boss_step++;
                break;
            case 5:
                if (pWork->boss->motion.end_state & 4) {
                    boss_state = 0;
                    boss_step = 0;
                }
                break;
            }
            break;
        case 2:
            switch (boss_step) {
            case 0:
                side = true;
                pWork->boss->motionSet(DataAdr(pG->room_data, 90), 3, 0, 1, 0);
                boss_step++;
                break;
            case 1:
                if (pWork->boss->motion.end_state & 4) {
                    boss_state = 0;
                    boss_step = 0;
                }
                break;
            }
            break;
        case 3:
            switch (boss_step) {
            case 0:
                side = false;
                pWork->boss->motionSet(DataAdr(pG->room_data, 91), 3, 0, 1, 0);
                boss_step++;
                break;
            case 1:
                if (pWork->boss->motion.end_state & 4) {
                    boss_state = 0;
                    boss_step = 0;
                }
                break;
            }
            break;
        case 4:
            switch (boss_step) {
            case 0:
                pWork->boss->motionSet(DataAdr(pG->room_data, 105), 3, 0, 0, 0);
                boss_step++;
                break;
            case 1:
                if (pWork->boss->motion.end_state & 4) {
                    boss_state = 0;
                    boss_step = 0;
                }
                break;
            }
            break;
        }
        switch (man_state) {
        case 0:
            switch (man_step) {
            case 0:
                pWork->man->motionSet(DataAdr(pG->room_data, 98), 10, 0, 4, 0);
                pWork->man_sub->motionSet(DataAdr(pG->room_data, 99), 10, 0, 4, 0);
                man_step++;
                break;
            case 1:
                break;
            }
            break;
        case 1:
            switch (man_step) {
            case 0:
                pWork->man->motionSet(DataAdr(pG->room_data, 100), 10, 20, 0, 0);
                pWork->man_sub->motionSet(DataAdr(pG->room_data, 102), 10, 20, 0, 0);
                SndCall(6, 2, &pWork->man->parts->world, 0, 0, NULL);
                man_step++;
                break;
            case 1:
                if (pWork->man->motion.seq_frame >= 50.0f) {
                    if (boss_state == 0) {
                        boss_state = side == false ? 2 : 3;
                        boss_step = 0;
                    }
                    man_step++;
                }
                break;
            case 2:
                if (MotionCheckCrossFrame(&pWork->man->motion, 65.0f) || MotionCheckCrossFrame(&pWork->man->motion, 72.0f)) {
                    SndCall(6, 1, &pWork->man->parts->world, 0, 0, NULL);
                }
                if (MotionCheckCrossFrame(&pWork->man->motion, 130.0f) || (pWork->man->motion.end_state & 4)) {
                    man_state = 0;
                    man_step = 0;
                }
                break;
            }
            break;
        case 2:
            switch (man_step) {
            case 0:
                pWork->man->motionSet(DataAdr(pG->room_data, 101), 5, 0, 0, 0);
                pWork->man_sub->motionSet(DataAdr(pG->room_data, 103), 5, 0, 0, 0);
                man_step++;
                break;
            case 1:
                if (MotionCheckCrossFrame(&pWork->man->motion, 70.0f) || (pWork->man->motion.end_state & 4)) {
                    man_state = 0;
                    man_step = 0;
                }
                break;
            }
            break;
        }
        pWork->man->setPos(man_pos);
        SceSleep(1);
    }
}

static void Evt_R61ES10_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
    case EVT_FUNC_MOVE:
    case EVT_FUNC_END:
        break;
    case EVT_FUNC_CANCEL:
        RSF_ON(pG->room_no, RSF_CANCEL_END);
        break;
    }
}

/* The result of the game and what it opens, then the title again. */
static void ending()
{
    static u32 save_sel;
    static u32 stop_flag;
    static u32 disp_flag;
    static u32 fade_time = 15;
    static char name[] = "SS/___/ada_res.dat";
    static u32 swap_margin = 0x20000;
    cDataSwap swap;

    SceEventStart(false);
    disp_flag = pG->disp_flag[0];
    pG->disp_flag[0] = 0xFFFFFFFF;
    DPF_OFF(DISP_FLAG_12);
    DPF_OFF(DISP_FLAG_14);
    DPF_OFF(DISP_FLAG_0F);
    stop_flag = pG->stop_flag[0];
    pG->stop_flag[0] = 0xFFFFFFFF;
    SPF_OFF(STOP_FLAG_08);
    SPF_OFF(STOP_FLAG_19);
    SceSleep(2);
    SceEventStart(false);

    u32 size;
    u32* data;
    setLangExt3(name + 3);
    Dvd.FileExistCheck(name, &size);
    size += sizeof(GameResult);
    size += swap_margin;
    swap.SwapOut((u32)pG->room_data, size, 0);
    IDAdaResult* result = new IDAdaResult;
    Dvd.ReadCheck(DvdReadN(name, 0, 0, 0, 0, 5, SOURCE_FILE, 1597), NULL, NULL, (u32*)&data);
    result->init(data);
    FadeKillAll();
    FadeIn(2, fade_time);
    while (!result->move()) {
        SceSleep(1);
    }
    while (!(Key.trg & 0xC0010000)) {
        SceSleep(1);
    }
    FadeOut(2, fade_time);
    while (FadeCheck(2)) {
        SceSleep(1);
    }
    AdasReport* report = new AdasReport;
    report->setReportNo(4);
    if (!Flg_ck(pSys->extra_flag, 3)) {
        result->omake_init(data, false);
        FadeIn(2, fade_time);
        while (FadeCheck(2)) {
            SceSleep(1);
        }
        cMes.MesSet(4, 100, mesBottom(), 0x01000052, 0, 0, 4);
        while (!result->omake_move()) {
            SceSleep(1);
        }
        cMes.DeleteAll();
        FadeOut(2, fade_time);
        while (FadeCheck(2)) {
            SceSleep(1);
        }
    }
    if (palger && !Flg_ck(pSys->extra_flag, 14)) {
        Flg_on(pSys->extra_flag, 14);
        result->omake_init(data, true);
        FadeIn(2, fade_time);
        while (FadeCheck(2)) {
            SceSleep(1);
        }
        cMes.MesSet(6, 100, mesBottom(), 0x01000052, 0, 0, 4);
        while (!result->omake_move()) {
            SceSleep(1);
        }
        cMes.DeleteAll();
        FadeOut(2, fade_time);
        while (FadeCheck(2)) {
            SceSleep(1);
        }
    }
    SceMesSet(0x8F, 1, 1, 100, mesBottom());
    save_sel = SceMesGetSelection();
    result->quit();
    delete result;
    swap.SwapIn();

    pG->clear_cnt++;
    if (pG->clear_cnt >= 100) {
        pG->clear_cnt = 99;
    }
    if (!Flg_ck(pSys->extra_flag, 3)) {
        Flg_on(&pSys->extra_new_flag, 8);
    }
    Flg_on(pSys->extra_flag, 3);
    if (!Flg_ck(pSys->extra_flag, 12)) {
        Flg_on(&pSys->extra_new_flag, 2);
    }
    Flg_on(pSys->extra_flag, 12);
    if (save_sel == 1) {
        CardSave(0, 18);
        SceSleep(1);
    }
    SYS_ON(SYSTEM_FLAG_05);
    SceExit();
}
