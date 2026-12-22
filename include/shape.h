#ifndef SHAPE_H
#define SHAPE_H

#include "types.h"

class cModel;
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
