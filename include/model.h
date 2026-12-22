#ifndef MODEL_H
#define MODEL_H

#include "types.h"
#include "motion.h"
#include "light_area.h"
#include "atari_info.h"
#include "coord.h"
#include "manager.h"
#include "ps2otw.h"
#include "vec.h"
#include "unit.h"

struct cModelData;
struct TEXBLEND_TBL;
struct MOTION_INFO;
class cCoord;
class cModel;
class cModelInfo;
class cParts;

enum TEXANM_BLND_TYPE { TEXANM_BLND_TYPE_0 };

struct TEXBLEND_TBL {
    u8 field_0x00;                   /* 0x00 */
    u8 field_0x01;                   /* 0x01 ? */
    u8 field_0x02[0x2];              /* 0x02 */
    u8 field_0x04;                   /* 0x04 */
    u8 field_0x05;                   /* 0x05 */
    u8 field_0x06;                   /* 0x06 ? */
    u8 field_0x07[0x1];              /* 0x07 */
    /* size 0x8 or more */
};

struct cBoundingBox {
    Vec field_0x00;                  /* 0x00 ? */
    Vec field_0x10;                  /* 0x10 ? */
    /* size 0x20 or more */
};

struct cModelData {
    u8 field_0x00;                   /* 0x00 ? */
    u8 field_0x01;                   /* 0x01 ? */
    u8 field_0x02;                   /* 0x02 ? */
    u8 field_0x03;                   /* 0x03 ? */
    s32 field_0x04;                  /* 0x04 ? */
    u16 field_0x08;                  /* 0x08 */
    u16 field_0x0a;                  /* 0x0A */
    float field_0x0c;                /* 0x0C ? */
    s32 field_0x10;                  /* 0x10 ? */
    s32 field_0x14;                  /* 0x14 ? */
    s32 field_0x18;                  /* 0x18 ? */
    s32 field_0x1c;                  /* 0x1C ? */
    s32 field_0x20;                  /* 0x20 */
    s32 field_0x24;                  /* 0x24 ? */
    s32 field_0x28;                  /* 0x28 ? */
    s32 field_0x2c;                  /* 0x2C ? */
    s32 field_0x30;                  /* 0x30 ? */
    s32 field_0x34;                  /* 0x34 ? */
    s32 field_0x38;                  /* 0x38 ? */
    u16 field_0x3c;                  /* 0x3C */
    u8 field_0x3e[0x2];              /* 0x3E */
    /* size 0x40 or more */
};

struct cModelState {
    s32 field_0x00;                  /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    /* size 0x8 or more */

    void SetLightIgnore(int);
    void setFlag(u32 bit) { field_0x04 |= bit; }
};

