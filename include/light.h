#ifndef LIGHT_H
#define LIGHT_H

#include "types.h"
#include "vec.h"
#include "gx.h"
#include "manager.h"
#include "unit.h"

class cLit;
class cLight;
class cLightEnv;
class cModel;
struct ESP_LIGHT_ENV;
struct tagVec;

struct cLightWork {
    u8 field_0x00;                   /* 0x00 ? */
    u8 field_0x01;                   /* 0x01 ? */
    u8 field_0x02;                   /* 0x02 */
    u8 field_0x03;                   /* 0x03 ? */
    float field_0x04;                /* 0x04 ? */
    u8 field_0x08[0x4];              /* 0x08 */
    float field_0x0c;                /* 0x0C ? */
    float field_0x10;                /* 0x10 ? */
    float field_0x14;                /* 0x14 ? */
    float field_0x18;                /* 0x18 ? */
    u8 field_0x1c;                   /* 0x1C ? */
    u8 field_0x1d;                   /* 0x1D ? */
    u8 field_0x1e;                   /* 0x1E ? */
    u8 field_0x1f;                   /* 0x1F ? */
    s32 field_0x20;                  /* 0x20 ? */
    u16 field_0x24;                  /* 0x24 ? */
    u16 field_0x26;                  /* 0x26 ? */
    s32 field_0x28;                  /* 0x28 ? */
    float field_0x2c;                /* 0x2C ? */
    float field_0x30;                /* 0x30 ? */
    float field_0x34;                /* 0x34 ? */
    s32 field_0x38;                  /* 0x38 ? */
    float field_0x3c;                /* 0x3C ? */
    u8 field_0x40[0xc];              /* 0x40 */
    s32 field_0x4c;                  /* 0x4C ? */
    u8 field_0x50[0x18];             /* 0x50 */
    s32 field_0x68;                  /* 0x68 ? */
    u8 field_0x6c[0x4];              /* 0x6C */
    /* size 0x70 or more */
};

class cLightMgr : public cManager<cLight> {
public:
    cLit* field_0x1c;                /* 0x1C */
    long field_0x20;                 /* 0x20 ? */
    s32 field_0x28;                  /* 0x28 */
    float field_0x2c;                /* 0x2C */
    float field_0x30;                /* 0x30 */
    u8 field_0x34;                   /* 0x34 */
    u8 field_0x35;                   /* 0x35 ? */
    u8 field_0x36;                   /* 0x36 ? */
    u8 field_0x37;                   /* 0x37 */
    s32 field_0x38;                  /* 0x38 */
    u8 field_0x3c[0x4];              /* 0x3C */
    s32 field_0x40;                  /* 0x40 ? */
    u8 field_0x44[0x4];              /* 0x44 */
    long field_0x48;                 /* 0x48 ? */
    long field_0x50;                 /* 0x50 ? */
    long field_0x58;                 /* 0x58 ? */
    u8 field_0x60[0x4];              /* 0x60 */
    float field_0x64;                /* 0x64 */
    u8 field_0x68[0x8];              /* 0x68 */
    u8 field_0x70;                   /* 0x70 ? */
    s8 field_0x71;                   /* 0x71 ? */
    u8 field_0x72[0x3];              /* 0x72 */
    s8 field_0x75;                   /* 0x75 ? */
    s8 field_0x76;                   /* 0x76 ? */
    s8 field_0x77;                   /* 0x77 ? */
    u8 field_0x78[0xc];              /* 0x78 */
    s32 field_0x84[16];              /* 0x84 */
    s32 field_0xc4;                  /* 0xC4 */
    s32 field_0xc8;                  /* 0xC8 */
    s32 field_0xcc;                  /* 0xCC */
    s32 field_0xd0;                  /* 0xD0 */
    s32 field_0xd4;                  /* 0xD4 ? */
    u8 field_0xd8;                   /* 0xD8 */
    u8 field_0xd9[0x3];              /* 0xD9 */
    float field_0xdc;                /* 0xDC */
    u8 field_0xe0[0x4];              /* 0xE0 */
    u8 field_0xe4;                   /* 0xE4 ? */
    u8 field_0xe5;                   /* 0xE5 ? */
    u8 field_0xe6;                   /* 0xE6 ? */
    u8 field_0xe7;                   /* 0xE7 ? */
    u8 field_0xe8;                   /* 0xE8 ? */
    u8 field_0xe9;                   /* 0xE9 ? */
    u8 field_0xea;                   /* 0xEA ? */
    u8 field_0xeb;                   /* 0xEB ? */
    u8 field_0xec;                   /* 0xEC ? */
    u8 field_0xed;                   /* 0xED ? */
    u8 field_0xee;                   /* 0xEE ? */
    u8 field_0xef;                   /* 0xEF ? */
    s32 field_0xf0;                  /* 0xF0 ? */
    u8 field_0xf4[0x4];              /* 0xF4 */
    /* size 0xF8 or more */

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
    cLight* create(const cLightWork*);
    cLight* createBack(const cLightWork*);
    cLight* create(u32, int, int, u8);
    cLight* createBack(u32, int, int, u8);
    cLight* create(LIT_TYPE, int, int, u8);
    int createBack(LIT_TYPE, int, int, u8);
    int onKind(u8);
    int offKind(u8);
    int checkKind(u8);
    int getKindLight(u8);
    int roomLitSet(u32);
    int roomLitCheck();
    int move();
    void hokanMove();
    cLightEnv* getEnvPtr();
    void setModel2(cModel*);
    void setCloth(cModel*, u32);
    void setEsp(ESP_LIGHT_ENV*, u32);
    int update(int, s8);
    int setThermo();
    int registCut(cLightEnv*, s8);
    cLit* getCutAddr(LIT_TYPE, int);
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

class cPenWind {
public:
    s8 field_0x00;                   /* 0x00 ? */
    u8 field_0x01;                   /* 0x01 ? */
    u8 field_0x02;                   /* 0x02 ? */
    u8 field_0x03[0x1];              /* 0x03 */
    /* size 0x4 or more */

