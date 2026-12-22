#ifndef OBJ_GON_H
#define OBJ_GON_H

#include "types.h"
#include "obj.h"

class cModel;
struct tagVec;

class cObjGon : public cObj {
public:
    virtual void move();

    void R0Init(cObjGon*);
    void R0Move(cObjGon*);
    void SatMove(cObjGon*, tagVec*);
    int SatMoveSub(cObjGon*, cModel*, tagVec*, tagVec*);
};

int SetObjGon(u32, u32, tagVec*, tagVec*, u32);

#endif
