#include "path.h"
#include "main_mem.h"
#include "include_asm.h"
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

    f32 rate = (t - (p - dir)->length) / (p->length - (p - dir)->length);
    a.x = (p - dir)->pos[0];
    a.y = (p - dir)->pos[1];
    a.z = (p - dir)->pos[2];
    b.x = p->pos[0];
    b.y = p->pos[1];
    b.z = p->pos[2];
    PSVECSubtract(&b, &a, &d);
    PSVECScale(&d, &d, rate);
    PSVECAdd(&a, &d, (Vec*)pos);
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

    f32 rate = (t - (p - dir)->length) / (p->length - (p - dir)->length);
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
    PSVECAdd(&a_world, &d, (Vec*)pos);
    return 1;
}

INCLUDE_ASM(PathGetMatEm__FP14tagPATH_HEADERP6cModelfPUsPA3_f);

/* The sum of the matrices of the parts that a point goes with. */
static void getWeightMatrix(Mtx m, cModel* model, PATH_POINT* p)
{
    Mtx world, inverse;

    ClearMatrices(world, inverse);
    f32 sum = 0.0f;
    for (int i = 0; i < p->parts_num; i++) {
        if (p->parts[i] > model->parts_num) {
            PSMTXIdentity(m);
            return;
        }
        cParts* parts = model->getPartsPtr(p->parts[i]);
        f32 weight = p->weight[i] * 0.01f;
        if (i == p->parts_num - 1) {
            weight = 1.0f - sum;
        }
        sum += weight;
        AddWeightedMatrices(world, parts->field_0x10, inverse, parts->field_0x120, weight);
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
        f32* a = (f32*)mem_alloc(sizeof(f32) * spline->num * spline->num, NULL, 0, true, 13, 16);
        if (a == NULL) {
            return 0;
        }
        f32* inv = (f32*)mem_alloc(sizeof(f32) * spline->num * spline->num, NULL, 0, true, 13, 16);
        if (inv == NULL) {
            Mem_free(a);
            return 0;
        }
        f32* x = (f32*)mem_alloc(spline->num * sizeof(f32), NULL, 0, true, 13, 16);
        if (x == NULL) {
            Mem_free(a);
            Mem_free(inv);
            return 0;
        }
        f32* y = (f32*)mem_alloc(spline->num * sizeof(f32), NULL, 0, true, 13, 16);
        if (y == NULL) {
            Mem_free(a);
            Mem_free(inv);
            Mem_free(x);
            return 0;
        }
        f32* z = (f32*)mem_alloc(spline->num * sizeof(f32), NULL, 0, true, 13, 16);
        if (z == NULL) {
            Mem_free(a);
            Mem_free(inv);
            Mem_free(x);
            Mem_free(y);
            return 0;
        }
        f32* r = (f32*)mem_alloc(spline->num * sizeof(f32), NULL, 0, true, 13, 16);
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
    f32 weight[64];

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
