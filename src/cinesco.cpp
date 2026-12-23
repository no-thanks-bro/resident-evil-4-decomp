/* The black bars above and below the picture in a scene. */
#include "cinesco.h"
#include "global.h"
#include "gx.h"
#include "libc.h"
#include "ps2gx.h"
#include "ps2mtx.h"
#include "vu0math.h"

#define CINESCO_TIME 15.0f

static void cinescoCheck(CINE_WORK* w);
static void cinescoIn(CINE_WORK* w);
static void cinescoOut(CINE_WORK* w);

CINE_WORK cine_work;

static void (*cinesco_tbl[])(CINE_WORK*) = { cinescoCheck, cinescoIn, cinescoOut };

void CinescoMove()
{
    STA_ON(STATUS_FLAG_07);
    cinesco_tbl[cine_work.r_no](&cine_work);
}

static void cinescoCheck(CINE_WORK* w)
{
    bool on = STA_CK(STATUS_FLAG_07) != 0;

    if (w->on != on) {
        w->on = on;
        if (w->on) {
            w->r_no = 1;
        } else {
            w->r_no = 2;
        }
        w->time = CINESCO_TIME;
    }
}

static void cinescoIn(CINE_WORK* w)
{
    w->time -= 1.0f;
    w->alpha = (u8)((CINESCO_TIME - w->time) / CINESCO_TIME * 255.0f);
    if (w->time <= 0.0f) {
        w->r_no = 0;
        w->alpha = 0xFF;
    }
}

static void cinescoOut(CINE_WORK* w)
{
    w->time -= 1.0f;
    w->alpha = (u8)(w->time / CINESCO_TIME * 255.0f);
    if (w->time <= 0.0f) {
        w->r_no = 0;
        w->alpha = 0;
    }
}

void Draw_cinesco()
{
    u8 alpha = cine_work.alpha;

    if (alpha == 0) {
        return;
    }
    GXSetBlendMode(1, 4, 5, 0);
    GXSetColorUpdate(true);
    {
        Mtx proj;
        Mtx mtx;

        C_MTXOrtho(proj, 0.0f, 448.0f, 0.0f, 512.0f, 0.0f, -100.0f);
        GXSetProjection(proj, 1);
        PSMTXIdentity(mtx);
        GXLoadPosMtxImm(mtx, 0);
        GXSetCurrentMtx(0);
    }
    {
        _GXColor color;
        color.r = color.g = color.b = color.a = 0;
        GXSetCullMode(0);
    }
    GXSetZMode(false, 7, true);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 4);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 1, 1, 0, 2);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxAttrFmt(0, 9, 1, 3, 0);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    GXBegin(0x80, 0, 8);
    EmGXPosition3s16(0, 0, 10);
    EmGXColor4u8(0, 0, 0, alpha);
    EmGXPosition3s16(512, 0, 10);
    EmGXColor4u8(0, 0, 0, alpha);
    EmGXPosition3s16(512, 56, 10);
    EmGXColor4u8(0, 0, 0, alpha);
    EmGXPosition3s16(0, 56, 10);
    EmGXColor4u8(0, 0, 0, alpha);
    EmGXPosition3s16(0, 393, 10);
    EmGXColor4u8(0, 0, 0, alpha);
    EmGXPosition3s16(512, 393, 10);
    EmGXColor4u8(0, 0, 0, alpha);
    EmGXPosition3s16(512, 449, 10);
    EmGXColor4u8(0, 0, 0, alpha);
    EmGXPosition3s16(0, 449, 10);
    EmGXColor4u8(0, 0, 0, alpha);
    GXEnd();
}

void CinescoInit()
{
    memset(&cine_work, 0, sizeof(CINE_WORK));
}
