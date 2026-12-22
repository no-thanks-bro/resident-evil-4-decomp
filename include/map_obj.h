#ifndef MAP_OBJ_H
#define MAP_OBJ_H

#include "types.h"
#include "libc.h"
#include "main_mem.h"
#include "manager.h"
#include "model.h"

class cMap : public cModel {
public:
    u8 no; /* 0x3E0: which one of the models with this id */

    cMap();
    virtual void move();
};

/* The models of the map screen. */
class cMapMgr : public cManager<cMap> {
public:
    cMapMgr();
    virtual void* memAlloc(u32 bytes) { return mem_alloc(bytes, NULL, 0, true, 13, 16); }
    virtual void memFree(void* p) { Mem_free(p); }
    virtual void memClear(void* p, u32 bytes) { memset(p, 0, bytes); }
    virtual int construct(cMap*, u32);

    cMap* room(u32 id, u8 no);
    void move();
};

extern cMapMgr MapMgr;

#endif
