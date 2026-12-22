#include "math.h"
#include "include_asm.h"
#include "libc.h"
#include "main_mem.h"
#include "ps2mtx.h"
#include "vu0math.h"
#include "vu0rot.h"

#define PI 3.1415926535f

/* The axes of m from a z axis and an approximate x axis. */
void SetOrientationZX(Vec* zAxis, Vec* xAxis, Mtx m)
{
    Vec x, y, z;

    VECNormalize(xAxis, &x)
    VECNormalize(zAxis, &z)
    PSVECCrossProduct(&z, &x, &y);
    VECNormalize(&y, &y)
    PSVECCrossProduct(&y, &z, &x);
    VECNormalize(&x, &x)
    PSMTXIdentity(m);
    m[0][0] = x.x;
    m[0][1] = x.y;
    m[0][2] = x.z;
    m[1][0] = y.x;
    m[1][1] = y.y;
    m[1][2] = y.z;
    m[2][0] = z.x;
    m[2][1] = z.y;
    m[2][2] = z.z;
}

/* The axes of m from a z axis and an approximate y axis. */
void SetOrientationZY(Vec* zAxis, Vec* yAxis, Mtx m)
{
    Vec x, y, z;

    VECNormalize(yAxis, &y)
    VECNormalize(zAxis, &z)
    PSVECCrossProduct(&y, &z, &x);
    VECNormalize(&x, &x)
    PSVECCrossProduct(&z, &x, &y);
    VECNormalize(&y, &y)
    PSMTXIdentity(m);
    m[0][0] = x.x;
    m[0][1] = x.y;
    m[0][2] = x.z;
    m[1][0] = y.x;
    m[1][1] = y.y;
    m[1][2] = y.z;
    m[2][0] = z.x;
    m[2][1] = z.y;
    m[2][2] = z.z;
}

/* The three angles that RotMatrix makes the same rotation from. */
void Matrix2AxisAngle(Mtx m, Vec& ang)
{
    Vec x, y, z, w;
    Mtx rot, inv, t;

    PSMTXTranspose(m, t);
    w.x = rot[0][0];
    w.y = rot[0][1];
    w.z = rot[0][2];
    x.x = t[0][0];
    x.y = t[0][1];
    x.z = t[0][2];
    y.x = t[1][0];
    y.y = t[1][1];
    y.z = t[1][2];
    z.x = t[2][0];
    z.y = t[2][1];
    z.z = t[2][2];
    ang.x = ang.y = ang.z = 0.0f;
    ang.x = Vu0Atan2f(-z.y, z.z);
    if (z.x > 1.0f) {
        ang.y = asinf(1.0f);
    } else if (z.x < -1.0f) {
        ang.y = asinf(-1.0f);
    } else {
        ang.y = asinf(z.x);
    }
    ang.x = -ang.x;
    ang.y = -ang.y;
    RotMatrix(rot, ang);
    PSMTXInverse(rot, inv);
    PSMTXConcat(m, inv, rot);
    w.x = rot[0][0];
    w.y = rot[0][1];
    w.z = rot[0][2];
    ang.z = Vu0Atan2f(w.y, w.x);
}

INCLUDE_ASM(VecRadLimit__FPf);

/* The angle between two vectors. */
f32 VecAngle(const Vec& a, const Vec& b)
{
    f32 c = PSVECDotProduct(&a, &b) / (PSVECMag(&a) * PSVECMag(&b));

    return acosf(c < -1.0f ? -1.0f : (c > 1.0f ? 1.0f : c));
}

f32 VecElevation(const Vec& v)
{
    return Vu0Atan2f(v.y, SQRTF(v.x * v.x + v.z * v.z));
}

/* Rotation around an axis through a point. */
void MtxRotAxisPosRad(Mtx m, const Vec& axis, const Vec& pos, f32 rad)
{
    Vec turned, d;
    Mtx back, rot, to, id, tmp;

    PSMTXIdentity(id);
    PSMTXRotAxisRad(m, &axis, rad);
    PSMTXMultVecSR(m, &pos, &turned);
    PSVECSubtract(&pos, &turned, &d);
    m[3][0] += d.x;
    m[3][1] += d.y;
    m[3][2] += d.z;
    PSMTXTrans(back, -pos.x, -pos.y, -pos.z);
    PSMTXRotAxisRad(rot, &axis, rad);
    PSMTXTrans(to, pos.x, pos.y, pos.z);
    PSMTXConcat(rot, back, m);
    PSMTXConcat(to, m, m);
}

/* d = a * s + b * t */
void VecLinearCombination(const Vec& a, f32 s, const Vec& b, f32 t, Vec& d)
{
    Vec v, w;

    PSVECScale(&a, &v, s);
    PSVECScale(&b, &w, t);
    PSVECAdd(&v, &w, &d);
}

