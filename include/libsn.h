/* Loading code modules (SN Systems' libsn). */
#ifndef LIBSN_H
#define LIBSN_H

#include "types.h"

extern "C" {
void snInitDllSystem(void** index);
int snDllLoaded(void* module, void* result);
int snDllUnload(void* module);
}

#endif
