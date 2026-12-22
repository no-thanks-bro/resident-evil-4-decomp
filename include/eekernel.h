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

extern "C" {
int CreateThread(ThreadParam* param);
int StartThread(int id, void* arg);
int DeleteThread(int id);
int TerminateThread(int id);
void ExitDeleteThread();
int WakeupThread(int id);
int ChangeThreadPriority(int id, int priority);
int GetThreadId();

int CreateSema(SemaParam* param);
int WaitSema(int id);
int SignalSema(int id);

void FlushCache(int operation);

/* The timer: 147.456 MHz */
u64 GetTimerSystemTime();
void TimerBusClock2USec(u64 clock, u32* sec, u32* usec);

int sceHiMemInit(void* start, u32 size);
void* sceHiMemAlign(u32 align, u32 size);
void sceHiMemFree(void* p);
}

#endif
