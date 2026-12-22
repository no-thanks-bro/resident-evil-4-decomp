#ifndef ESPGEN00_H
#define ESPGEN00_H

#include "types.h"

struct ESPSEQ_CONTROL;
struct cEspSeqHead;
struct cEspSeqTbl;
struct cEspgen;
class cModel;
struct tagVec;

void espgen00_UpdateMatrix(cEspgen*);
void Espgen00_Move(cEspgen*);
int Espgen00_SetFreeWork(cEspgen*, cEspSeqTbl*, cEspSeqHead*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*, int);

#endif