class cModel : public cCoord {
public:
    cParts* parts;                   /* 0x110 */
    u32 field_0x114;                 /* 0x114 */
    u8 r_no[4];                      /* 0x118 */
    u8 id;                           /* 0x11C */
    u8 field_0x11d;                  /* 0x11D */
    u8 parts_num;                    /* 0x11E */
    u8 field_0x11f;                  /* 0x11F */
    Vec field_0x120;                 /* 0x120 */
    Vec old_pos;                     /* 0x130 */
    Vec field_0x140;                 /* 0x140 */
    tagVec* field_0x150;             /* 0x150 */
    u8 field_0x154;                  /* 0x154 ? */
    u8 field_0x155;                  /* 0x155 */
    u8 field_0x156;                  /* 0x156 */
    u8 field_0x157;                  /* 0x157 */
    s32 field_0x158;                 /* 0x158 */
    s32 field_0x15c;                 /* 0x15C ? */
    u8 field_0x160;                  /* 0x160 ? */
    u8 field_0x161;                  /* 0x161 */
    u8 field_0x162;                  /* 0x162 ? */
    u8 field_0x163;                  /* 0x163 ? */
    s32 field_0x164;                 /* 0x164 */
    s32 field_0x168;                 /* 0x168 */
    s32 field_0x16c;                 /* 0x16C */
    s32 field_0x170;                 /* 0x170 ? */
    s32 field_0x174;                 /* 0x174 ? */
    float field_0x178;               /* 0x178 ? */
    s32 field_0x17c;                 /* 0x17C */
    s32 field_0x180;                 /* 0x180 */
    s32 field_0x184;                 /* 0x184 */
    float field_0x188;               /* 0x188 */
    float field_0x18c;               /* 0x18C ? */
    cModelInfo* model_info;          /* 0x190 */
    s32 field_0x194;                 /* 0x194 */
    s32 field_0x198;                 /* 0x198 */
    s32 field_0x19c;                 /* 0x19C */
    cLightInfo light_info;           /* 0x1A0 */
    MOTION_INFO motion;              /* 0x220 */
    MOTION_INFO* field_0x310;        /* 0x310 */
    s32 field_0x314;                 /* 0x314 */
    cModelData* field_0x318;         /* 0x318 ? */
    u8 field_0x31c[0x4];             /* 0x31C */
    cAtariInfo atari_info;           /* 0x320 */
    s32 field_0x390;                 /* 0x390 ? */
    s32 field_0x394;                 /* 0x394 ? */
    void* field_0x398;               /* 0x398 */
    cModelState state;               /* 0x39C */
    s32 field_0x3a4;                 /* 0x3A4 */
    float field_0x3a8;               /* 0x3A8 */
    u16 field_0x3ac;                 /* 0x3AC */
    u16 field_0x3ae;                 /* 0x3AE ? */
    u8 field_0x3b0[0x4];             /* 0x3B0 */
    u8 field_0x3b4;                  /* 0x3B4 */
    u8 field_0x3b5[0x7];             /* 0x3B5 */
    OTW otw;                         /* 0x3BC */
    /* size 0x3E0 */


    cModel();
    virtual void matUpdate();
    virtual void move() {}
    virtual void setNoSuspend(int);    // inline

    cModelInfo* modelInit(u32, u32);
    int initJoint(cModelData*);
    void releaseJoint();
    void setPartsOffset(cModelData*);
    void setPartsParent();
    void partsMatCalc();
    void matBlend(float, u32);
    void zeroPartsPosInit(tagVec&, tagVec&);
    void partsWorldCalc();
    void setParent(cCoord*, tagVec&, tagVec&);
    void setParent(cModel*, u32, tagVec&, tagVec&);
    void updateOldPos();
    void setPos(const tagVec&);
    void setAng(const tagVec&);
    void setSca(const tagVec&);
    void addModel(cModelInfo*);
    void partsFixMemory(u32);
    void partsFixAdjust();
    void push();
    int deleteModelData(cModelData*);
    int deleteModelInfo(cModelInfo*);
    int swapModelInfo(cModelData*, cModelInfo*);
    void releaseModelInfo();
    int makePartsList(u8);
    void setJointInfo(cModelData*);
    void releasePartsList(u32);
    void motionSet(u32, u8, u16, u16, u32);
    int motionMove();
    void motionPause();
    void setRno(u8 no0, u8 no1, u8 no2, u8 no3)
    {
        r_no[0] = no0;
        r_no[1] = no1;
        r_no[2] = no2;
        r_no[3] = no3;
    }
    int isTrans() const;    // inline
    cParts* getPartsPtr(int no) const;    // inline

    // static variable: mm
    // static variable: pm
};

