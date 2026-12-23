/* A box that falls, rolls, swims and is pushed away by the player. */
#include "obj09.h"
#include "atari.h"
#include "em.h"
#include "espgen42.h"
#include "esp_array.h"
#include "espgen43.h"
#include "global.h"
#include "math.h"
#include "new.h"
#include "player.h"
#include "ps2mtx.h"
#include "vu0math.h"

static float Obj09_gravity = 400.0f;
static float Obj09_spring = 100.0f;
static float Obj09_speed_rate = 0.99f;
static float Obj09_ang_speed_rate = 0.99f;
static float Obj09_damper = -4.0f;
static float Obj09_hit_speed_rate = 0.99f;
static float Obj09_hit_ang_speed_rate = 0.99f;
static float Obj09_friction_max = 10000.0f;
static float Obj09_depth_max = 50.0f;
static float Obj09_obj_depth_max = 30.0f;
static float Obj09_overlap = 0.1f;
static float Obj09_push = 0.0f;
static float Obj09_overlap_power = 5000.0f;

/* The corners of a box of size 1. */
static Vec Obj09_corner[8] = {
    { 0.5f, 0.5f, 0.5f },
    { 0.5f, 0.5f, -0.5f },
    { -0.5f, 0.5f, 0.5f },
    { -0.5f, 0.5f, -0.5f },
    { 0.5f, -0.5f, 0.5f },
    { 0.5f, -0.5f, -0.5f },
    { -0.5f, -0.5f, 0.5f },
    { -0.5f, -0.5f, -0.5f },
};

static float Obj09_friction = -1.0f;
static float Obj09_water_damper = -0.5f;
static float Obj09_pl_push = -2500.0f;
static float Obj09_pl_dist = 1500.0f;
static float Obj09_pl_drag = -0.015f;
static float Obj09_pl_spring = -0.25f;

static cObj09* Obj09_now;

/* A force that pulls at a point of it. */
static void Obj09_AddForce(cObj09* obj, Vec* pos, Vec* force)
{
    OBJ09_WORK* wk = &obj->wk;
    Vec torque;
    Vec d;

    PSVECSubtract(pos, &wk->pos, &d);
    PSVECCrossProduct(&d, force, &torque);
    PSVECAdd(&wk->force, force, &wk->force);
    PSVECAdd(&wk->torque, &torque, &wk->torque);
}

/* The equations of Euler: how the speed of a turning body changes. */
static void Obj09_Euler(Vec* w, Vec* torque, Vec* inertia, Vec* out)
{
    out->x = ((inertia->y - inertia->z) * w->y * w->z + torque->x) / inertia->x;
    out->y = ((inertia->z - inertia->x) * w->z * w->x + torque->y) / inertia->y;
    out->z = ((inertia->x - inertia->y) * w->x * w->y + torque->z) / inertia->z;
}

static void Obj09_SpeedUpdate(cObj09* obj, float dt)
{
    OBJ09_WORK* wk = &obj->wk;
    Vec acc;
    Vec torque;
    Mtx inv;
    Vec k1;
    Vec k2;
    Vec w;

    PSVECScale(&wk->force, &acc, dt / wk->mass);
    PSVECAdd(&wk->momentum, &acc, &wk->momentum);
    PSMTXInverse(wk->mat, inv);
    PSMTXMultVec(inv, &wk->torque, &torque);
    Obj09_Euler(&wk->ang_speed, &torque, &wk->inertia, &k1);
    PSVECScale(&k1, &k1, dt);
    PSVECScale(&k1, &w, 0.5f);
    PSVECAdd(&wk->ang_speed, &w, &w);
    Obj09_Euler(&w, &torque, &wk->inertia, &k2);
    PSVECScale(&k2, &k2, dt);
    PSVECAdd(&wk->ang_speed, &k2, &wk->ang_speed);
    if (PSVECMag(&wk->ang_speed) > 16.0f) {
        VECNormalize(&wk->ang_speed, &wk->ang_speed);
        PSVECScale(&wk->ang_speed, &wk->ang_speed, 16.0f);
    }
    PSMTXMultVec(wk->mat, &wk->ang_speed, &wk->world_ang_speed);
    wk->force.x = wk->force.y = wk->force.z = 0.0f;
    wk->torque.x = wk->torque.y = wk->torque.z = 0.0f;
}

