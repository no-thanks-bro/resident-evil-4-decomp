/* MotionHokan: 97.50% [regs], 480 of 480 instructions: only `rest` (f26) and old_z (f27) are the other way round (12 rows).
   Why: the allocator takes the higher priority first, log2(uses) * uses / length: rest 3*13/305 = 0.12787, old_z 3*8/188 = 0.12766.
   One instruction more in the loop outside the life of old_z (in front of PSVECMag(&z) or behind the sums), or one less inside
   it, turns them round; it must be one that `combine` removes again, so that the code stays the same.
   Seen: `bool all = (model->motion.flag & 0x2000) != 0; if (!all)` has the right registers and one `srl` too many (99.38%).
   Tried without effect: 6 forms of the size test, parent as a variable, nested tests, flags through an inline, all sums turned round.
   isScaleModel becomes static when this function is C++. sca_same = main:0x325378, sca_inverse = main:0x32537C (.data). */
extern f32 sca_same;    /* 2e-05 */
extern f32 sca_inverse; /* 0.1 */

inline bool isSameSize(f32 x)
{
    bool ret = false;
    f32 limit = sca_same;
    if (ABSF(1.0f - x) < limit) {
        ret = true;
    }
    return ret;
}

inline bool isInverseSize(f32 x)
{
    bool ret = false;
    f32 limit = sca_inverse;
    if (ABSF(1.0f - x) < limit) {
        ret = true;
    }
    return ret;
}

/* Goes over from the pose before into the motion, for as many frames as were given. */
void MotionHokan(cModel* model, MOTION_INFO* info)
{
    Vec pos;
    Quaternion old_quat;
    Quaternion now_quat;
    Quaternion quat;
    Mtx old_rot;
    Mtx now_rot;
    Vec x;
    Vec y;
    Vec z;
    bool is_scale = isScaleModel(model);

    info->hokan_count--;
    f32 rate = info->field_0xde - info->hokan_count;
    rate /= info->field_0xde;
    f32 rest = 1.0f - rate;
    for (cParts* p = model->parts; p; p = p->next_parts) {
        if (!(model->motion.flag & 0x2000)) {
            if (!(p->field_0x114 & 0x10000000)) {
                continue;
            }
            p->field_0x114 &= ~0x10000000;
        } else {
            if (!(p->field_0x114 & 0x80000000)) {
                continue;
            }
        }
        pos.x = p->old_mtx[3][0] * rest + p->field_0x50[3][0] * rate;
        pos.y = p->old_mtx[3][1] * rest + p->field_0x50[3][1] * rate;
        pos.z = p->old_mtx[3][2] * rest + p->field_0x50[3][2] * rate;

        x.x = p->old_mtx[0][0];
        x.y = p->old_mtx[0][1];
        x.z = p->old_mtx[0][2];
        y.x = p->old_mtx[1][0];
        y.y = p->old_mtx[1][1];
        y.z = p->old_mtx[1][2];
        z.x = p->old_mtx[2][0];
        z.y = p->old_mtx[2][1];
        z.z = p->old_mtx[2][2];
        f32 old_x = PSVECMag(&x);
        f32 old_y = PSVECMag(&y);
        f32 old_z = PSVECMag(&z);
        if (old_x != 0.0f) {
            PSVECScale(&x, &x, 1.0f / old_x);
        }
        if (old_y != 0.0f) {
            PSVECScale(&y, &y, 1.0f / old_y);
        }
        if (old_z != 0.0f) {
            PSVECScale(&z, &z, 1.0f / old_z);
        }
        old_rot[0][0] = x.x;
        old_rot[0][1] = x.y;
        old_rot[0][2] = x.z;
        old_rot[1][0] = y.x;
        old_rot[1][1] = y.y;
        old_rot[1][2] = y.z;
        old_rot[2][0] = z.x;
        old_rot[2][1] = z.y;
        old_rot[2][2] = z.z;

        x.x = p->field_0x50[0][0];
        x.y = p->field_0x50[0][1];
        x.z = p->field_0x50[0][2];
        y.x = p->field_0x50[1][0];
        y.y = p->field_0x50[1][1];
        y.z = p->field_0x50[1][2];
        z.x = p->field_0x50[2][0];
        z.y = p->field_0x50[2][1];
        z.z = p->field_0x50[2][2];
        f32 now_x = PSVECMag(&x);
        f32 now_y = PSVECMag(&y);
        f32 now_z = PSVECMag(&z);
        if (now_x != 0.0f) {
            PSVECScale(&x, &x, 1.0f / now_x);
        }
        if (now_y != 0.0f) {
            PSVECScale(&y, &y, 1.0f / now_y);
        }
        if (now_z != 0.0f) {
            PSVECScale(&z, &z, 1.0f / now_z);
        }
        now_rot[0][0] = x.x;
        now_rot[0][1] = x.y;
        now_rot[0][2] = x.z;
        now_rot[1][0] = y.x;
        now_rot[1][1] = y.y;
        now_rot[1][2] = y.z;
        now_rot[2][0] = z.x;
        now_rot[2][1] = z.y;
        now_rot[2][2] = z.z;

        C_QUATMtx(&old_quat, old_rot);
        C_QUATMtx(&now_quat, now_rot);
        C_QUATSlerp(&old_quat, &now_quat, &quat, rate);
        PSMTXQuat(p->field_0x50, &quat);

        /* a part that takes the size of its parent back */
        if (is_scale) {
            if (!(isSameSize(p->sca.x) && isSameSize(p->sca.y) && isSameSize(p->sca.z))) {
                cCoord* parent = p->parent;
                if (isInverseSize(parent->field_0xf0.x * p->sca.x) &&
                    isInverseSize(parent->field_0xf0.y * p->sca.y) &&
                    isInverseSize(parent->field_0xf0.z * p->sca.z)) {
                    p->field_0x114 |= 0x20000;
                }
            }
        } else {
            p->field_0x114 &= ~0x20000;
        }

        f32 sca_x;
        f32 sca_y;
        f32 sca_z;
        if (p->field_0x114 & 0x20000) {
            sca_x = 1.0f / p->parent->sca.x;
            sca_y = 1.0f / p->parent->sca.y;
            sca_z = 1.0f / p->parent->sca.z;
        } else if (info->state & 0x80000) {
            sca_x = now_x;
            sca_y = now_y;
            sca_z = now_z;
        } else {
            sca_x = old_x * rest + now_x * rate;
            sca_y = old_y * rest + now_y * rate;
            sca_z = old_z * rest + now_z * rate;
        }
        p->field_0x114 &= ~0x20000;
        p->field_0x50[0][0] *= sca_x;
        p->field_0x50[0][1] *= sca_x;
        p->field_0x50[0][2] *= sca_x;
        p->field_0x50[1][0] *= sca_y;
        p->field_0x50[1][1] *= sca_y;
        p->field_0x50[1][2] *= sca_y;
        p->field_0x50[2][0] *= sca_z;
        p->field_0x50[2][1] *= sca_z;
        p->field_0x50[2][2] *= sca_z;
        p->field_0xf0 = p->sca;
        p->sca.x = sca_x;
        p->sca.y = sca_y;
        p->sca.z = sca_z;
        TransMatrix(p->field_0x50, pos);
        PSMTXCopy(p->field_0x50, p->old_mtx);
    }
}




