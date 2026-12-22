#ifndef PATH_H
#define PATH_H

#include "types.h"

class cModel;
struct tagVec;

struct B_SPLINE_3_PTR {
};

struct FUNC_PATH_PTR {
};

struct tagPATH_HEADER {
};

int PathHasWeight(tagPATH_HEADER*);
float PathGetLength(tagPATH_HEADER*);
int PathGetPos(tagPATH_HEADER*, float, u16*, tagVec*);
int PathGetPosEm(tagPATH_HEADER*, cModel*, float, u16*, tagVec*);
int PathGetMatEm(tagPATH_HEADER*, cModel*, float, u16*, float (*)[3]);
int FuncPathParametrize(FUNC_PATH_PTR*, B_SPLINE_3_PTR*);
int FuncPathCalc(FUNC_PATH_PTR*, B_SPLINE_3_PTR*, float, float*);

#endif
