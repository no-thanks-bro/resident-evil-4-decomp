#ifndef ESPGEN_H
#define ESPGEN_H

#include "types.h"
#include "gx.h"
#include "vec.h"

struct cEffectCore;
struct cEspSeqTbl;
struct cEspgen;
class cModel;

/* Changes the values of an effect file. Bits of the three first members: 1 = speed, 2 = size, 4 = color. */
struct ESPSEQ_CONTROL {
    u8 set;           /* 0x00: these are used instead */
    u8 mul;           /* 0x01: multiplied */
    u8 add;           /* 0x02: added */
    Vec speed;        /* 0x10 */
    float width;      /* 0x20 */
    float height;     /* 0x24 */
    _GXColor color;   /* 0x28 */
};

struct cEspSeqHead {
    u16 num;          /* 0x00: of its effects */
    u8 field_0x02[8];
    u8 parts_no;      /* 0x0A: the part of the model, when none is given */
    u8 field_0x0b;
    float pos[3];     /* 0x0C */
    float ang[3];     /* 0x18: in degrees */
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
