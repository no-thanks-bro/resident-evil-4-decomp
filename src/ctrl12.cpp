#include "ctrl12.h"
#include "TexRender.h"
#include "est.h"
#include "new.h"

/* Times, counters and textures that all enemies of a kind have in common. */
enum { CTRL12_KIND = 0x12 };

struct CTRL12_WORK {
    s16 time[CTRL12_ID_NUM];
    u16 count[CTRL12_ID_CNT_NUM]; /* 0x1A */
    u16 field_0x26[1];            /* 0x26 */
    TexRenderMng* tex_em2b;       /* 0x28 */
    TexRenderMng* tex_em2c;       /* 0x2C */
};

void cCtrl12::move()
{
    CTRL12_WORK* wk = (CTRL12_WORK*)work;
    u32 i;

    for (i = 0; i < CTRL12_ID_NUM; i++) {
        if (wk->time[i]) {
            wk->time[i]--;
        }
    }
    for (i = 0; i < 1; i++) {
        wk->field_0x26[i] = 0;
    }
}

cCtrl* GetCtrlCtrl12()
{
    u32 num = CtrlMgr.getArrayNum();

    for (u32 i = 0; i < num; i++) {
        cCtrl* ctrl = CtrlMgr.at(i);
        if (ctrl->isAlive() && ctrl->id == CTRL12_KIND) {
            return ctrl;
        }
    }
    return CtrlMgr.createBack(CTRL12_KIND);
}

void Ctrl12Set(cCtrl* ctrl, CTRL12_ID id, short time)
{
    if (ctrl && ctrl->id == CTRL12_KIND) {
        if (id < CTRL12_ID_NUM) {
            CTRL12_WORK* wk = (CTRL12_WORK*)ctrl->work;
            wk->time[id] = time;
        }
    }
}

int Ctrl12Ck(cCtrl* ctrl, CTRL12_ID id)
{
    if (ctrl == NULL || ctrl->id != CTRL12_KIND) {
        return 0;
    }
    if (id >= CTRL12_ID_NUM) {
        return 0;
    }
    CTRL12_WORK* wk = (CTRL12_WORK*)ctrl->work;
    return wk->time[id] != 0;
}

void Ctrl12CntAdd(cCtrl* ctrl, CTRL12_ID_CNT id, int num)
{
    if (ctrl && ctrl->id == CTRL12_KIND) {
        CTRL12_WORK* wk = (CTRL12_WORK*)ctrl->work;
        if (id < CTRL12_ID_CNT_NUM) {
            wk->count[id] += num;
        }
    }
}

int Ctrl12CntCk(cCtrl* ctrl, CTRL12_ID_CNT id, u32 num)
{
    if (ctrl == NULL || ctrl->id != CTRL12_KIND) {
        return 0;
    }
    if (id >= CTRL12_ID_CNT_NUM) {
        return 0;
    }
    CTRL12_WORK* wk = (CTRL12_WORK*)ctrl->work;
    return wk->count[id] >= num;
}

TexRenderMng* Ctrl12GetTexRenderEm2b(cCtrl* ctrl)
{
    if (ctrl == NULL || ctrl->id != CTRL12_KIND) {
        return NULL;
    }
    CTRL12_WORK* wk = (CTRL12_WORK*)ctrl->work;
    if (wk->tex_em2b == NULL) {
        GetTexRenderMgr(&wk->tex_em2b);
        if (wk->tex_em2b) {
            EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 0x42, wk->tex_em2b->field_0x5a | 1, 0, NULL, NULL);
        }
    }
    return wk->tex_em2b;
}

TexRenderMng* Ctrl12GetTexRenderEm2c(cCtrl* ctrl)
{
    if (ctrl == NULL || ctrl->id != CTRL12_KIND) {
        return NULL;
    }
    CTRL12_WORK* wk = (CTRL12_WORK*)ctrl->work;
    if (wk->tex_em2c == NULL) {
        GetTexRenderMgr(&wk->tex_em2c);
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 0x24, 0, wk->tex_em2c->field_0x5a | 0x801, 0, NULL, NULL);
    }
    return wk->tex_em2c;
}
