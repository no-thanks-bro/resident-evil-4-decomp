/* Makes an effect again and again along a path. */
#include "espgen02.h"
#include "eff_sys.h"
#include "esp_array.h"
#include "esp_sub.h"
#include "espgen.h"
#include "global.h"
#include "light.h"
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
            wk->mat[3][0] = parts->mat[3][0] + pos.x;
            wk->mat[3][1] = parts->mat[3][1] + pos.y;
            wk->mat[3][2] = parts->mat[3][2] + pos.z;
            if (!(wk->flag & 2)) {
                wk->flag |= 1;
            }
        } else {
            PushEspgen(gen);
        }
    }
}

/* The factor of a value that changes until the end: down to 0 at 128, up to 10 times at -128. */
static float getChangeRate(ESPGEN02_WORK*, u8 change, float time)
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

/* The same place on the path, from 0 to 1. */
static inline float getPathRate(float rate)
{
    while (rate > 1.0f) {
        rate -= 1.0f;
    }
    while (rate < 0.0f) {
        rate += 1.0f;
    }
    return rate;
}

/* A rotation from its three axes. */
static inline void setAxes(Mtx m, const Vec& x, const Vec& y, const Vec& z)
{
    m[0][0] = x.x;
    m[1][0] = x.y;
    m[2][0] = x.z;
    m[0][1] = y.x;
    m[1][1] = y.y;
    m[2][1] = y.z;
    m[0][2] = z.x;
    m[1][2] = z.y;
    m[2][2] = z.z;
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
}

static inline void addTrans(Mtx m, const Vec& v)
{
    m[3][0] += v.x;
    m[3][1] += v.y;
    m[3][2] += v.z;
}

