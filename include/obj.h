#ifndef OBJ_H
#define OBJ_H

#include "types.h"
#include "manager.h"
#include "model.h"

class cObj;

class cObjMgr : public cManager<cObj> {
public:
    enum ID { ID_0 };

    cObjMgr();
    virtual void* memAlloc(u32);    // inline
    virtual void memFree(void*);    // inline
    virtual void memClear(void*, u32);    // inline
    virtual void log(char*, ...);
    virtual void destroy(cObj*);
    virtual int construct(cObj*, u32);

    int construct(cObj*, ID);
    void move();
};

class cObj : public cModel {
public:
    cObj();
};

extern cObjMgr ObjMgr;

#endif
