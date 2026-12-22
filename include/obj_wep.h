#ifndef OBJ_WEP_H
#define OBJ_WEP_H

#include "types.h"
#include "obj.h"

class cModel;
class cPlayer;
struct tagVec;

class cObjWep : public cObj {
public:
    cObjWep();
    virtual void move();
    virtual void moveAll() {}
    virtual void moveStay() {}
    virtual void moveReady() {}
    virtual void moveSet() {}
    virtual void moveFire() {}
    virtual void moveDown() {}
    virtual void moveReload() {}
    virtual void moveDrop() {}
    virtual void init(const cModel*);    // inline
    virtual void setMotion(cPlayer*) {}
    virtual void setHand() {}
    virtual void interrupt();
    virtual void endReload(int);
    virtual void reloadable();
    virtual int keyKamae();    // inline
    virtual void fire() {}
    virtual void beginReload() {}

    void setDisp(int, bool);
    void parentSet(const cModel*, u32, tagVec*, tagVec*);
    void parentRelease();
    void resetMotion();
    void trigger();
    int bulletNum();
    void drawLaserSight(bool, bool, bool);
    void getMarkerPos(tagVec&, tagVec&);
    void setAbility(float, float, float, float);    // inline
};

class cObjHand {
public:
    int keyKamae();
};

void Draw_line3d_222(const tagVec&, const tagVec&, u32, u32);

#endif
