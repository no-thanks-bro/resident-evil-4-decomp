#ifndef MANAGER_H
#define MANAGER_H

#include "types.h"

/* A pool of units of one kind: an array of slots and the list of the slots in use. */
template <class T> class cManager {
public:
    T* array;      /* 0x00 */
    u32 num;       /* 0x04: slots */
    u32 size;      /* 0x08: bytes per slot */
    u8 field_0x0c; /* 0x0C */
    T* first;      /* 0x10 */
    int field_0x14;

    cManager(u32 size, u8);
    virtual ~cManager();
    virtual void* memAlloc(u32 size) = 0;
    virtual void memFree(void* p) = 0;
    virtual void memClear(void* p, u32 size) = 0;
    virtual void log(char* format, ...);
    virtual int destroy(T* unit);
    virtual int construct(T* unit, u32 id) = 0;

    int arrayAlloc(u32 num);
    int arrayFree();
    int roomInit();
    int dieCheck();
    T* create();
    T* create(u32 id);
    T* create(u32 id, u32);
    T* createBack(u32 id);
    void destroyNow(T* unit);
    T* getPrevWork(T* unit);
    void beginEvent(u32);
    void endEvent(u32);
};

#endif
