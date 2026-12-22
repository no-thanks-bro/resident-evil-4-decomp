#ifndef FILTER0D_H
#define FILTER0D_H

#include "types.h"
#include "filter.h"

class OTW;

class FILTER0D : public FILTER {
public:
    struct FIL0DFREE;

    virtual void Trans();
    virtual void Init();
    virtual void Draw();

    void blur_render(OTW*, FIL0DFREE*);
    void Render(void*);
};

void Filter0dCapture();

#endif
