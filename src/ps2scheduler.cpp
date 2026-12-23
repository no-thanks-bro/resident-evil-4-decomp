/* The tasks of the game: threads that take their turn once a frame. */
#include "ps2scheduler.h"
#include "eekernel.h"
#include "global.h"
#include "libc.h"
#include "libgraph.h"
#include "main_mem.h"
#include "new.h"
#include "ps2_dma.h"
#include "ps2os.h"

extern u8 _gp[];

TASK* CTASK_MAIN = (TASK*)0xFFFFFFFF;
static int interruptTask = 0;
TASK* pCTask = CTASK_MAIN;
TASK Task[TASK_NUM];
u32 overflowTask;
int ps2_GlobalSema;
int ps2_SceSema;
int mainThreadId;
ThreadParam threadParam;

inline void TaskFree(TASK* task)
{
    task->status = TASK_FREE;
    task->suspend = 0;
}

extern "C" void PPCSync()
{
    PS2DMA::SyncPath();
    PS2DMA::GSWait();
}

void TaskSchedulerInit()
{
    SemaParam sema;
    u32 size = 0;
    u32 i;

    mainThreadId = GetThreadId();
    ChangeThreadPriority(mainThreadId, 24);
    sema.maxCount = 1;
    sema.initCount = 0;
    ps2_GlobalSema = CreateSema(&sema);
    ps2_SceSema = CreateSema(&sema);
    for (i = 0; i < TASK_NUM; i++) {
        Task[i].stackSize = GetStackSize(i);
        size += Task[i].stackSize;
    }
    u8* stack = (u8*)mem_alloc(size, NULL, 0, true, 13, 0x10);
    memset(stack, 0xB3, size);
    for (i = 0; i < TASK_NUM; i++) {
        memset(stack, 0xB0 + i, Task[i].stackSize);
        Task[i].stack = stack;
        Task[i].no = i;
        Task[i].thread = -1;
        Task[i].suspend = 0;
        Task[i].status = TASK_FREE;
        Task[i].sema = CreateSema(&sema);
        stack = (u8*)Task[i].stack + Task[i].stackSize;
    }
    interruptTask = 0;
}

void TaskAllClear()
{
    for (u32 i = 0; i < TASK_NUM; i++) {
        TaskKill(i);
    }
    interruptTask = 0;
}

int GetStackSize(u32 no)
{
    if (no != 4) {
        return no <= 6 ? 0x2000 : 0x1600;
    }
    return 0x3000;
}

bool CheckMainThread()
{
    return mainThreadId == GetThreadId();
}

void TaskScheduler()
{
    pCTask = Task;
    for (u32 i = 0; i < 7; i++) {
        if (i != TASK_INTERRUPT) {
            pCTask = &Task[i];
            TaskSchedulerMain(&Task[i]);
        }
    }
}

/* Lets a task run until it gives the semaphore back. */
void TaskSchedulerMain(TASK* task)
{
    if (TaskStatus(4) != TASK_FREE) {
        if (task >= &Task[7] || task == &Task[0]) {
            return;
        }
    }
    if (STA_CK(STATUS_FLAG_23) && !task->checkAttr(1)) {
        return;
    }
    if (STA_CK(STATUS_FLAG_0B) && !task->checkAttr(2)) {
        return;
    }
    switch (task->status) {
    case TASK_WAKEUP:
        task->status = TASK_START;
        WakeupThread(task->thread);
        break;
    case TASK_START:
        threadParam.entry = (void (*)(void*))task->func;
        threadParam.stack = task->stack;
        threadParam.stackSize = task->stackSize;
        threadParam.gpReg = _gp;
        threadParam.initPriority = task->priority;
        task->thread = CreateThread(&threadParam);
        task->status = TASK_RUN;
        StartThread(task->thread, task->arg);
        if (task->priority == PRIORITY_SCE) {
            WaitSema(ps2_SceSema);
        } else {
            WaitSema(ps2_GlobalSema);
        }
        break;
    case TASK_SLEEP:
        if (--task->sleep == 0) {
            task->status = TASK_RUN;
            SignalSema(task->sema);
            if (task->priority != PRIORITY_SCE) {
                WaitSema(ps2_GlobalSema);
            } else {
                WaitSema(ps2_SceSema);
            }
        }
        break;
    }
}

