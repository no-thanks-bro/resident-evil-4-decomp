#ifndef ESPGEN44_H
#define ESPGEN44_H

#include "types.h"

struct ESPSEQ_CONTROL;
struct cEspSeqHead;
struct cEspSeqTbl;
struct cEspgen;
class cModel;
struct tagVec;

struct ESPGEN44_WORK {
    u8 type; /* 0x00: 0 = filter05, 1 = filter06 */
};

void Espgen44_Move(cEspgen*);
void Espgen44_Trans(cEspgen*);
void Espgen44_Destruct(cEspgen*);
int Espgen44_SetFreeWork(cEspgen*, cEspSeqTbl*, cEspSeqHead*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*);

#endif
