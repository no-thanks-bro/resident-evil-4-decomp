#ifndef OBJ09_H
#define OBJ09_H

#include "types.h"
#include "obj.h"

class cObj;

class cObj09 : public cObj {
public:
    virtual void move();
};

void Obj09HitCheck(cObj*);
float LinerEquation3(float (*)[3], float*, float*);

#endif
