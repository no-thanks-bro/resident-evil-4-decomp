/* Move__13CameraControl: best 65.35%.
   226 instructions, the game 228; the scores fall because the table of the switch moves. Start with `delete now_camera` in CAM_MODE_MOTION and the order of the cases. */

extern f32 water_rate;    /* so far above the water the camera stays */

void CameraControl::Move()
{
    if (STA_CK(STATUS_FLAG_0D) || !(field_0x28 & 1)) {
        return;
    }
    state &= ~CAM_STATE_1;
    if (cut) {
        CalcAim(cut->data);
    }
    switch (mode) {
    case CAM_MODE_WAIT:
        r0_Wait();
        break;
    case CAM_MODE_FIX:
        r0_Fix();
        break;
    case CAM_MODE_PAN:
        r0_Pan();
        break;
    case CAM_MODE_TRACK:
        r0_Track();
        break;
    case CAM_MODE_RAIL_PAN:
        r0_RailPan();
        break;
    case CAM_MODE_MOTION:
        CamSmth.rate = 0.0f;
        now_camera->move();
        point = now_camera->point;
        if (((CameraMotion*)now_camera)->is_end == 1) {
            delete now_camera;
            mode = CAM_MODE_WAIT;
        }
        break;
    case CAM_MODE_RAIL_BEHIND:
        r0_RailBehind();
        break;
    case CAM_MODE_FREE:
        r0_Free();
        break;
    case CAM_MODE_DEBUG:
        r0_Debug();
        break;
    case CAM_MODE_UP_CUT:
        r0_UpCut();
        break;
    case CAM_MODE_QFPS:
        qfps.move();
        point = qfps.camera.point;
        break;
    case CAM_MODE_BINOCULAR:
    case CAM_MODE_LOOK_DOWN:
    case CAM_MODE_SCOPE:
    case CAM_MODE_ATTACH:
    case CAM_MODE_BATTERY:
        CamSmth.rate = 0.0f;
    case CAM_MODE_LOOK_AT:
    case CAM_MODE_PUSH:
        now_camera->move();
        point = now_camera->point;
        break;
    default:
        r0_Debug();
        break;
    }
    if (!STA_CK(STATUS_FLAG_13)) {
        f32 height;

        if (GetWaterHeight(point.pos, &height)) {
            f32 t = Vu0Sinf(point.fovy * PI / 360.0f) / Vu0Cosf(point.fovy * PI / 360.0f);
            f32 low = t * ZNEAR * (4.0f / 3.0f) * water_rate + height;
            if (point.pos.y < low) {
                point.pos.y = low;
            }
        }
    }
    interpolation.move(point);
    if (interpolation.cnt) {
        CamSmth.flag &= ~1;
    }
    CamSmth.move(interpolation.point);
    camera.point = CamSmth.point;
    CameraSetOrientationRoll(&camera);
    if (state & CAM_STATE_CUT) {
        pG->camera = CamCtrl.camera;
    }
}
