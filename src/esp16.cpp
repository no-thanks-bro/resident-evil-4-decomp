#include "esp16.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp3f.h"
#include "esp_sub.h"
#include "include_asm.h"
#include "light.h"
#include "math.h"
#include "model.h"
#include "new.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "vu0math.h"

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
    field_0xd8 = 1.0e8f;
    if (parent == pEffParentWorld) {
        start = pos;
    } else {
        PSMTXMultVec(parent->field_0x10, &pos, &start);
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

        PSMTXMultVec(wk->end->field_0x10, &end, &end);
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

INCLUDE_ASM(Esp16_Trans__FP4cEsp);

void cEsp16::Destruct()
{
    ESP16_WORK* wk = &work;

    if (wk->pos_buf && (wk->pos_buf->be_flag & 1)) {
        PushEsp(wk->pos_buf);
    }
    if (wk->speed_buf && (wk->speed_buf->be_flag & 1)) {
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
    field_0xd8 = 1.0e8f;
    flag2 |= 2;

    Vec start, zero;
    zero.x = zero.y = zero.z = 0.0f;
    if (parent == pEffParentWorld) {
        start = pos;
    } else {
        PSMTXMultVec(parent->field_0x10, &pos, &start);
    }
    for (int i = wk->num - 1; i >= 0; i--) {
        *Esp3f_GetVecPtr(wk->pos_buf, i) = start;
        *Esp3f_GetVecPtr(wk->speed_buf, i) = zero;
    }
    return 1;
}
