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

cCtrl* GetCtrlCtrl11();
int Ctrl11SetSe(cCtrl* ctrl, cEm* em, s16 time, u8 se, u8 no);
int Ctrl11SetSe2(cCtrl* ctrl, cEm* em, s16 time, u8 se, u8 no, u16 bank);
int Ctrl11StopAndSetSe(cCtrl* ctrl, cEm* em, s16 time, u8 se, u8 no);
int Ctrl11SetSeEm38(cCtrl* ctrl, cEm* em, u8 se);

#endif
