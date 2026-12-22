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

    if (w->model && (!w->model->isAlive() || w->model->field_0x114 != w->model_no)) {
        ObjMgr.destroy(this);
        return;
    }
    cLightInfo* light = &model->light_info;
    if ((light->field_0x79 & 3) == 2) {
        light->updateMatrix(model);
    }
    if (w->flag & 8) {
        MotionMove(this, NULL);
    }
    if (w->parent != pEffParentWorld) {
        if (w->parent_time != 0xFF && w->time >= w->parent_time) {
            Efm04RotMatrix(this, &w->parent->field_0x10);
            w->parent = pEffParentWorld;
        }
        if (w->parent != pEffParentWorld && w->model) {
            if (!(w->model->be_flag & 2)) {
                model->be_flag &= ~2;
            } else {
                model->be_flag |= 2;
            }
        }
    }
    if (w->move_start <= w->time) {
        old_pos = pos;
        PSVECAdd(&pos, &field_0x120, &pos);
        PSVECAdd(&field_0x120, &w->accel, &field_0x120);
        PSVECScale(&field_0x120, &field_0x120, w->speed_rate);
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
    if (field_0x157 != 2) {
        if (w->a < 250.0f) {
            field_0x157 = 8;
        } else {
            field_0x157 = 0;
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
    field_0x188 = w->a * (1.0f / 128.0f);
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
                float speed = RootSumSquare3(&field_0x120);
                dir.x = -normal.x;
                dir.y = -normal.y;
                dir.z = -normal.z;
                C_VECReflect(&field_0x120, &dir, &reflect);
                PSVECScale(&reflect, &field_0x120, speed * w->bounce);
                PSVECScale(&w->ang_speed, &w->ang_speed, -0.8f);
            }
        } else if (w->flag & 1) {
            tagVec* normal;
            float floor = EatMgr.getFloor(&pos, &normal, 600.0f, 100000.0f, 0);
            float height = w->floor_height;
            if (pos.y - height < floor) {
                hit = 1;
                field_0x120.x *= w->friction;
                field_0x120.y *= -w->bounce;
                field_0x120.z *= w->friction;
                pos.y = floor + height;
                PSVECScale(&w->ang_speed, &w->ang_speed, Obj04_ang_rate);
            }
        }
        if (hit && PSVECMag(&field_0x120) < 15.0f) {
            PSVECScale(&field_0x120, &field_0x120, 0.0f);
            PSVECScale(&w->accel, &w->accel, 0.0f);
            w->stop = 1;
        }
    }
    RotMatrix(field_0x10, ang);
    TransMatrix(field_0x10, pos);
    ScaleMatrix(field_0x10, sca);
    if (w->parent != pEffParentWorld) {
        PSMTXConcat(w->parent->field_0x10, field_0x10, field_0x10);
    }
    partsWorldCalc();
}

void Efm04RotMatrix(cObj* obj, Mtx* parent)
{
    Mtx mat;

    PSMTXMultVec(*parent, &obj->pos, &obj->pos);
    PSMTXMultVecSR(*parent, &obj->field_0x120, &obj->field_0x120);
    PSMTXMultVecSR(*parent, &((cObj04*)obj)->wk.accel, &((cObj04*)obj)->wk.accel);
    RotMatrix(mat, obj->ang);
    PSMTXConcat(*parent, mat, mat);
    Matrix2AxisAngle(mat, obj->ang);
}
