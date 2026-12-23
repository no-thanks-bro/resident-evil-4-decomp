#ifndef CAM_APP_H
#define CAM_APP_H

#include "types.h"
#include "vec.h"
#include "camera.h"

class cParts;
struct CAMERA;
class cCamera;
class cEm;
class cModel;
struct tagVec;

class cCamera : public CAMERA {
public:
    virtual ~cCamera() {}
    virtual void move() = 0;

    void* operator new(u32, void* p) { return p; }
    void operator delete(void*, u32) {}
};

class IDApplication {
public:
    virtual ~IDApplication() {}
    virtual void init(void*) {}
    virtual void move(void*) {}
    virtual void quit(void*) {}

    void operator delete(void*, u32) {}
};

class CameraAttachedToMotion : public cCamera {
public:
    cModel* model;                   /* 0x150 */
    u8 field_0x154[0x12c];           /* 0x154 */
    /* size 0x280 or more */

    CameraAttachedToMotion(cModel*);
    virtual ~CameraAttachedToMotion();
    virtual void move();
};

class FocusAnimation {
public:
    u8 state;                        /* 0x00: 0 = getting blurred, 1 = getting sharp */
    u8 field_0x01[0x3];              /* 0x01 */
    int cnt;                         /* 0x04 */
    float time;                      /* 0x08 */
    u8 alpha;                        /* 0x0C */
    u8 field_0x0d[0x3];              /* 0x0D */
    /* size 0x10 or more */

    void init(int);
    void move(u32);
    void quit();
    void clear();
};

class IdScope : public IDApplication {
public:
    s32 zoom;                        /* 0x04: kept while the game shows something else */
    s32 number;                      /* 0x08 */
    s32 on;                          /* 0x0C */
    /* size 0x10 or more */

    virtual void init(void*);
    virtual void move(void*);
    virtual void quit(void*);

    void save(void*);
    void load(void*);
};

class CameraScope : public cCamera {
public:
    Vec eye;                         /* 0x150: seen from the player */
    Vec dir;                         /* 0x160 */
    Vec ang;                         /* 0x170 */
    float ang_min;                   /* 0x180 */
    u8 field_0x184[0xc];             /* 0x184 */
    float ang_max;                   /* 0x190 */
    u8 field_0x194[0xc];             /* 0x194 */
    float zoom;                      /* 0x1A0 */
    u8 field_0x1a4[0xc];             /* 0x1A4 */
    Vec shake;                       /* 0x1B0: the hands are not still */
    u8 field_0x1c0[0xd];             /* 0x1C0 */
    u8 type;                         /* 0x1CD: 1, 2 = a better scope */
    u8 field_0x1ce[0x2];             /* 0x1CE */
    IdScope id;                      /* 0x1D0 */
    FocusAnimation focus;            /* 0x1E0 */
    u8 field_0x1f0[0x90];            /* 0x1F0 */
    /* size 0x280 or more */

    CameraScope(tagVec*, tagVec*);
    virtual ~CameraScope();
    virtual void move();

    void setParam(float, float);
    void getParam(float&, float&);
};

class IdBinocular : public IDApplication {
public:
    u8 field_0x04[0xc];              /* 0x04 */
    Vec compass_left;                /* 0x10: the place of unit 1 */
    Vec compass_right;               /* 0x20: of unit 3 */
    Vec field_0x30;                  /* 0x30 */
    float fovy;                      /* 0x40 */
    u8 field_0x44[0xc];              /* 0x44 */
    Vec gauge_pos;                   /* 0x50 */
    float gauge_height;              /* 0x60 */
    float gauge_width;               /* 0x64 */
    /* size 0x70 or more */

    virtual ~IdBinocular() {}
    virtual void move(void*);
    virtual void quit(void*);

    void init(void*, u32, u32);
};

class CameraBinocular : public cCamera {
public:
    s32 by_player;                   /* 0x150 */
    u8 field_0x154[0xc];             /* 0x154 */
    float ang_x;                     /* 0x160 */
    float ang_y;                     /* 0x164 */
    u8 field_0x168[0x8];             /* 0x168 */
    float min_x;                     /* 0x170 */
    float min_y;                     /* 0x174 */
    u8 field_0x178[0x8];             /* 0x178 */
    float max_x;                     /* 0x180 */
    float max_y;                     /* 0x184 */
    u8 field_0x188[0x8];             /* 0x188 */
    float zoom;                      /* 0x190 */
    u8 field_0x194[0xc];             /* 0x194 */
    IdBinocular id;                  /* 0x1A0 */
    FocusAnimation focus;            /* 0x210 */
    Vec eye;                         /* 0x220: seen from the player */
    Vec look;                        /* 0x230 */
    Vec eye_up;                      /* 0x240 */
    u32 tex_adr;                     /* 0x250: the files of the pictures */
    u32 id_adr;                      /* 0x254 */
    u8 field_0x258[0x28];            /* 0x258 */
    /* size 0x280 or more */

    CameraBinocular(tagVec*, tagVec*, u32, u32);
    virtual ~CameraBinocular();
    virtual void move();

    void setRange(float, float, float, float);
};

class CameraPushObject : public cCamera {
public:
    u8 field_0x150[0x130];           /* 0x150 */
    /* size 0x280 or more */

    CameraPushObject();
    virtual ~CameraPushObject();
    virtual void move();
};

class CameraLookAt : public cCamera {
public:
    u8 field_0x150[0x4];             /* 0x150 */
    cParts* parts;                   /* 0x154 */
    u8 field_0x158[0x128];           /* 0x158 */
    /* size 0x280 or more */

    CameraLookAt(CAMERA&);
    virtual ~CameraLookAt();
    virtual void move();
};

class CameraLookDownEm : public cCamera {
public:
    cParts* parts;                   /* 0x150 */
    u8 field_0x154[0x12c];           /* 0x154 */
    /* size 0x280 or more */

    CameraLookDownEm(cEm*, tagVec*);
    virtual ~CameraLookDownEm();
    virtual void move();
};

class CameraBattery : public cCamera {
public:
    float (*base)[4];                /* 0x150 */
    int no;                          /* 0x154 */
    bool on;                         /* 0x158: with the pictures of the battery */
    u8 field_0x15c[0x124];           /* 0x15C */
    /* size 0x280 or more */

    CameraBattery(float (*)[4], int, bool);
    virtual ~CameraBattery();
    virtual void move();
};

#endif
