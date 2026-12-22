/* Functions of the C library and the kernel that the game calls. */
#ifndef LIBC_H
#define LIBC_H

#include "types.h"

extern "C" {
void* memset(void* p, int value, u32 size);
void* memcpy(void* to, const void* from, u32 size);
char* strcpy(char* to, const char* from);
int strcmp(const char* a, const char* b);

void FlushCache(int operation);
}

#endif
