#ifndef LIGHT_AREA_H
#define LIGHT_AREA_H

#include "types.h"
#include "vec.h"

class cModel;
struct tagVec;

/* A light that hangs on a part of a model. */
class cLightInfo {
public:
    Mtx inv;         /* 0x00: from the world into the light */
    Vec ofs;         /* 0x40 */
    Vec size;        /* 0x50 */
    s32 light[4];    /* 0x60 */
    u32 mask;        /* 0x70 */
    float radius;    /* 0x74 */
    u8 flag;         /* 0x78 */
    u8 type;         /* 0x79: the lowest two bits are the shape */
    s8 parts;        /* 0x7A: 0 = the model itself, otherwise the number of the part + 1 */
    u8 field_0x7b;
    /* size 0x80 */

    cLightInfo();

    int init2(u8, short, tagVec*, tagVec*, u8);
    void updateMatrix(cModel*);
    int getPos(cModel*, tagVec&);
};

/* The brightness of a light over time: a list of values, one per call. */
class cLightPath {
public:
    u8* top;         /* 0x00 */
    u8* now;         /* 0x04 */
    u8 flag;         /* 0x08 */
    /* size 0xC */

    int setPath(u8*, u8);
    int movePath();
};

void LightAreaInit();
int LightAreaDataLoad(u32);
void LightAreaUpdate();

#endif
