/* calcAddr__13CameraControlPUc: best 99.09% in the first form, 68% in this one.
   the first form (99.09%) used `data` in cameraDataVersion, strncmp, `(_CUT_INFO*)(data + sizeof(CAM_FILE))` and in all returns, `f` in the loops; only the first `f->area_num` read s1 instead of s3: write it `((CAM_FILE*)data)->area_num`. With `f` everywhere a register is missing. */

/* The offsets of the file become addresses; older kinds of files get the values that they do not have. */
CAM_FILE* CameraControl::calcAddr(u8* data)
{
    CAM_FILE* f = (CAM_FILE*)data;
    int i;

    if (cameraDataVersion((char*)f) < 2) {
        return f;
    }
    bool is_b402 = strncmp((char*)f, "B402", 4) == 0;
    _CUT_INFO* info = (_CUT_INFO*)(f + 1);
    for (i = 0; i < f->area_num; i++, info++) {
        if ((u32)info->area > (u32)f) {
            return f;
        }
        info->area = (CUT_AREA*)((u32)f + (u32)info->area);
        if (info->data) {
            info->data = (_CAMERA_DATA*)((u32)f + (u32)info->data);
        }
    }
    CUT_AREA* area = (CUT_AREA*)info;
    for (i = 0; i < f->area_num; i++, area++) {
        area->point = (CAM_VEC*)((u32)f + (u32)area->point);
        if (is_b402) {
            area->attr = CUT_ATTR_NORMAL | CUT_ATTR_BATTLE;
        }
        if (area->attr & CUT_ATTR_START) {
            area->attr |= CUT_ATTR_FIRST;
        }
        if (cameraDataVersion((char*)f) < 4) {
            area->player = 1;
            area->field_0x09 = 0xFF;
        }
    }
    _CAMERA_DATA* cam = (_CAMERA_DATA*)area;
    for (i = 0; i < f->data_num; i++, cam++) {
        cam->pos = (Vec*)((u32)f + (u32)cam->pos);
        cam->target = (Vec*)((u32)f + (u32)cam->target);
        cam->roll = (f32*)((u32)f + (u32)cam->roll);
        cam->fovy = (f32*)((u32)f + (u32)cam->fovy);
        cam->time = (u16*)((u32)f + (u32)cam->time);
    }
    return f;
}
