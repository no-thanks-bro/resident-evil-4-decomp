/* roomInit__13CameraControl: best 97.78%, one lw missing.
   the game reads `file` a second time for cameraDataVersion; all else is equal. The same second read is in areaHitCheck: probably one cause. */

void CameraControl::roomInit()
{
    STA_ON(STATUS_FLAG_17);
    if (file) {
        flag = CAM_FLAG_RESET;
        s8 version = cameraDataVersion((char*)file);
        switch (version) {
        case 2:
        case 3:
        case 4:
            field_0x28 |= 1;
            break;
        case -1:
        case 0:
        case 1:
            field_0x28 |= 1;
            flag |= CAM_FLAG_NO_AREA;
            break;
        default:
            field_0x28 = 0;
            break;
        }
    } else {
        field_0x28 = 0;
    }
    cut = NULL;
    mode = CAM_MODE_QFPS;
    field_0x28 &= ~4;
    state &= ~CAM_STATE_CUT;
    state &= ~CAM_STATE_COMEBACK;
    qfps.offsetCorrection();
    qfps.bindDefaultCamera();
    qfps.setFloorRatio(1.0f / 3.0f);
    qfps.init();
    area_no = -1;
    sub_no = -1;
    camera_no = -1;
    field_0x8c0 = 60.0f;
    field_0x8c4 = 600.0f;
    field_0x8c8 = 400.0f;
    turn_max = PI / 4.0f;
    pitch_max = PI / 8.0f;
    field_0x8d4 = 15;
    stick_rate = 0.001f;
    smooth_rate = 0.75f;
    clearAttachCamera();
    flag |= CAM_FLAG_START;
    if (SYS_CK(SYSTEM_FLAG_0A)) {
        mode = CAM_MODE_WAIT;
        flag |= CAM_FLAG_AREA_OFF;
    }
    extra = NULL;
    now_camera = NULL;
    interpolation.cnt = 0;
    Check();
    Move();
    CameraMove();
    QuakeInit();
    memset(work, 9, sizeof(work));
}
