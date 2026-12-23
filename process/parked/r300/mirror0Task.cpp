/* 97.3% (369 of 370 instructions), class flow. Nothing to do here: it waits for a rule of the compiler (process/notes/S3_widths.md).
   The 0x40000000 of `Key.trg & 0x40000000` (64 bit) and the one of RMF_CK(ROOM_LASER1) (32 bit) are one register in ours, two in the game.
   With the copy of the compiler of that note (test only, not in the build) this text is a MATCH as it stands; its sister mirror1Task,
   which asks for another flag, matches with the compiler of the build.
   Back in: this text instead of INCLUDE_ASM(mirror0Task__Fv); and the declaration at the top `static` again. */
/* The player turns the second mirror; the camera stands behind it and turns with it. */
static void mirror0Task()
{
    SceEventStart(true);
    CamCtrl.CutCall(17);
    SceSleep(1);
    SceMesSet(0, 0, 1, 100, mesBottom());
    if (SceMesGetSelection() == 1) {
        CamCtrl.CutCall(13);
        SceSleep(1);
        pWork->count = 0;
        RMF_OFF(ROOM_DOOR_OPEN);
        pWork->camera = pG->camera;
        for (;;) {
            ActBtn.set((ACTION_TYPE)0x42, (SCE_PRIORITY)5, NULL, NULL, 2, (ActionButton::DISP_FLAG)11, (ACTION_FUNC_TYPE)0, NULL);
            SPF_OFF(STOP_FLAG_17);
            if (pWork->count == 0) {
                if (Key.trg & 0x40000000) {
                    break;
                }
                if (Key.on & 0x8000000) {
                    pWork->mirror_ang[0] += RAD(0.3f);
                }
                if (Key.on & 0x4000000) {
                    pWork->mirror_ang[0] -= RAD(0.3f);
                }
            }
            if (pWork->count == 1) {
                SndCall(6, 0x12, &SmdGetObjPtr(0x42)->pos, 0, 0, NULL);
            }
            if (RMF_CK(ROOM_DOOR_OPEN)) {
                SceExec(20, (void*)doorTask, NULL, 0, (SCE_PRIORITY)2, NULL);
                break;
            }
            if (pWork->mirror_ang[0] > 3.92f) {
                pWork->mirror_ang[0] = 3.92f;
            }
            if (pWork->mirror_ang[0] < 2.59f) {
                pWork->mirror_ang[0] = 2.59f;
            }
            CAMERA* cam = &pWork->camera;
            Vec pos = { -20664.0f, -10229.0f, -19603.0f };
            Mtx mtx;
            Vec dir;
            dir.x = cam->target.x - pos.x;
            dir.y = 0.0f;
            dir.z = cam->target.z - pos.z;
            float len = PSVECMag(&dir);
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = len;
            if (RMF_CK(ROOM_LASER1)) {
                float ang = Vu0Atan2f(pWork->laser_pos[1].x - pWork->laser_pos[0].x, pWork->laser_pos[1].z - pWork->laser_pos[0].z);
                ang += Muku2(ang, SmdGetObjPtr(0x3C)->ang.y, PI) * 0.3f;
                PSMTXRotRad(mtx, 'y', ang);
            } else {
                PSMTXRotRad(mtx, 'y', SmdGetObjPtr(0x3C)->ang.y);
            }
            PSMTXMultVecSR(mtx, &dir, &dir);
            dir.y = cam->target.y - pos.y;
            PSVECAdd(&dir, &pos, &cam->target);
            dir.x = cam->pos.x - pos.x;
            dir.y = 0.0f;
            dir.z = cam->pos.z - pos.z;
            len = PSVECMag(&dir);
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = len;
            if (RMF_CK(ROOM_LASER1)) {
                float ang = Vu0Atan2f(pWork->laser_pos[1].x - pWork->laser_pos[0].x, pWork->laser_pos[1].z - pWork->laser_pos[0].z);
                ang += Muku2(ang, SmdGetObjPtr(0x3C)->ang.y, PI) * 0.3f;
                PSMTXRotRad(mtx, 'y', ang);
            } else {
                PSMTXRotRad(mtx, 'y', SmdGetObjPtr(0x3C)->ang.y);
            }
            PSMTXMultVecSR(mtx, &dir, &dir);
            dir.x = -dir.x;
            dir.y = cam->pos.y - pos.y;
            dir.z = -dir.z;
            PSVECAdd(&dir, &pos, &cam->pos);
            pWork->camera.roll = 0.0f;
            CameraSetOrientationRoll(&pWork->camera);
            CamCtrl.SetExtraCamera(&pWork->camera);
            SceSleep(1);
        }
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}
