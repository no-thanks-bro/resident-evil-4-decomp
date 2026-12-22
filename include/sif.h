/* The connection to the I/O processor (Sony's libkernel). */
#ifndef SIF_H
#define SIF_H

#include "types.h"

extern "C" {
void sceSifInitRpc(u32 mode);
int sceSifRebootIop(const char* image);
int sceSifSyncIop();
int sceSifInitIopHeap();
int sceFsReset();
}

#endif
