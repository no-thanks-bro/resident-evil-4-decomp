/* Makes the effects of a table one after the other. */
#include "espgen10.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "espgen.h"
#include "est.h"
#include "light.h"
#include "math.h"
#include "model.h"
#include "new.h"
#include "ps2mtx.h"
#include "vu0math.h"

/* Makes the effect, or the generator, of one line of an effect file. */
int EspgenDataSet(cEspSeqHead* head, u32 no, cEffectCore* core, u32* rnd, cModel* model, u32 parts_no, float ((*mat)[4])[4], tagVec* pos,
                  tagVec* ang, ESPSEQ_CONTROL* ctrl, int use_pos)
{
    cEspSeqTbl* tbl = &head->tbl[no];
    cEsp* esp;
    int ret = 1;

    if (core->flag & 0x1000) {
        u32 model_no = tbl->model_no;
        cModel** list = EspEvModList;
        if (model_no >= 0x80) {
            model = NULL;
        } else {
            model = list[model_no];
        }
    }
    switch (tbl->is_gen) {
    case 0:
        if (!use_pos) {
            pos = NULL;
        }
        if (!EspSeqSet(tbl, core, rnd, model, mat, 0, 0.0f, &esp, ctrl, pos)) {
            ret = tbl->id == 0x44;
        }
        break;
    case 1:
        if (!EspgenSeqSet(head, no, core, model, parts_no, mat, pos, ang, ctrl, use_pos)) {
            ret = 0;
        }
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}

void SetEspCore(cEffectCore* core, u16 flag, u32 no, u8 kind, void* owner, u32 field_0x03)
{
    core->flag = flag;
    core->kind = kind;
    core->no = no;
    core->owner = owner;
    core->field_0x03 = field_0x03;
}

int PullEspEspgen(cEspgen** out, u16 flag, u32 kind, u8 no, void* owner, u32 field_0x03, u8 front)
{
    int ret;

    if (front == 1) {
        ret = PullEspgenFront(out);
    } else {
        ret = PullEspgen(out);
    }
    if (ret) {
        SetEspCore(&(*out)->core, flag, no, kind, owner, field_0x03);
    }
    return ret;
}

static inline bool isPosGiven(ESPGEN10_WORK* wk)
{
    if (wk->flag & 2) {
        return true;
    }
    return false;
}

/* Makes the effects of the file when their time has come. */
void espgen10_MoveSub(cEspgen* gen)
{
    ESPGEN10_WORK* wk = (ESPGEN10_WORK*)gen->work;
    cEspSeqHead* head = wk->head;
    cEspSeqTbl* tbl = &head->tbl[wk->no];
    cModel* model = wk->model;

    if (model && (!model->isAlive() || model->serial_no != wk->model_no)) {
        PushEspgen(gen);
        return;
    }
    if ((wk->parts_no >= 0xF8 && wk->parts_no <= 0xFD) || wk->parts_no == 0xFF) {
        PushEspgen(gen);
        return;
    }
    if (wk->parts_no == 0xFE) {
        RotMatrix(wk->mat, wk->ang);
        wk->mat[3][0] = wk->pos.x;
        wk->mat[3][1] = wk->pos.y;
        wk->mat[3][2] = wk->pos.z;
    } else {
        if (wk->model == NULL) {
            PushEspgen(gen);
            return;
        }
        if (!(wk->flag & 1)) {
            if (wk->parts_no >= model->parts_num) {
                PushEspgen(gen);
                return;
            }
            cParts* parts = model->getPartsPtr(wk->parts_no);
            Vec pos, ang;
            PSVECAdd(&wk->ang, &model->ang, &ang);
            RotMatrix(wk->mat, ang);
            PSMTXMultVecSR(wk->mat, &wk->pos, &pos);
            wk->mat[3][0] = parts->mat[3][0] + pos.x;
            wk->mat[3][1] = parts->mat[3][1] + pos.y;
            wk->mat[3][2] = parts->mat[3][2] + pos.z;
            if (!(head->flag & 1)) {
                wk->flag |= 1;
            }
        }
    }
    if (tbl->start < wk->time) {
        PushEspgen(gen);
        return;
    }
    while (tbl->start == wk->time) {
        if (!EspgenDataSet(head, wk->no, &gen->core, &wk->seed, wk->model, wk->parts_no, &wk->mat, &wk->pos, &wk->ang, wk->pControl,
                           isPosGiven(wk))) {
            return;
        }
        wk->no++;
        tbl++;
        if (wk->no >= head->num) {
            PushEspgen(gen);
            break;
        }
    }
    wk->time++;
}

static void espgen10_R0_Init(cEspgen* gen)
{
    espgen10_MoveSub(gen);
    gen->r_no = 1;
}

static void espgen10_R0_Move(cEspgen* gen)
{
    espgen10_MoveSub(gen);
}

static void (*espgen10_r0_tbl[2])(cEspgen*) = { espgen10_R0_Init, espgen10_R0_Move };

void Espgen10_Move(cEspgen* gen)
{
    espgen10_r0_tbl[gen->r_no](gen);
}
