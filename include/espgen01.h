#ifndef ESPGEN01_H
#define ESPGEN01_H

#include "types.h"
#include "espgen.h"
#include "vec.h"

class cModel;
struct tagVec;

/* The work of kind 1: the reflections of a light in the lens. They lie on a line through the middle of the screen. */
struct ESPGEN01_WORK {
    Vec ofs;                  /* 0x00: from the part of the model */
    Vec pos;                  /* 0x10: of the light */
    Vec dir;                  /* 0x20: where it shines to */
    float ang;                /* 0x30: half of the angle in which it is seen */
    float size;               /* 0x34: how far from the middle of the screen it is seen, 1 = up to the border */
    float scale_rate;         /* 0x38: how much the size changes with the brightness */
    float dist;               /* 0x3C: from here on it is not seen, 0 = no limit */
    u8 field_0x40[4];
    u16 field_0x44;           /* 0x44 */
    cModel* model;            /* 0x48 */
    u8 parts_no;              /* 0x4C */
    u16 flag;                 /* 0x4E: 0x1 = has a direction, 0x2 = walls hide it */
    float scr_x;              /* 0x50: on the screen */
    float scr_y;              /* 0x54 */
    u8 field_0x58[4];
    float field_0x5c;         /* 0x5C */
    u8 est_no;                /* 0x60: the effect file with the reflections */
    u8 est_file;              /* 0x61 */
    u32 seed;                 /* 0x64 */
};

void Espgen01_Move(cEspgen*);
void Espgen01_Trans(cEspgen*);
float GetDistAlpha(float, tagVec*);
float GetDirAlpha(float, tagVec*, tagVec*);
int Espgen01_SetFreeWork(cEspgen*, cEspSeqTbl*, cEspSeqHead*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*, int);

#endif
