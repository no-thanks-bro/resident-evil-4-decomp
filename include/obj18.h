#ifndef OBJ18_H
#define OBJ18_H

#include "types.h"
#include "obj.h"

class cEm;
class cModel;
class cObj;
struct tagVec;

enum OBJ18_TYPE { OBJ18_TYPE_0 };

class cObj18 : public cObj {
public:
    virtual void move();
};

int SetObj18(u32, u32, tagVec*, tagVec*, OBJ18_TYPE);
int DelObj18(cObj*);
void OyaSetObj18(cObj*, cEm*, u32);
int obj18GetOya(cModel**, cObj*);
void Obj18CmfSet(cObj*, u32);
int Obj18CmfGet(cObj*);

#endif
