/* A light with a trace. */
#include "esp0a.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "global.h"
#include "new.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "vu0math.h"

cEsp* Esp0a_Create()
{
    return new cEsp0a;
}

void cEsp0a::move()
{
    ESP0A_WORK* wk = &work;

    switch (wk->type) {
    case 0:
        PushEsp(this);
        break;
    case 1: {
        Vec dir, eye;
        Mtx m;
        float dot;

        PSMTXConcat(pG->camera.view, parent->mat, m);
        PSMTXMultVecSR(m, &speed, &dir);
        PSMTXMultVec(m, &pos, &eye);
        if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
            dir.y = 1.0f;
        }
        if (eye.x == 0.0f && eye.y == 0.0f && eye.z == 0.0f) {
            eye.y = 1.0f;
        }
        VECNormalize(&dir, &dir);
        VECNormalize(&eye, &eye);
        dot = PSVECDotProduct(&dir, &eye);
        if (eye.z < -0.9f && dot < -0.6f) {
            a = wk->alpha;
            a *= 1.0f - (-dot - 0.6f) / (1.0f - 0.6f) * (-eye.z - 0.9f) / (1.0f - 0.9f);
        } else if (eye.z < -0.9f && dot > 0.6f) {
            a = wk->alpha;
            a *= 1.0f - (dot - 0.6f) / (1.0f - 0.6f) * (-eye.z - 0.9f) / (1.0f - 0.9f);
        } else {
            a = wk->alpha;
        }
        break;
    }
    }
}

void Esp0a_Trans(cEsp* esp)
{
    ESP0A_WORK* wk = &((cEsp0a*)esp)->work;
    cEsp* moved;
    cEsp* p;
    u32 i;

    switch (wk->type) {
    case 0:
        break;
    case 1:
        i = 0;
        if (!PullEsp(&moved, 0)) {
            break;
        }
        *moved = *esp;
        moved->id = 0;
        for (; i < 50; i++) {
            if (PullEsp(&p, 0)) {
                Vec world;
                u16 no;

                *p = *moved;
                p->speed.x = p->speed.y = p->speed.z = 0.0f;
                p->scale_speed = 0.0f;
                p->r_rate = 1.0f;
                p->g_rate = 1.0f;
                p->b_rate = 1.0f;
                p->a_rate = 1.0f;
                p->fade_in_time = 0;
                p->keep_time = 0;
                p->move_start = 0;
                p->scale_start = 0;
                p->life = 1;
                p->time = 0;
                p->flag2 |= 0x1000;
                p->flag2 |= 0x80;
                if (p->parent != pEffParentWorld) {
                    PSMTXMultVec(p->parent->mat, &p->pos, &world);
                } else {
                    world = p->pos;
                }
                p->ot_type = OT_TYPE_0B;
                EspOtSort(&world, p->radius, 0.0f, p->ot_type, no);
                if (no != 0xFFFF) {
                    void (*func)(cEsp*);
                    if (!DPF_CK(DISP_FLAG_16)) {
                        func = EspCommonTransVu1;
                    } else {
                        func = EspCommonTrans;
                    }
                    p->otw.Append(p, (void (*)(void*))func, p->ot_type, no);
                }
            }
            if (!moved->CommonMove()) {
                break;
            }
        }
        if (moved->be_flag & ESP_BE_ALIVE) {
            PushEsp(moved);
        }
        break;
    }
}

int cEsp0a::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP0A_WORK* wk = &work;
    cEsp* moved;
    cEsp* p;
    u32 i;

    wk->type = tbl->prm[2];
    wk->alpha = start_color.a;
    switch (wk->type) {
    case 0:
        i = 0;
        if (!PullEsp(&moved, 0)) {
            break;
        }
        *moved = *this;
        moved->id = 0;
        for (; i < 50; i++) {
            if (PullEsp(&p, 0)) {
                *p = *moved;
                p->speed.x = p->speed.y = p->speed.z = 0.0f;
                p->scale_speed = 0.0f;
                p->r_rate = 1.0f;
                p->g_rate = 1.0f;
                p->b_rate = 1.0f;
                p->a_rate = 1.0f;
                p->fade_in_time = 0;
                p->keep_time = 0;
                p->move_start = 0;
                p->scale_start = 0;
                p->time = 0;
                p->life = tbl->prm[0];
                p->flag2 |= 0x80;
            }
            if (!moved->CommonMove()) {
                break;
            }
        }
        if (moved->be_flag & ESP_BE_ALIVE) {
            PushEsp(moved);
        }
        break;
    case 1:
        flag |= 0x400;
        flag2 |= 2;
        break;
    }
    return 1;
}
