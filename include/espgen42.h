#ifndef ESPGEN42_H
#define ESPGEN42_H

#include "types.h"

struct ESPSEQ_CONTROL;
struct cEspSeqHead;
struct cEspSeqTbl;
struct cEspgen;
class cModel;
struct tagVec;

void EspWaterInit();
void AddWaterPower(tagVec&, float);
void Espgen42SetNoWater(int);
int GetWaterHeight(tagVec&, float*);
int GetWaterCrossPos(const tagVec&, const tagVec&, tagVec&);
void Espgen42_Move(cEspgen*);
void Espgen42_Trans(cEspgen*);
cEspgen* SetWaterWork(cEspgen*, tagVec&, tagVec&, u32, u32, float, float);
void Espgen42_Destruct(cEspgen*);
int Espgen42_SetFreeWork(cEspgen*, cEspSeqTbl*, cEspSeqHead*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*);

#endif
