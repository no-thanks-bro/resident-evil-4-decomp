/* Functions of the C library that the game calls. */
#ifndef LIBC_H
#define LIBC_H

#include "types.h"
#include "eekernel.h"

typedef struct FILE FILE;

/* The state of the library; only its start is known here. */
struct _reent {
    int _errno;
    FILE* _stdin;
    FILE* _stdout;
    FILE* _stderr;
};

#define stderr (_impure_ptr->_stderr)

#ifdef __cplusplus
extern "C" {
#endif
extern struct _reent* _impure_ptr;

void* memset(void* p, int value, u32 size);
void* memcpy(void* to, const void* from, u32 size);
void* memmove(void* to, const void* from, u32 size);
char* strcpy(char* to, const char* from);
char* strcat(char* to, const char* from);
char* strchr(const char* s, int c);
char* strrchr(const char* s, int c);
char* strncpy(char* to, const char* from, u32 size);
u32 strlen(const char* s);
char* strupr(char* s);
void* memalign(u32 align, u32 size);
double log10(double x);
void free(void* p);
int strcmp(const char* a, const char* b);
int strncmp(const char* a, const char* b, u32 size);
char* strstr(const char* text, const char* part);
void exit(int status);
void abort();
int puts(const char* s);
void qsort(void* list, u32 num, u32 size, int (*compare)(const void*, const void*));

double pow(double x, double y);
double strtod(const char* str, char** end);
float fabsf(float x);
float sqrtf(float x);
float sinf(float x);
float cosf(float x);
float asinf(float x);
float acosf(float x);

int sprintf(char* to, const char* format, ...);
int fprintf(FILE* file, const char* format, ...);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
inline double atof(const char* str) { return strtod(str, NULL); }
#endif

#endif
