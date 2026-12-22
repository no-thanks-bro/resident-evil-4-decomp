#ifndef ESP_SUB_H
#define ESP_SUB_H

#include "types.h"

struct ESPSEQ_CONTROL;
struct _GXColor;
struct cEffectCore;
class cEsp;
class cModel;
struct tagVec;

struct cEspSeqTbl {
    u8 field_0x00[0x1];              /* 0x00 */
    u8 field_0x01;                   /* 0x01 */
    u8 field_0x02;                   /* 0x02 */
    u8 field_0x03;                   /* 0x03 ? */
    u8 field_0x04[0x2];              /* 0x04 */
    u8 field_0x06;                   /* 0x06 */
    u8 field_0x07;                   /* 0x07 */
    s32 field_0x08;                  /* 0x08 */
    float field_0x0c;                /* 0x0C */
    float field_0x10;                /* 0x10 */
    float field_0x14;                /* 0x14 */
    float field_0x18;                /* 0x18 */
    float field_0x1c;                /* 0x1C */
    float field_0x20;                /* 0x20 */
    float field_0x24;                /* 0x24 */
    float field_0x28;                /* 0x28 */
    float field_0x2c;                /* 0x2C */
    float field_0x30;                /* 0x30 */
    float field_0x34;                /* 0x34 */
    float field_0x38;                /* 0x38 */
    float field_0x3c;                /* 0x3C */
    float field_0x40;                /* 0x40 */
    float field_0x44;                /* 0x44 */
    float field_0x48;                /* 0x48 */
    float field_0x4c;                /* 0x4C */
    float field_0x50;                /* 0x50 */
    float field_0x54;                /* 0x54 */
    float field_0x58;                /* 0x58 */
    float field_0x5c;                /* 0x5C */
    float field_0x60;                /* 0x60 */
    float field_0x64;                /* 0x64 */
    float field_0x68;                /* 0x68 */
    float field_0x6c;                /* 0x6C */
    float field_0x70;                /* 0x70 */
    float field_0x74;                /* 0x74 */
    float field_0x78;                /* 0x78 */
    float field_0x7c;                /* 0x7C */
    float field_0x80;                /* 0x80 */
    float field_0x84;                /* 0x84 */
    float field_0x88;                /* 0x88 */
    float field_0x8c;                /* 0x8C */
    float field_0x90;                /* 0x90 */
    float field_0x94;                /* 0x94 */
    float field_0x98;                /* 0x98 */
    u8 field_0x9c;                   /* 0x9C */
    u8 field_0x9d;                   /* 0x9D */
    u8 field_0x9e;                   /* 0x9E */
    u8 field_0x9f;                   /* 0x9F */
    float field_0xa0;                /* 0xA0 */
    float field_0xa4;                /* 0xA4 */
    float field_0xa8;                /* 0xA8 */
    float field_0xac;                /* 0xAC */
    u16 field_0xb0;                  /* 0xB0 */
    u16 field_0xb2;                  /* 0xB2 */
    u16 field_0xb4;                  /* 0xB4 */
    u16 field_0xb6;                  /* 0xB6 */
    u16 field_0xb8;                  /* 0xB8 */
    u16 field_0xba;                  /* 0xBA */
    u8 field_0xbc;                   /* 0xBC ? */
    u8 field_0xbd;                   /* 0xBD ? */
    u16 field_0xbe;                  /* 0xBE ? */
    u8 field_0xc0;                   /* 0xC0 */
    u8 field_0xc1[0x1];              /* 0xC1 */
    u8 field_0xc2;                   /* 0xC2 */
    u8 field_0xc3;                   /* 0xC3 ? */
    u8 field_0xc4;                   /* 0xC4 ? */
    u8 field_0xc5;                   /* 0xC5 */
    u8 field_0xc6;                   /* 0xC6 ? */
    u8 field_0xc7;                   /* 0xC7 ? */
    u8 field_0xc8;                   /* 0xC8 ? */
    u8 field_0xc9;                   /* 0xC9 ? */
    u8 field_0xca;                   /* 0xCA ? */
    u8 field_0xcb;                   /* 0xCB ? */
    s32 field_0xcc;                  /* 0xCC ? */
    s32 field_0xd0;                  /* 0xD0 ? */
    float field_0xd4;                /* 0xD4 ? */
    float field_0xd8;                /* 0xD8 */
    float field_0xdc;                /* 0xDC */
    float field_0xe0;                /* 0xE0 */
    float field_0xe4;                /* 0xE4 */
    float field_0xe8;                /* 0xE8 */
    float field_0xec;                /* 0xEC */
    float field_0xf0;                /* 0xF0 */
    float field_0xf4;                /* 0xF4 */
    float field_0xf8;                /* 0xF8 */
    u8 field_0xfc;                   /* 0xFC */
    u8 field_0xfd;                   /* 0xFD */
    u8 field_0xfe;                   /* 0xFE */
    u8 field_0xff;                   /* 0xFF ? */
    u8 field_0x100[0x4];             /* 0x100 */
    u8 field_0x104;                  /* 0x104 ? */
    u8 field_0x105;                  /* 0x105 ? */
    u8 field_0x106;                  /* 0x106 ? */
    u8 field_0x107;                  /* 0x107 ? */
    u8 field_0x108[0x3];             /* 0x108 */
    u8 field_0x10b;                  /* 0x10B */
    u8 field_0x10c;                  /* 0x10C */
    u8 field_0x10d;                  /* 0x10D */
    s8 field_0x10e;                  /* 0x10E */
    u8 field_0x10f[0x1];             /* 0x10F */
    u16 field_0x110;                 /* 0x110 */
    u8 field_0x112[0x6];             /* 0x112 */
    float field_0x118;               /* 0x118 ? */
    float field_0x11c;               /* 0x11C ? */
    float field_0x120;               /* 0x120 ? */
    u8 field_0x124;                  /* 0x124 */
    u8 field_0x125;                  /* 0x125 */
    u8 field_0x126;                  /* 0x126 */
    u8 field_0x127;                  /* 0x127 */
    u8 field_0x128;                  /* 0x128 */
    u8 field_0x129;                  /* 0x129 ? */
    u8 field_0x12a;                  /* 0x12A ? */
    u8 field_0x12b;                  /* 0x12B ? */
    /* size 0x12C or more */
};

