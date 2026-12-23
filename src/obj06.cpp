/* A box as an object; it does nothing by itself. */
#include "obj06.h"
#include "math.h"
#include "vu0math.h"

cObjBox::cObjBox()
{
}

void cObjBox::move()
{
    RotMatrix(mat, ang);
    TransMatrix(mat, pos);
    ScaleMatrix(mat, sca);
    partsMatCalc();
    partsWorldCalc();
}
