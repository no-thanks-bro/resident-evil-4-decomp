#ifndef LIGHT_H
#define LIGHT_H

#include "types.h"
#include "vec.h"
#include "gx.h"
#include "libc.h"
#include "main_mem.h"
#include "manager.h"
#include "unit.h"
#include "light_const.h"
#include "light_rate.h"

/* Files compiled without optimisation keep these in .rodata. Their meaning is not known, the names are ours. */
const int LIGHT_CONST_7 = 1, LIGHT_CONST_8 = 2, LIGHT_CONST_9 = 4, LIGHT_CONST_10 = 3, LIGHT_CONST_11 = 6, LIGHT_CONST_12 = 5, LIGHT_CONST_13 = 7;

class cLit;
class cLight;
class cParts;
class cLightEnv;
class cModel;
struct ESP_LIGHT_ENV;
struct tagVec;

/* cLight::be_flag and cLightWork::be_flag, besides BE_ALIVE */
enum {
    LIGHT_BE_TRANS = 0x2,            /* shines: setTrans() */
    LIGHT_BE_SCR = 0x4               /* belongs to the cut of the room: checkScr() */
};

struct cLightWork {
    u8 be_flag;                      /* 0x00 */
    u8 type;                         /* 0x01 */
    u8 id;                           /* 0x02 */
    u8 mask;                         /* 0x03 */
    float range;                     /* 0x04 */
    _GXColor color;                  /* 0x08 */
    float bright;                    /* 0x0C */
    float pos_x;                     /* 0x10 */
    float pos_y;                     /* 0x14 */
    float pos_z;                     /* 0x18 */
    u8 parent_kind;                  /* 0x1C */
    u8 kind;                         /* 0x1D */
    u8 field_0x1e;                   /* 0x1E ? */
    u8 field_0x1f;                   /* 0x1F ? */
    u32 parent_no;                   /* 0x20 */
    u16 hit_r;                       /* 0x24 */
    u16 field_0x26;                  /* 0x26 ? */
    s32 field_0x28;                  /* 0x28 ? */
    float normal_x;                  /* 0x2C: from here to 0x4F by the type */
    float normal_y;                  /* 0x30 */
    float normal_z;                  /* 0x34 */
    s32 field_0x38;                  /* 0x38 ? */
    float fade;                      /* 0x3C */
    u8 field_0x40[0xc];              /* 0x40 */
    s32 field_0x4c;                  /* 0x4C ? */
    u8 field_0x50[0x18];             /* 0x50 */
    s32 field_0x68;                  /* 0x68 ? */
    u8 field_0x6c[0x4];              /* 0x6C */
    /* size 0x70 or more */
};

/* The wind for cloth and hair */
class cPenWind {
public:
    s8 ang;                          /* 0x00: 127 = half a turn */
    u8 power;                        /* 0x01: in percent */
    u8 rate;                         /* 0x02: in percent */
    u8 field_0x03[0x1];              /* 0x03 */

    void set();
};

struct LIGHT_FOG {
    int type;                        /* 0x00: _GXFogType */
    float start;                     /* 0x04 */
    float end;                       /* 0x08 */
    _GXColor color;                  /* 0x0C */
};

/* What a camera cut sets for the whole picture; its lights stand behind it. */
class cLightEnv {
public:
    _GXColor ambient_scr;            /* 0x00: the least light on the parts of the room */
    u32 light_num;                   /* 0x04 */
    LIGHT_FOG fog;                   /* 0x08 */
    int sky_fog_type;                /* 0x18 */
    u8 field_0x1c[0x8];              /* 0x1C */
    _GXColor sky_fog_color;          /* 0x24 */
    s32 focus_z;                     /* 0x28: from here on the picture is blurred, as a value of the depth buffer */
    u8 field_0x2c;                   /* 0x2C */
    u8 focus_power;                  /* 0x2D */
    u8 focus_level;                  /* 0x2E */
    u8 blur_alpha;                   /* 0x2F */
    u8 flag;                         /* 0x30: 1 = tune holds */
    u8 field_0x31[0x3];              /* 0x31 */
    _GXColor tune[3];                /* 0x34 */
    u8 cs_scale[0x4];                /* 0x40: [0] and [1] for gxCsScale */
    float far_rate;                  /* 0x44: how much nearer than the end of the fog nothing is drawn any more */
    u8 hokan_time;                   /* 0x48: how long the fog changes */
    u8 mpg_type;                     /* 0x49: MPGTYPE */
    u8 field_0x4a[0x2];              /* 0x4A */
    cPenWind wind;                   /* 0x4C */
    u8 blur_type;                    /* 0x50 */
    s8 blur_power;                   /* 0x51 */
    u8 lod_pow;                      /* 0x52 */
    u8 lod_num;                      /* 0x53 */
    u8 lod_type;                     /* 0x54 */
    s8 contrast[3];                  /* 0x55 */
    float lod_dist;                  /* 0x58 */
    _GXColor ambient;                /* 0x5C: the least light on a model */
    _GXColor ambient_em;             /* 0x60: the same for those with the flag 8 */
    /* size 0x64 */

