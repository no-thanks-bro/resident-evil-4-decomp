#ifndef VIEW_H
#define VIEW_H

#include "types.h"

struct CAMERA;

class VIEW {
public:
    void gameInit(CAMERA*);
    void roomInit();
    void init();
    void move();
    void setFarPlane(float);
    void initPerspective(float, float, float, float);
    void orientation();
};

#endif
