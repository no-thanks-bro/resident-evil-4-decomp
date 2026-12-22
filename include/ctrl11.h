#ifndef CTRL11_H
#define CTRL11_H

#include "types.h"
#include "ctrl.h"

class cCtrl;
class cEm;

class cCtrl11 : public cCtrl {
public:
    virtual void move();
};

int GetCtrlCtrl11();
int Ctrl11SetSe(cCtrl*, cEm*, short, u8, u8);
int Ctrl11SetSe2(cCtrl*, cEm*, short, u8, u8, u16);
int Ctrl11StopAndSetSe(cCtrl*, cEm*, short, u8, u8);
int Ctrl11SetSeEm38(cCtrl*, cEm*, u8);

#endif
