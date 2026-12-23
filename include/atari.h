#ifndef ATARI_H
#define ATARI_H

#include "types.h"
#include "at_eff_info.h"
#include "libc.h"
#include "main_mem.h"
#include "vec.h"
#include "manager.h"
#include "unit.h"

class cAtariInfo;
class cModel;
class cSat;
class cSatBlock;
class cSatFile;
class cSatMgr;
struct tagVec;

/* What a shot at a floor or a wall gives; EatGetEffectType() */
enum EAT_EFFECT_TYPE {
    EAT_EFFECT_TYPE_0, EAT_EFFECT_TYPE_1, EAT_EFFECT_TYPE_WATER, EAT_EFFECT_TYPE_3, EAT_EFFECT_TYPE_4, EAT_EFFECT_TYPE_5
};

/* A corner, a direction or an edge in the data of a hit model. */
struct SAT_VEC {
    float x;
    float y;
    float z;
};

/* One triangle. */
struct SAT_POLY {
    u16 vertex[3];                   /* 0x00 */
    u16 normal;                      /* 0x06 */
    u16 edge[3];                     /* 0x08 */
    u16 field_0x0e;                  /* 0x0E */
    u32 attr;                        /* 0x10 */
};

/* A box with the numbers of the triangles in it: floors first, then slopes, then walls. */
class cSatBlock {
public:
    SAT_VEC pos;                     /* 0x00: the corner with the lowest values */
    SAT_VEC size;                    /* 0x0C */
    u16 floor_num;                   /* 0x18 */
    u16 slope_num;                   /* 0x1A */
    u16 wall_num;                    /* 0x1C */
    u16 flag;                        /* 0x1E: 0x1 = smaller boxes follow instead of numbers */
    cSatBlock* next;                 /* 0x20: an offset in the file */
    u16 poly[2];                     /* 0x24: as many as there are */

    cSatBlock* child() { return (cSatBlock*)poly; }

    int lineOverlap(const tagVec&, const tagVec&, const tagVec&);
    int hitCheckSphere(tagVec&, tagVec&, float);
};

class cSatFile {
public:
    u8 type;                         /* 0x00: 0xFF = one model, 0x80 = a cSatHeader */
    u8 field_0x01;                   /* 0x01 */
    u16 vertex_num;                  /* 0x02 */
    u16 normal_num;                  /* 0x04 */
    u16 edge_num;                    /* 0x06 */
    u8 field_0x08[0x2];              /* 0x08 */
    u16 poly_num;                    /* 0x0A */
    u16 floor_num;                   /* 0x0C */
    u16 slope_num;                   /* 0x0E */
    u16 wall_num;                    /* 0x10 */
    u16 block_num;                   /* 0x12 */
    /* the vertices follow */

    SAT_VEC* getVertexPtr();
};

/* A file with several models. */
class cSatHeader {
public:
    u8 type;                         /* 0x00 */
    u8 field_0x01[0x3];              /* 0x01 */
    u32 offset[1];                   /* 0x04: as many as there are */

    cSatFile* getSat(u8);
};

/* The hit model of a room or of a thing. */
class cSat : public cUnit {
public:
    SAT_VEC* vertex;                 /* 0x0C */
    SAT_VEC* normal;                 /* 0x10 */
    SAT_VEC* edge;                   /* 0x14 */
    SAT_POLY* poly;                  /* 0x18 */
    u16 vertex_num;                  /* 0x1C */
    u16 poly_num;                    /* 0x1E */
    u16 floor_num;                   /* 0x20 */
    u16 slope_num;                   /* 0x22 */
    u16 wall_num;                    /* 0x24 */
    u16 block_num;                   /* 0x26 */
    u16 normal_num;                  /* 0x28 */
    u8 flag;                         /* 0x2A: 0x2 = the file is its own memory, 0x4 = in use */
    u8 field_0x2b;                   /* 0x2B */
    u16 edge_num;                    /* 0x2C */
    u8 field_0x2e[0x2];              /* 0x2E */
    cSatBlock* block;                /* 0x30 */
    u8 field_0x34[0x24];             /* 0x34 */
    u8 field_0x58;                   /* 0x58 ? */
    u8 field_0x59[0x1];              /* 0x59 */
    u16 field_0x5a;                  /* 0x5A ? */
    s32 field_0x5c;                  /* 0x5C ? */
    cSatFile* file;                  /* 0x60 */
    s32 field_0x64;                  /* 0x64 */
    u8 field_0x68[0x8];              /* 0x68 */
    Mtx mat __attribute__((aligned(16))); /* 0x70 */
    Mtx inv_mat;                     /* 0xB0: from the world to the model */
    /* size 0xF0 */

    cSat() { flag = 0; }
    bool isAlive() { return cUnit::isAlive() && flag & 4; }
    void onFlag(u8 bit) { flag |= bit; }
    void offFlag(u8 bit) { flag &= ~bit; }

    void init(cSatFile*, const tagVec&, const tagVec&);
    void setCoord(const tagVec&, const tagVec&);
    void setMatrix(const float (*)[4]);
    cSat& operator=(cSatFile&);
    void blockInit(cSatBlock*);
};

class cSatMgr : public cManager<cSat> {
public:
    s32 se_ck;                       /* 0x1C: for SEck */

    cSatMgr();
    virtual void* memAlloc(u32 bytes) { return mem_alloc(bytes, NULL, 0, true, 13, 16); }
    virtual void memFree(void* p) { Mem_free(p); }
    virtual void memClear(void* p, u32 bytes) { memset(p, 0, bytes); }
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

#define EAT_EFFECT_MAX 8

class cEatMgr : public cSatMgr {
public:
    AtEffInfo eff_info[EAT_EFFECT_MAX]; /* 0x20 */
    u8 eff_regist[EAT_EFFECT_MAX];   /* 0x240: the entry of eff_info is filled */
    /* size 0x248 */

    cEatMgr();
    virtual void log(char*, ...);

    void initEffInfo();
    void registEffInfo(EAT_EFFECT_TYPE, const AtEffInfo*);
    AtEffInfo* getEffInfo(EAT_EFFECT_TYPE) const;
};

extern cSatMgr SatMgr;
extern cEatMgr EatMgr;

void at_pos_calc(cModel*, tagVec&);

/* This hit model does not count any more. */
inline void SatFlagOff(cSat* sat, u32 flag) { sat->flag &= ~flag; }

#endif
