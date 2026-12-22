#ifndef PATH_H
#define PATH_H

#include "types.h"

class cModel;
struct tagVec;

struct B_SPLINE_3_POINT {
    float x;
    float y;
    float z;
};

/* A smooth curve through points: calculated once from a FUNC_PATH_PTR. */
struct B_SPLINE_3_PTR {
    int degree;                      /* 0x00 */
    int num;                         /* 0x04 */
    B_SPLINE_3_POINT point[1];       /* 0x08 */
};

struct FUNC_PATH_POINT {
    float x;
    float y;
    float z;
};

/* The points of a curve, as they stand in a file. */
struct FUNC_PATH_PTR {
    s8 degree;                       /* 0x00 */
    u8 field_0x01[0x6];              /* 0x01 */
    s8 num;                          /* 0x07 */
    u8 field_0x08[0x8];              /* 0x08 */
    FUNC_PATH_POINT point[1];        /* 0x10 */
};

struct PATH_POINT {
    float pos[3];                    /* 0x00 */
    float normal[3];                 /* 0x0C */
    float length;                    /* 0x18: of the way from its start to this point */
    u8 parts[3];                     /* 0x1C: the parts of a model that the point goes with */
    u8 parts_num;                    /* 0x1F */
    u8 weight[4];                    /* 0x20: of each of them, in percent */
    u8 field_0x24[0x4];              /* 0x24 */
    /* size 0x28 */
};

struct tagPATH_HEADER {
    u16 num;                         /* 0x00 */
    u8 field_0x02[0x2];              /* 0x02 */
    PATH_POINT point[1];             /* 0x04 */
};

int PathHasWeight(tagPATH_HEADER*);
float PathGetLength(tagPATH_HEADER*);
int PathGetPos(tagPATH_HEADER*, float, u16*, tagVec*);
int PathGetPosEm(tagPATH_HEADER*, cModel*, float, u16*, tagVec*);
int PathGetMatEm(tagPATH_HEADER*, cModel*, float, u16*, float (*)[4]);
int FuncPathParametrize(FUNC_PATH_PTR*, B_SPLINE_3_PTR*);
int FuncPathCalc(FUNC_PATH_PTR*, B_SPLINE_3_PTR*, float, float*);

#endif
