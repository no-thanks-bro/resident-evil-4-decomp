#ifndef CTRL12_H
#define CTRL12_H

#include "types.h"
#include "ctrl.h"

class cCtrl;

class TexRenderMng;

enum CTRL12_ID {
    CTRL12_ID_0, CTRL12_ID_1, CTRL12_ID_2, CTRL12_ID_3, CTRL12_ID_4, CTRL12_ID_5, CTRL12_ID_6, CTRL12_ID_7,
    CTRL12_ID_8, CTRL12_ID_9, CTRL12_ID_A, CTRL12_ID_B, CTRL12_ID_C, CTRL12_ID_NUM
};

enum CTRL12_ID_CNT {
    CTRL12_ID_CNT_0, CTRL12_ID_CNT_1, CTRL12_ID_CNT_2, CTRL12_ID_CNT_3, CTRL12_ID_CNT_4, CTRL12_ID_CNT_5, CTRL12_ID_CNT_NUM
};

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
