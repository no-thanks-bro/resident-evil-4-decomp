#ifndef LIGHT01_H
#define LIGHT01_H

#include "types.h"
#include "light.h"

class cLight;

class cLight01 : public cLight {
public:
    cLight01();
};

void Light01_Move(cLight*);

#endif