/* The direction that divides the angle between a and b in the ratio s : t. */
void VecInternalDivisionAngle(const Vec& a, f32 s, const Vec& b, f32 t, Vec& d)
{
    f32 ang = VecAngle(a, b);

    if (ang == 0.0f) {
        VECNormalize(&a, &d)
    } else if (ang != PI) {
        Mtx m;
        Vec axis;

        PSVECCrossProduct(&a, &b, &axis);
        PSMTXRotAxisRad(m, &axis, s / (t + s) * ang);
        PSMTXMultVecSR(m, &a, &d);
        VECNormalize(&d, &d)
    }
}

/* v = a * s + b * t for a v in the plane of a and b. */
void VecLinearDecomposition(const Vec& v, const Vec& a, const Vec& b, f32* s, f32* t)
{
    Vec n, h, ab, p;
    f32 len, r, k;

    len = PSVECMag(&v);
    PSVECCrossProduct(&a, &b, &n);
    PSVECCrossProduct(&v, &n, &h);
    PSVECSubtract(&b, &a, &ab);
    PSVECSubtract(&v, &a, &p);
    r = PSVECDotProduct(&h, &p) / PSVECDotProduct(&h, &ab);
    k = 1.0f - r;
    PSVECScale(&ab, &p, r);
    PSVECAdd(&a, &p, &p);
    len = len / PSVECMag(&p);
    *s = len * k;
    *t = len * r;
}

void ScaleMatrix(Mtx m, const Vec& scale)
{
    asm("lqc2 vf28, 0(%0)\n"
        "lqc2 vf29, 0x10(%0)\n"
        "lqc2 vf30, 0x20(%0)\n"
        "lqc2 vf31, 0(%1)\n"
        "vmulx.xyz vf28, vf28, vf31x\n"
        "vmuly.xyz vf29, vf29, vf31y\n"
        "vmulz.xyz vf30, vf30, vf31z\n"
        "sqc2 vf28, 0(%0)\n"
        "sqc2 vf29, 0x10(%0)\n"
        "sqc2 vf30, 0x20(%0)"
        : : "r"(m), "r"(&scale) : "memory");
}

/* Rotation around the x axis, then y, then z. */
void RotMatrix(Mtx m, const Vec& ang)
{
    f32 sx, cx, sy, cy, sz, cz;
    f32 sc, ss, cs, cc;

    if (ang.x == 0.0f) {
        sx = 0.0f;
        cx = 1.0f;
    } else {
        sx = Vu0Sinf(ang.x);
        cx = Vu0Cosf(ang.x);
    }
    if (ang.y == 0.0f) {
        sy = 0.0f;
        cy = 1.0f;
    } else {
        sy = Vu0Sinf(ang.y);
        cy = Vu0Cosf(ang.y);
    }
    if (ang.z == 0.0f) {
        sz = 0.0f;
        cz = 1.0f;
    } else {
        sz = Vu0Sinf(ang.z);
        cz = Vu0Cosf(ang.z);
    }
    SetLastRow(m);
    sc = sz * cx;
    ss = sz * sx;
    cs = cz * sx;
    cc = cz * cx;
    m[2][3] = 0.0f;
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[0][0] = cz * cy;
    m[0][1] = sz * cy;
    m[0][2] = -sy;
    m[1][0] = cs * sy - sc;
    m[1][1] = cc + ss * sy;
    m[1][2] = cy * sx;
    m[2][0] = cc * sy + ss;
    m[2][1] = sc * sy - cs;
    m[2][2] = cy * cx;
}

void low_RotMatrix(Mtx m, const Vec& ang)
{
    f32 sx, cx, sy, cy, sz, cz;
    f32 sc, ss, cs, cc;

    if (ang.x == 0.0f) {
        sx = 0.0f;
        cx = 1.0f;
    } else {
        sx = Vu0Sinf(ang.x);
        cx = Vu0Cosf(ang.x);
    }
    if (ang.y == 0.0f) {
        sy = 0.0f;
        cy = 1.0f;
    } else {
        sy = Vu0Sinf(ang.y);
        cy = Vu0Cosf(ang.y);
    }
    if (ang.z == 0.0f) {
        sz = 0.0f;
        cz = 1.0f;
    } else {
        sz = Vu0Sinf(ang.z);
        cz = Vu0Cosf(ang.z);
    }
    sc = sz * cx;
    ss = sz * sx;
    cs = cz * sx;
    cc = cz * cx;
    SetLastRow(m);
    m[2][3] = 0.0f;
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[0][0] = cz * cy;
    m[0][1] = sz * cy;
    m[0][2] = -sy;
    m[1][0] = cs * sy - sc;
    m[1][1] = cc + ss * sy;
    m[1][2] = cy * sx;
    m[2][0] = cc * sy + ss;
    m[2][1] = sc * sy - cs;
    m[2][2] = cy * cx;
}