void EspCommonTrans(cEsp*);
int EspEstSetSelect(u32, u8, u32, cEsp**, int);
int EspSeqSet(cEspSeqTbl*, cEffectCore*, u32*, cModel*, float ((*)[4])[4], u32, float, cEsp**, ESPSEQ_CONTROL*, tagVec*);
int GetBlendMode(u8);
int EspTransPoly(cEsp*, tagVec*, tagVec*, _GXColor, u16);
int EspCalcViewPos(tagVec*, tagVec*, float ((*)[4])[4], int);
int EspCalcVertex3D(int (*)[4], tagVec*, tagVec*, float ((*)[4])[4], int);
int EspCalcVertex2D(int (*)[4], tagVec*, float ((*)[4])[4], int);
int EspCalcVertexScr(int (*)[4], tagVec*, float ((*)[4])[4], int, bool);
void EspTrans3D(cEsp*, int (*)[4], tagVec*, _GXColor, u16);
void EspTrans2D(cEsp*, int (*)[4], tagVec*, _GXColor, u16);
int EspCalcVertexSimmer(cEsp*, tagVec*, tagVec, float ((*)[4])[4], float, _GXColor, int);
int Esp08_CalcVertexSimmer(cEsp*, tagVec*, tagVec, float ((*)[4])[4], float, _GXColor, int&);
int Esp18_CalcVertexSimmer(cEsp*, tagVec*, tagVec*, float ((*)[4])[4]);
void EspTransMesh(cEsp*, int, int, _GXColor, u16);
void EspMTXInverse(float ((*)[4])[4], float ((*)[4])[4]);
int EspCalcVertexScissor(tagVec*, tagVec*, float ((*)[4])[4], int);
void EspTransFan(cEsp*, int, _GXColor, u16);
void EspGetScissorPos(int (*)[4], tagVec*, int, int);
void EspCommonTransVu1(cEsp*);

#endif
