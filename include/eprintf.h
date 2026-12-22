#ifndef EPRINTF_H
#define EPRINTF_H

#include "types.h"

extern int eprintf_init;

void eprintf(int, int, u8, int, const char*, ...);

#endif
