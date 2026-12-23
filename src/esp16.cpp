/* A string that hangs down from a place, or between two. */
#include "esp16.h"
#include "camera.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp3f.h"
#include "esp_sub.h"
#include "global.h"
#include "light.h"
#include "math.h"
#include "model.h"
#include "new.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "vu0math.h"
#include "vu0packet.h"

cEsp* Esp16_Create()
{
    return new cEsp16;
}

void cEsp16::move()
{
    ESP16_WORK* wk = &work;
    Vec start, diff, dir;
    u32 i;

    if (!CommonMove()) {
        return;
    }
    if (!AnmMove()) {
        PushEsp(this);
        return;
    }
    radius = 1.0e8f;
    if (parent == pEffParentWorld) {
        start = pos;
    } else {
        PSMTXMultVec(parent->mat, &pos, &start);
    }
    for (i = 1; i < wk->num; i++) {
        PSVECAdd(Esp3f_GetVecPtr(wk->pos_buf, i), Esp3f_GetVecPtr(wk->speed_buf, i), Esp3f_GetVecPtr(wk->pos_buf, i));
        PSVECSubtract(Esp3f_GetVecPtr(wk->pos_buf, i - 1), Esp3f_GetVecPtr(wk->pos_buf, i), &diff);
        if (PSVECMag(&diff) > wk->length) {
            VECNormalize(&diff, &dir);
            PSVECScale(&dir, &diff, -wk->length);
            PSVECAdd(Esp3f_GetVecPtr(wk->pos_buf, i - 1), &diff, Esp3f_GetVecPtr(wk->pos_buf, i));
            PSVECScale(&dir, &diff, -PSVECDotProduct(&dir, Esp3f_GetVecPtr(wk->speed_buf, i)));
            PSVECAdd(Esp3f_GetVecPtr(wk->speed_buf, i), &diff, Esp3f_GetVecPtr(wk->speed_buf, i));
        }

        Vec add;
        add.x = wk->shake.x * fRand1_1();
        add.y = wk->shake.y * fRand1_1();
        add.z = wk->shake.z * fRand1_1();
        PSVECAdd(Esp3f_GetVecPtr(wk->pos_buf, i), &add, Esp3f_GetVecPtr(wk->pos_buf, i));
        PSVECScale(&diff, &diff, wk->spring);
        PSVECAdd(Esp3f_GetVecPtr(wk->speed_buf, i), &diff, Esp3f_GetVecPtr(wk->speed_buf, i));
        PSVECSubtract(Esp3f_GetVecPtr(wk->speed_buf, i - 1), &diff, Esp3f_GetVecPtr(wk->speed_buf, i - 1));
        PSVECAdd(Esp3f_GetVecPtr(wk->speed_buf, i), &wk->gravity, Esp3f_GetVecPtr(wk->speed_buf, i));
        PSVECScale(Esp3f_GetVecPtr(wk->speed_buf, i), Esp3f_GetVecPtr(wk->speed_buf, i), wk->speed_rate);
    }
    *Esp3f_GetVecPtr(wk->pos_buf, 0) = start;
    if (wk->end) {
        Vec end = { 0.0f, 0.01f, 0.0f };

        PSMTXMultVec(wk->end->mat, &end, &end);
        *Esp3f_GetVecPtr(wk->pos_buf, wk->num - 1) = end;
        for (i = wk->num - 2; i > 1; i--) {
            PSVECAdd(Esp3f_GetVecPtr(wk->pos_buf, i), Esp3f_GetVecPtr(wk->speed_buf, i), Esp3f_GetVecPtr(wk->pos_buf, i));
            PSVECSubtract(Esp3f_GetVecPtr(wk->pos_buf, i + 1), Esp3f_GetVecPtr(wk->pos_buf, i), &diff);
            if (PSVECMag(&diff) > wk->length) {
                VECNormalize(&diff, &dir);
                PSVECScale(&dir, &diff, -wk->length);
                PSVECAdd(Esp3f_GetVecPtr(wk->pos_buf, i + 1), &diff, Esp3f_GetVecPtr(wk->pos_buf, i));
                PSVECScale(&dir, &diff, -PSVECDotProduct(&dir, Esp3f_GetVecPtr(wk->speed_buf, i)));
                PSVECAdd(Esp3f_GetVecPtr(wk->speed_buf, i), &diff, Esp3f_GetVecPtr(wk->speed_buf, i));
            }

            Vec add;
            add.x = wk->shake.x * fRand1_1();
            add.y = wk->shake.y * fRand1_1();
            add.z = wk->shake.z * fRand1_1();
            PSVECAdd(Esp3f_GetVecPtr(wk->pos_buf, i), &add, Esp3f_GetVecPtr(wk->pos_buf, i));
            PSVECScale(&diff, &diff, wk->spring);
            PSVECAdd(Esp3f_GetVecPtr(wk->speed_buf, i), &diff, Esp3f_GetVecPtr(wk->speed_buf, i));
            PSVECSubtract(Esp3f_GetVecPtr(wk->speed_buf, i + 1), &diff, Esp3f_GetVecPtr(wk->speed_buf, i + 1));
            PSVECAdd(Esp3f_GetVecPtr(wk->speed_buf, i), &wk->gravity, Esp3f_GetVecPtr(wk->speed_buf, i));
            PSVECScale(Esp3f_GetVecPtr(wk->speed_buf, i), Esp3f_GetVecPtr(wk->speed_buf, i), wk->speed_rate);
        }
    }
}

