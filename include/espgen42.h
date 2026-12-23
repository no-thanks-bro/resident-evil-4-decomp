#ifndef ESPGEN42_H
#define ESPGEN42_H

#include "types.h"
#include "gx.h"
#include "vec.h"

struct ESPSEQ_CONTROL;
struct cEspSeqHead;
struct cEspSeqTbl;
struct cEspgen;
class cModel;

/* The work of a surface of water (espgen42, espgen45). */
struct ESPGEN_WATER_WORK {
    Vec pos;          /* 0x00 */
    Mtx mat;          /* 0x10: from the grid to the room */
    Mtx inv;          /* 0x50: back */
    u16 width;        /* 0x90: fields of the grid */
    u16 depth;        /* 0x92 */
    u8 field_0x94[4]; /* 0x94 */
    float size;       /* 0x98: of a field */
    void* buf[7];     /* 0x9C */
    _GXColor color;   /* 0xB8 */
    _GXColor rate;    /* 0xBC */
    u8 type;          /* 0xC0 */
    u8 field_0xc1;    /* 0xC1 */
    u8 tex_id;        /* 0xC2 */
    u8 flat;          /* 0xC3: how much lower the waves are */
    u16 field_0xc4;   /* 0xC4 */
    u16 field_0xc6;   /* 0xC6 */
    float field_0xc8; /* 0xC8 */
    float field_0xcc; /* 0xCC */
    float height;     /* 0xD0 */
    u8 flag;          /* 0xD4: 0x1 = has an end at its sides, 0x2 = with a mask */
    u8 mask_tex_id;   /* 0xD5 */
};

extern cEspgen* g_pWater;

void EspWaterInit();
void AddWaterPower(tagVec&, float);
void Espgen42SetNoWater(int);
int GetWaterHeight(tagVec&, float*);
int GetWaterCrossPos(const tagVec&, const tagVec&, tagVec&);
void Espgen42_Move(cEspgen*);
void Espgen42_Trans(cEspgen*);
cEspgen* SetWaterWork(cEspgen*, tagVec&, tagVec&, u32, u32, float, float);
void Espgen42_Destruct(cEspgen*);
int Espgen42_SetFreeWork(cEspgen*, cEspSeqTbl*, cEspSeqHead*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*);

#endif
