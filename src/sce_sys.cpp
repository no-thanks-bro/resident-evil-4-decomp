#include "noname.h"
#include "fade_white.h"
#include "sce_sys.h"
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "em_set.h"
#include "event.h"
#include "global.h"
#include "gx.h"
#include "libc.h"
#include "libgpu.h"
#include "main_mem.h"
#include "mes.h"
#include "pad.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2gx.h"
#include "ps2scheduler.h"
#include "ps2snd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sscrn.h"
#include "stage.h"

#define OT_END 0xFFFFFFFF

enum {
    COND_EM_FLAG,  /* the enemy of this number is dead, by the flags of the game */
    COND_AREA,     /* the camera is in this area */
    COND_EM_DEAD,  /* this enemy is dead */
    COND_FUNC,     /* this function says so */
    COND_ETC,      /* the thing of this number is broken */
    COND_ITEM      /* the item of this place is taken */
};

/* A task that starts as soon as something is true */
struct SCE_COND {
    u32 tag;
    void* func;    /* 0x4 */
    void* arg;     /* 0x8 */
    u8 task_no;    /* 0xC */
    u8 attr;       /* 0xD */
    u8 type;       /* 0xE */
    u32 param;     /* 0x10 */
};

cSceSys SceSys;
SCE_TASK* pCSceTask;
static u32 condOt[1];

static void cancelEvent();
static int checkEventCancel();

void ScenarioInit()
{
    memset(&SceSys, 0, sizeof(SceSys));
    if (SYS_CK(SYSTEM_FLAG_13)) {
        SceSys.chapter_no = 20;
    }
}

void ScenarioRoomInit()
{
    SceSys.cancel_stop_snd = 1;
    SceSys.cancel_flag_no = -1;
    SceSys.mgr_event = 0;
    SceSys.up_cut = 0;
    SceSys.event_cnt = 0;
    SceSys.field_0x6f = 0;
    SceSys.task_attr = 0;
    SceSys.cancel_on = 0;
    SceSys.jump_func = NULL;
    SceSys.jump_arg = NULL;
    SceSys.jump_func2 = NULL;
    SceSys.jump_arg2 = NULL;
    SceSys.cancel_func = NULL;
    SceSys.cancel_arg = NULL;
    SceSys.ladder_task = 0;
    SceSys.door_eff_type = 0;
    SceSys.item_get = 0;
    SceSys.chapter_end = 0;
    SCF_OFF(SCENARIO_FLAG_18);
    ScenarioTaskAllOff();
    SceInitItemEvent();
    if (!DBG_CK(DEBUG_FLAG_45)) {
        SceExecInitCondition();
        RoomData.execInitFunc(pG->room_no);
        SceSys.scheduler();
    }
    if (STA_CK(STATUS_FLAG_65)) {
        SubCharInit(1, pG->start_pos, pG->start_ang);
        SubCharCtrl(SCC_MODE_FOLLOW, 0);
    }
    EmSetFromList();
    SceAtSetSaveItem();
    SceAtRoomSet();
}

void ScenarioTaskAllOff()
{
    ClearOTagR(SceSys.ot, 16);
    memset(SceSys.task, 0, sizeof(SceSys.task));
    for (u32 i = SCE_TASK_TOP; i < SCE_TASK_TOP + SCE_TASK_NUM; i++) {
        SceKill(i);
    }
}

static void moveBefore()
{
    SceExecCheckCondition();
}

static void moveAfter()
{
    SubMissionCheck();
    SceAtCheckMoveScrAt();
}

void ScenarioMove()
{
    if (DBG_CK(DEBUG_FLAG_45)) {
        return;
    }
    moveBefore();
    if (SceSys.item_get == 0 && SceSys.chapter_end == 0) {
        if (!STA_CK(STATUS_FLAG_0B)) {
            checkEventCancel();
            RoomData.execMainFunc(pG->room_no);
        }
        if (!SPF_CK(STOP_FLAG_15)) {
            EvtMgr.Run();
        }
    } else if (STA_CK(STATUS_FLAG_56)) {
        EvtMgr.Run();
    }
    SceSys.scheduler();
    moveAfter();
}

/* The list of the tasks begins behind the one with the lowest priority. */
static SCE_TASK* getTaskTop()
{
    return (SCE_TASK*)&SceSys.ot[15];
}

static SCE_TASK* getTaskNext(SCE_TASK* st)
{
    u32 next = st->tag;

    while (next != OT_END) {
        if (next > (u32)&SceSys.ot[15]) {
            return (SCE_TASK*)next;
        }
        next = *(u32*)next;
    }
    return NULL;
}

