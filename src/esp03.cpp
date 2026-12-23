/* A line along the way the effect has gone. */
#include "esp03.h"
#include "atari.h"
#include "camera.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "global.h"
#include "libdma.h"
#include "libgraph.h"
#include "math.h"
#include "new.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "vu0math.h"
#include "vu0packet.h"

#define VIF_FLUSH 0x11000000

static void hit_check(cEsp03*);

/* Writes a DMA tag for everything behind it, if there is something, and ends the packet. */
static inline void EndDmaTag(OTW* otw, u64* tag, u64 adr)
{
    u32 num = ((u32)otw->vif1_ptr - (u32)tag) / 16 - 1;
    if (num) {
        AddTag(tag, DMA_TAG(num, 1) | adr, VIF_FLUSH, VIF_DIRECT(num));
        otw->Close();
    }
}

cEsp* Esp03_Create()
{
    return new cEsp03;
}

void cEsp03::move()
{
    ESP03_WORK* wk = &work;

    if (parent != pEffParentWorld && parent_time != 0xFF && time >= parent_time) {
        ApplyMatrix(&parent->mat);
        parent = pEffParentWorld;
    }
    if (wk->check & 1) {
        hit_check(this);
    }
    if (move_start <= time) {
        Vec* next = &wk->trace[wk->no];
        PSVECAdd(wk->last, &speed, next);
        PSVECAdd(&speed, &accel, &speed);
        PSVECScale(&speed, &speed, speed_rate);
        wk->last = next;
    }
    if (scale_speed != 0.0f && scale_start <= time) {
        scale += scale_speed;
        scale_speed *= scale_rate;
        if (scale <= 0.0f) {
            PushEsp(this);
            return;
        }
    }
    wk->width = (int)(width * scale / 33.333332f);
    if (ColorUpdate()) {
        if (life != 0 && time >= life) {
            PushEsp(this);
            return;
        }
        time++;
        wk->no = (wk->no + 1) & 3;
    }
}