/* Draws the string as a strip that is turned to the camera; it grows by a point in each frame. */
void Esp16_Trans(cEsp* esp)
{
    ESP16_WORK* wk = &((cEsp16*)esp)->work;
    _GXColor color;
    int scr[2][4];
    Vec cam, poly[2], dir, to_cam;
    cAnm* anm;
    u32 num = esp->time < wk->num ? esp->time + 1 : wk->num;

    if (!EspGetAnmAddr(esp->tex_id, &anm)) {
        return;
    }
    if (!esp->ColorSet(color)) {
        return;
    }
    CameraCurrentProjection();
    if (esp->parts_no >= 0xF8 && esp->parts_no <= 0xFD) {
        return;
    }

    Vec* next = NULL;
    RotMatrix(esp->mat, esp->ang);
    PSMTXConcat(pG->camera.view, esp->mat, esp->mat);
    cam = pG->camera.pos;
    Vec side = { 0.0f, 0.0f, 0.0f };
    Vec cross;

    float t, step;
    if (esp->flag & 4) {
        t = 1.0f;
        step = -1.0f / wk->num;
    } else {
        t = 0.0f;
        step = 1.0f / wk->num;
    }
    float s0, s1;
    if (esp->flag & 2) {
        s0 = 1.0f;
        s1 = 0.0f;
    } else {
        s0 = 0.0f;
        s1 = 1.0f;
    }

    EspTexSet(esp->tex_id, esp->anm_no, esp);
    u64 adr = 0;
    esp->otw.Open();
    u32 nop = 0;
    AppendQuad(&esp->otw, DMA_TAG(num * 4 + 6, 1) | adr, nop, VIF_DIRECT(num * 4 + 6));
    AppendGifTag(&esp->otw, num * 4 + 5, 1, 0xE);
    WriteQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    u64 rgbaq = SCE_GS_RGBAQ;
    WriteQuad(&esp->otw, GetBlendMode(esp->blend), SCE_GS_ALPHA_1);
    AppendQuad(&esp->otw, SCE_GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);
    AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(color.r, color.g, color.b, color.a, 0x3F800000), rgbaq);
    AppendQuad(&esp->otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);

    Vec* p = Esp3f_GetVecPtr(wk->pos_buf, 0);
    for (u32 i = 0; i < num; i++) {
        if (i != num - 1) {
            next = Esp3f_GetVecPtr(wk->pos_buf, i + 1);
            PSVECSubtract(next, p, &dir);
        }
        PSVECSubtract(p, &cam, &to_cam);
        PSVECCrossProduct(&dir, &to_cam, &cross);
        if (cross.x != 0.0f || cross.y != 0.0f || cross.z != 0.0f) {
            VECNormalize(&cross, &side);
        }
        float rate = (float)i / (num - 1);
        float size = (rate * esp->height + (1.0f - rate) * esp->width) * esp->scale;
        PSVECScale(&side, &poly[0], size);
        PSVECScale(&side, &poly[1], -size);
        PSVECAdd(&poly[0], p, &poly[0]);
        PSVECAdd(&poly[1], p, &poly[1]);
        poly[0].w = poly[1].w = 1.0f;
        if (!EspCalcVertex2D(scr, poly, &esp->mat, 2)) {
            return;
        }
        AppendST(&esp->otw, s0, t);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[0][0], (u16)scr[0][1], scr[0][2]), SCE_GS_XYZ2);
        t += step;
        AppendST(&esp->otw, s1, t);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[1][0], (u16)scr[1][1], scr[1][2]), SCE_GS_XYZ2);
        p = next;
    }
    esp->otw.Close();
}

void cEsp16::Destruct()
{
    ESP16_WORK* wk = &work;

    if (wk->pos_buf && (wk->pos_buf->be_flag & ESP_BE_ALIVE)) {
        PushEsp(wk->pos_buf);
    }
    if (wk->speed_buf && (wk->speed_buf->be_flag & ESP_BE_ALIVE)) {
        PushEsp(wk->speed_buf);
    }
}

int cEsp16::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP16_WORK* wk = &work;

    wk->num = (u8)(tbl->prm[0] + 2);
    if (parent != pEffParentWorld && (parent_time == 0xFF || time >= parent_time)) {
        if (tbl->prm[1] != 0) {
            u32 no = tbl->prm[1] - 1;
            if (no >= model->parts_num) {
                return 0;
            }
            wk->end = model->getPartsPtr(no);
        }
    }
    wk->gravity.x = tbl->prm_vec[1].x;
    wk->gravity.y = tbl->prm_vec[1].y;
    wk->gravity.z = tbl->prm_vec[1].z;
    wk->length = tbl->prm_vec[0].x;
    wk->speed_rate = tbl->prm_vec[0].y * 0.01f;
    wk->spring = tbl->prm_vec[0].z * 0.01f;
    wk->shake.x = tbl->prm_vec[2].x;
    wk->shake.y = tbl->prm_vec[2].y;
    wk->shake.z = tbl->prm_vec[2].z;
    if (!Esp3f_Alloc(sizeof(Vec), wk->num, &wk->pos_buf, &core) || !Esp3f_Alloc(sizeof(Vec), wk->num, &wk->speed_buf, &core)) {
        return 0;
    }
    radius = 1.0e8f;
    flag2 |= 2;

    Vec start, zero;
    zero.x = zero.y = zero.z = 0.0f;
    if (parent == pEffParentWorld) {
        start = pos;
    } else {
        PSMTXMultVec(parent->mat, &pos, &start);
    }
    for (int i = wk->num - 1; i >= 0; i--) {
        *Esp3f_GetVecPtr(wk->pos_buf, i) = start;
        *Esp3f_GetVecPtr(wk->speed_buf, i) = zero;
    }
    return 1;
}
