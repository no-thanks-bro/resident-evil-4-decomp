#ifndef EM_H
#define EM_H

#include "types.h"
#include "manager.h"
#include "model.h"

struct YARARE_INFO;
class cEm;
struct tagVec;

enum EM_STATUS { EM_STATUS_0 };

class cEmMgr : public cManager<cEm> {
public:
    cEmMgr();
    virtual void* memAlloc(u32);    // inline
    virtual void memFree(void*);    // inline
    virtual void memClear(void*, u32);    // inline
    virtual void log(char*, ...);
    virtual void destroy(cEm*);
    virtual int construct(cEm*, u32);

    int arrayAlloc(u32);
    void move();
    int isBattle();
    void destroyAll();
    cEm* getEmPtr(u8 id, cEm* em);
};

class cEm : public cModel {
public:
    cEm();
    virtual void move();
    virtual void setItem(u16, u16, u16, u16, s8);
    virtual void setNoItem();
    virtual int checkThrow();

    void setStatus(EM_STATUS);
    void clearStatus(EM_STATUS);
    int checkStatus(EM_STATUS);
    int initWork();
    void setTarget(u8, float, float, float);    // inline
};

class cDmgInfo {
public:
    cDmgInfo();

    void set(u8, u8, u8, tagVec&, float, YARARE_INFO*);
    void set(u8, u8);
    void clear();
    void move();
};

int IsGanado(int);

extern cEmMgr EmMgr;

#endif
