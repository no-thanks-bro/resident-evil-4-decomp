/* A model as an effect. */
#include "obj04.h"
#include "atari.h"
#include "eff_sys.h"
#include "math.h"
#include "motion.h"
#include "ps2mtx.h"
#include "sub.h"
#include "vu0math.h"

/* What is left of the turning after it hit the floor. */
static float Obj04_ang_rate = 0.0f;

void cObj04::move()
{
    OBJ04_WORK* w = &wk;
    cModel* model = this;

    if (w->model && (!w->model->isAlive() || w->model->serial_no != w->model_no)) {
        ObjMgr.destroy(this);
        return;
    }
    cLightInfo* light = &model->light_info;
    if ((light->type & 3) == 2) {
        light->updateMatrix(model);
    }
    if (w->flag & 8) {
        MotionMove(this, NULL);
    }
    if (w->parent != pEffParentWorld) {
        if (w->parent_time != 0xFF && w->time >= w->parent_time) {
            Efm04RotMatrix(this, &w->parent->mat);
            w->parent = pEffParentWorld;
        }
        if (w->parent != pEffParentWorld && w->model) {
            if (!(w->model->be_flag & BE_TRANS)) {
                model->be_flag &= ~BE_TRANS;
            } else {
                model->be_flag |= BE_TRANS;
            }
        }
    }
    if (w->move_start <= w->time) {
        old_pos = pos;
        PSVECAdd(&pos, &move_speed, &pos);
        PSVECAdd(&move_speed, &w->accel, &move_speed);
        PSVECScale(&move_speed, &move_speed, w->speed_rate);
    }
    if (w->scale_start <= w->time) {
        w->scale += w->scale_speed;
        w->scale_speed *= w->scale_rate;
        if (w->scale <= 0.0f) {
            ObjMgr.destroy(this);
            return;
        }
    }
    PSVECAdd(&ang, &w->ang_speed, &ang);
    if (w->fade_in_time < w->time) {
        if (w->time >= w->fade_in_time + w->keep_time) {
            w->r *= w->r_rate;
            w->g *= w->g_rate;
            w->b *= w->b_rate;
            w->a *= w->a_rate;
            if (w->r > 255.0f) {
                w->r = 255.0f;
            }
            if (w->g > 255.0f) {
                w->g = 255.0f;
            }
            if (w->b > 255.0f) {
                w->b = 255.0f;
            }
            if (w->a > 255.0f) {
                w->a = 255.0f;
            }
            if (w->a < 4.0f) {
                ObjMgr.destroy(this);
                return;
            }
        }
    } else if (w->fade_in_time) {
        float rate = (float)w->time / (float)w->fade_in_time;
        w->a = w->start_color.a * rate;
    }
    if (ot_kind != 2) {
        if (w->a < 250.0f) {
            ot_kind = 8;
        } else {
            ot_kind = 0;
        }
    }
    if (w->life && w->time >= w->life) {
        ObjMgr.destroy(this);
        return;
    }
    w->time++;
    model_info->color.r = (int)w->r;
    model_info->color.g = (int)w->g;
    model_info->color.b = (int)w->b;
    model_info->color.a = 0xFF;
    alpha = w->a * (1.0f / 128.0f);
    sca.y = w->height * w->scale;
    sca.z = sca.x = w->width * w->scale;
    if (!(w->stop & 1)) {
        int hit = 0;
        if (w->flag & 2) {
            Vec reflect;
            Vec hit_pos;
            Vec dir;
            Vec normal;
            if (SatMgr.hitCheck(old_pos, pos, &hit_pos, &normal, 0, 0)) {
                pos = hit_pos;
                PSVECAdd(&normal, &pos, &pos);
                hit = 1;
                float speed = RootSumSquare3(&move_speed);
                dir.x = -normal.x;
                dir.y = -normal.y;
                dir.z = -normal.z;
                C_VECReflect(&move_speed, &dir, &reflect);
                PSVECScale(&reflect, &move_speed, speed * w->rate.y);
                PSVECScale(&w->ang_speed, &w->ang_speed, -0.8f);
            }
        } else if (w->flag & 1) {
            tagVec* normal;
            float floor = EatMgr.getFloor(&pos, &normal, 600.0f, 100000.0f, 0);
            float height = w->floor_height;
            if (pos.y - height < floor) {
                hit = 1;
                move_speed.x *= w->rate.x;
                move_speed.y *= -w->rate.y;
                move_speed.z *= w->rate.x;
                pos.y = floor + height;
                PSVECScale(&w->ang_speed, &w->ang_speed, Obj04_ang_rate);
            }
        }
        if (hit && PSVECMag(&move_speed) < 15.0f) {
            PSVECScale(&move_speed, &move_speed, 0.0f);
            PSVECScale(&w->accel, &w->accel, 0.0f);
            w->stop = 1;
        }
    }
    RotMatrix(mat, ang);
    TransMatrix(mat, pos);
    ScaleMatrix(mat, sca);
    if (w->parent != pEffParentWorld) {
        PSMTXConcat(w->parent->mat, mat, mat);
    }
    partsWorldCalc();
}

void Efm04RotMatrix(cObj* obj, Mtx* parent)
{
    Mtx mat;

    PSMTXMultVec(*parent, &obj->pos, &obj->pos);
    PSMTXMultVecSR(*parent, &obj->move_speed, &obj->move_speed);
    PSMTXMultVecSR(*parent, &((cObj04*)obj)->wk.accel, &((cObj04*)obj)->wk.accel);
    RotMatrix(mat, obj->ang);
    PSMTXConcat(*parent, mat, mat);
    Matrix2AxisAngle(mat, obj->ang);
}