static void Obj09_Update(cObj09* obj, float dt)
{
    OBJ09_WORK* wk = &obj->wk;
    Vec d;
    Vec w;
    Mtx mat;
    Mtx turn;
    Vec x;
    Vec y;

    Obj09_SpeedUpdate(obj, dt);
    PSVECScale(&wk->momentum, &d, dt);
    PSVECAdd(&wk->pos, &d, &wk->pos);
    PSVECScale(&wk->world_ang_speed, &w, dt);
    turn[0][0] = 0.0f;
    turn[0][1] = -w.z;
    turn[0][2] = w.y;
    turn[0][3] = 0.0f;
    turn[1][0] = w.z;
    turn[1][1] = 0.0f;
    turn[1][2] = -w.x;
    turn[1][3] = 0.0f;
    turn[2][0] = -w.y;
    turn[2][1] = w.x;
    turn[2][2] = 0.0f;
    turn[2][3] = 0.0f;
    PSMTXConcat(turn, wk->mat, turn);
    mat[0][0] = wk->mat[0][0] + turn[0][0];
    mat[0][1] = wk->mat[0][1] + turn[0][1];
    mat[0][2] = wk->mat[0][2] + turn[0][2];
    mat[0][3] = wk->mat[0][3] + turn[0][3];
    mat[1][0] = wk->mat[1][0] + turn[1][0];
    mat[1][1] = wk->mat[1][1] + turn[1][1];
    mat[1][2] = wk->mat[1][2] + turn[1][2];
    mat[1][3] = wk->mat[1][3] + turn[1][3];
    mat[2][0] = wk->mat[2][0] + turn[2][0];
    mat[2][1] = wk->mat[2][1] + turn[2][1];
    mat[2][2] = wk->mat[2][2] + turn[2][2];
    mat[2][3] = wk->mat[2][3] + turn[2][3];

    /* makes the axes stand upright on each other again */
    x.x = mat[2][0];
    x.y = mat[2][1];
    x.z = mat[2][2];
    VECNormalize(&x, &x);
    mat[2][0] = x.x;
    mat[2][1] = x.y;
    mat[2][2] = x.z;
    x.x = mat[1][0];
    x.y = mat[1][1];
    x.z = mat[1][2];
    y.x = mat[2][0];
    y.y = mat[2][1];
    y.z = mat[2][2];
    PSVECCrossProduct(&x, &y, &x);
    VECNormalize(&x, &x);
    mat[0][0] = x.x;
    mat[0][1] = x.y;
    mat[0][2] = x.z;
    x.x = mat[2][0];
    x.y = mat[2][1];
    x.z = mat[2][2];
    y.x = mat[0][0];
    y.y = mat[0][1];
    y.z = mat[0][2];
    PSVECCrossProduct(&x, &y, &x);
    mat[1][0] = x.x;
    mat[1][1] = x.y;
    mat[1][2] = x.z;
    wk->mat = mat;
}

/* The mass that counts when two of them meet. */
inline float Obj09_GetMass(OBJ09_WORK* a, OBJ09_WORK* b)
{
    if (a->mass > b->mass * 2.0f) {
        return b->mass * 2.0f;
    }
    if (b->mass > a->mass * 2.0f) {
        return a->mass * 2.0f;
    }
    return a->mass + b->mass;
}

