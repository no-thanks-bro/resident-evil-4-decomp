#ifndef EMLTSB_H
#define EMLTSB_H

#include "types.h"


extern "C" {
void mlTsbInit();
void mlTsbExecServer();
void mlTsbSetBankAddr();
void mlTsbGetDataAddr();
void mlTsbRequest();
}

#endif
