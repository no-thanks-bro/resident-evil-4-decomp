#ifndef ESP_ARRAY_H
#define ESP_ARRAY_H

#include "types.h"
#include "ps2otw.h"

struct _GXColor;
class cEsp;
struct cEspSeqTbl;
struct tagVec;

class cEsp {
public:
    cEsp();
    virtual ~cEsp();
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
    virtual void Destruct();

    void* operator new(u32);
    int CommonMove();
    int ColorUpdate();
    int AnmMove();
    int ColorSet(_GXColor&);
    void ApplyMatrix(float ((*)[3])[3]);
};

int PullEsp(cEsp**, u8);
void PushEsp(cEsp*);
int EspMove();
float EspGetCameraPan();
float EspGetCameraPan2();
int EspTrans();
int EspArrayAlloc(u32);
int EspArrayFree();
void EspArrayClear();
int EspGetDmyPtr();
void EspOtSort(tagVec*, float, float, OT_TYPE, u16&);

#endif
