/* cameraHitCheck__FP6tagVecT0G6tagVecT2: best 69.57%, flow.
   the parts are right; look at `first`, at isInCylinder and at how the two places are handed on by value (`lq`/`sq`). */

extern f32 sub_near;      /* the partner in the way of the camera: from how near, and how large he counts */
extern f32 sub_size;
extern f32 sub_size_down;
extern f32 sub_height;

static inline f32 distanceXZ(Vec a, Vec b)
{
    a.y = 0.0f;
    b.y = 0.0f;
    return PSVECDistance(&a, &b);
}

static inline int isInCylinder(const Vec& pos, const Vec& bottom, f32 r, f32 height)
{
    int ret = 0;

    if (bottom.y <= pos.y && pos.y <= bottom.y + height && distanceXZ(pos, bottom) <= r) {
        ret = 1;
    }
    return ret;
}

/* The first thing in the way of the camera; the partner (id 3) counts too. */
int cameraHitCheck(tagVec* hit, tagVec* normal, tagVec from, tagVec to)
{
    int ret = 0;
    Vec em_pos;
    Vec obj_pos;
    Vec sat_pos;
    Vec em_normal;
    Vec obj_normal;
    Vec sat_normal;
    int em = EmHitCheck(&em_pos, &em_normal, &from, &to, 1);
    int obj = ObjHitCheck(&obj_pos, &obj_normal, &from, &to, 1);
    int sat = SatMgr.hitCheck(from, to, &sat_pos, &sat_normal, 0x8000, 0x1C2810);

    if (em | obj | sat) {
        f32 min = 0.0f;
        f32 dist;
        int first = 1;

        if (em) {
            min = PSVECDistance(&from, &em_pos);
            *hit = em_pos;
            *normal = em_normal;
            first = 0;
        }
        if (obj) {
            dist = PSVECDistance(&from, &obj_pos);
            if (first || dist < min) {
                min = dist;
                *hit = obj_pos;
                *normal = obj_normal;
                first = 0;
            }
        }
        if (sat) {
            dist = PSVECDistance(&from, &sat_pos);
            if (first || dist < min) {
                *hit = sat_pos;
                *normal = sat_normal;
            }
        }
        ret = 1;
    }
    if (pSUB && pSUB->id == 3) {
        Vec end;
        Vec sub_hit;
        Vec sub_normal;
        cAtariInfo info;
        cAtariInfo* at = &info;
        cCoord* parts;

        info = pSUB->atari_info;
        if (at->field_0x1c) {
            parts = pSUB->getPartsPtr(at->field_0x1c - 1);
        } else {
            parts = pSUB;
        }
        if (parts) {
            Vec bottom;

            at->field_0x00.y -= 1000.0f;
            at->field_0x18 += 1000.0f;
            PSMTXMultVec(parts->field_0x10, &at->field_0x00, &bottom);
            f32 r = at->field_0x10 * sub_near;
            if (ret) {
                end = *hit;
            } else {
                end = to;
            }
            if (isInCylinder(end, bottom, r, at->field_0x18) == 1) {
                if (STA_CK(STATUS_FLAG_52)) {
                    at->field_0x10 *= sub_size_down;
                } else {
                    at->field_0x10 *= sub_size;
                }
                if (ObaLineHitChk(pSUB, &info, from, end, sub_hit, sub_normal)) {
                    if (!STA_CK(STATUS_FLAG_52)) {
                        sub_hit.y += sub_height;
                    }
                    *hit = sub_hit;
                    ret = 1;
                }
            }
        }
    }
    return ret;
}
