#ifndef COORD_H
#define COORD_H

#include "types.h"
#include "unit.h"

class cCoord : public cUnit {
public:
    virtual void matUpdate();    // inline
};

#endif
