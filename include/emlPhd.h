#ifndef EMLPHD_H
#define EMLPHD_H

#include "types.h"


extern "C" {
void IsSafeHeadChunk();
void IsSafeProgChunk();
void IsSafeSmplChunk();
void IsSafeVagiChunk();
void GetNumSplit();
void GetPhdParam();
void CalcPhdParam();
}

#endif
