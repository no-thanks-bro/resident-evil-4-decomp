#ifndef ESP_EFM_H
#define ESP_EFM_H

#include "types.h"

struct cEffectCore;
struct cEspSeqTbl;
class cModel;
class cObj;
struct tagVec;

int GetEfmMoveIdMax();
int GetEfmMoveId(u8);
void EfmDelete(u16, u8, void*);
void EfmDeleteSub(cObj*);
void EfmDeleteEvent();
void EfmArrayClear();
int EfmSeqSet(cEspSeqTbl*, cEffectCore*, u32*, cModel*, float ((*)[4])[4], u32, float, tagVec*);
int SetEffModel(u32, u32, tagVec*, tagVec*);

#endif
