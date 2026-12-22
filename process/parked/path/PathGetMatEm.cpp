/* PathGetMatEm: parked at 80%, class flow; everything outside the loop over the two points (tangents) is as it should be.
   Seen in the asm, not yet in the source:
   - the loop over i has i + 1 calculated at its head and copied to i at its end;
   - the loop over j is not turned to count down: it ends when the pointer to the point before (n - 1) reaches its end;
   - the index of the point before is n - 1 times 40, of the one behind n times 40 plus 40 (array access through
     path->point gives both), all counted from a pointer that is made at the top of the function (top);
   - the stretch from "rate" on fits with "p - dir" written out and tan0 / tan1 as Vec; the last loop takes prev from a register.
   Tried: 60 forms of the two neighbours (index, pointer, in front of or in the loop), i++ early, next = i + 1, switch,
   ternary, tangents as float[2][4]. Best: i++ early with pointers to both neighbours (81%).
   Next idea: the tangent of one point is an inline function with path and the point as parameters.
   The two switches are path_use_tangent (0x325770) and path_use_curve (0x325774), both 1. */
inline void setMatrix(Mtx m, const Vec& x, const Vec& y, const Vec& z, const Vec& pos)
{
    f32 m00 = x.x;
    f32 m01 = x.y;
    f32 m02 = x.z;
    f32 m10 = y.x;
    f32 m11 = y.y;
    f32 m12 = y.z;
    f32 m20 = z.x;
    f32 m21 = z.y;
    f32 m22 = z.z;
    f32 m30 = pos.x;
    f32 m31 = pos.y;
    f32 m32 = pos.z;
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
    int i, j;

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

    PATH_POINT* prev = p - dir;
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
    VECNormalize(&d, &front);
    PSVECScale(&d, &d, rate);
    PSVECAdd(&a_world, &d, &pos);

    for (i = 0; i < 2; i++) {
        PATH_POINT* q = prev;
        if (i != 0) {
            q = p;
        }
        int n = q - top;
        for (j = 0; j < 3; j++) {
            f32 v;
            if (n == 0) {
                v = top[n + 1].pos[j] - q->pos[j];
            } else if (path->num - 1 == n) {
                v = q->pos[j] - top[n - 1].pos[j];
            } else {
                v = (top[n + 1].pos[j] - top[n - 1].pos[j]) * 0.5f;
            }
            if (i == 0) {
                (&tan0.x)[j] = v;
            } else {
                (&tan1.x)[j] = v;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        _HERMITE_1_POINT from, to;
        from.time = 0.0f;
        from.value = (p - dir)->pos[i];
        from.out_tan = from.in_tan = (&tan0.x)[i];
        to.time = 1.0f;
        to.value = p->pos[i];
        to.out_tan = to.in_tan = (&tan1.x)[i];
        Hermite_1(&from, &to, rate, &(&curve_pos.x)[i]);
        Hermite_1_dt(&from, &to, rate, &(&curve_dir.x)[i]);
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

