#ifndef ESPGEN10_H
#define ESPGEN10_H

#include "types.h"

struct ESPSEQ_CONTROL;
struct cEspSeqHead;
struct cEspgen;
class cModel;
struct tagVec;

struct cEffectCore {
};

int EspgenDataSet(cEspSeqHead*, u32, cEffectCore*, u32*, cModel*, u32, float ((*)[3])[3], tagVec*, tagVec*, ESPSEQ_CONTROL*, int);
void SetEspCore(cEffectCore*, u16, u32, u8, void*, u32);
int PullEspEspgen(cEspgen**, u16, u32, u8, void*, u32, u8);
void Espgen10_Move(cEspgen*);

#endif
