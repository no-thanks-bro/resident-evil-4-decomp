#ifndef CSEAPI_H
#define CSEAPI_H

#include "types.h"


extern "C" {
void CseSetupThrd(int priority);
void CseInit();
void CseExecServer();
void CseSetSoundMode();
void CseSetMasterVolume();
void CseRegistMemMap();
void CseChangeMemMapPage();
void CseRegistPhd();
void CseRegistTsb();
void CseDownloadBd();
void CseCheckDownloadStatus();
void CseResetMasterFade();
void CseSetBankFade();
void CseResetBankFade();
void CseSetEffect();
void CseSeStopAll();
void CseSeStopBankAll();
void CseSeStopGuid();
}

#endif
