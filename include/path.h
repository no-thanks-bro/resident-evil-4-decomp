#ifndef PATH_H
#define PATH_H

#include "types.h"

class cModel;
struct tagVec;

struct B_SPLINE_3_PTR {
    s32 field_0x00;                  /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    float field_0x08;                /* 0x08 */
    float field_0x0c;                /* 0x0C */
    float field_0x10;                /* 0x10 */
    float field_0x14;                /* 0x14 */
    float field_0x18;                /* 0x18 */
    float field_0x1c;                /* 0x1C */
    /* size 0x20 or more */
};

struct FUNC_PATH_PTR {
    s8 field_0x00;                   /* 0x00 ? */
    u8 field_0x01[0x6];              /* 0x01 */
    s8 field_0x07;                   /* 0x07 */
    u8 field_0x08[0x8];              /* 0x08 */
    float field_0x10;                /* 0x10 ? */
    float field_0x14;                /* 0x14 ? */
    float field_0x18;                /* 0x18 ? */
    float field_0x1c;                /* 0x1C ? */
    float field_0x20;                /* 0x20 ? */
    float field_0x24;                /* 0x24 ? */
    /* size 0x28 or more */
};

struct tagPATH_HEADER {
    u16 field_0x00;                  /* 0x00 */
    u8 field_0x02[0x2];              /* 0x02 */
    float field_0x04[6];             /* 0x04 ? */
    float field_0x1c;                /* 0x1C */
    u8 field_0x20[0x3];              /* 0x20 */
    u8 field_0x23;                   /* 0x23 ? */
    u8 field_0x24[0x27];             /* 0x24 */
    u8 field_0x4b;                   /* 0x4B ? */
    /* size 0x4C or more */
};

int PathHasWeight(tagPATH_HEADER*);
float PathGetLength(tagPATH_HEADER*);
int PathGetPos(tagPATH_HEADER*, float, u16*, tagVec*);
int PathGetPosEm(tagPATH_HEADER*, cModel*, float, u16*, tagVec*);
int PathGetMatEm(tagPATH_HEADER*, cModel*, float, u16*, float (*)[4]);
int FuncPathParametrize(FUNC_PATH_PTR*, B_SPLINE_3_PTR*);
int FuncPathCalc(FUNC_PATH_PTR*, B_SPLINE_3_PTR*, float, float*);

#endif
