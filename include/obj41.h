#ifndef OBJ41_H
#define OBJ41_H

#include "types.h"
#include "obj.h"

class cEm;
class cObj;
class cObj41;

class cObj41 : public cObj {
public:
    virtual void move();
};

int SetObj41(cEm*, u32);
void MotSetObj41(u32, cObj*, u32, u8);
int Obj41CatchCk(cObj41*);
void em3fPlSEReset();
int em3fPlSECtrl(u16*);

#endif
