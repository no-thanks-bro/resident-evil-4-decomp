/* rotate__FP7cEmItem: 97.48%: only the constant 1 / PI of LIMIT_ANGLE lies in $f4, in the game in $f5 (4 places).
   Without effect: one variable for all angles, LIMIT_ANGLE(x += y), a variable for the result. Worse: `if` for `switch`, speed + angle. */
/* Turns the first part: 1 = it swings, 2 = it keeps its own direction. */
static void rotate(cEmItem* em)
{
    EM_ITEM_WORK* wk = &em->wk;
    cParts* parts;
    Mtx mat;

    switch (wk->rot_type) {
    case 1:
        parts = em->getPartsPtr(0);
        PSMTXRotRad(mat, 'x', SINF(wk->rot_x) * wk->max_x);
        PSMTXConcat(mat, parts->field_0x10, parts->field_0x10);
        TransMatrix(parts->field_0x10, parts->world);
        PSMTXRotRad(mat, 'z', SINF(wk->rot_z) * wk->max_z);
        PSMTXConcat(mat, parts->field_0x10, parts->field_0x10);
        TransMatrix(parts->field_0x10, parts->world);
        PSMTXRotRad(mat, 'y', SINF(wk->rot_y) * wk->max_y);
        PSMTXConcat(parts->field_0x10, mat, parts->field_0x10);
        TransMatrix(parts->field_0x10, parts->world);
        wk->rot_x += wk->speed_x;
        wk->rot_x = LIMIT_ANGLE(wk->rot_x);
        wk->rot_y += wk->speed_y;
        wk->rot_y = LIMIT_ANGLE(wk->rot_y);
        wk->rot_z += wk->speed_z;
        wk->rot_z = LIMIT_ANGLE(wk->rot_z);
        break;
    case 2:
        parts = em->getPartsPtr(0);
        RotMatrix(parts->field_0x10, em->ang);
        TransMatrix(parts->field_0x10, parts->world);
        break;
    }
}
