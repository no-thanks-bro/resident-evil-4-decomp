#ifndef FILTER06_H
#define FILTER06_H

#include "types.h"
#include "filter.h"

class OTW;
struct tagVEC;

class cParticle06 {
public:
    void init(u32);
    void move();
};

class FILTER06 : public FILTER {
public:
    struct FIL06FREE;

    virtual void Trans();
    virtual void Init();
    virtual void Draw();

    void Render(void*);
    int rain_render(OTW*, FIL06FREE*);
};

void Filter06SetParam(int, u8, u8, u8, u8, float, float, tagVEC&, tagVEC&, float, u8);

#endif
