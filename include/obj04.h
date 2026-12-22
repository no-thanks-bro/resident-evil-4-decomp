#ifndef OBJ04_H
#define OBJ04_H

#include "types.h"
#include "obj.h"

class cObj;

class cObj04 : public cObj {
public:
    virtual void move();
};

void Efm04RotMatrix(cObj*, float ((*)[4])[4]);

#endif
