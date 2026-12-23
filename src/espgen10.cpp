#include "espgen10.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "espgen.h"
#include "est.h"
#include "include_asm.h"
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

    if (core->field_0x00 & 0x1000) {
        u32 no = tbl->model_no;
        cModel** list = EspEvModList;
        if (no >= 0x80) {
            model = NULL;
        } else {
            model = list[no];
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
    core->field_0x00 = flag;
    core->field_0x02 = kind;
    core->field_0x04 = no;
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

/* Makes the effects of the file when their time has come. */
void espgen10_MoveSub(cEspgen* gen);
INCLUDE_ASM(espgen10_MoveSub__FP7cEspgen);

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
