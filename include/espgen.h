#ifndef ESPGEN_H
#define ESPGEN_H

#include "types.h"
#include "vec.h"

struct cEffectCore;
struct cEspSeqTbl;
struct cEspgen;
class cModel;
struct tagVec;

struct ESPSEQ_CONTROL {
    u8 field_0x00;                   /* 0x00 ? */
    u8 field_0x01;                   /* 0x01 ? */
    u8 field_0x02;                   /* 0x02 ? */
    u8 field_0x03[0xd];              /* 0x03 */
    Vec field_0x10;                  /* 0x10 */
    float field_0x20;                /* 0x20 ? */
    float field_0x24;                /* 0x24 ? */
    u8 field_0x28;                   /* 0x28 ? */
    u8 field_0x29;                   /* 0x29 ? */
    u8 field_0x2a;                   /* 0x2A ? */
    u8 field_0x2b;                   /* 0x2B ? */
    /* size 0x30 or more */
};

struct cEspSeqHead {
    u8 field_0x00;                   /* 0x00 ? */
    u8 field_0x01;                   /* 0x01 */
    u8 field_0x02[0x4];              /* 0x02 */
    u8 field_0x06;                   /* 0x06 ? */
    u8 field_0x07;                   /* 0x07 ? */
    u16 field_0x08;                  /* 0x08 */
    u8 field_0x0a;                   /* 0x0A ? */
    u8 field_0x0b[0x1];              /* 0x0B */
    float field_0x0c;                /* 0x0C */
    float field_0x10;                /* 0x10 */
    float field_0x14;                /* 0x14 */
    float field_0x18;                /* 0x18 ? */
    float field_0x1c;                /* 0x1C ? */
    float field_0x20;                /* 0x20 ? */
    u8 field_0x24[0x34];             /* 0x24 */
    float field_0x58;                /* 0x58 ? */
    float field_0x5c;                /* 0x5C ? */
    float field_0x60;                /* 0x60 ? */
    u8 field_0x64[0xa4];             /* 0x64 */
    u8 field_0x108;                  /* 0x108 */
    u8 field_0x109;                  /* 0x109 ? */
    u8 field_0x10a;                  /* 0x10A ? */
    u8 field_0x10b[0x5];             /* 0x10B */
    s16 field_0x110;                 /* 0x110 ? */
    u8 field_0x112[0x2];             /* 0x112 */
    /* size 0x114 or more */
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
