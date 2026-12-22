#ifndef ESPGEN10_H
#define ESPGEN10_H

#include "types.h"

struct ESPSEQ_CONTROL;
struct cEspSeqHead;
struct cEspgen;
class cModel;
struct tagVec;

struct cEffectCore {
    u16 field_0x00;                  /* 0x00 */
    u8 field_0x02;                   /* 0x02 */
    u8 field_0x03;                   /* 0x03 */
    u8 field_0x04;                   /* 0x04 ? */
    u8 field_0x05[0x3];              /* 0x05 */
    void* field_0x08;                /* 0x08 */
    u8 field_0x0c;                   /* 0x0C */
    u8 field_0x0d;                   /* 0x0D */
    u8 field_0x0e;                   /* 0x0E */
    u8 field_0x0f;                   /* 0x0F ? */
    /* size 0x10 or more */
};

int EspgenDataSet(cEspSeqHead*, u32, cEffectCore*, u32*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*, int);
void SetEspCore(cEffectCore*, u16, u32, u8, void*, u32);
int PullEspEspgen(cEspgen**, u16, u32, u8, void*, u32, u8);
void Espgen10_Move(cEspgen*);

#endif
