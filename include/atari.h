#ifndef ATARI_H
#define ATARI_H

#include "types.h"
#include "vec.h"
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
    s32 field_0x1c;                  /* 0x1C */
    u8 field_0x20;                   /* 0x20 ? */
    u8 field_0x21[0x3];              /* 0x21 */
    /* size 0x24 or more */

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
    cSat* create(u32, u32, const tagVec*, const tagVec*, u8);
    cSat* create(const tagVec*, const tagVec*, const tagVec*, float, u32, u32);
    int polySphereCk(tagVec*, tagVec*, float, u32, tagVec*, u32);
    int hitCheck(const tagVec&, tagVec&, tagVec*, tagVec*, u32, u32);
    int hitCheck2(const tagVec&, tagVec&, tagVec*, tagVec**, u32, u32);
    int hitCheck3(const tagVec&, tagVec&, u32, u32);
};

class cSatBlock {
public:
    float field_0x00;                /* 0x00 */
    u8 field_0x04[0x4];              /* 0x04 */
    float field_0x08;                /* 0x08 */
    float field_0x0c;                /* 0x0C */
    u8 field_0x10[0x4];              /* 0x10 */
    float field_0x14;                /* 0x14 */
    u8 field_0x18[0x6];              /* 0x18 */
    u16 field_0x1e;                  /* 0x1E ? */
    s32 field_0x20;                  /* 0x20 ? */
    /* size 0x24 or more */

    int lineOverlap(const tagVec&, const tagVec&, const tagVec&);
    int hitCheckSphere(tagVec&, tagVec&, float);
};

class cEatMgr : public cSatMgr {
public:
    s32 field_0x24;                  /* 0x24 ? */
    s32 field_0x28;                  /* 0x28 ? */
    s32 field_0x2c;                  /* 0x2C ? */
    s32 field_0x30;                  /* 0x30 ? */
    u8 field_0x34;                   /* 0x34 ? */
    u8 field_0x35[0x3];              /* 0x35 */
    u8 field_0x38;                   /* 0x38 ? */
    u8 field_0x39[0x3];              /* 0x39 */
    s32 field_0x3c;                  /* 0x3C ? */
    u8 field_0x40;                   /* 0x40 ? */
    u8 field_0x41[0x3];              /* 0x41 */
    s32 field_0x44;                  /* 0x44 ? */
    s32 field_0x48;                  /* 0x48 ? */
    s32 field_0x4c;                  /* 0x4C ? */
    s32 field_0x50;                  /* 0x50 ? */
    s32 field_0x54;                  /* 0x54 ? */
    s32 field_0x58;                  /* 0x58 ? */
    s32 field_0x5c;                  /* 0x5C ? */
    s32 field_0x60;                  /* 0x60 ? */
    u8 field_0x64[0x4];              /* 0x64 */
    s32 field_0x68;                  /* 0x68 ? */
    u8 field_0x6c[0x4];              /* 0x6C */
    s32 field_0x70;                  /* 0x70 ? */
    u8 field_0x74[0x4];              /* 0x74 */
    s32 field_0x78;                  /* 0x78 ? */
    u8 field_0x7c[0x4];              /* 0x7C */
    s32 field_0x80;                  /* 0x80 ? */
    u8 field_0x84[0x4];              /* 0x84 */
    s32 field_0x88;                  /* 0x88 ? */
    u8 field_0x8c[0x4];              /* 0x8C */
    s32 field_0x90;                  /* 0x90 ? */
    u8 field_0x94[0x4];              /* 0x94 */
    u8 field_0x98[6][0x44];          /* 0x98 ?: int first in each */
    u8 field_0x230[0x10];            /* 0x230 */
    u8 field_0x240;                  /* 0x240 */
    u8 field_0x241[0x3];             /* 0x241 */
    /* size 0x244 or more */

    cEatMgr();
    virtual void log(char*, ...);

    void initEffInfo();
    void registEffInfo(EAT_EFFECT_TYPE, const AtEffInfo*);
    AtEffInfo* getEffInfo(EAT_EFFECT_TYPE) const;
};

class cSat : public cUnit {
public:
    s32 field_0x0c;                  /* 0x0C */
    s32 field_0x10;                  /* 0x10 */
    s32 field_0x14;                  /* 0x14 */
    s32 field_0x18;                  /* 0x18 */
    u16 field_0x1c;                  /* 0x1C ? */
    u16 field_0x1e;                  /* 0x1E */
    u16 field_0x20;                  /* 0x20 ? */
    u16 field_0x22;                  /* 0x22 ? */
    u16 field_0x24;                  /* 0x24 ? */
    u16 field_0x26;                  /* 0x26 ? */
    u16 field_0x28;                  /* 0x28 ? */
    u8 field_0x2a;                   /* 0x2A */
    u8 field_0x2b[0x1];              /* 0x2B */
    u16 field_0x2c;                  /* 0x2C ? */
    u8 field_0x2e[0x2];              /* 0x2E */
    cSatBlock* field_0x30;           /* 0x30 */
    u8 field_0x34[0x24];             /* 0x34 */
    u8 field_0x58;                   /* 0x58 ? */
    u8 field_0x59[0x1];              /* 0x59 */
    u16 field_0x5a;                  /* 0x5A ? */
    s32 field_0x5c;                  /* 0x5C ? */
    cSatFile* field_0x60;            /* 0x60 ? */
    s32 field_0x64;                  /* 0x64 ? */
    u8 field_0x68[0x8];              /* 0x68 */
    Mtx field_0x70;                  /* 0x70 */
    u8 field_0xb0[0x40];             /* 0xB0 */
    /* size 0xF0 */

    void init(cSatFile*, const tagVec&, const tagVec&);
    void setCoord(const tagVec&, const tagVec&);
    void setMatrix(const float (*)[4]);
    void operator=(cSatFile&);
    void blockInit(cSatBlock*);
};

class cSatFile {
public:
    u8 field_0x00[0x2];              /* 0x00 */
    u16 field_0x02;                  /* 0x02 ? */
    u16 field_0x04;                  /* 0x04 ? */
    u16 field_0x06;                  /* 0x06 ? */
    u8 field_0x08[0x2];              /* 0x08 */
    u16 field_0x0a;                  /* 0x0A ? */
    u16 field_0x0c;                  /* 0x0C ? */
    u16 field_0x0e;                  /* 0x0E ? */
    u16 field_0x10;                  /* 0x10 ? */
    u16 field_0x12;                  /* 0x12 ? */
    /* size 0x14 or more */

    int getVertexPtr();
};

class cSatHeader {
public:
    cSatFile field_0x00;             /* 0x00 */
    /* size 0x14 or more */

    cSatHeader* getSat(u8);
};

extern cSatMgr SatMgr;
extern cEatMgr EatMgr;

void at_pos_calc(cModel*, tagVec&);

#endif
