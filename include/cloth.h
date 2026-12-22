#ifndef CLOTH_H
#define CLOTH_H

#include "types.h"

class Cloth;
struct TEXHeader;
struct _GXTexObj;
struct _GXTlutObj;
struct tagVec;

class Cloth {
public:
    void Set(tagVec, tagVec, u8, u8, float, float, float, TEXHeader**, _GXTexObj*, _GXTlutObj*, int);
    void SetPosAng(tagVec, tagVec);
    void Destroy();
    void calcSpeed(float);
    void move();
    void calcNormal();
    void disturbance(u32, u32, float);
};

void ClothInit();
void ClothRoomInit();
int ClothTexSetUp(u8*, TEXHeader**, _GXTexObj*, _GXTlutObj*);
int PullCloth(Cloth**);
void ClothDraw();

#endif
