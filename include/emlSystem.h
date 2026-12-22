#ifndef EMLSYSTEM_H
#define EMLSYSTEM_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif
int mlSysInitSoundEngine(int mode);
int mlSysSetMono(int mono);
int mlSysSetMasterVolume(int volume);
int mlSysSetBankVolume(int bank, int volume);
int mlSysSetBankFade(int bank, int volume, int time);
int mlSysResetMasterFade();
int mlSysResetBankFade(int bank);
#ifdef __cplusplus
}
#endif

#endif