static void espgen02_MoveSub(cEspgen* gen)
{
    ESPGEN02_WORK* wk = (ESPGEN02_WORK*)gen->work;
    int i;
    int is_size = 0;
    int wait = 0;
    float speed = 0.0f;
    float size = 0.0f;
    float alpha = 0.0f;
    int is_speed = 0;
    int is_alpha = 0;

    if (wk->model && (!wk->model->isAlive() || wk->model->serial_no != wk->model_no)) {
        PushEspgen(gen);
        return;
    }
    espgen02_UpdateMatrix(gen);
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
        Mtx scale;
        Mtx rot;
        Mtx base;
        PSMTXIdentity(base);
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
        for (i = 0; i < wk->num + 1; i++) {
            tagPATH_HEADER* path = EspGetPathAddr(wk->path_no, wk->path_file);
            if (path == NULL) {
                return;
            }
            float length = PathGetLength(path);
            float rate = (wk->path_pos + fRandSeed0_1(&wk->seed) * wk->path_pos_rand) * 0.01f;
            rate = getPathRate(rate);
            float len = length * rate;
            if (len < 0.0f) {
                len = 0.0f;
            }
            if (len > length - 1.01f) {
                len = length - 1.01f;
            }
            Vec path_pos;
            if (PathHasWeight(path)) {
                if (wk->model) {
                    PathGetPosEm(path, wk->model, len, &wk->path_key, &path_pos);
                } else {
                    PathGetPos(path, len, &wk->path_key, &path_pos);
                }
            } else {
                PathGetPos(path, len, &wk->path_key, &path_pos);
            }
            PSMTXIdentity(scale);
            if (wk->flag & 4) {
                PSMTXScale(scale, wk->path_scale.x, wk->path_scale.y, wk->path_scale.z);
            }
            Vec path_ang;
            path_ang.x = wk->path_ang_x * PI * 2.0f / 256.0f;
            path_ang.y = wk->path_ang_y * PI * 2.0f / 256.0f;
            path_ang.z = 0.0f;
            RotMatrix(rot, path_ang);
            Mtx mat;
            Mtx look;
            Vec next, x, y, z;
            if (wk->path_flag & 1) {
                len += 1.0f;
                if (PathHasWeight(path)) {
                    if (wk->model) {
                        PathGetPosEm(path, wk->model, len, &wk->path_key, &next);
                    } else {
                        PathGetPos(path, len, &wk->path_key, &next);
                    }
                } else {
                    PathGetPos(path, len, &wk->path_key, &next);
                }
                PSVECSubtract(&next, &path_pos, &z);
                y.x = 0.0f;
                y.y = 1.0f;
                y.z = 0.0f;
                VECNormalize(&z, &z);
                PSVECCrossProduct(&z, &y, &x);
                PSVECCrossProduct(&x, &z, &y);
                setAxes(look, x, y, z);
                PSMTXMultVec(scale, &path_pos, &path_pos);
                PSMTXMultVec(rot, &path_pos, &path_pos);
                PSMTXCopy(wk->mat, mat);
                mat[3][0] -= tbl->pos.x + wk->mat[3][0];
                mat[3][1] -= tbl->pos.y + wk->mat[3][1];
                mat[3][2] -= tbl->pos.z + wk->mat[3][2];
                PSMTXConcat(look, mat, mat);
                PSMTXConcat(rot, mat, mat);
                mat[3][0] += tbl->pos.x + wk->mat[3][0];
                mat[3][1] += tbl->pos.y + wk->mat[3][1];
                mat[3][2] += tbl->pos.z + wk->mat[3][2];
                addTrans(mat, path_pos);
            } else if (wk->path_flag & 2) {
                len += 1.0f;
                if (PathHasWeight(path)) {
                    if (wk->model) {
                        PathGetPosEm(path, wk->model, len, &wk->path_key, &next);
                    } else {
                        PathGetPos(path, len, &wk->path_key, &next);
                    }
                } else {
                    PathGetPos(path, len, &wk->path_key, &next);
                }
                PSVECSubtract(&next, &path_pos, &z);
                y.x = 0.0f;
                y.y = -1.0f;
                y.z = 0.0f;
                VECNormalize(&z, &z);
                PSVECCrossProduct(&y, &z, &x);
                PSVECCrossProduct(&z, &x, &y);
                setAxes(look, x, y, z);
                PSMTXMultVec(scale, &path_pos, &path_pos);
                PSMTXMultVec(rot, &path_pos, &path_pos);
                PSMTXCopy(wk->mat, mat);
                mat[3][0] -= tbl->pos.x + wk->mat[3][0];
                mat[3][1] -= tbl->pos.y + wk->mat[3][1];
                mat[3][2] -= tbl->pos.z + wk->mat[3][2];
                PSMTXConcat(look, mat, mat);
                PSMTXConcat(rot, mat, mat);
                mat[3][0] += tbl->pos.x + wk->mat[3][0];
                mat[3][1] += tbl->pos.y + wk->mat[3][1];
                mat[3][2] += tbl->pos.z + wk->mat[3][2];
                addTrans(mat, path_pos);
            } else {
                PSMTXMultVec(scale, &path_pos, &path_pos);
                PSMTXMultVec(rot, &path_pos, &path_pos);
                PSMTXCopy(wk->mat, mat);
                addTrans(mat, path_pos);
            }
            cEsp* esp;
            int ret;
            tagVec* pos = wk->flag & 8 ? &wk->pos : NULL;
            if (wk->gen_flag & 1) {
                ret = EspSeqSet(tbl, &gen->core, &wk->seed, wk->model, &base, 1, ang, &esp, wk->pControl, pos);
                ang += step;
            } else {
                ret = EspSeqSet(tbl, &gen->core, &wk->seed, wk->model, &base, 0, 0.0f, &esp, wk->pControl, pos);
            }
            if (ret) {
                esp->ApplyMatrix(&mat);
                if (is_size) {
                    esp->width *= size;
                    esp->height *= size;
                }
                if (is_speed) {
                    PSVECScale(&esp->speed, &esp->speed, speed);
                }
                if (is_alpha) {
                    esp->start_color.a = (u8)(esp->start_color.a * alpha);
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
        wk->model_no = model->serial_no;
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
