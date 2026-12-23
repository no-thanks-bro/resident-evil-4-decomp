#ifndef CAM_QFPS_H
#define CAM_QFPS_H

#include "types.h"
#include "vec.h"
#include "camera.h"

struct CAMERA_POINT;
struct _CAMERA_DATA;
struct _CUT_INFO;
struct tagVec;

struct QFPS_OFFSET {
    Vec pos;                         /* 0x00: of the camera, from the player */
    Vec pivot;                       /* 0x10: by the player, the view turns round it */
    Vec target;                      /* 0x20 */
    float roll;                      /* 0x30 */
    float fovy;                      /* 0x34 */
    /* size 0x40 */
};

class CameraQuasiFPS {
public:
    CAMERA camera;                   /* 0x00 */
    QFPS_OFFSET (*offset_tbl[15])[2][3]; /* 0x140: by the way the player stands */
    QFPS_OFFSET (*move_tbl[6])[2][3];    /* 0x17C: by the kind of player */
    QFPS_OFFSET (*offset)[2][3];     /* 0x194 */
    QFPS_OFFSET (*move_offset)[2][3]; /* 0x198 */
    QFPS_OFFSET* now_ofs;            /* 0x19C */
    QFPS_OFFSET* old_ofs;            /* 0x1A0: the one before, while it changes */
    s32 lr_info;                     /* 0x1A4 */
    u8 field_0x1a8[0x8];             /* 0x1A8 */
    Vec base_ofs;                    /* 0x1B0: once: how far the player's matrix is moved, */
    Vec base_dir;                    /* 0x1C0: and where it looks */
    Mtx player_mtx;                  /* 0x1D0 */
    tagVec* floor_normal;            /* 0x210 */
    s32 field_0x214;                 /* 0x214 ? */
    float smooth_rate;               /* 0x218 */
    u8 player_type;                  /* 0x21C */
    u8 offset_type;                  /* 0x21D */
    u8 reset;                        /* 0x21E: goes to its place at once */
    u8 field_0x21f[0x41];            /* 0x21F */
    float blend_rate;                /* 0x260 */
    s32 blend_max;                   /* 0x264 */
    s32 blend_cnt;                   /* 0x268 */
    u8 field_0x26c[0x4];             /* 0x26C */
    Vec look_pos;                    /* 0x270 */
    u8 fblr;                         /* 0x280: what checkFBLR() says */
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
    void keepOffset()
    {
        if (offset && move_offset) {
            setBlendData(offset, move_offset);
        }
    }
    void setAreaData(_CAMERA_DATA*);
    void offsetCorrection();
    void bindDefaultCamera();
    void bindAreaCamera(_CUT_INFO*);
    void init();
    void move();
};

#endif
