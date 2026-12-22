#ifndef FILTER03_H
#define FILTER03_H

#include "types.h"
#include "filter.h"

class OTW;

class FILTER03 : public FILTER {
public:
    struct FIL03FREE;

    virtual ~FILTER03() {}
    virtual void Trans();
    virtual void Init();
    virtual void Draw();

    void paste_frame(OTW*, float, float, float, float, float, u32, u32, u32);
    void glare_render(FIL03FREE*, OTW*);
    static void Render(void*);
};

void Filter03SetParam(int, u8, u8, u8, u8, int);

#endif
