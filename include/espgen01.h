#ifndef ESPGEN01_H
#define ESPGEN01_H

#include "types.h"

struct ESPSEQ_CONTROL;
struct cEspSeqHead;
struct cEspSeqTbl;
struct cEspgen;
class cModel;
struct tagVec;

void Espgen01_Move(cEspgen*);
void Espgen01_Trans(cEspgen*);
float GetDistAlpha(float, tagVec*);
float GetDirAlpha(float, tagVec*, tagVec*);
int Espgen01_SetFreeWork(cEspgen*, cEspSeqTbl*, cEspSeqHead*, cModel*, u32, float ((*)[3])[3], tagVec*, tagVec*, ESPSEQ_CONTROL*, int);

#endif
