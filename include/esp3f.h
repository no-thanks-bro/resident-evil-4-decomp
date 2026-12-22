#ifndef ESP3F_H
#define ESP3F_H

#include "types.h"
#include "esp_array.h"

struct cEffectCore;
class cEsp;
struct cEspSeqTbl;

class cEsp3f : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
    virtual void Destruct();
};

int Esp3f_Create();
int Esp3f_Alloc(u32, u32, cEsp**, cEffectCore*);
int Esp3f_GetVecPtr(cEsp*, u32);

#endif
