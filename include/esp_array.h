#ifndef ESP_ARRAY_H
#define ESP_ARRAY_H

#include "types.h"
#include "vec.h"
#include "espgen10.h"
#include "ps2otw.h"

class cModel;
struct _GXColor;
class cEsp;
struct cEspSeqTbl;
struct tagVec;

class cEsp {
public:
    cEffectCore field_0x00;          /* 0x00 */
    u8 field_0x10;                   /* 0x10 */
    u8 field_0x11;                   /* 0x11 ? */
    u8 field_0x12[0x1];              /* 0x12 */
    u8 field_0x13;                   /* 0x13 */
    u16 field_0x14;                  /* 0x14 */
    u16 field_0x16;                  /* 0x16 */
    s32 field_0x18;                  /* 0x18 */
    cModel* field_0x1c;              /* 0x1C */
    Vec field_0x20;                  /* 0x20 ? */
    Vec field_0x30;                  /* 0x30 */
    Vec field_0x40;                  /* 0x40 */
    float field_0x50;                /* 0x50 */
    u8 field_0x54[0xc];              /* 0x54 */
    Vec field_0x60;                  /* 0x60 ? */
    Vec field_0x70;                  /* 0x70 */
    Vec field_0x80;                  /* 0x80 */
    float field_0x90;                /* 0x90 */
    float field_0x94;                /* 0x94 */
    float field_0x98;                /* 0x98 */
    float field_0x9c;                /* 0x9C */
    float field_0xa0;                /* 0xA0 */
    u8 field_0xa4;                   /* 0xA4 */
    u8 field_0xa5;                   /* 0xA5 */
    u8 field_0xa6;                   /* 0xA6 */
    u8 field_0xa7;                   /* 0xA7 */
    float field_0xa8;                /* 0xA8 */
    float field_0xac;                /* 0xAC */
    float field_0xb0;                /* 0xB0 */
    float field_0xb4;                /* 0xB4 */
    float field_0xb8;                /* 0xB8 */
    float field_0xbc;                /* 0xBC */
    float field_0xc0;                /* 0xC0 */
    float field_0xc4;                /* 0xC4 */
    u16 field_0xc8;                  /* 0xC8 ? */
    u16 field_0xca;                  /* 0xCA ? */
    u16 field_0xcc;                  /* 0xCC */
    u16 field_0xce;                  /* 0xCE */
    u16 field_0xd0;                  /* 0xD0 */
    u16 field_0xd2;                  /* 0xD2 */
    u8 field_0xd4;                   /* 0xD4 */
    u8 field_0xd5;                   /* 0xD5 ? */
    u16 field_0xd6;                  /* 0xD6 ? */
    float field_0xd8;                /* 0xD8 ? */
    u8 field_0xdc[0x4];              /* 0xDC */
    Mtx field_0xe0;                  /* 0xE0 */
    u8 field_0x120;                  /* 0x120 */
    u8 field_0x121;                  /* 0x121 */
    u16 field_0x122;                 /* 0x122 ? */
    u8 field_0x124;                  /* 0x124 */
    u8 field_0x125;                  /* 0x125 */
    u8 field_0x126;                  /* 0x126 */
    u8 field_0x127[0x1];             /* 0x127 */
    OTW field_0x128;                 /* 0x128 */
    u8 field_0x140[0x4];             /* 0x140 */
    s16 field_0x144;                 /* 0x144 ? */
    s16 field_0x146;                 /* 0x146 */
    /* 0x148: virtual table */
    /* size 0x150 or more */

    cEsp();
    virtual ~cEsp();
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
    virtual void Destruct();

    void* operator new(u32);
    int CommonMove();
    int ColorUpdate();
    int AnmMove();
    int ColorSet(_GXColor&);
    void ApplyMatrix(float ((*)[4])[4]);
};

int PullEsp(cEsp**, u8);
void PushEsp(cEsp*);
int EspMove();
float EspGetCameraPan();
float EspGetCameraPan2();
int EspTrans();
int EspArrayAlloc(u32);
int EspArrayFree();
void EspArrayClear();
cEsp* EspGetDmyPtr();
void EspOtSort(tagVec*, float, float, OT_TYPE, u16&);

#endif