/* Rotation around the z axis, then x, then y. */
void RotMatrixZXY(Mtx m, const Vec& ang)
{
    Mtx t;

    PSMTXRotRad(m, 'y', ang.y);
    PSMTXRotRad(t, 'x', ang.x);
    PSMTXConcat(m, t, m);
    PSMTXRotRad(t, 'z', ang.z);
    PSMTXConcat(m, t, m);
}

/* A cubic from p[0] to p[1] with the slopes q[0] and q[1]. */
f32 hermite(f32* p, f32* q, f32 t)
{
    f32 t2 = t * t;
    f32 t3 = t * t2;
    f32 h1 = -(2.0f * t3) + 3.0f * t2;
    f32 h0 = -h1 + 1.0f;
    f32 h3 = t3 - t2;
    f32 h2 = h3 - t2 + t;

    return p[0] * h0 + p[1] * h1 + q[0] * h2 + q[1] * h3;
}

/* The weights of the n control points of a B-spline at t. The knots come from the times of the
   points, or lie one apart. */
int de_Boor_Cox(int n, f32* time, f32 t, int degree, f32* weight)
{
    f32 b[68][4];
    f32 knot[68];
    int k = degree + 1;
    int i, j;

    for (i = 0; i < n + k; i++) {
        for (j = 0; j < k; j++) {
            b[i][j] = 0.0f;
        }
    }
    if (time != NULL) {
        for (i = 0; i < k; i++) {
            knot[i] = time[0];
        }
        for (i = k; i < n; i++) {
            knot[i] = (time[i - k] + time[i]) * 0.5f;
        }
        for (i = n; i < n + k; i++) {
            knot[i] = time[n - 1];
        }
    } else {
        for (i = 0; i < k; i++) {
            knot[i] = 0.0f;
        }
        for (i = k; i < n; i++) {
            knot[i] = (i - k) + k * 0.5f;
        }
        for (i = n; i < n + k; i++) {
            knot[i] = n - 1;
        }
    }
    for (i = 0; i < n; i++) {
        if (knot[i] <= t && t < knot[i + 1]) {
            b[i][0] = 1.0f;
        }
    }
    if (knot[n + k - 2] <= t && t <= knot[n + k - 1] + 0.00001f) {
        b[n - 1][0] = 1.0f;
    }
    for (j = 1; j < k; j++) {
        for (i = 0; i < n; i++) {
            b[i][j] = 0.0f;
            if (knot[i + 1] != knot[i + j + 1]) {
                b[i][j] += (knot[i + j + 1] - t) * b[i + 1][j - 1] / (knot[i + j + 1] - knot[i + 1]);
            }
            if (knot[i] != knot[i + j]) {
                b[i][j] += (t - knot[i]) * b[i][j - 1] / (knot[i + j] - knot[i]);
            }
        }
    }
    for (i = 0; i < n; i++) {
        weight[i] = b[i][k - 1];
    }
    return 1;
}

/* Takes the n x n matrix a apart into a lower and an upper triangle, in place; row[] is the order of
   the rows. Returns the determinant. */
INCLUDE_ASM(MtxNNLUDecomposition__FiPfPi);

/* Returns the determinant, 0 if there is no inverse matrix. */
f32 MtxNNInverse(int n, f32* a, f32* inv)
{
    int i, j, k;
    int r;
    int* row;
    f32* lu;
    f32 det, v;

    row = (int*)mem_alloc(n * sizeof(int), NULL, 0, true, 13, 16);
    if (row == NULL) {
        return 0.0f;
    }
    lu = (f32*)mem_alloc(n * n * sizeof(f32), NULL, 0, true, 13, 16);
    if (lu == NULL) {
        Mem_free(row);
        return 0.0f;
    }
    memcpy(lu, a, n * n * sizeof(f32));
    det = MtxNNLUDecomposition(n, lu, row);
    if (det != 0.0f) {
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                r = row[j];
                v = 0.0f;
                if (r == i) {
                    v = 1.0f;
                }
                for (k = 0; k < j; k++) {
                    v -= lu[r * n + k] * inv[k * n + i];
                }
                inv[j * n + i] = v;
            }
            for (j = n - 1; j >= 0; j--) {
                r = row[j];
                v = inv[j * n + i];
                for (k = j + 1; k < n; k++) {
                    v -= lu[r * n + k] * inv[k * n + i];
                }
                inv[j * n + i] = v / lu[r * n + j];
            }
        }
    }
    Mem_free(lu);
    Mem_free(row);
    return det;
}

/* dst = a * src for a matrix of n rows and m columns. */
void MtxNNMultVecSR(int n, int m, f32* a, f32* src, f32* dst)
{
    int i, j;

    for (i = 0; i < n; i++) {
        dst[i] = 0.0f;
        for (j = 0; j < m; j++) {
            dst[i] += a[m * i + j] * src[j];
        }
    }
}

INCLUDE_ASM(SQRTF__Ff);

INCLUDE_ASM(SINF__Ff);

INCLUDE_ASM(COSF__Ff);
