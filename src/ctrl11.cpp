#include "ctrl11.h"
#include "em.h"
#include "ps2snd.h"

/* The sound effects of a kind of enemy: none of them starts again before its time is over. */
enum {
    CTRL11_ID = 0x11,
    CTRL11_SE_NUM = 15,
    CTRL11_SE_EM38 = 15,
    CTRL11_BANK = 8
};

struct CTRL11_WORK {
    s16 time[16];
    u32 handle[16]; /* 0x20 */
};

void cCtrl11::move()
{
    CTRL11_WORK* wk = (CTRL11_WORK*)work;

    for (u32 i = 0; i < CTRL11_SE_NUM; i++) {
        if (wk->time[i]) {
            wk->time[i]--;
        }
    }
}

cCtrl* GetCtrlCtrl11()
{
    u32 num = CtrlMgr.getArrayNum();

    for (u32 i = 0; i < num; i++) {
        cCtrl* ctrl = CtrlMgr.at(i);
        if (ctrl->isAlive() && ctrl->id == CTRL11_ID) {
            return ctrl;
        }
    }
    return CtrlMgr.createBack(CTRL11_ID);
}

int Ctrl11SetSe(cCtrl* ctrl, cEm* em, s16 time, u8 se, u8 no)
{
    if (ctrl && ctrl->id == CTRL11_ID) {
        CTRL11_WORK* wk = (CTRL11_WORK*)ctrl->work;
        if (wk->time[no] == 0) {
            wk->handle[no] = SndCall(CTRL11_BANK, se, &em->pos, em->id, 0, em);
            wk->time[no] = time;
            return wk->handle[no];
        }
    }
    return 0;
}

int Ctrl11SetSe2(cCtrl* ctrl, cEm* em, s16 time, u8 se, u8 no, u16 bank)
{
    if (ctrl && ctrl->id == CTRL11_ID) {
        CTRL11_WORK* wk = (CTRL11_WORK*)ctrl->work;
        wk->handle[no] = SndCall(bank, se, &em->getPartsPtr(0)->world, em->id, 0, em);
        wk->time[no] = time;
        return wk->handle[no];
    }
    return 0;
}

int Ctrl11StopAndSetSe(cCtrl* ctrl, cEm* em, s16 time, u8 se, u8 no)
{
    if (ctrl && ctrl->id == CTRL11_ID) {
        CTRL11_WORK* wk = (CTRL11_WORK*)ctrl->work;
        SndStop(wk->handle[no], 0);
        wk->handle[no] = SndCall(CTRL11_BANK, se, &em->getPartsPtr(0)->world, em->id, 0, em);
        wk->time[no] = time;
        return wk->handle[no];
    }
    return 0;
}

int Ctrl11SetSeEm38(cCtrl* ctrl, cEm* em, u8 se)
{
    if (ctrl && ctrl->id == CTRL11_ID) {
        CTRL11_WORK* wk = (CTRL11_WORK*)ctrl->work;
        SndStop(wk->handle[CTRL11_SE_EM38], 0);
        return wk->handle[CTRL11_SE_EM38] = SndCall(CTRL11_BANK, se, &em->getPartsPtr(0)->world, em->id, 0, em);
    }
    return 0;
}