/* Do the corners of the one that moves now stand in this one? */
void Obj09HitCheck(cObj* p)
{
    cObj09* obj = (cObj09*)p;
    Mtx now_mat;
    Mtx inv;
    Mtx mat;
    Vec local;
    Vec corner;
    Vec center;
    Vec world;
    Vec normal;
    Vec force;
    Vec v;
    Vec vn;

    if (obj->id != 9) {
        return;
    }
    cObj09* now = Obj09_now;
    if (obj == now) {
        return;
    }
    OBJ09_WORK* wk = &obj->wk;
    OBJ09_WORK* now_wk = &now->wk;
    PSMTXCopy(obj->wk.mat, mat);
    TransMatrix(mat, obj->wk.pos);
    PSMTXInverse(mat, inv);
    PSMTXCopy(now->wk.mat, now_mat);
    TransMatrix(now_mat, now->wk.pos);
    float max = 0.0f;
    center.x = center.y = center.z = 0.0f;
    for (int i = 0; i < 8; i++) {
        corner.x = Obj09_corner[i].x * now_wk->size.x;
        corner.y = Obj09_corner[i].y * now_wk->size.y;
        corner.z = Obj09_corner[i].z * now_wk->size.z;
        PSMTXMultVec(now_mat, &corner, &world);
        PSMTXMultVec(now_mat, &center, &center);
        PSMTXMultVec(inv, &world, &local);
        PSMTXMultVec(inv, &center, &center);
        if (local.x > -wk->size.x * 0.5f && local.x < wk->size.x * 0.5f &&
            local.y > -wk->size.y * 0.5f && local.y < wk->size.y * 0.5f &&
            local.z > -wk->size.z * 0.5f && local.z < wk->size.z * 0.5f) {
            float min = 1e16f;
            float depth;
            float mass;
            float dot;

            if ((local.x + wk->size.x) * (center.x + wk->size.x) < 0.0f) {
                depth = ABSF(local.x + wk->size.x);
                if (depth < min) {
                    normal.x = -1.0f;
                    normal.y = 0.0f;
                    normal.z = 0.0f;
                    min = depth;
                }
            }
            if ((local.x - wk->size.x) * (center.x - wk->size.x) < 0.0f) {
                depth = ABSF(local.x - wk->size.x);
                if (depth < min) {
                    normal.x = 1.0f;
                    normal.y = 0.0f;
                    normal.z = 0.0f;
                    min = depth;
                }
            }
            if ((local.y + wk->size.y) * (center.y + wk->size.y) < 0.0f) {
                depth = ABSF(local.y + wk->size.y);
                if (depth < min) {
                    normal.x = 0.0f;
                    normal.y = -1.0f;
                    normal.z = 0.0f;
                    min = depth;
                }
            }
            if ((local.y - wk->size.y) * (center.y - wk->size.y) < 0.0f) {
                depth = ABSF(local.y - wk->size.y);
                if (depth < min) {
                    normal.x = 0.0f;
                    normal.y = 1.0f;
                    normal.z = 0.0f;
                    min = depth;
                }
            }
            if ((local.z + wk->size.z) * (center.z + wk->size.z) < 0.0f) {
                depth = ABSF(local.z + wk->size.z);
                if (depth < min) {
                    normal.x = 0.0f;
                    normal.y = 0.0f;
                    normal.z = -1.0f;
                    min = depth;
                }
            }
            if ((local.z - wk->size.z) * (center.z - wk->size.z) < 0.0f) {
                depth = ABSF(local.z - wk->size.z);
                if (depth < min) {
                    normal.x = 0.0f;
                    normal.y = 0.0f;
                    normal.z = 1.0f;
                    min = depth;
                }
            }
            if (min == 1e16f) {
                normal.x = 0.0f;
                normal.y = 1.0f;
                normal.z = 0.0f;
            }
            depth = min;
            if (max < depth) {
                max = depth;
            }
            float size = PSVECMag(&wk->size);
            float now_size = PSVECMag(&now_wk->size);
            float big = (size < now_size) ? now_size : size;
            if (depth > big * Obj09_overlap) {
                /* too deep in it: straight apart */
                PSVECSubtract(&now_wk->pos, &wk->pos, &normal);
                if (normal.x == 0.0f && normal.y == 0.0f && normal.z == 0.0f) {
                    normal.y = 1.0f;
                }
                VECNormalize(&normal, &normal);
                PSVECScale(&normal, &force, Obj09_GetMass(wk, now_wk) * Obj09_overlap_power);
                Obj09_AddForce(Obj09_now, &now_wk->pos, &force);
                PSVECScale(&force, &force, -1.0f);
                Obj09_AddForce(obj, &wk->pos, &force);
            }
            if (depth > Obj09_obj_depth_max) {
                depth = Obj09_obj_depth_max;
            }
            mass = Obj09_GetMass(wk, now_wk);
            depth *= mass * Obj09_spring;
            PSVECScale(&normal, &force, depth);
            Obj09_AddForce(Obj09_now, &world, &force);
            PSVECScale(&force, &force, -1.0f);
            Obj09_AddForce(obj, &world, &force);

            PSVECCrossProduct(&now_wk->world_ang_speed, &corner, &v);
            PSVECAdd(&now_wk->momentum, &v, &v);
            dot = PSVECDotProduct(&normal, &v);
            PSVECScale(&normal, &vn, dot);
            PSVECScale(&normal, &force, dot * (mass * Obj09_damper));
            Obj09_AddForce(Obj09_now, &world, &force);
            PSVECScale(&force, &force, -1.0f);
            Obj09_AddForce(obj, &world, &force);

            PSVECScale(&wk->momentum, &wk->momentum, Obj09_hit_speed_rate);
            PSVECScale(&now_wk->momentum, &now_wk->momentum, Obj09_hit_speed_rate);
            PSVECScale(&wk->ang_speed, &wk->ang_speed, Obj09_hit_ang_speed_rate);
            PSVECScale(&now_wk->ang_speed, &now_wk->ang_speed, Obj09_hit_ang_speed_rate);
        }
    }
    if (max != 0.0f) {
        PSVECScale(&normal, &v, max * Obj09_push);
        PSVECAdd(&now_wk->pos, &v, &now_wk->pos);
        PSVECScale(&normal, &v, max * -Obj09_push);
        PSVECAdd(&wk->pos, &v, &wk->pos);
    }
}

