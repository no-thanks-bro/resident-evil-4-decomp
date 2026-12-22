#ifndef CAM_APP_H
#define CAM_APP_H

#include "types.h"
#include "camera.h"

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

    void operator delete(void*, u32) {}
};

class CameraAttachedToMotion : public cCamera {
public:
    CameraAttachedToMotion(cModel*);
    virtual ~CameraAttachedToMotion();
    virtual void move();
};

class FocusAnimation {
public:
    void init(int);
    void move(u32);
    void quit();
    void clear();
};

class CameraScope : public cCamera {
public:
    CameraScope(tagVec*, tagVec*);
    virtual ~CameraScope();
    virtual void move();

    void setParam(float, float);
    void getParam(float&, float&);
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
    virtual void init(void*);
    virtual void move(void*);
    virtual void quit(void*);

    void save(void*);
    void load(void*);
};

class CameraBinocular : public cCamera {
public:
    CameraBinocular(tagVec*, tagVec*, u32, u32);
    virtual ~CameraBinocular();
    virtual void move();

    void setRange(float, float, float, float);
};

class IdBinocular : public IDApplication {
public:
    virtual void move(void*);
    virtual void quit(void*);

    void init(void*, u32, u32);
};

class CameraPushObject : public cCamera {
public:
    CameraPushObject();
    virtual ~CameraPushObject();
    virtual void move();
};

class CameraLookAt : public cCamera {
public:
    CameraLookAt(CAMERA&);
    virtual ~CameraLookAt();
    virtual void move();
};

class CameraLookDownEm : public cCamera {
public:
    CameraLookDownEm(cEm*, tagVec*);
    virtual ~CameraLookDownEm();
    virtual void move();
};

class CameraBattery : public cCamera {
public:
    CameraBattery(float (*)[4], int, bool);
    virtual ~CameraBattery();
    virtual void move();
};

#endif
