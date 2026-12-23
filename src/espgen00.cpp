#include "espgen00.h"
#include "eff_sys.h"
#include "esp_array.h"
#include "esp_sub.h"
#include "espgen.h"
#include "global.h"
#include "light.h"
#include "math.h"
#include "model.h"
#include "new.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "vu0math.h"

/* Where the effects are made: at the part of the model, or at a fixed place. */
void espgen00_UpdateMatrix(cEspgen* gen)
{
    ESPGEN00_WORK* wk = (ESPGEN00_WORK*)gen->work;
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

/* The factor of a value that changes until the end: down to 0 at 128, up to 10 times at -128. */
static float getChangeRate(ESPGEN00_WORK*, u8 change, float time)
{
    s8 rate = change;
    float ret;

    if (rate >= 0) {
        ret = change / 128.0f;
        ret = 1.0f - time * ret;
    } else {
        ret = rate / -128.0f;
        ret = time * ret * 10.0f + 1.0f;
    }
    return ret;
}

static void espgen00_MoveSub(cEspgen* gen)
{
    ESPGEN00_WORK* wk = (ESPGEN00_WORK*)gen->work;
    int wait = 0;
    int is_size = 0;
    int is_speed = 0;
    int is_alpha = 0;
    float speed = 0.0f;
    float size = 0.0f;
    float alpha = 0.0f;

    if (wk->model && (!wk->model->isAlive() || wk->model->field_0x114 != wk->model_no)) {
        PushEspgen(gen);
        return;
    }
    espgen00_UpdateMatrix(gen);
    if (wk->life) {
        float time = (float)wk->time / (float)wk->life;
        if (wk->size_change) {
            is_size = 1;
            size = getChangeRate(wk, wk->size_change, time);
        }
        if (wk->speed_change) {
            is_speed = 1;
            speed = getChangeRate(wk, wk->speed_change, time);
        }
        if (wk->alpha_change) {
            is_alpha = 1;
            alpha = getChangeRate(wk, wk->alpha_change, time);
        }
        if (wk->wait_change) {
            wait = (int)(time * wk->wait_change);
        }
    }
    if (wk->wait_count == 0) {
        cEspSeqTbl* tbl = wk->tbl;
        if (wk->wait + wait < 0) {
            wk->wait_count = 0;
        } else {
            wk->wait_count = wk->wait + wait;
        }
        if (wk->wait_rand) {
            int count = Rnd() % (wk->wait_rand * 2) - wk->wait_rand + wk->wait_count;
            if (count < 0) {
                wk->wait_count = 0;
            } else if (count > 255) {
                wk->wait_count = 255;
            } else {
                wk->wait_count = count;
            }
        }
        if ((int)(g_pEspSys->esp_num - g_pEspSys->esp_use_num) < wk->num + 1) {
            return;
        }
        float ang = 0.0f;
        float step = 6.28f / (wk->num + 1);
        for (int i = 0; i < wk->num + 1; i++) {
            cEsp* esp;
            int ret;
            tagVec* pos = wk->flag & 4 ? &wk->pos : NULL;
            if (wk->gen_flag & 1) {
                ret = EspSeqSet(tbl, &gen->core, &wk->seed, wk->model, &wk->mat, 1, ang, &esp, wk->pControl, pos);
                ang += step;
            } else {
                ret = EspSeqSet(tbl, &gen->core, &wk->seed, wk->model, &wk->mat, 0, 0.0f, &esp, wk->pControl, pos);
            }
            if (ret) {
                if (is_size) {
                    esp->width *= size;
                    esp->height *= size;
                }
                if (is_speed) {
                    PSVECScale(&esp->speed, &esp->speed, speed);
                }
                if (is_alpha) {
                    float a = esp->start_color.a * alpha;
                    if (a > 255.0f) {
                        a = 255.0f;
                    }
                    esp->start_color.a = (u8)a;
                    esp->a *= alpha;
                }
            }
        }
    } else {
        wk->wait_count--;
    }
    wk->time++;
    if (wk->life && wk->time >= wk->life) {
        PushEspgen(gen);
    }
}

static void espgen00_R0_Init(cEspgen* gen)
{
    espgen00_MoveSub(gen);
    gen->r_no = 1;
}

static void espgen00_R0_Move(cEspgen* gen)
{
    espgen00_MoveSub(gen);
}

static void (*espgen00_r0_tbl[2])(cEspgen*) = { espgen00_R0_Init, espgen00_R0_Move };

static inline u32 isMovedInEvent(cModel* model) { return model->be_flag & 0x800; }

void Espgen00_Move(cEspgen* gen)
{
    ESPGEN00_WORK* wk = (ESPGEN00_WORK*)gen->work;

    if (wk->model && STA_CK(STATUS_FLAG_23) && !isMovedInEvent(wk->model) == true) {
        return;
    }
    espgen00_r0_tbl[gen->r_no](gen);
}

int Espgen00_SetFreeWork(cEspgen* gen, cEspSeqTbl* tbl, cEspSeqHead* head, cModel* model, u32 parts_no, float ((*mat)[4])[4], tagVec* pos,
                         tagVec* ang, ESPSEQ_CONTROL* ctrl, int use_pos)
{
    ESPGEN00_WORK* wk = (ESPGEN00_WORK*)gen->work;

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
        wk->flag |= 4;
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
    return 1;
}