static void delTask(TASK* task)
{
    SCE_TASK* st = getTaskTop();

    while (1) {
        st = getTaskNext(st);
        if (st == NULL) {
            break;
        }
        if (st->task == task) {
            DelPrim(&SceSys.ot[15], &st->tag);
            if (st->cancel == 1) {
                st->cancel = 0;
                SceSys.cancel_on = 0;
            }
            break;
        }
    }
}

void cSceSys::scheduler()
{
    TASK* now = pCTask;
    SCE_TASK* st;
    u32 i;

    if (SceSys.item_get == 0 && SceSys.chapter_end == 0) {
        for (i = SCE_TASK_TOP; i < SCE_TASK_TOP + SCE_TASK_NUM; i++) {
            getTask(i).done = 0;
        }
    } else {
        task[0].done = 0;
        for (i = SCE_TASK_TOP + 1; i < SCE_TASK_TOP + SCE_TASK_NUM; i++) {
            getTask(i).done = 1;
        }
    }

    st = getTaskTop();
    while ((st = getTaskNext(st)) != NULL && !SPF_CK(STOP_FLAG_08)) {
        if (st->done) {
            continue;
        }
        st->done = 1;
        pCSceTask = st;
        pCTask = st->task;
        TaskSchedulerMain(pCTask);
        if (pCTask->status == TASK_RUN) {
            delTask(pCTask);
            pCTask->status = TASK_FREE;
        }
        if (pG->r_no == 2 && read_wait) {
            pCTask = now;
            TaskSleep(1);
            now = pCTask;
            st->done = 0;
        }
        if (field_0x00 == 1) {
            pCTask = now;
            GXDrawDone();
            now = pCTask;
            st->done = 0;
            field_0x00 = 0;
        }
        st = getTaskTop();
    }
    pCTask = now;
}

SCE_TASK* SceExec(u32 no, void* func, void* arg, u8 attr, SCE_PRIORITY prio, cModel* model)
{
    TASK* task;
    SCE_TASK* st;

    if (no == 0) {
        SetTaskModelPtr(model, NULL);
        ((void (*)(void*))func)(arg);
        return NULL;
    }
    if (no >= SCE_TASK_TOP + SCE_TASK_NUM) {
        no = 0;
        for (u32 i = SCE_TASK_TOP + SCE_TASK_NUM - 1; i >= SCE_TASK_TOP + 1; i--) {
            if (Task[i].status == TASK_FREE) {
                no = i;
                break;
            }
        }
    }
    if (no < SCE_TASK_TOP || no >= SCE_TASK_TOP + SCE_TASK_NUM) {
        return NULL;
    }
    task = TaskExec(no, func, arg);
    if (task == NULL) {
        return NULL;
    }
    st = &SceSys.task[no - SCE_TASK_TOP];
    st->task = task;
    st->cancel = 0;
    AddPrim(&SceSys.ot[prio], &st->tag);
    task->priority = PRIORITY_SCE;
    SetTaskModelPtr(model, task);
    if (attr) {
        task->attr = attr;
    } else if (!SceSys.checkCTaskRange()) {
        task->attr = 1;
    } else {
        task->attr = pCTask->attr;
    }
    return st;
}

void SceSleep(u32 frames)
{
    if (SceSys.checkCTaskRange()) {
        TaskSleep(frames);
    }
}

void SceExit()
{
    if (SceSys.checkCTaskRange()) {
        delTask(pCTask);
        TaskExit();
    }
}

void SceKill(u32 no)
{
    delTask(&Task[no]);
    TaskKill(no);
}

void SceKill(SCE_TASK* st)
{
    delTask(st->task);
    TaskKill(st->task);
}

void SceKill(TASK* task)
{
    delTask(task);
    TaskKill(task);
}

void SceKill(void* (*func)(void*))
{
    SCE_TASK* st = getTaskTop();

    while ((st = getTaskNext(st)) != NULL) {
        TASK* task = st->task;
        if (task->task_func == (void*)func) {
            SceKill(task);
        }
    }
}

/* Is the task that runs one of these? */
int cSceSys::checkCTaskRange()
{
    if (pCTask == NULL) {
        return 0;
    }
    if (pCTask == CTASK_MAIN) {
        return 0;
    }
    return pCTask->no >= SCE_TASK_TOP && pCTask->no < SCE_TASK_TOP + SCE_TASK_NUM;
}

SCE_TASK* SceCTask()
{
    return pCSceTask;
}

void SceExecInitCondition()
{
    ClearOTagR(condOt, 1);
}

