#ifndef OBJ05_H
#define OBJ05_H

#include "types.h"
#include "obj.h"

class cObj;

class cObj05 : public cObj {
public:
    virtual void move();
};

void Efm05RotMatrix(cObj*, float ((*)[4])[4]);

#endif
