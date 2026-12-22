#ifndef FILTER06_H
#define FILTER06_H

#include "types.h"
#include "vec.h"
#include "filter.h"

class OTW;
struct tagVEC;

class cParticle06 {
public:
    Vec pos;       /* 0x00 */
    Vec speed;     /* 0x10 */
    u8 field_0x20[0x4];
    u8 alpha;      /* 0x24 */
    u8 alpha_now;  /* 0x25: weaker with the distance */

    void init(u32);
    void move();
};

class FILTER06 : public FILTER {
public:
    struct FIL06FREE;

    virtual ~FILTER06() {}
    virtual void Trans();
    virtual void Init();
    virtual void Draw();

    static void Render(void*);
    int rain_render(OTW*, FIL06FREE*);
};

extern Vec cam_vec_LR; /* the direction to the right of the camera */

void Filter06SetParam(int, u8, u8, u8, u8, float, float, tagVEC&, tagVEC&, float, u8);

#endif
