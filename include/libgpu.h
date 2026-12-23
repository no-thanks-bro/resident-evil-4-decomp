#ifndef LIBGPU_H
#define LIBGPU_H

#include "types.h"

/* Ordering tables: lists of addresses, the end is 0xFFFFFFFF */

void AddPrim(u32* ot, u32* prim);
void DelPrim(u32* ot, u32* prim);
void ClearOTagR(u32* ot, int num);

#endif
