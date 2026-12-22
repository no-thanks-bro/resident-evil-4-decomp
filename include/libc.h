/* Functions of the C library that the game calls. */
#ifndef LIBC_H
#define LIBC_H

#include "types.h"
#include "eekernel.h"

#ifdef __cplusplus
extern "C" {
#endif
void* memset(void* p, int value, u32 size);
void* memcpy(void* to, const void* from, u32 size);
char* strcpy(char* to, const char* from);
int strcmp(const char* a, const char* b);
int strncmp(const char* a, const char* b, u32 size);
void exit(int status);
#ifdef __cplusplus
}
#endif

#endif