    cLightWork* getLightWork(u32);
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
    u8 type;                         /* 0x0D: how it shines, light_func[] */
    u8 id;                           /* 0x0E: its class and its move function */
    u8 mask;                         /* 0x0F: for whom, cModel::light_info.flag */
    float range;                     /* 0x10: 0 = everywhere */
    _GXColor base_color;             /* 0x14 */
    float bright;                    /* 0x18 */
    u8 field_0x1c[0x4];              /* 0x1C */
    Vec pos;                         /* 0x20: from its parent */
    u8 parent_kind;                  /* 0x30: 0 none, 1 enemy, 2 part of the room, 3 thing of the room, 4 object */
    u8 kind;                         /* 0x31: cLightMgr::kind_flag */
    u8 field_0x32;                   /* 0x32 */
    u8 field_0x33;                   /* 0x33 */
    union {
        u32 parent_no;               /* 0x34: which model, in the upper half which part */
        struct {
            u16 parent_id;
            u16 parent_parts;        /* 0x36 */
        };
    };
    u16 hit_r;                       /* 0x38: how far it keeps from a wall, 0 = it does not */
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
    Vec world_pos;                   /* 0x90 */
    cModel* parent_model;            /* 0xA0 */
    /* size 0xB0 or more */


    cLight();

    void move();
    cLight& operator=(const cLightWork&);
    bool ckFlag(u32 bit) { return (be_flag & bit) != 0; }
    bool checkScr();
    int setParent(u8, u32);
    bool setParent(cModel*);
    cModel* calcParent();
    cParts* getCoord();
    bool isParent(const cModel*);
    int calcPos(tagVec*, tagVec*);
    Vec getPos() { return world_pos; }
    int getNormal(tagVec*, tagVec*);
    void setTrans(int);
    void hitAdjust();
    void setSpotNormal(tagVec&);
    void setSpotTarget(tagVec&);
};

class cLightMgr : public cManager<cLight> {
public:
    static const float FarDistance;  /* of the fog that is not to be seen */

    cLit* lit;                       /* 0x1C: the one in use */
    cLightEnv env;                   /* 0x20 */
    u32 kind_flag[8];                /* 0x84: for each number (cLight::kind): is the light on? */
    u8 field_0xa4[0x20];             /* 0xA4 */
    u32* path;                       /* 0xC4: a number, then as many offsets */
    cLit* room_lit;                  /* 0xC8: by LIT_TYPE */
    cLit* room_lit1;                 /* 0xCC: the lights of the cuts */
    cLit* room_lit2;                 /* 0xD0 */
    s32 cut_no;                      /* 0xD4 */
    u8 hokan_time;                   /* 0xD8: until the fog is that of the new cut */
    u8 field_0xd9[0x3];              /* 0xD9 */
    float field_0xdc;                /* 0xDC */
    u8 field_0xe0[0x4];              /* 0xE0 */
    _GXColor tune[3];                /* 0xE4 */
    s32 field_0xf0;                  /* 0xF0 ? */
    /* size 0xF4 */

    enum LIT_TYPE { LIT_TYPE_0, LIT_TYPE_1, LIT_TYPE_2 };

    cLightMgr();
    virtual void* memAlloc(u32 bytes) { return mem_alloc(bytes, NULL, 0, true, 13, 16); }
    virtual void memFree(void* p) { Mem_free(p); }
    virtual void memClear(void* p, u32 bytes) { memset(p, 0, bytes); }
    virtual void log(char*, ...);
    virtual int construct(cLight*, u32);

    void init(void (**)(cLight*));
    int roomInit(u32, u32, u32);
    /* the functions of the manager, which the ones below would hide */
    cLight* create(u32 id) { return cManager<cLight>::create(id); }
    cLight* create() { return cManager<cLight>::create(); }
    /* GUESS: the game removed this function; known is only that one of the three is longer than the others. */
    cLight* create(u8 id, u8 no) { return cManager<cLight>::create(id, no); }
    cLight* create(const cLightWork*);
    cLight* createBack(const cLightWork*);
    cLight* create(u32, int, int, u8);
    cLight* createBack(u32, int, int, u8);
    cLight* create(LIT_TYPE, int, int, u8);
    cLight* createBack(LIT_TYPE, int, int, u8);
    int onKind(u8);
    int offKind(u8);
    bool checkKind(u8);
    cLight* getKindLight(u8);
    int roomLitSet(u32);
    bool roomLitCheck();
    int move();
    void hokanMove();
    cLightEnv* getEnvPtr();
    void setModel2(cModel*);
    void setCloth(cModel*, u32);
    void setEsp(ESP_LIGHT_ENV*, u32);
    int update(int, s8);
    int setThermo();
    int registCut(cLightEnv*, s8);
    cLightEnv* getCutAddr(LIT_TYPE, int);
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
    u8* getPathPtr(u16);
    void setItemLight();
    void beginEvent();
    void endEvent();
    void inSscrn();
    void outSscrn(u32);
};

class cLit {
public:
    u16 cut_num;                     /* 0x00 */
    u8 version;                      /* 0x02 */
    u8 max_light;                    /* 0x03: of one cut */
    u32 cut[11];                     /* 0x04: offsets, 0 = none */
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
    cLightEnv* getCut(u16);
    int versionUp();
    int getMaxLight();
};

class cLight02 : public cLight {
public:
};

class cLight06 : public cLight {
public:
};

void Light00_Move(cLight*);

extern cLightMgr LightMgr;
inline void LightSetModel2(cModel* model) { LightMgr.setModel2(model); }

#endif
