#ifndef CAM_QFPS_H
#define CAM_QFPS_H

#include "types.h"
#include "vec.h"

struct CAMERA_POINT;
struct _CAMERA_DATA;
struct _CUT_INFO;
struct tagVec;

struct QFPS_OFFSET {
    Vec field_0x00;                  /* 0x00 */
    Vec field_0x10;                  /* 0x10 */
    Vec field_0x20;                  /* 0x20 */
    float field_0x30;                /* 0x30 */
    float field_0x34;                /* 0x34 */
    /* size 0x40 or more */
};

class CameraQuasiFPS {
public:
    u8 field_0x00[0x100];            /* 0x00 */
    Vec field_0x100;                 /* 0x100 ? */
    Vec field_0x110;                 /* 0x110 ? */
    float field_0x120;               /* 0x120 */
    float field_0x124;               /* 0x124 ? */
    u8 field_0x128[0x18];            /* 0x128 */
    s32 field_0x140;                 /* 0x140 */
    s32 field_0x144;                 /* 0x144 ? */
    s32 field_0x148;                 /* 0x148 ? */
    s32 field_0x14c;                 /* 0x14C ? */
    s32 field_0x150;                 /* 0x150 ? */
    s32 field_0x154;                 /* 0x154 ? */
    s32 field_0x158;                 /* 0x158 ? */
    s32 field_0x15c;                 /* 0x15C ? */
    s32 field_0x160;                 /* 0x160 ? */
    s32 field_0x164;                 /* 0x164 ? */
    s32 field_0x168;                 /* 0x168 ? */
    s32 field_0x16c;                 /* 0x16C ? */
    s32 field_0x170;                 /* 0x170 ? */
    s32 field_0x174;                 /* 0x174 ? */
    s32 field_0x178;                 /* 0x178 ? */
    s32 field_0x17c;                 /* 0x17C */
    s32 field_0x180;                 /* 0x180 ? */
    s32 field_0x184;                 /* 0x184 ? */
    s32 field_0x188;                 /* 0x188 ? */
    s32 field_0x18c;                 /* 0x18C ? */
    s32 field_0x190;                 /* 0x190 ? */
    s32 field_0x194;                 /* 0x194 */
    s32 field_0x198;                 /* 0x198 */
    s32 field_0x19c;                 /* 0x19C */
    s32 field_0x1a0;                 /* 0x1A0 */
    s32 field_0x1a4;                 /* 0x1A4 ? */
    u8 field_0x1a8[0x8];             /* 0x1A8 */
    Vec field_0x1b0;                 /* 0x1B0 ? */
    Vec field_0x1c0;                 /* 0x1C0 ? */
    float field_0x1d0;               /* 0x1D0 ? */
    float field_0x1d4[3];            /* 0x1D4 ? */
    u8 field_0x1e0[2][0x10];         /* 0x1E0 ?: float first in each */
    Vec field_0x200;                 /* 0x200 ? */
    tagVec* field_0x210;             /* 0x210 ? */
    s32 field_0x214;                 /* 0x214 ? */
    float field_0x218;               /* 0x218 */
    u8 field_0x21c;                  /* 0x21C ? */
    u8 field_0x21d;                  /* 0x21D ? */
    u8 field_0x21e;                  /* 0x21E */
    u8 field_0x21f[0x41];            /* 0x21F */
    float field_0x260;               /* 0x260 ? */
    float field_0x264;               /* 0x264 ? */
    s32 field_0x268;                 /* 0x268 */
    u8 field_0x26c[0x4];             /* 0x26C */
    Vec field_0x270;                 /* 0x270 ? */
    u8 field_0x280;                  /* 0x280 ? */
    u8 field_0x281[0x3];             /* 0x281 */
    float field_0x284;               /* 0x284 */
    float field_0x288;               /* 0x288 */
    float field_0x28c;               /* 0x28C */
    s16 field_0x290;                 /* 0x290 ? */
    u16 field_0x292;                 /* 0x292 */
    s32 field_0x294;                 /* 0x294 */
    /* size 0x2A0 or more */

    void LRinfo(void*);
    int LRcheck();
    void calcDepressionRatio();
    void setPlayerLocation(float (*)[4], tagVec*);
    void calcBaseMatrix(float (*)[4]);
    int checkFBLR();
    void setBlendCount(int);
    void setFloorRatio(float);
    void checkCameraType();
    void calcOffset(QFPS_OFFSET*);
    void hitCheck(float (*)[4], QFPS_OFFSET*, CAMERA_POINT*);
    void setBlendData(QFPS_OFFSET ((*)[2])[3], QFPS_OFFSET ((*)[2])[3]);
    void setAreaData(_CAMERA_DATA*);
    void offsetCorrection();
    void bindDefaultCamera();
    void bindAreaCamera(_CUT_INFO*);
    void init();
    void move();
};

#endif
