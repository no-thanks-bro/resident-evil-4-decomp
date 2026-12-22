#ifndef FILTER09_H
#define FILTER09_H

#include "types.h"
#include "filter.h"

class OTW;

class FILTER09 : public FILTER {
public:
    struct FIL09FREE;

    virtual ~FILTER09() {}
    virtual void Trans();
    virtual void Init();
    virtual void Draw();

    void fade_render(FIL09FREE*, OTW*);
    void draw_scrn(OTW*, float, u8, float);
    static void Render(void*);
};

void Filter09GetEFB();
void Filter09SetbUse(int, int);
int Filter09GetbUse();

#endif