/* Stops the game when the task that runs has used its stack up to the last byte.
   GUESS: the game removed this function; known are only its texts and the variable overflowTask. */
void TaskStackCheck()
{
    if (*(u8*)pCTask->stack != 0xB0 + pCTask->no) {
        overflowTask = pCTask->no;
        OSReport("***************************************\n");
        OSReport("Stack overflow in Thread %d !!\n", overflowTask);
        OSReport("***************************************\n");
        OSPanic("D:/ps2/Bio4/Prog/ps2scheduler.cpp", __LINE__, "End of biohazard4");
    }
}

TASK* TaskExec(u32 no, void* func, void* arg)
{
    if (TaskStatus(no) != TASK_FREE) {
        return NULL;
    }
    TASK* task = &Task[no];
    task->func = func;
    task->task_func = func;
    task->status = TASK_START;
    task->arg = arg;
    task->attr = 6;
    task->priority = PRIORITY_TASK;
    return task;
}

void TaskSleep(u32 frames)
{
    pCTask->sleep = frames;
    pCTask->status = (pCTask->status & TASK_SUSPEND) | TASK_SLEEP;
    if (pCTask->priority != PRIORITY_SCE) {
        SignalSema(ps2_GlobalSema);
    } else {
        SignalSema(ps2_SceSema);
    }
    WaitSema(pCTask->sema);
}

void TaskChain(void* func, void* arg)
{
    pCTask->func = func;
    pCTask->task_func = func;
    pCTask->status = TASK_START;
    pCTask->arg = arg;
    if (pCTask->priority != PRIORITY_SCE) {
        SignalSema(ps2_GlobalSema);
    } else {
        SignalSema(ps2_SceSema);
    }
    ExitDeleteThread();
}

void TaskExit()
{
    if (CheckMainThread()) {
        OSReport("ERROR!!! Main Thread Exit.");
        while (true) {
            sceGsSyncV(0);
        }
    }
    TaskFree(pCTask);
    if (pCTask->priority != PRIORITY_SCE) {
        SignalSema(ps2_GlobalSema);
    } else {
        SignalSema(ps2_SceSema);
    }
    ExitDeleteThread();
}

void TaskKill(u32 no)
{
    TASK* task = &Task[no];

    if (task->status != TASK_FREE) {
        if (task->status != TASK_START) {
            TerminateThread(task->thread);
            DeleteThread(task->thread);
        }
        TaskFree(task);
    }
}

void TaskKill(TASK* task)
{
    if (task->status != TASK_FREE) {
        if (task->status != TASK_START) {
            TerminateThread(task->thread);
            DeleteThread(task->thread);
        }
        TaskFree(task);
    }
}

void TaskSuspend(u32 no)
{
    Task[no].suspend++;
    Task[no].status |= TASK_SUSPEND;
}

void TaskSignal(u32 no)
{
    TASK* task = &Task[no];

    if (task->suspend != 0) {
        if (--task->suspend == 0) {
            task->status &= ~TASK_SUSPEND;
        }
    }
}

int TaskStatus(u32 no)
{
    return Task[no].status;
}

void SetTaskModelPtr(cModel* model, TASK* task)
{
    if (task == NULL) {
        pCTask->model = model;
    } else {
        task->model = model;
    }
}

void iTaskScheduler()
{
    if (interruptTask == 1) {
        TASK* task = &Task[TASK_INTERRUPT];
        pCTask = task;
        task->status &= ~TASK_SUSPEND;
        TaskSchedulerMain(task);
        pCTask = NULL;
    }
}

TASK* iTaskExec(void* func)
{
    if (interruptTask == 0) {
        interruptTask = 1;
        TASK* task = TaskExec(TASK_INTERRUPT, func, NULL);
        task->priority = 20;
        return task;
    }
    return NULL;
}

void iTaskKill()
{
    interruptTask = 0;
    TaskKill(&Task[TASK_INTERRUPT]);
}

void iTaskExit()
{
    interruptTask = 0;
    TaskExit();
}
