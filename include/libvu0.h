#ifndef LIBVU0_H
#define LIBVU0_H

/* Sony's vector library */

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef int sceVu0IVECTOR[4] __attribute__((aligned(16)));

extern "C" {
void sceVu0FTOI4Vector(sceVu0IVECTOR, sceVu0FVECTOR);
void sceVu0FTOI0Vector(sceVu0IVECTOR, sceVu0FVECTOR);
}

#endif
