#include "path.h"
#include "main_mem.h"
#include "hermite.h"
#include "math.h"
#include "model.h"
#include "ps2mtx.h"
#include "vu0math.h"
#include "vu0path.h"
#include "vu0ps2mtx.h"

static void getWeightMatrix(Mtx m, cModel* model, PATH_POINT* p);

inline void ClearMatrices(Mtx a, Mtx b)
{
    MTXClear(a);
    MTXClear(b);
}

/* Does any point of the way go with the parts of a model? */
int PathHasWeight(tagPATH_HEADER* path)
{
    int sum = 0;
    PATH_POINT* p = path->point;

    for (int i = 0; i < path->num; i++, p++) {
        sum += p->parts_num;
    }
    return sum != 0;
}

float PathGetLength(tagPATH_HEADER* path)
{
    return (&path->point[path->num])[-1].length;
}

/* The place at the distance t from the start. no is the point to begin the search with, and becomes
   the one in front of or behind the place. */
int PathGetPos(tagPATH_HEADER* path, float t, u16* no, tagVec* pos)
{
    PATH_POINT* p = path->point;
    Vec a, b, d;

    if (PathGetLength(path) <= t || t < 0.0f) {
        pos->x = pos->y = pos->z = 0.0f;
        return 0;
    }
    p += *no;
    int dir = -1;
    if (p->length <= t) {
        dir = 1;
    }
    do {
        p += dir;
        *no += dir;
    } while (dir * p->length < dir * t);
    *no -= dir;

    float rate = (t - (p - dir)->length) / (p->length - (p - dir)->length);
    a.x = (p - dir)->pos[0];
    a.y = (p - dir)->pos[1];
    a.z = (p - dir)->pos[2];
    b.x = p->pos[0];
    b.y = p->pos[1];
    b.z = p->pos[2];
    PSVECSubtract(&b, &a, &d);
    PSVECScale(&d, &d, rate);
    PSVECAdd(&a, &d, pos);
    return 1;
}

/* The same for a way that goes with the parts of a model. */
int PathGetPosEm(tagPATH_HEADER* path, cModel* model, float t, u16* no, tagVec* pos)
{
    PATH_POINT* p = path->point;
    Vec a, b, a_world, b_world, d;
    Mtx a_mtx, b_mtx;

    if (PathGetLength(path) <= t || t < 0.0f) {
        pos->x = pos->y = pos->z = 0.0f;
        return 0;
    }
    p += *no;
    int dir = -1;
    if (p->length <= t) {
        dir = 1;
    }
    do {
        p += dir;
        *no += dir;
    } while (dir * p->length < dir * t);
    *no -= dir;

    float rate = (t - (p - dir)->length) / (p->length - (p - dir)->length);
    a.x = (p - dir)->pos[0];
    a.y = (p - dir)->pos[1];
    a.z = (p - dir)->pos[2];
    b.x = p->pos[0];
    b.y = p->pos[1];
    b.z = p->pos[2];
    getWeightMatrix(a_mtx, model, p - dir);
    getWeightMatrix(b_mtx, model, p);
    PSMTXMultVec(a_mtx, &a, &a_world);
    PSMTXMultVec(b_mtx, &b, &b_world);
    PSVECSubtract(&b_world, &a_world, &d);
    PSVECScale(&d, &d, rate);
    PSVECAdd(&a_world, &d, pos);
    return 1;
}

inline void setMatrix(Mtx m, const Vec& x, const Vec& y, const Vec& z, const Vec& pos)
{
    float m00 = x.x;
    float m01 = x.y;
    float m02 = x.z;
    float m10 = y.x;
    float m11 = y.y;
    float m12 = y.z;
    float m20 = z.x;
    float m21 = z.y;
    float m22 = z.z;
    float m30 = pos.x;
    float m31 = pos.y;
    float m32 = pos.z;
    m[0][0] = m00;
    m[0][1] = m01;
    m[0][2] = m02;
    m[1][0] = m10;
    m[1][1] = m11;
    m[1][2] = m12;
    m[2][0] = m20;
    m[2][1] = m21;
    m[2][2] = m22;
    m[3][0] = m30;
    m[3][1] = m31;
    m[3][2] = m32;
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    m[3][3] = 1.0f;
}

static int path_use_tangent = 1;
static int path_use_curve = 1;

