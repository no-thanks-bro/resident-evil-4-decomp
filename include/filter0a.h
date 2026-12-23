#ifndef FILTER0A_H
#define FILTER0A_H

#include "types.h"
#include "filter.h"

class OTW;

class FILTER0A : public FILTER {
public:
    virtual ~FILTER0A() {}
    virtual void Trans();
    virtual void Init();
    virtual void Draw();

    static void Render(void*);
    void filter0a_init(OTW*);
    void filter0a_copy_down_size(OTW*, FILTER::BUFFTYPE, u32, u32, FILTER::BUFFTYPE, u32, u32);
    void filter0a_copy_up_size(OTW*, FILTER::BUFFTYPE, u32, u32, FILTER::BUFFTYPE, u32, u32);
    void filter0a_bokashi(OTW*, float, float);
    void filter0a_mask_texture(OTW*, u64);
    void filter0a_mask_blend(OTW*);
};

extern u8 use_filter0a;
extern u8 filter0a_mask_flag;
extern u8 filter0a_mask_id;
extern u8 filter0a_mask_alpha;

#endif
