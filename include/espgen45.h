#ifndef ESPGEN45_H
#define ESPGEN45_H

#include "types.h"

struct ESPSEQ_CONTROL;
struct cEspSeqHead;
struct cEspSeqTbl;
struct cEspgen;
class cModel;
struct tagVec;

struct tagESP4C_WK {
};

void Espgen45_static_init();
void Espgen45_Move(cEspgen*);
void Espgen45_Trans(cEspgen*);
int SetWaterWork45(cEspgen*, tagVec&, tagVec&, u32, u32, float, float);
void Espgen45_Destruct(cEspgen*);
int Espgen45_SetFreeWork(cEspgen*, cEspSeqTbl*, cEspSeqHead*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*);
void Estgen45SetTargetCamera(int);
void Estgen45SetTargetHeight(int);
void Estgen45SetSizeOverWrite(int);
void Estgen45SetColorOverWrite(int);
void Estgen45SetColorMul(int);
void Estgen45SetParamOverWrite(int);
void Estgen45SetTargetPos(float, float);
void Estgen45SetHeight(float);
void Estgen45SetSize(float);
void Estgen45SetColor(u8, u8, u8, u8, float, float, float, float);
void Estgen45SetParam(tagESP4C_WK*);

#endif
