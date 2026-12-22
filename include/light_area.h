#ifndef LIGHT_AREA_H
#define LIGHT_AREA_H

#include "types.h"

class cModel;
struct tagVec;

class cLightInfo {
public:
    cLightInfo();

    int init2(u8, short, tagVec*, tagVec*, u8);
    void updateMatrix(cModel*);
    int getPos(cModel*, tagVec&);
};

class cLightPath {
public:
    int setPath(u8*, u8);
    int movePath();
};

void LightAreaInit();
int LightAreaDataLoad(u32);
void LightAreaUpdate();

#endif
