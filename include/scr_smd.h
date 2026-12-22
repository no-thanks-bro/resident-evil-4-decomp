#ifndef SCR_SMD_H
#define SCR_SMD_H

#include "types.h"
#include "vec.h"

class cEm;
struct TEXPalette;
class cObj;
class cSmd;
struct tagVec;

struct cSmxData {
    u8 field_0x00[0x1];              /* 0x00 */
    u8 field_0x01;                   /* 0x01 ? */
    u8 field_0x02[0xe];              /* 0x02 */
    u8 field_0x10;                   /* 0x10 ? */
    u8 field_0x11[0x3];              /* 0x11 */
    /* size 0x14 or more */
};

class cSmd {
public:
    TEXPalette* field_0x00;          /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    s32 field_0x08;                  /* 0x08 */
    s32 field_0x0c;                  /* 0x0C ? */
    Vec field_0x10;                  /* 0x10 */
    u8 field_0x20[0x10];             /* 0x20 */
    u8 field_0x30;                   /* 0x30 ? */
    u8 field_0x31;                   /* 0x31 ? */
    u8 field_0x32;                   /* 0x32 ? */
    u8 field_0x33;                   /* 0x33 */
    u8 field_0x34[0x4];              /* 0x34 */
    u8 field_0x38;                   /* 0x38 ? */
    u8 field_0x39[0x3a];             /* 0x39 */
    u8 field_0x73;                   /* 0x73 ? */
    /* size 0x80 or more */

    cSmd* getWorkPtr(int);
    int getBinPtr(int);
    int getTplPtr(int);
    int getMotPtr(int);
    int getWorkNum();
};

int SmdInit(cSmd*, cSmxData*, cSmd*);
void SmdClear(int);
void SmdSetup(int);
void SmxSetFlag(cObj*, u32);
cEm* SmdGetObjPtr(int);
int SmdGetObjNum();
cSmd* SmdGetWorkPtr(int);
cObj* SmdGetGroupObjPtr(int);
int SmdGetGroupObjPtr2(int);
cObj* SmdGetGroupNext(cObj*);
void SmdSetTrans(int, int);
cObj* SetObjSmd(u32, u32, const tagVec&, const tagVec&, u8, bool);

#endif
