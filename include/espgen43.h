#ifndef ESPGEN43_H
#define ESPGEN43_H

#include "types.h"
#include "gx.h"
#include "vec.h"

struct ESPSEQ_CONTROL;
struct cEspSeqHead;
struct cEspSeqTbl;
class cModel;

struct cEspgen;

/* The work of a surface of sand. */
struct ESPGEN43_WORK {
    Mtx mat;        /* 0x00: from the grid to the room */
    Mtx inv;        /* 0x40: back */
    u16 width;      /* 0x80: fields of the grid */
    u16 depth;      /* 0x82 */
    u8 field_0x84[4]; /* 0x84 */
    float size;     /* 0x88: of a field */
    void* buf[3];   /* 0x8C */
    u8 field_0x98[4]; /* 0x98 */
    _GXColor color; /* 0x9C */
    _GXColor rate;  /* 0xA0 */
    u8 tex_id;      /* 0xA4 */
    u8 field_0xa5;  /* 0xA5 */
};

void AddSandPower(tagVec&, float);
void GetSandHeightSub(cEspgen*);
int GetSandHeight(tagVec&, float*);
void Espgen43_Move(cEspgen*);
void Espgen43_Trans(cEspgen*);
void Espgen43_TransSub(cEspgen*);
cEspgen* SetSandWork(cEspgen*, tagVec&, tagVec&, u32, u32, float, float);
void Espgen43_Destruct(cEspgen*);
int Espgen43_SetFreeWork(cEspgen*, cEspSeqTbl*, cEspSeqHead*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*);

#endif