static int checkCondition(SCE_COND* cond)
{
    cEm* em[1];

    switch (cond->type) {
    case COND_EM_FLAG:
        if (CkEmDie(cond->param)) {
            return 1;
        }
        break;
    case COND_AREA:
        if (CamCtrl.CurrentAreaNo() == cond->param) {
            return 1;
        }
        break;
    case COND_EM_DEAD:
        em[0] = (cEm*)cond->param;
        if (em[0]->hp <= 0 && em[0]->r_no[0] == 3) {
            return 1;
        }
        break;
    case COND_FUNC:
        if (((int (*)())cond->param)() == 1) {
            return 1;
        }
        break;
    case COND_ETC:
        if (getRoomEtcBreak(cond->param, em, 1) == 1 && em[0]->hp <= 0) {
            return 1;
        }
        break;
    case COND_ITEM:
        if (SceAtPtr(cond->param) && SceAtItemFlgCk(cond->param) == 1) {
            return 1;
        }
        break;
    }
    return 0;
}

void SceExecCheckCondition()
{
    SCE_COND* cond = (SCE_COND*)condOt[0];

    while ((u32)cond != OT_END) {
        if ((u32)cond > (u32)condOt && checkCondition(cond) == 1) {
            if (cond->func) {
                SceExec(cond->task_no, cond->func, cond->arg, cond->attr, SCE_PRIORITY_2, NULL);
            }
            DelPrim(condOt, &cond->tag);
            Mem_free(cond);
        }
        cond = (SCE_COND*)cond->tag;
    }
}

void SceExecLinkCondition(u8 type, u32 param, u32 task_no, void* func, void* arg, u8 attr)
{
    SCE_COND* cond = (SCE_COND*)mem_alloc(sizeof(SCE_COND), NULL, 0, true, 13, 16);

    cond->type = type;
    cond->param = param;
    cond->task_no = task_no;
    cond->func = func;
    cond->arg = arg;
    cond->attr = attr;
    AddPrim(condOt, &cond->tag);
}

void SceExecLinkEmDead(cEm* em, u32 task_no, void* func, void* arg, u8 attr)
{
    SceExecLinkCondition(COND_EM_DEAD, (u32)em, task_no, func, arg, attr);
}

int EmMoveActiveCheck(cEm* em)
{
    if (!(em->be_flag & BE_ALIVE)) {
        return 0;
    }
    if (!(em->be_flag & BE_MOVE)) {
        return 0;
    }
    if (!(em->be_flag & BE_TRANS)) {
        return 0;
    }
    if (em->hp <= 0) {
        return 0;
    }
    return em != pPL;
}

/* The picture comes back out of black. */
inline void FadeIn(u32 time)
{
    FadeSet(0, (_GXColor){ 0, 0, 0, 0xFF }, (_GXColor){ 0, 0, 0, 0 }, time, 0, 0x80000000);
}

/* Ends the event at once: its messages, its sound and its task go. */
static void cancelEvent()
{
    u32 no;

    pG->stop_flag[0] = SceSys.cancel_stop_flag;
    cMes.DeleteAll();
    if (SceSys.cancel_stop_snd == 1) {
        SndEventStrStop(0);
    }
    if (SceSys.cancel_flag_no >= 0) {
        RMF_ON(SceSys.cancel_flag_no);
    }
    for (no = SCE_TASK_TOP; no < SCE_TASK_TOP + SCE_TASK_NUM; no++) {
        if (SceSys.task[no - SCE_TASK_TOP].cancel == 1) {
            SceKill(no);
            SceSys.task[no - SCE_TASK_TOP].cancel = 0;
            break;
        }
    }
    if (SceSys.cancel_func) {
        SceExec(no, (void*)SceSys.cancel_func, SceSys.cancel_arg, 2, SCE_PRIORITY_2, NULL);
    }
    FadeIn(10);
}

/* What happens when the player cancels the event of the task that runs: func(arg) is started then. */
void SceSetEventCancel(bool on, void* func, void* arg, int flag_no, bool stop_snd)
{
    if (on == true) {
        SceSys.cancel_on = on;
        SceCTask()->cancel = on;
    } else {
        SceSys.cancel_on = 0;
        SceCTask()->cancel = 0;
    }
    if (flag_no >= 0) {
        RMF_OFF(flag_no);
    }
    SceSys.cancel_func = (void (*)(void*))func;
    SceSys.cancel_arg = arg;
    SceSys.cancel_flag_no = flag_no;
    SceSys.cancel_stop_snd = stop_snd;
}

static int checkEventCancel()
{
    if (SceSys.cancel_on != 1) {
        return 0;
    }
    if (SndReadcheck()) {
        return 0;
    }
    if (!(Key.trg & 0x20000000)) {
        return 0;
    }
    FadeSet(0, (_GXColor){ 0, 0, 0, 0 }, (_GXColor){ 0, 0, 0, 0xFF }, 0, 0, 0);
    SceSys.cancel_stop_flag = pG->stop_flag[0];
    pG->stop_flag[0] = 0xFFFFFFFF;
    KeyStop(0x540EFCF1000);
    cancelEvent();
    SceSys.cancel_on = 0;
    SubScreenWait(20);
    return 1;
}
