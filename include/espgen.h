#ifndef ESPGEN_H
#define ESPGEN_H

#include "types.h"
#include "gx.h"
#include "vec.h"
#include "esp_sub.h"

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

/* An effect file: this, then its lines. */
struct cEspSeqHead {
    u16 num;             /* 0x00: of its effects */
    u8 field_0x02[6];    /* 0x02 */
    u16 flag;            /* 0x08: 0x1 = follows the model */
    u8 parts_no;         /* 0x0A: the part of the model, when none is given */
    u8 field_0x0b;       /* 0x0B */
    float pos[3];        /* 0x0C */
    float ang[3];        /* 0x18: in degrees */
    u8 field_0x24[0xC];  /* 0x24 */
    cEspSeqTbl tbl[1];   /* 0x30 */
};

/* Who made an effect: to find it again when it has to be removed. */
struct cEffectCore {
    u16 flag;       /* 0x00 */
    u8 kind;        /* 0x02 */
    u8 field_0x03;  /* 0x03 */
    u32 no;         /* 0x04 */
    void* owner;    /* 0x08 */
};

/* cEspgen::be_flag */
enum {
    GEN_BE_ALIVE = 0x1,              /* in use */
    GEN_BE_DIE = 0x2                 /* to be removed */
};

/* Makes effects again and again, or is one itself (water, sand, a filter). */
struct cEspgen {
    cEffectCore core;                /* 0x00 */
    u8 be_flag;                      /* 0x0C: GEN_BE_... */
    u8 id;                           /* 0x0D: the kind */
    u8 field_0x0e;                   /* 0x0E */
    u8 moved;                        /* 0x0F: in this frame, so it is drawn */
    u8 r_no;                         /* 0x10 */
    u8 work[0x100] __attribute__((aligned(16))); /* 0x20: what it means depends on the kind */

    bool isEmpty() { return (be_flag & GEN_BE_ALIVE) == 0; }
};

void EspgenDummyMove(cEspgen*);
void EspgenInit();
int EspgenRoomInit();
u8 GetEspgenIdMax();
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
