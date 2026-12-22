#ifndef EMLSYSTEM_H
#define EMLSYSTEM_H

#include "types.h"


extern "C" {
void mlSysInitSoundEngine();
void mlSysSetMono();
void mlSysSetMasterVolume();
void mlSysSetBankVolume();
void mlSysSetBankFade();
void mlSysResetMasterFade();
void mlSysResetBankFade();
}

#endif
