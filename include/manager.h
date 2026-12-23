#ifndef MANAGER_H
#define MANAGER_H

#include "types.h"

/* Files compiled without optimisation keep these in .rodata, behind those of angle.h. The names are ours. */
const int CONST_4 = 4;          // meaning not known
const u8 MANAGER_DELETE = 0;    // cManager::type: a unit is removed at once,
const u8 MANAGER_MARK_600 = 1;  // or only marked and removed later
const u8 MANAGER_MARK_200 = 2;
const int CONST_1 = 1;          // meaning not known

/* A pool of units of one kind: an array of slots, and a list of those that are in use. T is a cUnit. */
template <class T> class cManager {
public:
    T* array;       /* 0x00 */
    u32 num;        /* 0x04: slots in the array */
    u32 size;       /* 0x08: bytes per slot */
    u8 type;        /* 0x0C: how a unit is removed, see destroy() */
    T* active;      /* 0x10: first unit of the list */
    int func_tbl;   /* 0x14: what init() was given: functions by the kind of the unit */

    cManager(u32 unit_size, u8 destroy_type);
    virtual ~cManager() {}
    virtual void* memAlloc(u32 bytes) = 0;
    virtual void memFree(void* p) = 0;
    virtual void memClear(void* p, u32 bytes) = 0;
    virtual void log(char* format, ...) {}
    virtual void destroy(T* unit);
    virtual int construct(T* unit, u32 id) = 0;

    T* fastAt(u32 no)
    {
        u32 offset = size * no;
        return (T*)((u32)array + offset);
    }
    T* at(u32 no)
    {
        if (no >= num) {
            return 0;
        }
        return fastAt(no);
    }
    T* getActiveWork() { return active; }
    T* getNext(T* unit) { return (T*)unit->getNext(); }
    u32 getArrayNum() { return num; }
    void addListFront(T* unit);
    void addListBack(T* unit);
    void removeList(T* unit);

    bool arrayAlloc(u32 count);
    bool arrayFree();
    bool roomInit();
    bool init(void (**func)(T*));
    bool dieCheck();
    T* create(u32 id);
    T* create();
    T* create(u32 id, u32 no);
    T* createBack(u32 id);
    void destroyNow(T* unit);
    void destroyAll();
    T* getPrevWork(T* unit);
    void beginEvent(u32 no);
    void endEvent(u32 no);
    void forEach(void (*func)(T*));
    /* The same for all slots, used or not */
    void forEachSlot(void (*func)(T*))
    {
        for (u32 i = 0; i < num; i++) {
            func(fastAt(i));
        }
    }
};

template <class T> cManager<T>::cManager(u32 unit_size, u8 destroy_type)
    : array(0), num(0), size(unit_size), type(destroy_type), active(0)
{
}

template <class T> inline void cManager<T>::addListFront(T* unit)
{
    for (T* p = getActiveWork(); p; p = (T*)(void*)p->getNext()) {
        if (p == unit) {
            return;
        }
    }
    unit->setNext(active);
    active = unit;
}

template <class T> inline void cManager<T>::addListBack(T* unit)
{
    T* p;

    for (p = getActiveWork(); p; p = (T*)p->getNext()) {
        if (p == unit) {
            return;
        }
    }
    p = active;
    if (p == 0) {
        active = unit;
        return;
    }
    while (p->getNext()) {
        p = (T*)p->getNext();
    }
    p->setNext(unit);
    unit->setNext(0);
}

template <class T> inline void cManager<T>::removeList(T* unit)
{
    T* p = getActiveWork();

    if (p == unit) {
        active = (T*)unit->getNext();
        unit->setNext(0);
        return;
    }
    while (p->getNext()) {
        if (p->getNext() == unit) {
            p->setNext(unit->getNext());
            unit->setNext(0);
            return;
        }
        p = (T*)p->getNext();
    }
}

template <class T> bool cManager<T>::arrayAlloc(u32 count)
{
    arrayFree();
    array = (T*)memAlloc(size * count);
    num = count;
    if (count) {
        memClear(array, size * num);
    }
    return true;
}

