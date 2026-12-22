#ifndef CSEBASE_H
#define CSEBASE_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif
int cseSetupThrd(int priority);
int cseInitSoundEngine(int mode);
int cseExecServer();
int cseCheckVTransStatus(int mode);
int cseMemMapInit(void* map);
int cseMemMapChgPage(u32 page);
int cseMemMapSetPhdAddr(u32 bank, void* phd);
int cseTsbSetBankAddr(int bank, void* tsb);
int cseSendBd2Spu(void* bd, u32 size, u32 bank, u32 offset);
#ifdef __cplusplus
}
#endif

#endif
