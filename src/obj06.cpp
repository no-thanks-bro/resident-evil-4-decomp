#include "obj06.h"
#include "math.h"
#include "vu0math.h"

cObjBox::cObjBox()
{
}

void cObjBox::move()
{
    RotMatrix(field_0x10, ang);
    TransMatrix(field_0x10, pos);
    ScaleMatrix(field_0x10, sca);
    partsMatCalc();
    partsWorldCalc();
}
