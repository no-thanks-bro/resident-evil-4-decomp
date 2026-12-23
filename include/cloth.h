#ifndef CLOTH_H
#define CLOTH_H

#include "types.h"
#include "vec.h"
#include "ps2otw.h"

struct TEXHeader;
struct _GXTexObj;
struct _GXTlutObj;
struct tagVec;

/* Cloth::be_flag */
enum {
    CLOTH_BE_ALIVE = 0x1,            /* in use */
    CLOTH_BE_TRANS = 0x20            /* is drawn */
};

class Cloth {
public:
    u8 be_flag;                      /* 0x00: CLOTH_BE_... */
    u8 field_0x01[0x1];              /* 0x01 */
    u8 x_num;                        /* 0x02: points across */
    u8 y_num;                        /* 0x03: points down */
    float x_len;                     /* 0x04: from one point to the next */
    float y_len;                     /* 0x08 */
    float scale;                     /* 0x0C */
    Vec* pos;                        /* 0x10 */
    Vec* normal;                     /* 0x14 */
    Vec* speed;                      /* 0x18 */
    u8 field_0x1c[0x4];              /* 0x1C */
    Mtx mtx;                         /* 0x20 */
    Vec center;                      /* 0x60 */
    float radius;                    /* 0x70 */
    TEXHeader** tex;                 /* 0x74 */
    _GXTlutObj* tlut_obj;            /* 0x78 */
    _GXTexObj* tex_obj;              /* 0x7C */
    u8 r;                            /* 0x80 */
    u8 g;                            /* 0x81 */
    u8 b;                            /* 0x82 */
    u8 a;                            /* 0x83 */
    Vec* work;                       /* 0x84: the memory of the points */
    s32 fix_type;                    /* 0x88: what does not move: 0 = the top row, else the top four */
    s32 add_blend;                   /* 0x8C: 1 = its colour is added to the picture */
    OTW otw;                         /* 0x90 */
    /* size 0xB0 */

    void Set(tagVec, tagVec, u8, u8, float, float, float, TEXHeader**, _GXTexObj*, _GXTlutObj*, int);
    void SetPosAng(tagVec ang, tagVec pos);
    void Destroy();
    void calcSpeed(float);
    void move();
    void calcNormal();
    void disturbance(u32, u32, float);
};

extern Cloth ClothWk[8];

void ClothInit();
void ClothRoomInit();
int ClothTexSetUp(u8*, TEXHeader**, _GXTexObj*, _GXTlutObj*);
int PullCloth(Cloth**);
void ClothDraw();

#endif
