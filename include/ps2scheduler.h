#ifndef PS2SCHEDULER_H
#define PS2SCHEDULER_H

#include "types.h"

class cModel;

enum {
    TASK_NUM = 20,
    TASK_INTERRUPT = 6 /* the one that iTaskExec() starts */
};

enum TASK_STATUS {
    TASK_FREE = 0,
    TASK_START = 1,
    TASK_SLEEP = 2,
    TASK_RUN = 3,
    TASK_WAKEUP = 4,
    TASK_SUSPEND = 0x80 /* with one of the others */
};

/* The priorities of the threads */
enum {
    PRIORITY_SCE = 22,
    PRIORITY_TASK = 23
};

struct TASK {
    void* stack;
    u8 status;   /* 0x4 */
    u8 priority; /* 0x5 */
    u8 no;       /* 0x6 */
    int thread;  /* 0x8 */
    int sema;    /* 0xC */
    u8 attr;     /* 0x10 */
    u16 suspend; /* 0x12 */
    u16 sleep;   /* 0x14 */
    u16 stackSize; /* 0x16 */
    void* arg;   /* 0x18 */
    u8 field_0x1c[0x324];
    void* func;    /* 0x340 */
    void* field_0x344;
    cModel* model; /* 0x348 */
    u32 field_0x34c;

    u32 checkAttr(u32 bit) { return ((u32)attr >> bit) & 1; }
};

extern TASK* CTASK_MAIN;
/* The task that runs */
struct CTASK {
    TASK* p;

    CTASK(TASK* task) : p(task) { }
    operator TASK*() { return p; }
    TASK* operator->() { return p; }
};
extern CTASK pCTask;
extern TASK Task[TASK_NUM];
extern u32 overflowTask;
extern int ps2_GlobalSema;
extern int ps2_SceSema;
extern int mainThreadId;

void TaskSchedulerInit();
void TaskAllClear();
int GetStackSize(u32);
bool CheckMainThread();
void TaskScheduler();
void TaskSchedulerMain(TASK*);
void TaskStackCheck();
TASK* TaskExec(u32 no, void* func, void* arg);
void TaskSleep(u32);
void TaskChain(void*, void*);
void TaskExit();
void TaskKill(u32);
void TaskKill(TASK*);
void TaskSuspend(u32);
void TaskSignal(u32);
int TaskStatus(u32);
void SetTaskModelPtr(cModel* model, TASK* task);
void iTaskScheduler();
TASK* iTaskExec(void*);
void iTaskKill();
void iTaskExit();

extern "C" {
void PPCSync();
}

#endif
