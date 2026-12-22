#ifndef PS2SCHEDULER_H
#define PS2SCHEDULER_H

#include "types.h"

class cModel;

struct TASK {
};

void TaskSchedulerInit();
void TaskAllClear();
int GetStackSize(u32);
int CheckMainThread();
void TaskScheduler();
void TaskSchedulerMain(TASK*);
int TaskExec(u32, void*, void*);
void TaskSleep(u32);
void TaskChain(void*, void*);
void TaskExit();
void TaskKill(u32);
void TaskKill(TASK*);
void TaskSuspend(u32);
void TaskSignal(u32);
int TaskStatus(u32);
void SetTaskModelPtr(cModel*, TASK*);
void iTaskScheduler();
int iTaskExec(void*);
void iTaskKill();
void iTaskExit();

extern "C" {
void PPCSync();
}

#endif
