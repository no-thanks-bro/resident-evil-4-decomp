#ifndef ESPGEN10_H
#define ESPGEN10_H

#include "types.h"
#include "espgen.h"
#include "gx.h"
#include "vec.h"

struct ESPSEQ_CONTROL;
struct cEffectCore;
struct cEspSeqHead;
struct cEspgen;
class cModel;
struct tagVec;

/* The work of kind 0x10: makes the effects of a table one after the other */
struct ESPGEN10_WORK {
    cEspSeqHead* head;
    cModel* model;            /* 0x04 */
    u32 model_no;             /* 0x08 */
    u16 time;                 /* 0x0C */
    u8 no;                    /* 0x0E: the next line of the file */
    u8 flag;                  /* 0x0F: 0x1 = does not follow the model any more, 0x2 = the place is given */
    u16 parts_no;             /* 0x10 */
    u32 seed;                 /* 0x14 */
    u8 field_0x18[8];
    Mtx mat;                  /* 0x20 */
    Vec pos;                  /* 0x60 */
    Vec ang;                  /* 0x70 */
    ESPSEQ_CONTROL control;   /* 0x80 */
    ESPSEQ_CONTROL* pControl; /* 0xB0: control, or NULL */
};

int EspgenDataSet(cEspSeqHead*, u32, cEffectCore*, u32*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*, int);
void SetEspCore(cEffectCore*, u16, u32, u8, void*, u32);
int PullEspEspgen(cEspgen**, u16, u32, u8, void*, u32, u8);
void Espgen10_Move(cEspgen*);

#endif
