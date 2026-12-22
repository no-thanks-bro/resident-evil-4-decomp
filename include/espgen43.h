#ifndef ESPGEN43_H
#define ESPGEN43_H

#include "types.h"

struct ESPSEQ_CONTROL;
struct cEspSeqHead;
struct cEspSeqTbl;
class cModel;
struct tagVec;

struct cEspgen {
};

void AddSandPower(tagVec&, float);
void GetSandHeightSub(cEspgen*);
int GetSandHeight(tagVec&, float*);
void Espgen43_Move(cEspgen*);
void Espgen43_Trans(cEspgen*);
void Espgen43_TransSub(cEspgen*);
int SetSandWork(cEspgen*, tagVec&, tagVec&, u32, u32, float, float);
void Espgen43_Destruct(cEspgen*);
int Espgen43_SetFreeWork(cEspgen*, cEspSeqTbl*, cEspSeqHead*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*);

#endif
