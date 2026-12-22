#ifndef EMLMEMMAP_H
#define EMLMEMMAP_H

#include "types.h"


extern "C" {
void mlMemMapInit();
void mlMemMapChgPage();
void mlMemMapGetBankAddr();
void mlMemMapGetEEA();
void mlMemMapSetPhdAddr();
void mlMemMapGetPhdAddr();
}

#endif