/* Splits a matrix in two triangles; returns its determinant. */
static float LU3(float (*a)[3], int* row)
{
    int i, j, k, ii, ik;
    float t, u, det;
    float weight[3];

    det = 0.0f;
    for (k = 0; k < 3; k++) {
        row[k] = k;
        u = 0.0f;
        for (j = 0; j < 3; j++) {
            t = ABSF(a[k][j]);
            if (t > u) {
                u = t;
            }
        }
        if (u == 0.0f) {
            goto end;
        }
        weight[k] = 1.0f / u;
    }
    det = 1.0f;
    for (k = 0; k < 3; k++) {
        u = -1.0f;
        for (i = k; i < 3; i++) {
            ii = row[i];
            t = ABSF(a[ii][k]) * weight[ii];
            if (t > u) {
                u = t;
                j = i;
            }
        }
        ik = row[j];
        if (j != k) {
            row[j] = row[k];
            row[k] = ik;
            det = -det;
        }
        u = a[ik][k];
        det *= u;
        if (u == 0.0f) {
            goto end;
        }
        for (i = k + 1; i < 3; i++) {
            ii = row[i];
            t = (a[ii][k] /= u);
            for (j = k + 1; j < 3; j++) {
                a[ii][j] -= t * a[ik][j];
            }
        }
    }
end:
    return det;
}

static void Solve3(float (*a)[3], float* b, int* row, float* x)
{
    int i, j, ii;
    float t;

    for (i = 0; i < 3; i++) {
        ii = row[i];
        t = b[ii];
        for (j = 0; j < i; j++) {
            t -= a[ii][j] * x[j];
        }
        x[i] = t;
    }
    for (i = 2; i >= 0; i--) {
        t = x[i];
        ii = row[i];
        for (j = i + 1; j < 3; j++) {
            t -= a[ii][j] * x[j];
        }
        x[i] = t / a[ii][i];
    }
}

