#ifndef ESPGEN_H
#define ESPGEN_H

#include "types.h"

struct cEffectCore;
struct cEspSeqTbl;
struct cEspgen;
class cModel;
struct tagVec;

struct ESPSEQ_CONTROL {
};

struct cEspSeqHead {
};

void EspgenDummyMove(cEspgen*);
void EspgenInit();
int EspgenRoomInit();
int GetEspgenIdMax();
int EspgenArrayAlloc(u32);
int EspgenArrayFree();
int PullEspgen(cEspgen**);
void PushEspgen(cEspgen*);
int PullEspgenFront(cEspgen**);
void EspgenArrayClear();
int EspgenMove();
int EspgenTrans();
void EspgenDelete(u16, u8, void*);
void EspgenDeleteEvent();
int EspgenGetCallNo();
void EspgenIncCallNo();
int EspgenApplyFunc(void (*)(cEspgen*));
int EspgenSetFreeWork(cEspgen*, cEspSeqTbl*, cEspSeqHead*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*, int);
int EspgenSeqSet(cEspSeqHead*, u32, cEffectCore*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*, int);

#endif
