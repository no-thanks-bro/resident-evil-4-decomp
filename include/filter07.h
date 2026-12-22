#ifndef FILTER07_H
#define FILTER07_H

#include "types.h"
#include "filter.h"

class OTW;

class FILTER07 : public FILTER {
public:
    struct FIL07FREE;

    virtual ~FILTER07() {}
    virtual void Trans();
    virtual void Init();
    virtual void Draw();

    static void Render(void*);
    void filter07_init(OTW*);
    void filter07_copy_down_size(OTW*, FILTER::BUFFTYPE, u32, u32, FILTER::BUFFTYPE, u32, u32);
    void filter07_blend(OTW*, float);
    void filter07_ga_convert(OTW*);
    void filter07_trans_clut(OTW*);
    void filter07_8H(OTW*);
};

#endif
