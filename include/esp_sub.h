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
};

void EspCommonTrans(cEsp*);
int EspEstSetSelect(u32, u8, u32, cEsp**, int);
int EspSeqSet(cEspSeqTbl*, cEffectCore*, u32*, cModel*, float ((*)[3])[3], u32, float, cEsp**, ESPSEQ_CONTROL*, tagVec*);
int GetBlendMode(u8);
int EspTransPoly(cEsp*, tagVec*, tagVec*, _GXColor, u16);
int EspCalcViewPos(tagVec*, tagVec*, float ((*)[3])[3], int);
int EspCalcVertex3D(int (*)[3], tagVec*, tagVec*, float ((*)[3])[3], int);
int EspCalcVertex2D(int (*)[3], tagVec*, float ((*)[3])[3], int);
int EspCalcVertexScr(int (*)[3], tagVec*, float ((*)[3])[3], int, bool);
void EspTrans3D(cEsp*, int (*)[3], tagVec*, _GXColor, u16);
void EspTrans2D(cEsp*, int (*)[3], tagVec*, _GXColor, u16);
int EspCalcVertexSimmer(cEsp*, tagVec*, tagVec, float ((*)[3])[3], float, _GXColor, int);
int Esp08_CalcVertexSimmer(cEsp*, tagVec*, tagVec, float ((*)[3])[3], float, _GXColor, int&);
int Esp18_CalcVertexSimmer(cEsp*, tagVec*, tagVec*, float ((*)[3])[3]);
void EspTransMesh(cEsp*, int, int, _GXColor, u16);
void EspMTXInverse(float ((*)[3])[3], float ((*)[3])[3]);
int EspCalcVertexScissor(tagVec*, tagVec*, float ((*)[3])[3], int);
void EspTransFan(cEsp*, int, _GXColor, u16);
void EspGetScissorPos(int (*)[3], tagVec*, int, int);
void EspCommonTransVu1(cEsp*);

#endif
