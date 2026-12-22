#ifndef ESPGEN02_H
#define ESPGEN02_H

#include "types.h"

struct ESPSEQ_CONTROL;
struct cEspSeqHead;
struct cEspSeqTbl;
struct cEspgen;
class cModel;
struct tagVec;

void espgen02_UpdateMatrix(cEspgen*);
void Espgen02_Move(cEspgen*);
int Espgen02_SetFreeWork(cEspgen*, cEspSeqTbl*, cEspSeqHead*, cModel*, u32, float ((*)[3])[3], tagVec*, tagVec*, ESPSEQ_CONTROL*, int);

#endif
