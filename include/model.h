#ifndef MODEL_H
#define MODEL_H

#include "types.h"
#include "coord.h"
#include "manager.h"
#include "ps2otw.h"
#include "vec.h"
#include "unit.h"

class cCoord;
class cModel;
class cModelInfo;
class cParts;

enum TEXANM_BLND_TYPE { TEXANM_BLND_TYPE_0 };

struct TEXBLEND_TBL {
};

struct cBoundingBox {
};

struct cModelData {
};

class cModel : public cCoord {
public:
    cParts* parts;            /* 0x110 */
    u32 field_0x114;          /* 0x114 */
    u8 r_no[4];               /* 0x118: which step of move() */
    u8 id;                    /* 0x11C */
    u8 field_0x11d[0x39];     /* 0x11D */
    u8 field_0x156;           /* 0x156 */
    u8 field_0x157[0x265];    /* 0x157 */
    OTW otw;                  /* 0x3BC */
    u8 field_0x3d4[0xC];      /* 0x3D4 */

    cModel();
    virtual void matUpdate();
    virtual void move() {}
    virtual void setNoSuspend(int);    // inline

    int modelInit(u32, u32);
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
    void setRno(u8, u8, u8, u8);    // inline
    int isTrans() const;    // inline
    cParts* getPartsPtr(int no) const;    // inline

    // static variable: mm
    // static variable: pm
};

class cModelInfo : public cUnit {
public:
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

    int create(u32, u32);
};

void getBoundingBox(cModelData*, cBoundingBox*);
int GetPartsAddr(cParts*, u32);
int GetModelInfoAddr(cModelInfo*, u32);
void ModelInfoSetTrans(cModel*, u32, bool);

#endif
