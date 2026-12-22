#ifndef ESP00_H
#define ESP00_H

#include "types.h"
#include "esp_array.h"

class cEsp00 : public cEsp {
public:
    virtual void move();
};

cEsp* Esp00_Create();

#endif
