#ifndef EMLSE_H
#define EMLSE_H

#include "types.h"


extern "C" {
void mlSeSetLfo();
void mlSeStop();
void mlSeKeyOff();
void mlSeStopAll();
void mlSeStopBankAll();
void mlSeSetRealTimeParam();
void mlSeSetEffect();
void mlSeSendBd2Spu();
void mlSeKeyOn();
void mlSeSetMMIX();
void mlSeStopGuid();
void mlSeChgGuid();
void mlSeChgID();
}

#endif