/* Three equations with three unknowns: a * x = b. Returns 0 if they have no solution. */
float LinerEquation3(float (*a)[3], float* b, float* x)
{
    int row[3];
    float det = LU3(a, row);

    if (det != 0.0f) {
        Solve3(a, b, row, x);
    }
    return det;
}

/* A corner is in the ground or in a wall. */
static void Obj09_HitSat(cObj09* obj, OBJ09_WORK* wk, Vec* pos, Vec* corner, Vec* world, Vec* hit, Vec* normal)
{
    Vec d;
    Vec v;
    Vec vn;
    Vec vt;
    Vec r;
    float dot;
    float depth;
    float power;

    PSVECSubtract(hit, world, &d);
    dot = PSVECDotProduct(normal, &d);
    if (d.x == 0.0f && d.y == 0.0f && d.z == 0.0f) {
        d.y = 1.0f;
    }
    VECNormalize(&d, &d);
    PSVECScale(&d, &d, dot);
    depth = PSVECMag(&d);
    PSVECScale(normal, &v, depth);
    PSVECAdd(&wk->pos, &v, &wk->pos);
    if (depth > Obj09_depth_max) {
        depth = Obj09_depth_max;
    }
    depth *= Obj09_spring * wk->mass;
    PSVECScale(normal, &d, depth);
    Obj09_AddForce(obj, hit, &d);

    PSVECCrossProduct(&wk->world_ang_speed, corner, &v);
    PSVECAdd(&wk->momentum, &v, &v);
    dot = PSVECDotProduct(normal, &v);
    PSVECScale(normal, &vn, dot);
    dot *= Obj09_damper * wk->mass;
    PSVECScale(normal, &d, dot);
    Obj09_AddForce(obj, hit, &d);

    PSVECSubtract(&v, &vn, &vt);
    power = PSVECMag(&vn);
    power *= Obj09_friction * wk->mass;
    if (vt.x == 0.0f && vt.y == 0.0f && vt.z == 0.0f) {
        d.x = d.y = d.z = 0.0f;
    } else {
        VECNormalize(&vt, &d);
    }
    PSVECScale(&d, &d, power);

    /* how the speed at this point changes with a push at it */
    PSVECSubtract(hit, &wk->pos, &r);
    Vec q = r;
    float mat[3][3];
    float b[3];
    float x[3];
    float ix = 1.0f / wk->inertia.x, iy = 1.0f / wk->inertia.y, iz = 1.0f / wk->inertia.z;
    float im = 1.0f / wk->mass;
    mat[0][0] = iy * q.z * q.z + iz * q.y * q.y + im;
    mat[0][1] = -iz * q.x * q.y;
    mat[0][2] = -iy * q.x * q.z;
    mat[1][0] = -iz * q.x * q.y;
    mat[1][1] = iz * q.x * q.x + ix * q.z * q.z + im;
    mat[1][2] = -ix * q.y * q.z;
    mat[2][0] = -iy * q.x * q.z;
    mat[2][1] = -ix * q.y * q.z;
    mat[2][2] = ix * q.y * q.y + iy * q.x * q.x + im;
    b[0] = -vt.x * 2.0f;
    b[1] = -vt.y * 2.0f;
    b[2] = -vt.z * 2.0f;
    if (LinerEquation3(mat, b, x) == 0.0f) {
        d.x = d.y = d.z = 0.0f;
    } else {
        d.x = x[0];
        d.y = x[1];
        d.z = x[2];
        float mag = PSVECMag(&d);
        float max = PSVECMag(&vn) * Obj09_friction_max * wk->mass;
        if (mag > max) {
            if (mag > 0.0f) {
                PSVECScale(&d, &d, SQRTF(max / mag));
            } else {
                d.x = d.y = d.z = 0.0f;
            }
        }
    }
    Obj09_AddForce(obj, hit, &d);
}

