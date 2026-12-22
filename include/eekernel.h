/* The kernel of the main processor (Sony's libkernel). */
#ifndef EEKERNEL_H
#define EEKERNEL_H

#include "types.h"

extern "C" {
void FlushCache(int operation);

/* The timer: 147.456 MHz */
u64 GetTimerSystemTime();
void TimerBusClock2USec(u64 clock, u32* sec, u32* usec);

int sceHiMemInit(void* start, u32 size);
void* sceHiMemAlign(u32 align, u32 size);
void sceHiMemFree(void* p);
}

#endif
