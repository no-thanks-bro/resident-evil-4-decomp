/* searchRail__FP13_CAM_B_SPLINEP12_CAMERA_DATAP6tagVecUi: best 75.55%.
   274 instructions, the game 258: probably the three loads of data->target that the game does once in each round. */

/* The place on the rail that is nearest to aim: between two points, or one of the points itself */
void searchRail(_CAM_B_SPLINE* spline, _CAMERA_DATA* data, tagVec* aim, u32)
{
    f32 min = 1.0e10f;
    int found = 0;
    int i;

    for (i = 0; i < data->num - 1; i++) {
        Vec dir;
        Vec v;
        Vec p1 = { data->target[i + 1].x, data->target[i + 1].y, data->target[i + 1].z, 1.0f };
        Vec p0 = { data->target[i].x, data->target[i].y, data->target[i].z, 1.0f };

        PSVECSubtract(&p1, &p0, &dir);
        dir.y = 0.0f;
        PSVECSubtract(aim, &p0, &v);
        v.y = 0.0f;
        f32 t0 = PSVECDotProduct(&dir, &v) / PSVECMag(&dir);
        PSVECSubtract(aim, &p1, &v);
        v.y = 0.0f;
        f32 t1 = PSVECDotProduct(&dir, &v) / PSVECMag(&dir);
        if (t0 * t1 < 0.0f) {
            dir.y = data->target[i + 1].y - data->target[i].y;
            PSVECScale(&dir, &v, t0 / PSVECMag(&dir));
            PSVECAdd(&v, &p0, &v);
            f32 dist = PSVECDistance(aim, &v);
            if (dist < min) {
                min = dist;
                spline->t = i + t0 / PSVECMag(&dir);
                spline->no = i;
                found = 1;
            }
        }
    }
    if (found) {
        int no = 0;
        f32 point_min = 1.0e10f;

        for (i = 0; i < data->num; i++) {
            Vec d;
            Vec p = { data->target[i].x, data->target[i].y, data->target[i].z, 1.0f };

            PSVECSubtract(aim, &p, &d);
            f32 dist = PSVECMag(&d);
            if (dist < point_min) {
                point_min = dist;
                no = i;
            }
        }
        if (point_min < min) {
            spline->t = no;
            spline->no = no;
        }
    } else {
        f32 point_min = 1.0e10f;

        for (i = 0; i < data->num; i++) {
            Vec d;
            Vec p = { data->target[i].x, data->target[i].y, data->target[i].z, 1.0f };

            PSVECSubtract(aim, &p, &d);
            f32 dist = PSVECMag(&d);
            if (dist < point_min) {
                point_min = dist;
                spline->t = i;
                spline->no = i;
            }
        }
    }
}