    void set();
};

class cLightEnv {
public:
    union {
        long field_0x00;             /* 0x00 ? */
        _GXColor ambient_scr;        /* 0x00: the least light on the parts of the room */
    };
    long field_0x08;                 /* 0x08 ? */
    long field_0x10;                 /* 0x10 ? */
    long field_0x18;                 /* 0x18 ? */
    s32 field_0x20;                  /* 0x20 ? */
    u8 field_0x24[0x4];              /* 0x24 */
    s32 focus_z;                     /* 0x28: from here on the picture is blurred, as a value of the depth buffer */
    u8 field_0x2c;                   /* 0x2C */
    u8 focus_power;                  /* 0x2D */
    u8 focus_level;                  /* 0x2E */
    u8 field_0x2f;                   /* 0x2F */
    u8 field_0x30;                   /* 0x30 */
    u8 field_0x31[0x7];              /* 0x31 */
    long field_0x38;                 /* 0x38 ? */
    u8 field_0x40;                   /* 0x40 ? */
    u8 field_0x41;                   /* 0x41 ? */
    u8 field_0x42[0x6];              /* 0x42 */
    u8 field_0x48;                   /* 0x48 ? */
    u8 field_0x49;                   /* 0x49 ? */
    u8 field_0x4a[0x2];              /* 0x4A */
    cPenWind field_0x4c;             /* 0x4C */
    u8 field_0x50[0x2];              /* 0x50 */
    u8 field_0x52;                   /* 0x52 ? */
    u8 field_0x53;                   /* 0x53 */
    u8 field_0x54;                   /* 0x54 ? */
    u8 field_0x55[0x3];              /* 0x55 */
    float field_0x58;                /* 0x58 ? */
    _GXColor ambient;                /* 0x5C: the least light on a model */
    _GXColor ambient_em;             /* 0x60: the same for those with the flag 8 */
    /* size 0x64 or more */

