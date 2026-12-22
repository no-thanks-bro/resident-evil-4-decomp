#ifndef FILTER00_H
#define FILTER00_H

#include "types.h"
#include "filter.h"

class OTW;

class FILTER00 : public FILTER {
public:
    struct FIL00FREE;

    virtual ~FILTER00() {}
    virtual void Trans();
    virtual void Init();
    virtual void Draw();

    void blur_render(OTW*, FIL00FREE*);
    void eff_spread(OTW*, FIL00FREE*);
    void contrast(OTW*, FIL00FREE*);
    static void Render(void*);
};

void Filter00SetContrast(u8, u8, u8);
void Filter00SetAlpha(u8);
void Filter00SetPower(s8);
void Filter00SetType(u8);
void Filter00SetAddSpread(u8, int, u8, u8, u8, u8, u8, float, float, float, u32);

#endif
