#include "cdataswap.h"
#include "include_asm.h"
#include "angle.h"
#include "model.h"
#include "motion.h"
#include "ps2mtx.h"
#include "sub.h"
#include "vu0math.h"

INCLUDE_ASM(__9cDataSwap);

cDataSwap::~cDataSwap()
{
}

int cDataSwap::SwapOut(u32, u32, u32)
{
    return 0;
}

void cDataSwap::SwapIn()
{
}

cMotBase::cMotBase()
{
    model = NULL;
    count = 0xFF;
}

void cMotBase::set(cModel* m, u32 data, tagVec& p, tagVec& a, u8 frames)
{
    model = m;
    pos = old_pos = p;
    ang = old_ang = a;
    count = frames;
}

void cMotBase::set(cModel* m, tagVec& p, tagVec& a, u8 frames)
{
    set(m, (u32)m->motion.data, p, a, frames);
    m->motion.flag &= ~1;
}

/* Something else has moved the model: the base goes with it. */
void cMotBase::adjust()
{
    Vec diff;

    if (count != 0xFF) {
        PSVECSubtract(&model->pos, &old_pos, &diff);
        PSVECAdd(&pos, &diff, &pos);
        ang.y += model->ang.y - old_ang.y;
    }
}

void cMotBase::move()
{
    Vec speed;
    Vec rot;

    if (count == 0xFF) {
        return;
    }
    MotionGetSpeed(model, &model->motion, 0, &speed, &rot);
    PSMTXMultVecSR(model->field_0x10, &speed, &speed);
    PSVECAdd(&pos, &speed, &pos);
    PSVECAdd(&ang, &rot, &ang);
    if (count) {
        PSVECSubtract(&pos, &model->pos, &speed);
        PSVECScale(&speed, &speed, 1.0f / count);
        PSVECAdd(&model->pos, &speed, &model->pos);
        model->ang.y += Muku2(model->ang.y, ang.y, PI / count);
        count--;
        if (count == 0) {
            model->motion.flag |= 1;
            count = 0xFF;
        }
    } else {
        model->pos = pos;
        model->ang = ang;
    }
    old_pos = model->pos;
    old_ang = model->ang;
}
