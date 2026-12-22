#ifndef CTRL12_H
#define CTRL12_H

#include "types.h"
#include "ctrl.h"

class cCtrl;

class TexRenderMng;

enum CTRL12_ID { CTRL12_ID_0, CTRL12_ID_NUM = 13 };

enum CTRL12_ID_CNT { CTRL12_ID_CNT_0, CTRL12_ID_CNT_NUM = 6 };

class cCtrl12 : public cCtrl {
public:
    virtual void move();
};

cCtrl* GetCtrlCtrl12();
void Ctrl12Set(cCtrl*, CTRL12_ID, short);
int Ctrl12Ck(cCtrl*, CTRL12_ID);
void Ctrl12CntAdd(cCtrl*, CTRL12_ID_CNT, int);
int Ctrl12CntCk(cCtrl*, CTRL12_ID_CNT, u32);
TexRenderMng* Ctrl12GetTexRenderEm2b(cCtrl*);
TexRenderMng* Ctrl12GetTexRenderEm2c(cCtrl*);

#endif
