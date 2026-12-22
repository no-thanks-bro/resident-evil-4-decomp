//@ PSMTXIdentity@em40:0x7e240 PSVECAdd@em40:0x7e298 PSVECSubtract@em40:0x7e2e8 PSVECScale@em40:0x7e338 PSVECMag@em40:0x7e388 TransMatrix__FPA3_fRC6tagVec@em40:0x7e5a0
#include "vu0math.h"
void use(Vec *a, Vec *b, Mtx m)
{
    PSMTXIdentity(m);
    PSVECAdd(a, b, a);
    PSVECSubtract(a, b, a);
    PSVECScale(a, b, 1.0f);
    PSVECMag(a);
    TransMatrix(m, *a);
}