/* The matrix of something that moves along the way: its axes and its place. */
int PathGetMatEm(tagPATH_HEADER* path, cModel* model, float t, u16* no, float (*m)[4])
{
    PATH_POINT* top = path->point;
    Vec a, b, a_world, b_world, d;
    Mtx a_mtx, b_mtx;
    Vec a_normal, b_normal, a_normal_world, b_normal_world;
    Vec side, up, front;
    Vec pos, curve_pos, curve_dir;
    Vec tan0, tan1;

    if (PathGetLength(path) <= t || t < 0.0f) {
        PSMTXIdentity(m);
        return 0;
    }
    PATH_POINT* p = top + *no;
    int dir = -1;
    if (p->length <= t) {
        dir = 1;
    }
    do {
        p += dir;
        *no += dir;
    } while (dir * p->length < dir * t);
    *no -= dir;

    float rate = (t - (p - dir)->length) / (p->length - (p - dir)->length);
    a.x = (p - dir)->pos[0];
    a.y = (p - dir)->pos[1];
    a.z = (p - dir)->pos[2];
    b.x = p->pos[0];
    b.y = p->pos[1];
    b.z = p->pos[2];
    getWeightMatrix(a_mtx, model, p - dir);
    getWeightMatrix(b_mtx, model, p);
    PSMTXMultVec(a_mtx, &a, &a_world);
    PSMTXMultVec(b_mtx, &b, &b_world);
    PSVECSubtract(&b_world, &a_world, &d);
    VECNormalize(&d, &front);
    PSVECScale(&d, &d, rate);
    PSVECAdd(&a_world, &d, &pos);

    /* The direction of the curve at both points: from the neighbours of each, or from the one it has */
    PATH_POINT* prev = p - dir;
    for (int i = 0; i < 2; i++) {
        PATH_POINT* point = i == 0 ? prev : p;
        int point_no = point - top;
        int back_no = point_no - 1;
        int next_no = point_no + 1;
        PATH_POINT* back_point = &top[back_no];
        PATH_POINT* next_point = &top[next_no];
        float* now = point->pos;
        float* back = back_point->pos;
        float* next = next_point->pos;
        for (int j = 0; j < 3; j++) {
            float* from = &back[j];
            float tan;
            if (point_no == 0) {
                tan = next[j] - now[j];
            } else if (path->num - 1 == point_no) {
                tan = now[j] - *from;
            } else {
                tan = (next[j] - *from) * 0.5f;
            }
            if (i == 0) {
                (&tan0.x)[j] = tan;
            } else {
                (&tan1.x)[j] = tan;
            }
        }
    }
    for (int i = 0; i < 3; i++) {
        _HERMITE_1_POINT from, to;
        float* out = &curve_pos.x;
        float* out_dt = &curve_dir.x;
        from.time = 0.0f;
        from.value = prev->pos[i];
        from.out_tan = from.in_tan = (&tan0.x)[i];
        to.time = 1.0f;
        to.value = p->pos[i];
        to.out_tan = to.in_tan = (&tan1.x)[i];
        Hermite_1(&from, &to, rate, &out[i]);
        Hermite_1_dt(&from, &to, rate, &out_dt[i]);
    }
    PSMTXMultVec(a_mtx, &curve_pos, &curve_pos);
    PSMTXMultVecSR(a_mtx, &curve_dir, &curve_dir);

    a_normal.x = (p - dir)->normal[0];
    a_normal.y = (p - dir)->normal[1];
    a_normal.z = (p - dir)->normal[2];
    b_normal.x = p->normal[0];
    b_normal.y = p->normal[1];
    b_normal.z = p->normal[2];
    PSMTXMultVecSR(a_mtx, &a_normal, &a_normal_world);
    PSMTXMultVecSR(b_mtx, &b_normal, &b_normal_world);
    PSVECSubtract(&b_normal_world, &a_normal_world, &d);
    PSVECScale(&d, &d, rate);
    PSVECAdd(&a_normal_world, &d, &up);
    PSVECCrossProduct(&up, &front, &side);
    if (path_use_tangent) {
        VECNormalize(&curve_dir, &front);
        PSVECCrossProduct(&up, &front, &side);
        PSVECCrossProduct(&front, &side, &up);
        VECNormalize(&side, &side);
        VECNormalize(&up, &up);
    } else {
        PSVECCrossProduct(&side, &up, &front);
        VECNormalize(&side, &side);
        VECNormalize(&up, &up);
        VECNormalize(&front, &front);
    }
    if (path_use_curve) {
        setMatrix(m, side, up, front, curve_pos);
    } else {
        setMatrix(m, side, up, front, pos);
    }
    return 1;
}

