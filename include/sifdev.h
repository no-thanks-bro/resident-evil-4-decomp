/* Files and modules through the I/O processor (Sony's libkernel). */
#ifndef SIFDEV_H
#define SIFDEV_H

#include "types.h"

#define SCE_RDONLY 1

#define SCE_SEEK_SET 0
#define SCE_SEEK_CUR 1
#define SCE_SEEK_END 2

extern "C" {
int sceOpen(const char* name, int flag, ...);
int sceClose(int fd);
int sceLseek(int fd, int offset, int whence);
int sceRead(int fd, void* buf, int size);
int sceSifLoadModuleBuffer(void* addr, int args, const char* argp);
}

#endif
