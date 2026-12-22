#include "obj05.h"
#include "atari.h"
#include "esp_sub.h"
#include "include_asm.h"
#include "math.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"

#define PI 3.1415927f

INCLUDE_ASM(move__6cObj05);

void Efm05RotMatrix(cObj* obj, Mtx* parent)
{
    Mtx mat;

    PSMTXMultVec(*parent, &obj->pos, &obj->pos);
    RotMatrix(mat, obj->ang);
    PSMTXConcat(*parent, mat, mat);
    Matrix2AxisAngle(mat, obj->ang);
    mat[3][0] = 0.0f;
    mat[3][1] = 0.0f;
    mat[3][2] = 0.0f;
    PSMTXMultVec(mat, &((cObj05*)obj)->wk.center, &((cObj05*)obj)->wk.center);
}

/* inline functions */
INCLUDE_ASM(_$_6cObj05);

INCLUDE_ASM(__tf6cObj05);
