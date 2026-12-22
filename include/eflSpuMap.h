#ifndef EFLSPUMAP_H
#define EFLSPUMAP_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif
int flSpuMapInit(void* map);
int flSpuMapChgPage(u32 page);
u32 flSpuMapGetBankAddr(u32 bank);
u32 flSpuMapGetEEA(int core);
#ifdef __cplusplus
}
#endif

#endif
