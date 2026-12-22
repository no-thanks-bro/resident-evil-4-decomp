#ifndef OBJ02_H
#define OBJ02_H

#include "types.h"
#include "obj.h"

class cObjScr : public cObj {
public:
    cObjScr();
    virtual void move();

    void moveRotate();
    void moveSwingRot();
    void SetCallBack(void (*)(cObjScr*));
};

#endif
