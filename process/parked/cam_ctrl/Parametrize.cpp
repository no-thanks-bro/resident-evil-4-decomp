/* Parametrize__FP12_CAMERA_DATAP13_CAM_B_SPLINE: best 98.18%, 2 instructions too many.
   an lw and an lq too many. */

/* A curve through the points of the data: solves for the points that a B-spline needs. */
void Parametrize(_CAMERA_DATA* data, _CAM_B_SPLINE* spline)
{
    int i;

    spline->num = data->num;
    if (data->num < 2) {
        return;
    }
    f32* mtx = (f32*)mem_alloc(sizeof(f32) * spline->num * spline->num, NULL, 0, true, 13, 16);
    f32* inv = (f32*)mem_alloc(sizeof(f32) * spline->num * spline->num, NULL, 0, true, 13, 16);
    f32* pos_x = (f32*)mem_alloc(sizeof(f32) * spline->num, NULL, 0, true, 13, 16);
    f32* pos_y = (f32*)mem_alloc(sizeof(f32) * spline->num, NULL, 0, true, 13, 16);
    f32* pos_z = (f32*)mem_alloc(sizeof(f32) * spline->num, NULL, 0, true, 13, 16);
    f32* target_x = (f32*)mem_alloc(sizeof(f32) * spline->num, NULL, 0, true, 13, 16);
    f32* target_y = (f32*)mem_alloc(sizeof(f32) * spline->num, NULL, 0, true, 13, 16);
    f32* target_z = (f32*)mem_alloc(sizeof(f32) * spline->num, NULL, 0, true, 13, 16);
    f32* roll = (f32*)mem_alloc(sizeof(f32) * spline->num, NULL, 0, true, 13, 16);
    f32* fovy = (f32*)mem_alloc(sizeof(f32) * spline->num, NULL, 0, true, 13, 16);

    spline->order = 2;
    if (spline->num - 1 < 2) {
        spline->order = spline->num - 1;
    }
    for (i = 0; i < spline->num; i++) {
        pos_x[i] = data->pos[i].x;
        pos_y[i] = data->pos[i].y;
        pos_z[i] = data->pos[i].z;
        target_x[i] = data->target[i].x;
        target_y[i] = data->target[i].y;
        target_z[i] = data->target[i].z;
        roll[i] = data->roll[i];
        fovy[i] = data->fovy[i];
    }
    for (i = 0; i < spline->num; i++) {
        de_Boor_Cox(spline->num, NULL, i, spline->order, &mtx[i * spline->num]);
    }
    MtxNNInverse(spline->num, mtx, inv);
    MtxNNMultVecSR(spline->num, spline->num, inv, pos_x, spline->pos_x);
    MtxNNMultVecSR(spline->num, spline->num, inv, pos_y, spline->pos_y);
    MtxNNMultVecSR(spline->num, spline->num, inv, pos_z, spline->pos_z);
    MtxNNMultVecSR(spline->num, spline->num, inv, target_x, spline->target_x);
    MtxNNMultVecSR(spline->num, spline->num, inv, target_y, spline->target_y);
    MtxNNMultVecSR(spline->num, spline->num, inv, target_z, spline->target_z);
    MtxNNMultVecSR(spline->num, spline->num, inv, roll, spline->roll);
    MtxNNMultVecSR(spline->num, spline->num, inv, fovy, spline->fovy);
    Mem_free(mtx);
    Mem_free(inv);
    Mem_free(pos_x);
    Mem_free(pos_y);
    Mem_free(pos_z);
    Mem_free(target_x);
    Mem_free(target_y);
    Mem_free(target_z);
    Mem_free(roll);
    Mem_free(fovy);
}
