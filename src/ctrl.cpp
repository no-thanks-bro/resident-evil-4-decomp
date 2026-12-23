/* Controls that several models share: their manager and the empty base class. */
#include "ctrl.h"
#include "ctrl11.h"
#include "ctrl12.h"
#include "ctrl14.h"
#include "light.h"

cCtrlMgr CtrlMgr;

cCtrlMgr::cCtrlMgr() : cManager<cCtrl>(sizeof(cCtrl), 2)
{
}

int cCtrlMgr::construct(cCtrl* ctrl, u32 id)
{
    ctrl->id = id;
    switch (id) {
    case 0x00:
        new (ctrl) cCtrl00;
        break;
    case 0x01:
        new (ctrl) cCtrl01;
        break;
    case 0x10:
        new (ctrl) cCtrl10;
        break;
    case 0x11:
        new (ctrl) cCtrl11;
        break;
    case 0x12:
        new (ctrl) cCtrl12;
        break;
    case 0x14:
        new (ctrl) cCtrl14;
        break;
    default:
        new (ctrl) cCtrl;
        break;
    }
    return 1;
}

void cCtrlMgr::move()
{
    dieCheck();
    for (u32 i = 0; i < getArrayNum(); i++) {
        cCtrl* ctrl = fastAt(i);
        if (ctrl->isAlive()) {
            ctrl->move();
        }
    }
}

void cCtrl::move()
{
}

void cCtrl::trans()
{
}
