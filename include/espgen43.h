#ifndef ESPGEN43_H
#define ESPGEN43_H

#include "types.h"
#include "vec.h"
#include "espgen10.h"

struct ESPSEQ_CONTROL;
struct cEspSeqHead;
struct cEspSeqTbl;
class cModel;
struct tagVec;

struct cEspgen {
    cEffectCore core;                /* 0x00 */
    u8 be_flag;                      /* 0x0C */
    u8 id;                           /* 0x0D: the kind, N of EspgenN_Move */
    u8 field_0x0e[0x2];              /* 0x0E */
    u8 field_0x10;                   /* 0x10 */
    u8 field_0x11[0xf];              /* 0x11 */
    cEspSeqTbl* field_0x20;          /* 0x20 */
    cModel* field_0x24;              /* 0x24 */
    float field_0x28;                /* 0x28 ? */
    u16 field_0x2c;                  /* 0x2C */
    u16 field_0x2e;                  /* 0x2E */
    Vec field_0x30;                  /* 0x30 ? */
    Mtx field_0x40;                  /* 0x40 */
    u8 field_0x80;                   /* 0x80 */
    u8 field_0x81;                   /* 0x81 */
    u8 field_0x82[0x2];              /* 0x82 */
    u32 field_0x84;                  /* 0x84 */
    u8 field_0x88[0x8];              /* 0x88 */
    Vec field_0x90;                  /* 0x90 */
    u8 field_0xa0;                   /* 0xA0 ? */
    u8 field_0xa1;                   /* 0xA1 ? */
    u8 field_0xa2;                   /* 0xA2 ? */
    u8 field_0xa3;                   /* 0xA3 ? */
    u8 field_0xa4[0x4];              /* 0xA4 */
    float field_0xa8;                /* 0xA8 ? */
    s32 field_0xac;                  /* 0xAC ? */
    u16 field_0xb0;                  /* 0xB0 ? */
    u16 field_0xb2;                  /* 0xB2 */
    s32 field_0xb4;                  /* 0xB4 ? */
    float field_0xb8;                /* 0xB8 */
    s32 field_0xbc;                  /* 0xBC ? */
    s32 field_0xc0;                  /* 0xC0 ? */
    s32 field_0xc4;                  /* 0xC4 ? */
    s32 field_0xc8;                  /* 0xC8 ? */
    s32 field_0xcc;                  /* 0xCC ? */
    ESPSEQ_CONTROL* field_0xd0;      /* 0xD0 */
    s32 field_0xd4;                  /* 0xD4 ? */
    u8 field_0xd8;                   /* 0xD8 ? */
    u8 field_0xd9;                   /* 0xD9 ? */
    u8 field_0xda;                   /* 0xDA ? */
    u8 field_0xdb;                   /* 0xDB ? */
    u8 field_0xdc;                   /* 0xDC ? */
    u8 field_0xdd;                   /* 0xDD ? */
    u8 field_0xde;                   /* 0xDE ? */
    u8 field_0xdf;                   /* 0xDF ? */
    u8 field_0xe0;                   /* 0xE0 ? */
    u8 field_0xe1;                   /* 0xE1 ? */
    u8 field_0xe2;                   /* 0xE2 ? */
    u8 field_0xe3;                   /* 0xE3 ? */
    u8 field_0xe4;                   /* 0xE4 ? */
    u8 field_0xe5;                   /* 0xE5 ? */
    u8 field_0xe6;                   /* 0xE6 ? */
    u8 field_0xe7;                   /* 0xE7 ? */
    float field_0xe8;                /* 0xE8 */
    float field_0xec;                /* 0xEC */
    Vec field_0xf0;                  /* 0xF0 ? */
    u8 field_0x100;                  /* 0x100 ? */
    /* size 0x110 or more */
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
