/* isInQuad__FP6tagVecP8CUT_AREA: best 98.53%, regs at 2 places.
   only the order of `(no + (num - 1)) % num`: the game has `v1 - 1` first, then `a0 + v0`. */

/* A point of the file as a vector */
#define TO_VEC(p) ((Vec){ (p).x, (p).y, (p).z, 1.0f })

/* On the inner side of all four edges */
static int isInQuad(Vec* pos, CUT_AREA* area)
{
    Vec e1;
    Vec e2;
    Vec d;
    Vec c1;
    Vec c2;
    f32 y = pos->y + 100.0f;

    if (y < area->bottom) {
        return 0;
    }
    if (y >= area->bottom + area->height) {
        return 0;
    }
    for (int i = 0; i < 2; i++) {
        int no = (i * 2 + 1) % area->point_num;
        Vec p0 = TO_VEC(area->point[no]);
        Vec p1 = TO_VEC(area->point[(no + (area->point_num - 1)) % area->point_num]);
        Vec p2 = TO_VEC(area->point[(no + 1) % area->point_num]);

        PSVECSubtract(pos, &p0, &d);
        PSVECSubtract(&p1, &p0, &e1);
        PSVECSubtract(&p2, &p0, &e2);
        PSVECCrossProduct(&e1, &d, &c1);
        PSVECCrossProduct(&e2, &d, &c2);
        if (c1.y > 0.0f || c2.y < 0.0f) {
            return 0;
        }
    }
    return 1;
}