class cModelInfo : public cUnit {
public:
    cModelData* model_data;          /* 0x0C */
    void* tex_palette;               /* 0x10 */
    void* next_info;                 /* 0x14 ? */
    u8 field_0x18;                   /* 0x18 */
    u8 field_0x19;                   /* 0x19 ? */
    u8 field_0x1a;                   /* 0x1A ? */
    u8 field_0x1b;                   /* 0x1B */
    u8 field_0x1c;                   /* 0x1C ? */
    u8 field_0x1d;                   /* 0x1D */
    u8 field_0x1e;                   /* 0x1E */
    u8 field_0x1f;                   /* 0x1F */
    void* field_0x20;                /* 0x20 */
    s32 field_0x24;                  /* 0x24 */
    s32 field_0x28;                  /* 0x28 */
    s32 field_0x2c;                  /* 0x2C ? */
    s32 field_0x30;                  /* 0x30 ? */
    u8 field_0x34;                   /* 0x34 */
    u8 field_0x35[0x7];              /* 0x35 */
    s32 field_0x3c;                  /* 0x3C */
    u16 field_0x40;                  /* 0x40 ? */
    u8 field_0x42[0x2];              /* 0x42 */
    float field_0x44;                /* 0x44 */
    s32 field_0x48;                  /* 0x48 ? */
    s32 tpl_addr;                    /* 0x4C ? */
    u8 field_0x50[0xc];              /* 0x50 */
    float field_0x5c;                /* 0x5C */
    u8 field_0x60[4][0x8];           /* 0x60 ?: int first in each */
    u8 field_0x80[0x4];              /* 0x80 */
    u16 blend_flag;                  /* 0x84 */
    u16 blend_ratio;                 /* 0x86 ? */
    u8 field_0x88[0x1];              /* 0x88 */
    u8 blend_type;                   /* 0x89 ? */
    u8 field_0x8a[0x2];              /* 0x8A */
    TEXBLEND_TBL* blend_tbl;         /* 0x8C ? */
    s32 field_0x90;                  /* 0x90 ? */
    s32 field_0x94;                  /* 0x94 ? */
    float field_0x98;                /* 0x98 */
    float field_0x9c;                /* 0x9C */
    u8 field_0xa0[0x30];             /* 0xA0 */
    cBoundingBox bounding_box;       /* 0xD0 */
    Vec field_0xf0;                  /* 0xF0 ? */
    Vec field_0x100;                 /* 0x100 ? */
    Vec field_0x110;                 /* 0x110 ? */
    Vec field_0x120;                 /* 0x120 ? */
    /* size 0x130 or more */

    cModelInfo();

    void init(u32, u32);
    void addTplAddr(u32);
    void setTexBlendTbl(TEXBLEND_TBL*);
    void setBlendRatio(u16);
    void setBlendType(TEXANM_BLND_TYPE);
    void setSpecular(u8, u8, u8);
};

class cParts : public cCoord {
public:
    cParts* next_parts;              /* 0x110 */
    s32 field_0x114;                 /* 0x114 */
    u8 field_0x118[0x8];             /* 0x118 */
    Vec field_0x120;                 /* 0x120 ? */
    Vec field_0x130;                 /* 0x130 ? */
    Vec field_0x140;                 /* 0x140 ? */
    Vec field_0x150;                 /* 0x150 ? */
    u8 field_0x160[0x50];            /* 0x160 */
    s32 field_0x1b0;                 /* 0x1B0 ? */
    u8 field_0x1b4[0x2c];            /* 0x1B4 */
    Vec field_0x1e0;                 /* 0x1E0 */
    u8 field_0x1f0[0x80];            /* 0x1F0 */
    /* size 0x270 */

    cParts();
};

class cPartsMgr : public cManager<cParts> {
public:
    cPartsMgr();
    virtual void* memAlloc(u32);    // inline
    virtual void memFree(void*);    // inline
    virtual void memClear(void*, u32);    // inline
    virtual void log(char*, ...);
    virtual int construct(cParts*, u32);

    int createSequential(u32);
};

class cModInfoMgr : public cManager<cModelInfo> {
public:
    cModInfoMgr();
    virtual void* memAlloc(u32);    // inline
    virtual void memFree(void*);    // inline
    virtual void memClear(void*, u32);    // inline
    virtual void log(char*, ...);
    virtual int construct(cModelInfo*, u32);

    cModelInfo* create(u32, u32);
};

void getBoundingBox(cModelData*, cBoundingBox*);
int GetPartsAddr(cParts*, u32);
cModelInfo* GetModelInfoAddr(cModelInfo*, u32);
void ModelInfoSetTrans(cModel*, u32, bool);

#endif
