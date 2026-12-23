/* move__11ItemExamine, 0x209240. Best 99.36% as it stands here (466 of 466 instructions).
   Left: only the limit of the angle (Key.stick_y): the game has `mov.s f12, f2; sub.s f12, f12, f3; swc1 f2` (rad = limit; rad -= g_rad_x; g_rad_x =
   limit), and loads g_rad_x before the limit. `rad = limit; rad -= g_rad_x;` written plainly is joined to one `sub.s` and the blocks change (95.9%).
   When it is in: `static` again for dummyTrans in src/examine.cpp.
   Tried: a variable for the limit, one body for both limits, goto, inline with `float&`, min and max in other order.
   Seen in a third session, 20 more forms: the blocks are right with `float lim;` and `if (rad + g_rad_x >= (lim = -examine_rad_max)) { rad = lim;
   rad -= g_rad_x; g_rad_x = lim; }` in both arms (98.5%): then only `mov.s f12, f2; sub.s f12, f12, f3` is joined to one `sub.s f12, f2, f3`.
   Both arms are written out in the game (the address and g_rad_x are used again without a new load), so no `goto`. Needed: what keeps
   the compiler from putting the copy into the subtraction. */
#define Clamp(x, min, max) ((x) < (min) ? (min) : (max) < (x) ? (max) : (x))

void ItemExamine::move()
{
    Mtx mtx;
    Vec axis;
    Vec origin = { 0.0f, 0.0f, 0.0f };
    int type = 0;
    float time;

    if (id == 0x93) {
        time = examine_time * 2.0f;
    } else {
        time = examine_time;
    }
    if (data) {
        switch (mode) {
        case 1:
            switch (data->axis_type[1]) {
            case 0:
                type = 0;
                break;
            case 1:
                type = 1;
                break;
            }
            break;
        case 0:
            switch (data->axis_type[0]) {
            case 0:
                type = 0;
                break;
            case 1:
                type = 1;
                break;
            }
            break;
        }
        switch (type) {
        case 0:
            axis.x = 0.0f;
            axis.y = 1.0f;
            axis.z = 0.0f;
            PSMTXIdentity(mtx);
            MtxRotAxisPosRad(mtx, axis, origin, PI / time);
            break;
        case 1:
            axis.x = model->field_0x10[1][0];
            axis.y = model->field_0x10[1][1];
            axis.z = model->field_0x10[1][2];
            PSMTXIdentity(mtx);
            MtxRotAxisPosRad(mtx, axis, origin, PI / time);
            break;
        }
    } else {
        PSMTXIdentity(mtx);
        if (mode != 2) {
            axis.x = 0.0f;
            axis.y = 1.0f;
            axis.z = 0.0f;
            MtxRotAxisPosRad(mtx, axis, origin, PI / time);
        }
    }
    PSMTXConcat(mtx, model->field_0x10, model->field_0x10);
    model->partsMatCalc();
    model->partsWorldCalc();
    if (mode == 2) {
        if (Key.on & 0xC00000) {
            float dist = itemCamera.distance;
            if (Key.on & 0x400000) {
                dist += examine_key_speed;
            }
            if (Key.on & 0x800000) {
                dist -= examine_key_speed;
            }
            CameraCamposDistance(&itemCamera, Clamp(dist, examine_dist_min, examine_dist_max));
        } else {
            float stick = Joy[0].substick_y;
            if (stick != 0.0f) {
                float dist = itemCamera.distance;
                dist += examine_stick_speed * (stick * examine_stick_rate);
                CameraCamposDistance(&itemCamera, Clamp(dist, examine_dist_min, examine_dist_max));
            }
        }
        if (Key.stick_x) {
            Vec up = { 0.0f, 1.0f, 0.0f };
            CameraRotAxisPosRad(&itemCamera, &up, &itemCamera.target, RAD(Key.stick_x * -0.1f));
        }
        if (Key.stick_y) {
            float rad = RAD(Key.stick_y * -0.05f);
            if (rad + g_rad_x >= -examine_rad_max) {
                rad = g_rad_x - (-examine_rad_max);
                rad = -rad;
                g_rad_x = -examine_rad_max;
            } else if (rad + g_rad_x <= -examine_rad_min) {
                rad = g_rad_x - (-examine_rad_min);
                rad = -rad;
                g_rad_x = -examine_rad_min;
            } else {
                g_rad_x += rad;
            }
            CameraCamposRot(&itemCamera, 'X', rad);
        }
        itemCamera.roll = 0.0f;
        itemCamera.fovy = 30.0f;
        CameraSetOrientationRoll(&itemCamera);
    } else {
        cBoundingBox* box = &model->model_info->bounding_box;
        float size = box->size.x * box->size.x;
        size += box->size.y * box->size.y;
        size = SQRTF(size + box->size.z * box->size.z);
        if (data) {
            size /= data->scale;
        }
        Vec top = id_sys->unitPtr(0xF2, (ID_CLASS)0x26)->field_0xc0;
        Vec bottom = id_sys->unitPtr(0xF3, (ID_CLASS)0x26)->field_0xc0;
        Vec center;
        PSVECAdd(&top, &bottom, &center);
        PSVECScale(&center, &center, 0.5f);
        float screen = 240.0f / Vu0Tanf(RAD(30.0f) * 0.5f);
        float rad_top = Vu0Atan2f(top.y, screen);
        float rad_bottom = Vu0Atan2f(bottom.y, screen);
        float rad = Vu0Atan2f(center.y, screen);
        float dist = size * Vu0Tanf((PI - ABSF(rad_top - rad_bottom)) * 0.5f);
        float y = dist * SINF(rad);
        float z = dist * COSF(rad);
        examine_pos.y = examine_target.y = -y;
        examine_pos.z = z;
        itemCamera.pos = examine_pos;
        itemCamera.target = examine_target;
        itemCamera.up = examine_up;
        itemCamera.fovy = 30.0f;
    }
    C_MTXPerspective(itemCamera.proj, itemCamera.fovy, 4.0f / 3.0f, ZNEAR, ZFAR);
    C_MTXLookAt(itemCamera.view, &itemCamera.pos, &itemCamera.up, &itemCamera.target);
    LightMgr.setModel2(model);
    if (!STA_CK(STATUS_FLAG_0D)) {
        OTW otw;
        otw.Append((void*)0xCDCDCDCD, dummyTrans, (OT_TYPE)dummy_ot, dummy_no);
    }
}

