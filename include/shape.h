#ifndef SHAPE_H
#define SHAPE_H

#include "types.h"

class cModel;

/* cModelInfo::shape_flag */
enum { SHAPE_LOOP = 0x1, SHAPE_STOP = 0x2, SHAPE_REVERSE = 0x4, SHAPE_WIDE = 0x8 };
class cModelInfo;

int ShapeSet(cModelInfo*, short, u32, u32);
int ShapeMove(cModelInfo*);
void ShapeEnd(cModelInfo*);
void SetOriginalShape(cModelInfo*);
void ClrShape(cModel*);
int SetShape(cModelInfo*, float, u32);
void ResetShape(cModelInfo*, u32);
void CalculateShape_new(cModelInfo*, float, u32, u32);

#endif
