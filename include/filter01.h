#ifndef FILTER01_H
#define FILTER01_H

#include "types.h"
#include "filter.h"

class OTW;

class FILTER01 : public FILTER {
public:
    struct FIL01FREE;

    virtual ~FILTER01() {}
    virtual void Trans();
    virtual void Init();
    virtual void Draw();

    static void Render(void*);
    void filter01_copy_frame(OTW*);
    void filter01_bokashi_normal(OTW*, u8, int);
    void filter01_bokashi_beautiful(OTW*, float);
};

void Filter01SetParam_CamZ(u8, float, float, u8);
void Filter01SetParam(u8, float, int, u8);

#endif
