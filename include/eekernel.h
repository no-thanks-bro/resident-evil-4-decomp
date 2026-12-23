/* The kernel of the main processor (Sony's libkernel). */
#ifndef EEKERNEL_H
#define EEKERNEL_H

#include "types.h"

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    u32 attr;
    u32 option;
};

struct ThreadParam {
    int status;
    void (*entry)(void*);
    void* stack;
    int stackSize;
    void* gpReg;
    int initPriority;
    int currentPriority;
    u32 attr;
    u32 option;
    int waitType;
    int waitId;
    int wakeupCount;
};

typedef struct SemaParam SemaParam;
typedef struct ThreadParam ThreadParam;

#ifdef __cplusplus
extern "C" {
#endif
int CreateThread(ThreadParam* param);
int StartThread(int id, void* arg);
int DeleteThread(int id);
int TerminateThread(int id);
void ExitDeleteThread();
int WakeupThread(int id);
int ChangeThreadPriority(int id, int priority);
int GetThreadId();
int ReferThreadStatus(int id, ThreadParam* param);
int SleepThread();
int iWakeupThread(int id);
int DelayThread(u32 usec);

int CreateSema(SemaParam* param);
int WaitSema(int id);
int SignalSema(int id);
int iSignalSema(int id);
int iPollSema(int id);
int iReferSemaStatus(int id, SemaParam* param);

/* Functions that are called by an interrupt */
#define INTC_TIM0 9
int AddIntcHandler(int cause, int (*handler)(int), int next);
int RemoveIntcHandler(int cause, int id);
int EnableIntc(int cause);
int DisableIntc(int cause);

int DIntr();
int EIntr();
int QueryIntrContext();

void FlushCache(int operation);

/* The timer: 147.456 MHz */
u64 GetTimerSystemTime();
void TimerBusClock2USec(u64 clock, u32* sec, u32* usec);

int sceHiMemInit(void* start, u32 size);
void* sceHiMemAlign(u32 align, u32 size);
void sceHiMemFree(void* p);

/* Counters that call a function when they reach a value */
int sceTimerInit(int mode);
int sceTimerGetPreScaleFactor();
int sceTimerAllocCounter();
int sceTimerSetHandler(int counter, u32 count, int (*handler)(int, u32, u32, void*), void* arg);
int sceTimerSetCount(int counter, u32 count);
int sceTimerStartCounter(int counter);

/* The global pointer, for ThreadParam */
extern u8 _gp[];
#ifdef __cplusplus
}
#endif

#endif
