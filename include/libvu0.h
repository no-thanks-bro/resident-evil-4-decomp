#ifndef LIBVU0_H
#define LIBVU0_H

/* Sony's vector library */

typedef float sceVu0FVECTOR[4];
typedef int sceVu0IVECTOR[4];

extern "C" {
void sceVu0FTOI4Vector(sceVu0IVECTOR, sceVu0FVECTOR);
}

#endif
