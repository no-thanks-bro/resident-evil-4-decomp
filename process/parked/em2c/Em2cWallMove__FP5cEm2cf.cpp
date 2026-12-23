/* Best: 93.0%, flow: 442 of 442 instructions, frame 0x10 too large, s5 too many.
   Next: only the test of the last hitCheck (bnez over a b) and the address of em->pos behind it differ; try another form of that last return. */
bool Em2cWallMove(cEm2c* em, float rate)
{
    EM2C_WORK* wk = &em->wk;
    Mtx mat;
    Vec norm;
    Vec norm0;
    Vec norm1;
    Vec norm2;
    Vec norm3;
    Vec hit;
    Vec from;
    Vec to;
    Vec up;
    Vec axis;
    float dot;
    float rad;

    PSMTXCopy(em->field_0x10, mat);
    TransMatrix(mat, em->pos);
    from.x = 0.0f;
    from.y = 700.0f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = -500.0f;
    to.z = 1200.0f;
    PSMTXMultVec(mat, &from, &from);
    PSMTXMultVec(mat, &to, &to);
    norm0.x = 0.0f;
    norm0.y = 0.0f;
    norm0.z = 0.0f;
    if (SatMgr.hitCheck(from, to, NULL, &norm, 0, 0x383830)) {
        norm0 = norm;
    }
    from.x = 0.0f;
    from.y = 700.0f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = -500.0f;
    to.z = -1200.0f;
    PSMTXMultVec(mat, &from, &from);
    PSMTXMultVec(mat, &to, &to);
    norm1.x = 0.0f;
    norm1.y = 0.0f;
    norm1.z = 0.0f;
    if (SatMgr.hitCheck(from, to, NULL, &norm, 0, 0x383830)) {
        norm1 = norm;
    }
    from.x = 0.0f;
    from.y = 700.0f;
    from.z = 0.0f;
    to.x = -1200.0f;
    to.y = -500.0f;
    to.z = 0.0f;
    PSMTXMultVec(mat, &from, &from);
    PSMTXMultVec(mat, &to, &to);
    norm2.x = 0.0f;
    norm2.y = 0.0f;
    norm2.z = 0.0f;
    if (SatMgr.hitCheck(from, to, NULL, &norm, 0, 0x383830)) {
        norm2 = norm;
    }
    from.x = 0.0f;
    from.y = 700.0f;
    from.z = 0.0f;
    to.x = 1200.0f;
    to.y = -500.0f;
    to.z = 0.0f;
    PSMTXMultVec(mat, &from, &from);
    PSMTXMultVec(mat, &to, &to);
    norm3.x = 0.0f;
    norm3.y = 0.0f;
    norm3.z = 0.0f;
    if (SatMgr.hitCheck(from, to, NULL, &norm, 0, 0x383830)) {
        norm3 = norm;
    }
    PSVECAdd(&norm0, &norm1, &axis);
    PSVECAdd(&norm2, &axis, &axis);
    PSVECAdd(&norm3, &axis, &axis);
    if (axis.x == 0.0f && axis.y == 0.0f && axis.z == 0.0f) {
        axis.y = 1.0f;
    }
    VECNormalize(&axis, &wk->field_0x6a0);
    em->motion.state |= 0x40000000;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    PSMTXMultVecSR(em->field_0x10, &up, &up);
    VECNormalize(&up, &up);
    dot = PSVECDotProduct(&up, &wk->field_0x6a0);
    if (dot == -1.0f || dot == 1.0f) {
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
    } else {
        PSVECCrossProduct(&up, &wk->field_0x6a0, &axis);
    }
    rad = acosf(dot);
    if (rad > 0.001f) {
        PSMTXRotAxisRad(mat, &axis, rad * rate);
        PSMTXConcat(mat, em->field_0x10, em->field_0x10);
    }
    TransMatrix(em->field_0x10, em->pos);
    from.x = 0.0f;
    from.y = 600.0f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = -600.0f;
    to.z = 0.0f;
    PSMTXMultVec(em->field_0x10, &from, &from);
    PSMTXMultVec(em->field_0x10, &to, &to);
    if (!SatMgr.hitCheck(from, to, &hit, &norm, 0, 0x383830)) {
        return false;
    }
    em->pos = hit;
    rad = acosf(PSVECDotProduct(&norm, &wk->field_0x6a0));
    axis.x = 0.0f;
    axis.y = Vu0Sinf(rad) * 700.0f;
    axis.z = 0.0f;
    PSMTXMultVecSR(em->field_0x10, &axis, &axis);
    PSVECAdd(&em->pos, &axis, &em->pos);
    TransMatrix(em->field_0x10, em->pos);
    return true;
}
