#include "espgen02.h"
#include "eff_sys.h"
#include "esp_array.h"
#include "esp_sub.h"
#include "espgen.h"
#include "global.h"
#include "include_asm.h"
#include "math.h"
#include "model.h"
#include "new.h"
#include "path.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "vu0math.h"

/* Where the effects are made: at the part of the model, or at a fixed place. */
void espgen02_UpdateMatrix(cEspgen* gen)
{
    ESPGEN02_WORK* wk = (ESPGEN02_WORK*)gen->work;
    cModel* model = wk->model;

    if ((wk->parts_no >= 0xF8 && wk->parts_no <= 0xFD) || wk->parts_no == 0xFF) {
        PushEspgen(gen);
        return;
    }
    if (wk->parts_no != 0xFE && model && !(wk->flag & 1)) {
        if (wk->parts_no < model->parts_num) {
            cParts* parts = model->getPartsPtr(wk->parts_no);
            Vec pos, ang;
            PSVECAdd(&wk->ang, &model->ang, &ang);
            RotMatrix(wk->mat, ang);
            PSMTXMultVecSR(wk->mat, &wk->pos, &pos);
            wk->mat[3][0] = parts->field_0x10[3][0] + pos.x;
            wk->mat[3][1] = parts->field_0x10[3][1] + pos.y;
            wk->mat[3][2] = parts->field_0x10[3][2] + pos.z;
            if (!(wk->flag & 2)) {
                wk->flag |= 1;
            }
        } else {
            PushEspgen(gen);
        }
    }
}

INCLUDE_ASM(getChangeRate__FP13ESPGEN02_WORKUcf);

void espgen02_MoveSub(cEspgen* gen);
INCLUDE_ASM(espgen02_MoveSub__FP7cEspgen);

void Espgen02_Move(cEspgen* gen)
{
    espgen02_MoveSub(gen);
}

int Espgen02_SetFreeWork(cEspgen* gen, cEspSeqTbl* tbl, cEspSeqHead* head, cModel* model, u32 parts_no, float ((*mat)[4])[4], tagVec* pos,
                         tagVec* ang, ESPSEQ_CONTROL* ctrl, int use_pos)
{
    ESPGEN02_WORK* wk = (ESPGEN02_WORK*)gen->work;

    wk->tbl = tbl;
    wk->model = model;
    if (model) {
        wk->model_no = model->field_0x114;
    } else {
        wk->model_no = 0;
    }
    wk->time = 0;
    wk->wait_count = 0;
    wk->life = tbl->gen_life;
    wk->wait = tbl->gen_wait;
    wk->num = tbl->gen_num;
    wk->size_change = tbl->gen_size;
    wk->speed_change = tbl->gen_speed;
    wk->alpha_change = tbl->gen_alpha;
    wk->wait_change = tbl->gen_wait_change;
    wk->gen_flag = tbl->gen_flag;
    wk->wait_rand = tbl->gen_wait_rand;
    if (wk->wait_rand) {
        wk->wait += Rnd() % wk->wait_rand;
    }
    if (head->flag & 1) {
        wk->flag |= 2;
    }
    if (use_pos == 1) {
        wk->flag |= 8;
    }
    wk->parts_no = parts_no;
    wk->pos = *pos;
    wk->ang = *ang;
    if (wk->gen_flag & 2) {
        wk->seed = tbl->gen_rnd + 0x12345678;
    } else {
        wk->seed = Rnd() | Rnd() << 8 | Rnd() << 16;
    }
    PSMTXCopy(*mat, wk->mat);
    if (ctrl) {
        wk->pControl = &wk->control;
        wk->control = *ctrl;
    } else {
        wk->pControl = NULL;
    }
    wk->path_no = tbl->gen_path_no;
    wk->path_file = tbl->gen_path_file;
    wk->path_pos = tbl->gen_path_pos;
    wk->path_pos_rand = tbl->gen_path_pos_rand;
    wk->path_ang_x = tbl->gen_path_ang_x;
    wk->path_ang_y = tbl->gen_path_ang_y;
    wk->path_flag = tbl->gen_path_flag;
    if (tbl->gen_path_scale.x != 0.0f || tbl->gen_path_scale.y != 0.0f || tbl->gen_path_scale.z != 0.0f) {
        wk->flag |= 4;
        wk->path_scale.x = tbl->gen_path_scale.x;
        wk->path_scale.y = tbl->gen_path_scale.y;
        wk->path_scale.z = tbl->gen_path_scale.z;
        PSVECScale(&wk->path_scale, &wk->path_scale, 0.1f);
        wk->path_scale.x += 1.0f;
        wk->path_scale.y += 1.0f;
        wk->path_scale.z += 1.0f;
    }
    return 1;
}
