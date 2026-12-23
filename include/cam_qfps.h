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
    QFPS_OFFSET (*offset_tbl[15])[2][3]; /* 0x140: by the way the player stands */
    QFPS_OFFSET (*move_tbl[6])[2][3];    /* 0x17C: by the kind of player */
    QFPS_OFFSET (*offset)[2][3];     /* 0x194 */
    QFPS_OFFSET (*move_offset)[2][3]; /* 0x198 */
    QFPS_OFFSET* now_ofs;            /* 0x19C */
    QFPS_OFFSET* old_ofs;            /* 0x1A0: the one before, while it changes */
    s32 field_0x1a4;                 /* 0x1A4 ? */
    u8 field_0x1a8[0x8];             /* 0x1A8 */
    Vec field_0x1b0;                 /* 0x1B0 ? */
    Vec field_0x1c0;                 /* 0x1C0 ? */
    Mtx player_mtx;                  /* 0x1D0 */
    tagVec* field_0x210;             /* 0x210 ? */
    s32 field_0x214;                 /* 0x214 ? */
    float field_0x218;               /* 0x218 */
    u8 player_type;                  /* 0x21C */
    u8 offset_type;                  /* 0x21D */
    u8 field_0x21e;                  /* 0x21E */
    u8 field_0x21f[0x41];            /* 0x21F */
    float field_0x260;               /* 0x260 ? */
    s32 field_0x264;                 /* 0x264 */
    s32 field_0x268;                 /* 0x268 */
    u8 field_0x26c[0x4];             /* 0x26C */
    Vec look_pos;                    /* 0x270 */
    u8 field_0x280;                  /* 0x280 ? */
    u8 field_0x281[0x3];             /* 0x281 */
    float depression;                /* 0x284: -1.0 to 1.0, how far the camera looks up or down */
    float turn;                      /* 0x288: radians, how far to the side */
    float floor_ratio;               /* 0x28C */
    s16 look_time;                   /* 0x290: how long it looks at look_pos */
    s16 look_cnt;                    /* 0x292 */
    u32 flag;                        /* 0x294 */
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
