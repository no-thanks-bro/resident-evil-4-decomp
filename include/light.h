#ifndef LIGHT_H
#define LIGHT_H

#include "types.h"
#include "manager.h"
#include "unit.h"

class cLight;
class cLightEnv;
class cModel;
struct tagVec;

struct ESP_LIGHT_ENV {
};

struct cLightWork {
};

class cLightMgr : public cManager<cLight> {
public:
    enum LIT_TYPE { LIT_TYPE_0 };

    cLightMgr();
    virtual void* memAlloc(u32);    // inline
    virtual void memFree(void*);    // inline
    virtual void memClear(void*, u32);    // inline
    virtual void log(char*, ...);
    virtual int construct(cLight*, u32);

    void init(void (**)(cLight*));
    int roomInit(u32, u32, u32);
    /* the functions of the manager, which the ones below would hide */
    cLight* create(u32 id) { return cManager<cLight>::create(id); }
    cLight* create() { return cManager<cLight>::create(); }
    cLight* create(u32 id, u32 no) { return cManager<cLight>::create(id, no); }
    int create(const cLightWork*);
    int createBack(const cLightWork*);
    int create(u32, int, int, u8);
    int createBack(u32, int, int, u8);
    int create(LIT_TYPE, int, int, u8);
    int createBack(LIT_TYPE, int, int, u8);
    int onKind(u8);
    int offKind(u8);
    int checkKind(u8);
    int getKindLight(u8);
    int roomLitSet(u32);
    int roomLitCheck();
    int move();
    void hokanMove();
    int getEnvPtr();
    void setModel2(cModel*);
    void setCloth(cModel*, u32);
    void setEsp(ESP_LIGHT_ENV*, u32);
    int update(int, s8);
    int setThermo();
    int registCut(cLightEnv*, s8);
    int getCutAddr(LIT_TYPE, int);
    void setFogStart(float);
    void setFogEnd(float);
    void setFog();
    void setBlur();
    void deleteScr();
    void offScr(u32);
    int setEnv(cLightEnv*, s8);
    void setTune(cLightEnv*);
    int setMipmap(cLightEnv*);
    int loadLit(cLightWork*, u32);
    int initPath(u32);
    int getPathPtr(u16);
    void setItemLight();
    void beginEvent();
    void endEvent();
    void inSscrn();
    void outSscrn(u32);

    // static variable: FarDistance
};

class cLightEnv {
public:
    int getLightWork(u32);
};

class cLit {
public:
    int getSafeCutNo(int);
    int getCut(u16);
    int versionUp();
    int getMaxLight();
};

class cLight : public cUnit {
public:
    u8 field_0x0c[0x58]; /* 0x0C */
    u8 work[0x24];       /* 0x64: for the function of the light's type */
    u16 parent;          /* 0x88 */

    cLight();

    void move();
    void operator=(const cLightWork&);
    int checkScr();
    int setParent(u8, u32);
    int setParent(cModel*);
    int calcParent();
    int getCoord();
    int isParent(const cModel*);
    int calcPos(tagVec*, tagVec*);
    int getNormal(tagVec*, tagVec*);
    void setTrans(int);
    void hitAdjust();
    void setSpotNormal(tagVec&);
    void setSpotTarget(tagVec&);
};

class cPenWind {
public:
    void set();
};

class cLight02 : public cLight {
public:
};

class cLight06 : public cLight {
public:
};

void Light00_Move(cLight*);

extern cLightMgr LightMgr;

#endif
