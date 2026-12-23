#ifndef CAM_APP_H
#define CAM_APP_H

#include "types.h"
#include "vec.h"
#include "camera.h"

class cCoord;
struct CAMERA;
class IDApplication;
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

class CameraAttachedToMotion : public cCamera {
public:
    cModel* field_0x150;             /* 0x150 ? */
    u8 field_0x154[0x12c];           /* 0x154 */
    /* size 0x280 or more */

    CameraAttachedToMotion(cModel*);
    virtual ~CameraAttachedToMotion();
    virtual void move();
};

class FocusAnimation {
public:
    u8 field_0x00;                   /* 0x00 */
    u8 field_0x01[0x3];              /* 0x01 */
    float field_0x04;                /* 0x04 ? */
    float field_0x08;                /* 0x08 */
    u8 field_0x0c;                   /* 0x0C */
    u8 field_0x0d[0x3];              /* 0x0D */
    /* size 0x10 or more */

    void init(int);
    void move(u32);
    void quit();
    void clear();
};

class IDApplication {
public:
    virtual ~IDApplication();    // inline
    virtual void init(void*) {}
    virtual void move(void*) {}
    virtual void quit(void*) {}

    void operator delete(void*, u32) {}
};

class IdScope : public IDApplication {
public:
    s32 field_0x04;                  /* 0x04 ? */
    s32 field_0x08;                  /* 0x08 ? */
    s32 field_0x0c;                  /* 0x0C */
    /* size 0x10 or more */

    virtual void init(void*);
    virtual void move(void*);
    virtual void quit(void*);

    void save(void*);
    void load(void*);
};

class CameraScope : public cCamera {
public:
    Vec field_0x150;                 /* 0x150 */
    Vec field_0x160;                 /* 0x160 ? */
    Vec field_0x170;                 /* 0x170 */
    float field_0x180;               /* 0x180 */
    u8 field_0x184[0xc];             /* 0x184 */
    float field_0x190;               /* 0x190 */
    u8 field_0x194[0xc];             /* 0x194 */
    float field_0x1a0;               /* 0x1A0 */
    u8 field_0x1a4[0xc];             /* 0x1A4 */
    float field_0x1b0;               /* 0x1B0 */
    float field_0x1b4;               /* 0x1B4 */
    s32 field_0x1b8;                 /* 0x1B8 ? */
    u8 field_0x1bc[0x11];            /* 0x1BC */
    u8 field_0x1cd;                  /* 0x1CD */
    u8 field_0x1ce[0x2];             /* 0x1CE */
    IdScope field_0x1d0;             /* 0x1D0 */
    FocusAnimation field_0x1e0;      /* 0x1E0 */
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
    float field_0x10;                /* 0x10 */
    u8 field_0x14[0xc];              /* 0x14 */
    float field_0x20;                /* 0x20 */
    u8 field_0x24[0x1c];             /* 0x24 */
    float field_0x40;                /* 0x40 */
    u8 field_0x44[0xc];              /* 0x44 */
    Vec field_0x50;                  /* 0x50 */
    float field_0x60;                /* 0x60 */
    float field_0x64;                /* 0x64 */
    /* size 0x70 or more */

    virtual void move(void*);
    virtual void quit(void*);

    void init(void*, u32, u32);
};

class CameraBinocular : public cCamera {
public:
    s32 field_0x150;                 /* 0x150 */
    u8 field_0x154[0xc];             /* 0x154 */
    float field_0x160;               /* 0x160 */
    float field_0x164;               /* 0x164 */
    u8 field_0x168[0x8];             /* 0x168 */
    float field_0x170;               /* 0x170 */
    float field_0x174;               /* 0x174 */
    u8 field_0x178[0x8];             /* 0x178 */
    float field_0x180;               /* 0x180 */
    float field_0x184;               /* 0x184 */
    u8 field_0x188[0x8];             /* 0x188 */
    float field_0x190;               /* 0x190 */
    u8 field_0x194[0xc];             /* 0x194 */
    IdBinocular field_0x1a0;         /* 0x1A0 */
    FocusAnimation field_0x210;      /* 0x210 */
    u8 field_0x220[0x30];            /* 0x220 */
    s32 field_0x250;                 /* 0x250 ? */
    s32 field_0x254;                 /* 0x254 ? */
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
    cCoord* field_0x154;             /* 0x154 ? */
    u8 field_0x158[0x128];           /* 0x158 */
    /* size 0x280 or more */

    CameraLookAt(CAMERA&);
    virtual ~CameraLookAt();
    virtual void move();
};

class CameraLookDownEm : public cCamera {
public:
    cCoord* field_0x150;             /* 0x150 ? */
    u8 field_0x154[0x12c];           /* 0x154 */
    /* size 0x280 or more */

    CameraLookDownEm(cEm*, tagVec*);
    virtual ~CameraLookDownEm();
    virtual void move();
};

class CameraBattery : public cCamera {
public:
    Mtx* field_0x150;                /* 0x150 ? */
    s32 field_0x154;                 /* 0x154 */
    s32 field_0x158;                 /* 0x158 */
    u8 field_0x15c[0x124];           /* 0x15C */
    /* size 0x280 or more */

    CameraBattery(float (*)[4], int, bool);
    virtual ~CameraBattery();
    virtual void move();
};

#endif
