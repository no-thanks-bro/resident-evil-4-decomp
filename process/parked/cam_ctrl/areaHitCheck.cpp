/* areaHitCheck__13CameraControl: best 82.29%.
   288 instructions, the game 286. `file` is read again behind its test. */

/* Looks for the area the player is in and takes its camera. */
void CameraControl::areaHitCheck()
{
    s8 old_area = area_no;
    u8 player = 1;
    CAM_FILE* f;
    _CUT_INFO* info;
    CUT_AREA* area;
    _CAMERA_DATA* data;
    s8 i;

    if (file && (flag & CAM_FLAG_NO_AREA)) {
        if (flag & CAM_FLAG_RESET) {
            mode = CAM_MODE_QFPS;
            qfps.init();
            flag &= ~CAM_FLAG_RESET;
        }
        return;
    }
    if (file == NULL || (f = file, cameraDataVersion((char*)f) < 2)) {
        sub_no = area_no = camera_no = -1;
        mode = CAM_MODE_QFPS;
        if (old_area != -1 || (flag & CAM_FLAG_RESET)) {
            qfps.init();
            flag &= ~CAM_FLAG_RESET;
        }
        cut = NULL;
        return;
    }
    if (SubCharGetStatus() & 0x20000000) {
        player = 2;
    } else {
        switch (pG->field_0x7eea) {
        case 1:
            if (pSys->field_0x08 == 0) {
                player = pG->field_0x7ec9 == 0 ? 1 : 4;
                break;
            }
        case 0:
            player = 1;
            break;
        case 2:
            player = pG->stage == 5 ? 1 : 8;
            break;
        case 3:
            player = 0x20;
            break;
        case 5:
            player = 0x10;
            break;
        case 4:
            player = 0x40;
            break;
        }
    }
    info = (_CUT_INFO*)(f + 1);
    for (i = 0; i < f->area_num; i++, info++) {
        data = info->data;
        area = info->area;
        if (isAreaOn(area, CUT_ATTR_FIRST, player) && isInArea(&pPL->pos, area, pPL->ang.y)) {
            if ((flag & CAM_FLAG_RESET) || data->camera_no != camera_no) {
                switchCamera(info);
            }
            return;
        }
    }
    u8 old_battle = battle;
    if (battle_wait > 0) {
        battle_wait--;
    }
    battle = battle_wait == 0 && EmMgr.isBattle() ? CUT_ATTR_BATTLE : CUT_ATTR_NORMAL;
    if (flag & CAM_FLAG_BATTLE) {
        battle = CUT_ATTR_BATTLE;
    }
    if (old_battle != battle) {
        flag |= CAM_FLAG_RESET;
    }
    if (area_no != -1 && !(flag & CAM_FLAG_RESET)) {
        area = cut->area;
        if (isAreaOn(area, battle, player) && isInArea(&pPL->pos, area, pPL->ang.y)) {
            return;
        }
    }
    info = (_CUT_INFO*)(f + 1);
    for (i = 0; i < f->area_num; i++, info++) {
        area = info->area;
        data = info->data;
        if (isAreaOn(area, battle, player) && isInArea(&pPL->pos, area, pPL->ang.y)) {
            if ((flag & CAM_FLAG_RESET) || data->camera_no != camera_no) {
                switchCamera(info);
            }
            return;
        }
    }
    area_no = -1;
    sub_no = -1;
    camera_no = -1;
    cut = NULL;
    if (flag & CAM_FLAG_RESET) {
        flag &= ~CAM_FLAG_RESET;
        qfps.bindDefaultCamera();
        qfps.init();
        mode = CAM_MODE_QFPS;
        step = 0;
        LightMgr.update(0, -1);
    } else if (old_area != area_no) {
        mode = CAM_MODE_QFPS;
        if (old_mode == CAM_MODE_QFPS) {
            qfps.keepOffset();
            qfps.setBlendCount(10);
        }
        qfps.bindDefaultCamera();
        LightMgr.update(0, -1);
    }
}
