#ifndef CSEBASE_H
#define CSEBASE_H

#include "types.h"


extern "C" {
void cseSetupThrd();
void cseInitSoundEngine();
void cseExecServer();
void cseCheckVTransStatus();
void cseMemMapInit();
void cseMemMapChgPage();
void cseMemMapSetPhdAddr();
void cseTsbSetBankAddr();
void cseSendBd2Spu();
}

#endif