template <class T> bool cManager<T>::arrayFree()
{
    if (array == 0) {
        return false;
    }
    memFree(array);
    array = 0;
    return true;
}

template <class T> bool cManager<T>::roomInit()
{
    array = 0;
    num = 0;
    active = 0;
    return true;
}

/* func: what a unit does, by its kind */
template <class T> bool cManager<T>::init(void (**func)(T*))
{
    func_tbl = (int)func;
    return roomInit();
}

template <class T> T* cManager<T>::create(u32 id)
{
    for (u32 i = 0; i < num; i++) {
        T* unit = fastAt(i);
        if (unit->isEmpty()) {
            memClear(unit, size);
            if (!construct(unit, id)) {
                return 0;
            }
            addListFront(unit);
            return unit;
        }
    }
    return 0;
}

template <class T> T* cManager<T>::create()
{
    return create(0);
}

template <class T> T* cManager<T>::create(u32 id, u32 no)
{
    if (no >= num) {
        return 0;
    }
    T* unit = fastAt(no);
    if (!unit->isEmpty()) {
        return 0;
    }
    memClear(unit, size);
    construct(unit, id);
    addListFront(unit);
    return unit;
}

template <class T> T* cManager<T>::createBack(u32 id)
{
    for (int i = num - 1; i >= 0; i--) {
        T* unit = fastAt(i);
        if (unit->isEmpty()) {
            memClear(unit, size);
            if (!construct(unit, id)) {
                return 0;
            }
            addListBack(unit);
            return unit;
        }
    }
    return 0;
}

template <class T> void cManager<T>::destroyNow(T* unit)
{
    u8 old = type;

    type = 0;
    destroy(unit);
    type = old;
}

template <class T> T* cManager<T>::getPrevWork(T* unit)
{
    T* prev = (T*)((u8*)unit - size);

    if (prev < array || prev >= fastAt(num - 1)) {
        return 0;
    }
    return prev;
}

template <class T> inline void cManager<T>::destroy(T* unit)
{
    if ((u32)unit < 0x100000 || (u32)unit > 0x7FFFFFF) {
        return;
    }
    if (unit->isAlive()) {
        removeList(unit);
    }
    switch (type) {
    case MANAGER_DELETE:
        if (unit->isAlive()) {
            delete unit;
            unit->be_flag = 0;
        }
        break;
    case MANAGER_MARK_600:
        unit->be_flag |= BE_DIE | BE_DIE_NOW;
        break;
    case MANAGER_MARK_200:
        unit->be_flag |= BE_DIE;
        break;
    }
}

template <class T> inline void cManager<T>::forEach(void (*func)(T*))
{
    T* p = getActiveWork();

    while (p) {
        T* unit = p;
        p = getNext(p);
        func(unit);
    }
}

template <class T> void cManager<T>::destroyAll()
{
    for (u32 i = 0; i < num; i++) {
        T* unit = fastAt(i);

        if (unit->isAlive()) {
            destroy(unit);
        }
    }
}

/* Ends what destroy() has only marked: first 0x200, at the next call 0x400, then the unit is removed. */
template <class T> bool cManager<T>::dieCheck()
{
    for (u32 i = 0; i < num; i++) {
        T* unit = fastAt(i);
        if (unit->be_flag & (BE_ALIVE | BE_DIE | BE_DIE_NOW)) {
            if (unit->be_flag & BE_DIE_NOW) {
                unit->be_flag = 0;
                delete unit;
            } else if (unit->be_flag & BE_DIE) {
                unit->be_flag |= BE_DIE_NOW;
            }
        }
    }
    return true;
}

template <class T> void cManager<T>::beginEvent(u32 no)
{
    for (u32 i = 0; i < num; i++) {
        T* unit = fastAt(i);
        if (unit->isAlive()) {
            unit->beginEvent(no);
        }
    }
}

template <class T> void cManager<T>::endEvent(u32 no)
{
    for (u32 i = 0; i < num; i++) {
        T* unit = fastAt(i);
        if (unit->isAlive()) {
            unit->endEvent(no);
        }
    }
}

#endif
