#ifndef ATARI_H
#define ATARI_H

#include "types.h"
#include "manager.h"
#include "unit.h"

class AtEffInfo;
class cAtariInfo;
class cModel;
class cSat;
class cSatBlock;
class cSatFile;
class cSatMgr;
struct tagVec;

enum EAT_EFFECT_TYPE { EAT_EFFECT_TYPE_0 };

class cSatMgr : public cManager<cSat> {
public:
    cSatMgr();
    virtual void* memAlloc(u32);    // inline
    virtual void memFree(void*);    // inline
    virtual void memClear(void*, u32);    // inline
    virtual void log(char*, ...);
    virtual void destroy(cSat*);
    virtual int construct(cSat*, u32);

    int check(cModel*, u32);
    int checkRect(cModel*);
    int checkAir(cModel*, u32);
    float scrAtCheckSphere(cModel*, cAtariInfo*, u32);
    float scrAtCheckSphereAir(cModel*, cAtariInfo*, u32);
    void wallAdjust(tagVec*, tagVec*, tagVec*, float, u32, u32);
    void adjust(tagVec*, tagVec*, tagVec*, float, u32, u32);
    float getFloor(tagVec*, tagVec**, float, float, u32);
    int create(u32, u32, const tagVec*, const tagVec*, u8);
    int create(const tagVec*, const tagVec*, const tagVec*, float, u32, u32);
    int polySphereCk(tagVec*, tagVec*, float, u32, tagVec*, u32);
    int hitCheck(const tagVec&, tagVec&, tagVec*, tagVec*, u32, u32);
    int hitCheck2(const tagVec&, tagVec&, tagVec*, tagVec**, u32, u32);
    int hitCheck3(const tagVec&, tagVec&, u32, u32);
};

class cSatBlock {
public:
    int lineOverlap(const tagVec&, const tagVec&, const tagVec&);
    int hitCheckSphere(tagVec&, tagVec&, float);
};

class cEatMgr : public cSatMgr {
public:
    cEatMgr();
    virtual void log(char*, ...);

    void initEffInfo();
    void registEffInfo(EAT_EFFECT_TYPE, const AtEffInfo*);
    int getEffInfo(EAT_EFFECT_TYPE) const;
};

class cSat : public cUnit {
public:
    void init(cSatFile*, const tagVec&, const tagVec&);
    void setCoord(const tagVec&, const tagVec&);
    void setMatrix(const float (*)[4]);
    void operator=(cSatFile&);
    void blockInit(cSatBlock*);
};

class cSatFile {
public:
    int getVertexPtr();
};

class cSatHeader {
public:
    int getSat(u8);
};

void at_pos_calc(cModel*, tagVec&);

#endif
