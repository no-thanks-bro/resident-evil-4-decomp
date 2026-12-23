/* An effect that falls and jumps up from the ground, like a cartridge case. */
#include "esp07.h"
#include "atari.h"
#include "eff_sys.h"
#include "esp_call.h"
#include "esp_sub.h"
#include "est.h"
#include "global.h"
#include "new.h"
#include "ps2mtx.h"
#include "sub.h"
#include "vu0math.h"

static void hit_floor(cEsp*, float);
static void move_start_floor(cEsp*);
static void move_floor(cEsp*);
static void move_wall(cEsp*);

cEsp* Esp07_Create()
{
    return new cEsp07;
}

static void hit_floor(cEsp* esp, float floor)
{
    ESP07_WORK* wk = &((cEsp07*)esp)->work;
    float half = esp->height * 0.5f * esp->scale;

    if (esp->pos.y - half < floor) {
        esp->pos.y = floor + half;
        if (wk->se) {
            Vec dir;
            float dist;

            PSVECSubtract(&pG->camera.pos, &esp->pos, &dir);
            dist = PSVECMag(&dir);
            if (wk->se == 3 || dist < 8000.0f) {
                EspCallSeType(wk->se, &esp->pos);
            }
        }
        if (wk->end == 1 || wk->end == 2) {
            Vec ang, pos;

            if (esp->speed.x == 0.0f && esp->speed.z == 0.0f) {
                ang.x = ang.y = ang.z = 0.0f;
            } else {
                ang.x = ang.z = 0.0f;
                ang.y = Vu0Atan2f(esp->speed.x, esp->speed.z);
            }
            pos = esp->pos;
            pos.y = floor + 65.0f;
            EstSet(NULL, 0xFFFFFFFF, &pos, &ang, wk->eff_no, wk->est_no, esp->core.flag, esp->core.kind,
                   esp->core.owner, NULL);
            if (wk->end != 2) {
                PushEsp(esp);
                return;
            }
        }
        if (wk->end == 3) {
            PushEsp(esp);
            return;
        }
        esp->speed.x *= wk->rate.x;
        esp->speed.y *= -wk->rate.y;
        esp->speed.z *= wk->rate.x;
        if (PSVECMag(&esp->speed) < 10.0f) {
            wk->flag = 1;
            PSVECScale(&esp->speed, &esp->speed, 0.0f);
            PSVECScale(&esp->accel, &esp->accel, 0.0f);
        }
    }
}

static void move_start_floor(cEsp* esp)
{
    ESP07_WORK* wk = &((cEsp07*)esp)->work;

    if (!(wk->flag & 2)) {
        tagVec* normal;
        wk->flag |= 2;
        wk->floor = SatMgr.getFloor(&esp->pos, &normal, 600.0f, 100000.0f, 0);
    }
    hit_floor(esp, wk->floor);
}

static void move_floor(cEsp* esp)
{
    tagVec* normal;

    hit_floor(esp, SatMgr.getFloor(&esp->pos, &normal, 600.0f, 100000.0f, 0));
}

static void move_wall(cEsp* esp)
{
    ESP07_WORK* wk = &((cEsp07*)esp)->work;
    Vec refl, hit, inv, next, normal;

    PSVECAdd(&esp->pos, &esp->speed, &next);
    if (SatMgr.hitCheck(esp->pos, next, &hit, &normal, 0, 0)) {
        esp->pos = hit;
        PSVECAdd(&normal, &esp->pos, &esp->pos);
        if (wk->se) {
            EspCallSeType(wk->se, &esp->pos);
        }
        if (wk->end == 1 || wk->end == 2) {
            Vec ang;

            if (esp->speed.x == 0.0f && esp->speed.z == 0.0f) {
                ang.x = ang.y = ang.z = 0.0f;
            } else {
                ang.x = ang.z = 0.0f;
                ang.y = Vu0Atan2f(esp->speed.x, esp->speed.z);
            }
            if (normal.y > 0.98f) {
                EstSet(NULL, 0xFFFFFFFF, &esp->pos, &ang, wk->eff_no, wk->est_no, esp->core.flag,
                       esp->core.kind, esp->core.owner, NULL);
            } else {
                EstSet(NULL, 0xFFFFFFFF, &esp->pos, &ang, wk->wall_eff_no, wk->wall_est_no, esp->core.flag,
                       esp->core.kind, esp->core.owner, NULL);
            }
            if (wk->end != 2) {
                PushEsp(esp);
                return;
            }
        }
        if (wk->end == 3) {
            PushEsp(esp);
            return;
        }

        float len = RootSumSquare3(&esp->speed);
        PSVECScale(&normal, &inv, -1.0f);
        C_VECReflect(&esp->speed, &inv, &refl);
        PSVECScale(&refl, &esp->speed, len * wk->rate.y);
        PSVECScale(&esp->ang_speed, &esp->ang_speed, -0.8f);
        esp->flag2 &= ~0x3000;
    }
}

void cEsp07::move()
{
    ESP07_WORK* wk = &work;

    if (CommonMove()) {
        if (!(wk->flag & 1)) {
            switch (wk->type) {
            case 0:
                move_start_floor(this);
                break;
            case 1:
                move_floor(this);
                break;
            case 2:
                move_wall(this);
                break;
            default:
                PushEsp(this);
                return;
            }
        }
        if (!AnmMove()) {
            PushEsp(this);
        }
    }
}

int cEsp07::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP07_WORK* wk = &work;

    wk->rate.x = tbl->prm_vec[0].x;
    wk->rate.y = tbl->prm_vec[0].y;
    wk->rate.z = tbl->prm_vec[0].z;
    PSVECScale(&wk->rate, &wk->rate, 0.1f);
    wk->eff_no = tbl->prm[0];
    wk->est_no = tbl->prm[1];
    wk->wall_eff_no = tbl->prm[2];
    wk->wall_est_no = tbl->prm[3];
    wk->type = tbl->prm_sub[0];
    wk->end = tbl->prm_sub[1];
    wk->se = tbl->prm_sub[2];
    if (wk->type >= 3 || wk->end >= 4 || wk->se >= 4) {
        return 0;
    }
    if (life == 0) {
        life = 0x80;
    }
    return 1;
}
