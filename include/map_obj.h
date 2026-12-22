#ifndef MAP_OBJ_H
#define MAP_OBJ_H

#include "types.h"
#include "manager.h"
#include "model.h"

class cMap;

class cMapMgr : public cManager<cMap> {
public:
    cMapMgr();
    virtual void* memAlloc(u32);    // inline
    virtual void memFree(void*);    // inline
    virtual void memClear(void*, u32);    // inline
    virtual int construct(cMap*, u32);

    int room(u32, u8);
    void move();
};

class cMap : public cModel {
public:
    cMap();
    virtual void move();
};

#endif
