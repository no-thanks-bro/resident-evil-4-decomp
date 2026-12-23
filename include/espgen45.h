#ifndef ESPGEN45_H
#define ESPGEN45_H

#include "types.h"
#include "vec.h"

struct ESPSEQ_CONTROL;
struct cEspSeqHead;
struct cEspSeqTbl;
struct cEspgen;
class cModel;

/* The work of cEsp4c. */
struct tagESP4C_WK {
    u8 type;          /* 0x00 */
    u8 field_0x01;    /* 0x01 */
    u8 tex_id;        /* 0x02 */
    u8 flat;          /* 0x03: instead of ESPGEN_WATER_WORK::flat */
    u16 field_0x04;   /* 0x04 */
    u16 field_0x06;   /* 0x06 */
    float field_0x08; /* 0x08 */
    float field_0x0c; /* 0x0C */
    Vec ang;          /* 0x10: in radians */
    u8 flag;          /* 0x20: 0x2 = with a mask */
    u8 mask_tex_id;   /* 0x21 */
};


void Espgen45_static_init();
void Espgen45_Move(cEspgen*);
void Espgen45_Trans(cEspgen*);
cEspgen* SetWaterWork45(cEspgen*, tagVec&, tagVec&, u32, u32, float, float);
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