void cObj09::move()
{
    OBJ09_WORK* w = &wk;
    cObj09* obj = this;

    if (w->pos.y < -10000.0f) {
        w->pos.x = 8000.0f;
        w->pos.y = 10000.0f;
        w->pos.z = 8000.0f;
    }
    Obj09_now = this;
    ObjMgr.forEach(Obj09HitCheck);

    u32 count = 0;
    Vec start = w->pos;
    Vec corner;
    Vec world;
    Vec hit;
    Vec normal;
    for (int i = 0; i < 8; i++) {
        corner.x = Obj09_corner[i].x * w->size.x;
        corner.y = Obj09_corner[i].y * w->size.y;
        corner.z = Obj09_corner[i].z * w->size.z;
        PSMTXMultVecSR(w->mat, &corner, &corner);
        PSVECAdd(&corner, &w->pos, &world);
        if (SatMgr.hitCheck(start, world, &hit, &normal, 0, 0)) {
            Obj09_HitSat(this, w, &start, &corner, &world, &hit, &normal);
            count++;
            if (count >= 5) {
                break;
            }
        }
    }

    w->momentum.y -= Obj09_gravity;

    Vec p;
    Vec v;
    Vec n;
    float height;
    if (GetWaterHeight(w->pos, &height) && w->pos.y < height) {
        w->momentum.y += Obj09_gravity * 1.2f;
        AddWaterPower(w->pos, -w->momentum.y * 0.000002f);
        AddWaterPower(w->pos, PSVECMag(&w->momentum) * 0.00001f);
        w->momentum.y *= 0.5f;
        PSVECScale(&w->ang_speed, &w->ang_speed, 0.92f);
        p = w->pos;
        PSVECScale(&w->momentum, &v, Obj09_water_damper * w->mass);
        p.x += PSVECMag(&w->size);
        Obj09_AddForce(obj, &p, &v);
    }

    p = pPL->pos;
    p.y += 1000.0f;
    PSVECSubtract(&w->pos, &p, &p);
    float dist = PSVECMag(&p);
    if (dist < 500.0f) {
        VECNormalize(&p, &v);
        PSVECScale(&v, &v, (dist - 500.0f) * Obj09_pl_push * w->mass);
        Obj09_AddForce(obj, &w->pos, &v);
    }
    if (dist < Obj09_pl_dist) {
        VECNormalize(&p, &n);
        PSVECSubtract(&pPL->parts->world, &pPL->parts->older_world, &v);
        PSVECScale(&v, &v, (dist - Obj09_pl_dist) * Obj09_pl_drag * w->mass);
        PSVECScale(&n, &n, (dist - Obj09_pl_dist) * Obj09_pl_spring * w->mass);
        PSVECAdd(&v, &n, &v);
        Obj09_AddForce(obj, &w->pos, &v);
    }

    if (GetSandHeight(w->pos, &height) && w->pos.y < height) {
        v = w->pos;
        v.x += 150.0f;
        AddSandPower(v, -2.0f);
        v = w->pos;
        v.x -= 150.0f;
        AddSandPower(v, -2.0f);
        v = w->pos;
        v.z += 150.0f;
        AddSandPower(v, -2.0f);
        v = w->pos;
        v.z -= 150.0f;
        AddSandPower(v, -2.0f);
        v = w->pos;
        AddSandPower(v, -2.0f);
    }

    Obj09_Update(this, 1.0f / 30.0f);
    PSVECScale(&w->momentum, &w->momentum, Obj09_speed_rate);
    PSVECScale(&w->ang_speed, &w->ang_speed, Obj09_ang_speed_rate);
    if (SatMgr.hitCheck(w->old_pos, w->pos, NULL, NULL, 0, 0)) {
        w->pos = w->old_pos;
        PSVECScale(&w->momentum, &w->momentum, 0.6f);
        PSVECScale(&w->ang_speed, &w->ang_speed, 0.6f);
    }
    w->old_pos = w->pos;
    PSMTXCopy(w->mat, mat);
    TransMatrix(mat, w->pos);
    ScaleMatrix(mat, sca);
    partsMatCalc();
    partsWorldCalc();
}