    cLightEnv* getLightWork(u32);
};

class cLit {
public:
    u16 field_0x00;                  /* 0x00 */
    u8 field_0x02;                   /* 0x02 ? */
    u8 field_0x03;                   /* 0x03 ? */
    s32 field_0x04[11];              /* 0x04 */
    u8 field_0x30;                   /* 0x30 ? */
    u8 field_0x31[0x3];              /* 0x31 */
    u8 field_0x34;                   /* 0x34 ? */
    u8 field_0x35;                   /* 0x35 ? */
    u8 field_0x36;                   /* 0x36 ? */
    u8 field_0x37;                   /* 0x37 ? */
    u8 field_0x38;                   /* 0x38 ? */
    u8 field_0x39;                   /* 0x39 ? */
    u8 field_0x3a;                   /* 0x3A ? */
    u8 field_0x3b;                   /* 0x3B ? */
    u8 field_0x3c;                   /* 0x3C ? */
    u8 field_0x3d;                   /* 0x3D ? */
    u8 field_0x3e;                   /* 0x3E ? */
    u8 field_0x3f;                   /* 0x3F ? */
    u8 field_0x40;                   /* 0x40 ? */
    u8 field_0x41;                   /* 0x41 ? */
    u8 field_0x42[0x6];              /* 0x42 */
    u8 field_0x48;                   /* 0x48 ? */
    u8 field_0x49;                   /* 0x49 ? */
    u8 field_0x4a[0x2];              /* 0x4A */
    u8 field_0x4c;                   /* 0x4C ? */
    u8 field_0x4d;                   /* 0x4D ? */
    u8 field_0x4e;                   /* 0x4E ? */
    u8 field_0x4f[0x3];              /* 0x4F */
    u8 field_0x52;                   /* 0x52 ? */
    u8 field_0x53;                   /* 0x53 ? */
    u8 field_0x54;                   /* 0x54 ? */
    u8 field_0x55;                   /* 0x55 ? */
    u8 field_0x56;                   /* 0x56 ? */
    u8 field_0x57;                   /* 0x57 ? */
    s32 field_0x58;                  /* 0x58 ? */
    /* size 0x5C or more */

    int getSafeCutNo(int);
    cLit* getCut(u16);
    int versionUp();
    int getMaxLight();
};

struct LIGHT_POINT {
    float fade;                      /* 0x00: over how long a way the light goes down to nothing */
};

struct LIGHT_SPOT {
    Vec normal;                      /* 0x00 */
    float cutoff;                    /* 0x10: the angle of the cone */
    float fade;                      /* 0x14 */
};

/* The values for GXInitLightAttn as they are */
struct LIGHT_ATTN {
    Vec normal;                      /* 0x00 */
    float a0;                        /* 0x10 */
    float a1;                        /* 0x14 */
    float a2;                        /* 0x18 */
    float k0;                        /* 0x1C */
    float k1;                        /* 0x20 */
    float k2;                        /* 0x24 */
};

/* A light that comes from the same side everywhere */
struct LIGHT_PARALLEL {
    Vec dir;                         /* 0x00 */
    u32 flag;                        /* 0x10: 1 = dir is seen from the camera */
    float fade;                      /* 0x14 */
};

class cLight : public cUnit {
public:
    u8 field_0x0c[0x1];              /* 0x0C */
    u8 field_0x0d;                   /* 0x0D */
    u8 field_0x0e;                   /* 0x0E */
    u8 field_0x0f;                   /* 0x0F */
    float field_0x10;                /* 0x10 */
    _GXColor base_color;             /* 0x14 */
    float field_0x18;                /* 0x18 */
    u8 field_0x1c[0x4];              /* 0x1C */
    Vec field_0x20;                  /* 0x20 */
    u8 field_0x30;                   /* 0x30 */
    u8 field_0x31;                   /* 0x31 */
    u8 field_0x32;                   /* 0x32 */
    u8 field_0x33;                   /* 0x33 */
    s32 field_0x34;                  /* 0x34 ? */
    u16 field_0x38;                  /* 0x38 */
    u16 field_0x3a;                  /* 0x3A ? */
    s32 field_0x3c;                  /* 0x3C ? */
    union {                          /* 0x40: by the kind of the light */
        struct {
            Vec normal;              /* 0x40 */
            float field_0x50;        /* 0x50 ? */
            float field_0x54;        /* 0x54 */
            float field_0x58;        /* 0x58 */
            float field_0x5c;        /* 0x5C ? */
            float field_0x60;        /* 0x60 ? */
            u8 work[0x1C];           /* 0x64 */
        };
        LIGHT_POINT point;
        LIGHT_SPOT spot;
        LIGHT_ATTN attn;
        LIGHT_PARALLEL parallel;
    };
    u8 r_no;                         /* 0x80 */
    u8 field_0x81[0x3];              /* 0x81 */
    _GXColor color;                  /* 0x84: base_color as the move function changes it */
    u16 parent;                      /* 0x88 ? */
    u8 field_0x8a[0x6];              /* 0x8A */
    Vec field_0x90;                  /* 0x90 */
    cModel* field_0xa0;              /* 0xA0 */
    /* size 0xB0 or more */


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
    Vec getPos() { return field_0x90; }
    int getNormal(tagVec*, tagVec*);
    void setTrans(int);
    void hitAdjust();
    void setSpotNormal(tagVec&);
    void setSpotTarget(tagVec&);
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
