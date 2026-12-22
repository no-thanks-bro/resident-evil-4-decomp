#ifndef LIGHT_AREA_H
#define LIGHT_AREA_H

#include "types.h"
#include "vec.h"

class cModel;
struct tagVec;

class cLightInfo {
public:
    s32 field_0x00;                  /* 0x00 ? */
    s32 field_0x04;                  /* 0x04 */
    s32 field_0x08;                  /* 0x08 */
    s32 field_0x0c;                  /* 0x0C */
    s32 field_0x10;                  /* 0x10 */
    u8 field_0x14[0x2c];             /* 0x14 */
    Vec field_0x40;                  /* 0x40 */
    Vec field_0x50;                  /* 0x50 */
    s32 field_0x60;                  /* 0x60 */
    s32 field_0x64;                  /* 0x64 ? */
    u8 field_0x68[0x8];              /* 0x68 */
    s32 field_0x70;                  /* 0x70 */
    float field_0x74;                /* 0x74 ? */
    u8 field_0x78;                   /* 0x78 */
    u8 field_0x79;                   /* 0x79 */
    s8 field_0x7a;                   /* 0x7A */
    u8 field_0x7b;                   /* 0x7B ? */
    /* size 0x80 or more */

    cLightInfo();

    int init2(u8, short, tagVec*, tagVec*, u8);
    void updateMatrix(cModel*);
    int getPos(cModel*, tagVec&);
};

class cLightPath {
public:
    u8* field_0x00;                  /* 0x00 ? */
    u8* field_0x04;                  /* 0x04 ? */
    float field_0x08;                /* 0x08 ? */
    /* size 0xC or more */

    int setPath(u8*, u8);
    int movePath();
};

void LightAreaInit();
int LightAreaDataLoad(u32);
void LightAreaUpdate();

#endif