/* The sum of the matrices of the parts that a point goes with. */
static void getWeightMatrix(Mtx m, cModel* model, PATH_POINT* p)
{
    Mtx world, inverse;

    ClearMatrices(world, inverse);
    float sum = 0.0f;
    for (int i = 0; i < p->parts_num; i++) {
        if (p->parts[i] > model->parts_num) {
            PSMTXIdentity(m);
            return;
        }
        cParts* parts = model->getPartsPtr(p->parts[i]);
        float weight = p->weight[i] * 0.01f;
        if (i == p->parts_num - 1) {
            weight = 1.0f - sum;
        }
        sum += weight;
        AddWeightedMatrices(world, parts->mat, inverse, parts->offset_mat, weight);
    }
    PSMTXConcat(world, inverse, m);
}

/* Calculates the curve that goes through the points. */
int FuncPathParametrize(FUNC_PATH_PTR* path, B_SPLINE_3_PTR* spline)
{
    int i;

    spline->num = path->num;
    spline->degree = path->degree;
    if (spline->num - 1 < spline->degree) {
        spline->degree = spline->num - 1;
    }
    if (spline->num >= 2) {
        float* a = (float*)mem_alloc(sizeof(float) * spline->num * spline->num, NULL, 0, true, 13, 16);
        if (a == NULL) {
            return 0;
        }
        float* inv = (float*)mem_alloc(sizeof(float) * spline->num * spline->num, NULL, 0, true, 13, 16);
        if (inv == NULL) {
            Mem_free(a);
            return 0;
        }
        float* x = (float*)mem_alloc(spline->num * sizeof(float), NULL, 0, true, 13, 16);
        if (x == NULL) {
            Mem_free(a);
            Mem_free(inv);
            return 0;
        }
        float* y = (float*)mem_alloc(spline->num * sizeof(float), NULL, 0, true, 13, 16);
        if (y == NULL) {
            Mem_free(a);
            Mem_free(inv);
            Mem_free(x);
            return 0;
        }
        float* z = (float*)mem_alloc(spline->num * sizeof(float), NULL, 0, true, 13, 16);
        if (z == NULL) {
            Mem_free(a);
            Mem_free(inv);
            Mem_free(x);
            Mem_free(y);
            return 0;
        }
        float* r = (float*)mem_alloc(spline->num * sizeof(float), NULL, 0, true, 13, 16);
        if (r == NULL) {
            Mem_free(a);
            Mem_free(inv);
            Mem_free(x);
            Mem_free(y);
            Mem_free(z);
            return 0;
        }
        FUNC_PATH_POINT* p = path->point;
        for (i = 0; i < spline->num; i++) {
            x[i] = p->x;
            y[i] = p->y;
            z[i] = p->z;
            p++;
        }
        for (i = 0; i < spline->num; i++) {
            if (de_Boor_Cox(spline->num, NULL, i, spline->degree, &a[spline->num * i]) == 0) {
                return 0;
            }
        }
        if (MtxNNInverse(spline->num, a, inv) == 0.0f) {
            return 0;
        }
        MtxNNMultVecSR(spline->num, spline->num, inv, x, r);
        for (i = 0; i < spline->num; i++) {
            spline->point[i].x = r[i];
        }
        MtxNNMultVecSR(spline->num, spline->num, inv, y, r);
        for (i = 0; i < spline->num; i++) {
            spline->point[i].y = r[i];
        }
        MtxNNMultVecSR(spline->num, spline->num, inv, z, r);
        for (i = 0; i < spline->num; i++) {
            spline->point[i].z = r[i];
        }
        Mem_free(a);
        Mem_free(inv);
        Mem_free(x);
        Mem_free(y);
        Mem_free(z);
        Mem_free(r);
    }
    return 1;
}

/* The place at the time t on the curve. */
int FuncPathCalc(FUNC_PATH_PTR*, B_SPLINE_3_PTR* spline, float t, float* pos)
{
    float weight[64];

    if (spline->num >= 64) {
        return 0;
    }
    if (de_Boor_Cox(spline->num, NULL, t, spline->degree, weight) == 0) {
        Mem_free(weight);
        return 0;
    }
    pos[0] = pos[1] = pos[2] = 0.0f;
    for (int i = 0; i < spline->num; i++) {
        pos[0] += weight[i] * spline->point[i].x;
        pos[1] += weight[i] * spline->point[i].y;
        pos[2] += weight[i] * spline->point[i].z;
    }
    return 1;
}
