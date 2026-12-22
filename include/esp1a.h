#ifndef ESP1A_H
#define ESP1A_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;
struct tagVec;

class cEsp1a : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp1a_Create();
void get_angle(const tagVec&, float&, float&);

#endif
