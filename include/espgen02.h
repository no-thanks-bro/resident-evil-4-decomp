#ifndef ESPGEN02_H
#define ESPGEN02_H

#include "types.h"
#include "coord.h"
#include "espgen.h"
#include "vec.h"

class cModel;
struct tagVec;

/* The work of kind 2: like kind 0, along a path. */
struct ESPGEN02_WORK {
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
    u8 flag;                  /* 0x19: 0x1 = does not follow the model any more, 0x2 = follows it, 0x4 = the path has a size, 0x8 = the place is given */
    u8 parts_no;              /* 0x1A */
    u8 wait_rand;             /* 0x1B */
    u8 field_0x1c[4];
    Mtx mat;                  /* 0x20 */
    Vec pos;                  /* 0x60 */
    Vec ang;                  /* 0x70 */
    u8 size_change;           /* 0x80: how these change until the end */
    u8 speed_change;          /* 0x81 */
    u8 alpha_change;          /* 0x82 */
    s8 wait_change;           /* 0x83 */
    ESPSEQ_CONTROL control;   /* 0x90 */
    ESPSEQ_CONTROL* pControl; /* 0xC0: control, or NULL */
    u8 path_no;               /* 0xC4 */
    u8 path_file;             /* 0xC5 */
    u8 path_pos;              /* 0xC6: where on it, in hundredths */
    u8 path_pos_rand;         /* 0xC7 */
    u16 path_key;             /* 0xC8: where it was found last */
    u8 path_ang_x;            /* 0xCA: 256 = one turn */
    u8 path_ang_y;            /* 0xCB */
    Vec path_scale;           /* 0xD0 */
    u8 path_flag;             /* 0xE0: 0x1, 0x2 = the effects look along the path */
};

void espgen02_UpdateMatrix(cEspgen*);
void Espgen02_Move(cEspgen*);
int Espgen02_SetFreeWork(cEspgen*, cEspSeqTbl*, cEspSeqHead*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*, int);

#endif
