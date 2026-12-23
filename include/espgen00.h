#ifndef ESPGEN00_H
#define ESPGEN00_H

#include "types.h"
#include "coord.h"
#include "espgen.h"
#include "vec.h"

class cModel;
struct tagVec;

/* The work of kind 0: makes the effect of one line again and again. */
struct ESPGEN00_WORK {
    cEspSeqTbl* tbl;
    cModel* model;            /* 0x04 */
    u32 model_no;             /* 0x08 */
    u16 time;                 /* 0x0C */
    u16 life;                 /* 0x0E: 0 = without end */
    u8 field_0x10;
    u8 wait;                  /* 0x11: frames between two effects */
    u8 wait_count;            /* 0x12 */
    u8 num;                   /* 0x13: how many more at once */
    u32 seed;                 /* 0x14 */
    u8 gen_flag;              /* 0x18: 0x1 = spread over a circle, 0x2 = always the same random numbers */
    u8 flag;                  /* 0x19: 0x1 = does not follow the model any more, 0x2 = follows it, 0x4 = the place is given */
    u8 parts_no;              /* 0x1A */
    u8 wait_rand;             /* 0x1B */
    u8 size_change;           /* 0x1C: how these change until the end */
    u8 speed_change;          /* 0x1D */
    u8 alpha_change;          /* 0x1E */
    s8 wait_change;           /* 0x1F */
    Mtx mat;                  /* 0x20 */
    Vec pos;                  /* 0x60 */
    Vec ang;                  /* 0x70 */
    ESPSEQ_CONTROL control;   /* 0x80 */
    ESPSEQ_CONTROL* pControl; /* 0xB0: control, or NULL */
};

void espgen00_UpdateMatrix(cEspgen*);
void Espgen00_Move(cEspgen*);
int Espgen00_SetFreeWork(cEspgen*, cEspSeqTbl*, cEspSeqHead*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*, int);

#endif
