#ifndef EM36_H
#define EM36_H

#include "em.h"

class cEm36 : public cEm {
public:
    virtual ~cEm36();    // inline
    virtual void move();
    virtual void setR307Appear();
    virtual int ckFindPL();
    virtual void setFindPL();
};

#endif