void Esp03_Trans(cEsp* esp)
{
    ESP03_WORK* wk = &((cEsp03*)esp)->work;

    if (esp->parts_no >= 0xF8 && esp->parts_no <= 0xFD) {
        PushEsp(esp);
        return;
    }

    RotMatrix(esp->mat, esp->ang);
    TransMatrix(esp->mat, esp->pos);
    {
        Mtx m;
        PSMTXConcat(pG->camera.view, esp->parent->mat, m);
        PSMTXConcat(m, esp->mat, esp->mat);
    }
    CameraCurrentProjection();

    int r = (u8)esp->r >> 1;
    int g = (u8)esp->g >> 1;
    int b = (u8)esp->b >> 1;
    int a = (u8)esp->a >> 1;
    int num = wk->num;

    if (num == 10) {
        Vec side, up;
        Vec poly[4];
        int scr[4][4];
        Vec* last = &wk->trace[(wk->no - 1) & 3];

        VECNormalize(&pG->camera.up, &up);
        PSVECScale(&up, &up, esp->width * 0.5f);
        PSVECSubtract(last, &pG->camera.pos, &side);
        PSVECCrossProduct(&up, &side, &side);
        VECNormalize(&side, &side);
        PSVECScale(&side, &side, esp->width * 0.5f);
        PSVECAdd(last, &side, &poly[0]);
        PSVECAdd(last, &up, &poly[1]);
        PSVECSubtract(last, &side, &poly[2]);
        PSVECSubtract(last, &up, &poly[3]);
        poly[0].w = poly[1].w = poly[2].w = poly[3].w = 1.0f;
        if (EspCalcVertex2D(scr, poly, &esp->mat, 4)) {
            esp->otw.Open();
            u32 nop = 0;
            AppendQuad(&esp->otw, DMA_CNT(10), nop, VIF_DIRECT(10));
            AppendQuad(&esp->otw, SCE_GIF_SET_TAG(9, 1, 0, 0, 0, 1), 0xE);
            u64 reg = SCE_GS_PRIM;
            AppendQuad(&esp->otw, SCE_GS_SET_PRIM(4, 0, 0, 0, 1, 0, 0, 0, 0), reg);
            AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(r, g, b, a, 0x3F800000), SCE_GS_RGBAQ);
            AppendQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
            AppendQuad(&esp->otw, GetBlendMode(esp->blend), SCE_GS_ALPHA_1);
            AppendQuad(&esp->otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[0][0], (u16)scr[0][1], scr[0][2]), SCE_GS_XYZ3);
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[1][0], (u16)scr[1][1], scr[1][2]), SCE_GS_XYZ3);
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[2][0], (u16)scr[2][1], scr[2][2]), SCE_GS_XYZ2);
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[3][0], (u16)scr[3][1], scr[3][2]), SCE_GS_XYZ2);
            esp->otw.Close();
        }
    } else {
        Vec v;
        int scr[1][4];
        int no = wk->no;
        int first = 1;
        int i;

        esp->otw.Open();
        u64* dma_tag = BeginTag(&esp->otw);
        u64* gif_tag = BeginTag(&esp->otw);
        AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(r, g, b, a, 0x3F800000), SCE_GS_RGBAQ);
        AppendQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
        AppendQuad(&esp->otw, GetBlendMode(esp->blend), SCE_GS_ALPHA_1);
        AppendQuad(&esp->otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);
        if (esp->flag2 & 0x40) {
            AppendQuad(&esp->otw, SCE_GS_SET_PRIM(1, 0, 0, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);

            int pos[2][4];
            Vec poly[4];
            Vec out[4];
            for (i = 0; i < num; i++) {
                no--;
                no &= 3;
                v = wk->trace[no];
                v.w = 1.0f;
                poly[1] = poly[0];
                poly[2] = poly[3];
                poly[0] = v;
                poly[3] = v;
                if (i != 0) {
                    if (EspCalcVertexScissor(poly, out, &esp->mat, 4) >= 3) {
                        EspGetScissorPos(pos, out, 2, 0);
                        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)pos[0][0], (u16)pos[0][1], pos[0][2]), SCE_GS_XYZ3);
                        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)pos[1][0], (u16)pos[1][1], pos[1][2]), SCE_GS_XYZ2);
                    }
                }
            }
        } else {
            AppendQuad(&esp->otw, SCE_GS_SET_PRIM(2, 0, 0, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);
            for (i = 0; i < num; i++) {
                no--;
                no &= 3;
                v = wk->trace[no];
                v.w = 1.0f;
                if (!EspCalcVertex2D(scr, &v, &esp->mat, 1)) {
                    first = 1;
                } else if (first > 0) {
                    first--;
                    AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[0][0], (u16)scr[0][1], scr[0][2]), SCE_GS_XYZ3);
                } else {
                    AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[0][0], (u16)scr[0][1], scr[0][2]), SCE_GS_XYZ2);
                }
            }
        }
        u64 adr = 0;
        EndGifTag(&esp->otw, gif_tag, 1, 0xE);
        EndDmaTag(&esp->otw, dma_tag, adr);
    }
}

int cEsp03::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP03_WORK* wk = &work;

    wk->last = &wk->trace[0];
    wk->no = 1;
    if (tbl->prm[0] != 10) {
        wk->num = 4 - tbl->prm[0];
        if (wk->num < 2) {
            wk->num = 2;
        } else if (wk->num > 6) {
            wk->num = 6;
        }
    } else {
        wk->num = 10;
    }
    wk->check = tbl->prm[1];
    if (wk->check >= 2) {
        return 0;
    }
    radius = 1.0e8f;
    flag2 |= 2;
    return 1;
}

/* Ends the effect when it hits something on its way. */
static void hit_check(cEsp03* esp)
{
    Vec hit, to, norm, from;

    PSVECAdd(esp->work.last, &esp->pos, &from);
    PSVECAdd(&from, &esp->speed, &to);
    if (EatMgr.hitCheck(from, to, &hit, &norm, 0, 0)) {
        esp->life = 1;
        esp->time = 1;
    }
}
