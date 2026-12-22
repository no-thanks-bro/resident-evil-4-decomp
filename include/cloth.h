#ifndef CLOTH_H
#define CLOTH_H

#include "types.h"
#include "vec.h"

class Cloth;
struct TEXHeader;
struct _GXTexObj;
struct _GXTlutObj;
struct tagVec;

class Cloth {
public:
    u8 field_0x00;                   /* 0x00 ? */
    u8 field_0x01[0x1];              /* 0x01 */
    u8 field_0x02;                   /* 0x02 */
    u8 field_0x03;                   /* 0x03 */
    float field_0x04;                /* 0x04 */
    float field_0x08;                /* 0x08 */
    float field_0x0c;                /* 0x0C ? */
    s32 field_0x10;                  /* 0x10 */
    s32 field_0x14;                  /* 0x14 ? */
    s32 field_0x18;                  /* 0x18 */
    u8 field_0x1c[0x4];              /* 0x1C */
    Mtx field_0x20;                  /* 0x20 */
    float field_0x60;                /* 0x60 ? */
    s32 field_0x64;                  /* 0x64 ? */
    s32 field_0x68;                  /* 0x68 ? */
    u8 field_0x6c[0x4];              /* 0x6C */
    float field_0x70;                /* 0x70 ? */
    TEXHeader** field_0x74;          /* 0x74 ? */
    _GXTlutObj* field_0x78;          /* 0x78 ? */
    _GXTexObj* field_0x7c;           /* 0x7C ? */
    u8 field_0x80;                   /* 0x80 ? */
    u8 field_0x81;                   /* 0x81 ? */
    u8 field_0x82;                   /* 0x82 ? */
    u8 field_0x83;                   /* 0x83 ? */
    s32 field_0x84;                  /* 0x84 */
    s32 field_0x88;                  /* 0x88 */
    s32 field_0x8c;                  /* 0x8C ? */
    /* size 0x90 or more */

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
