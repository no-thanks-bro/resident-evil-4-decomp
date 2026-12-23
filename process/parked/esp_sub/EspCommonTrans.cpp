/* EspCommonTrans, 94.29%. Left: width and height in $f4 / $f3 (ours exchanged), and `addiu $v0, $s1, 0xE0` with a copy to $s2 behind the
   unit matrix (ours in $s2 at once; EspCommonTransVu1 has the same with $s5). Local pointers and set-up functions made no difference.
   Decided: `u32 flag = esp->flag;` in the branch of the screen, `float px = x * w, py = y * h;`. */
/* Mirrors the picture. */
inline void FlipPicture(cEsp* esp, u32 flag)
{
    if (flag & 2) {
        esp->mat[0][0] = -esp->mat[0][0];
        esp->mat[3][0] = -esp->mat[3][0];
    }
    if (flag & 4) {
        esp->mat[1][1] = -esp->mat[1][1];
        esp->mat[3][1] = -esp->mat[3][1];
    }
}

void EspCommonTrans(cEsp* esp)
{
    Mtx m;
    cAnm* anm;
    float w, h, x, y;

    if (esp->type != 0) {
        EspTransType(esp, esp->field_0x121, esp->type);
        return;
    }
    if (!EspGetAnmAddr(esp->tex_id, &anm)) {
        return;
    }
    w = esp->width * esp->scale;
    h = esp->height * esp->scale;
    if (anm->ofs_x == 0) {
        x = -0.5f;
    } else {
        x = (float)-anm->ofs_x / (float)anm->width;
    }
    if (anm->ofs_y == 0) {
        y = -0.5f;
    } else {
        y = -1.0f + (float)anm->ofs_y / (float)anm->height;
    }
    PSMTXIdentity(esp->mat);
    esp->mat[0][0] = w;
    esp->mat[1][1] = h;
    float px = x * w;
    float py = y * h;
    esp->mat[3][0] = px;
    esp->mat[3][1] = py;

    if (IS_SCREEN_PARTS(esp->parts_no)) {
        u32 flag = esp->flag;
        if (flag & 2) {
            esp->mat[0][0] = -w;
            esp->mat[3][0] = -px;
        }
        if (!(flag & 4)) {
            esp->mat[1][1] = -h;
            esp->mat[3][1] = -py;
        }
        PSMTXRotRad(m, 'z', esp->ang.z);
        PSMTXConcat(m, esp->mat, esp->mat);
        esp->mat[3][0] += esp->pos.x;
        esp->mat[3][1] += esp->pos.y;
        esp->mat[3][2] += esp->pos.z;
        esp->field_0x13 = ESP_POS_SCREEN;
    } else {
        CameraCurrentProjection();
        if (!(esp->flag & 1) && !(esp->flag & 0x80000)) {
            Vec pos;
            Mtx view;

            FlipPicture(esp, esp->flag);
            esp->mat[0][0] = -esp->mat[0][0];
            esp->mat[3][0] = -esp->mat[3][0];
            esp->mat[1][1] = -esp->mat[1][1];
            esp->mat[3][1] = -esp->mat[3][1];
            PSMTXRotRad(m, 'z', esp->ang.z);
            PSMTXConcat(m, esp->mat, esp->mat);
            PSMTXConcat(pG->camera.view, esp->parent->field_0x10, view);
            PSMTXMultVec(view, &esp->pos, &pos);
            esp->mat[3][0] += pos.x;
            esp->mat[3][1] += pos.y;
            esp->mat[3][2] += pos.z;
            esp->field_0x13 = ESP_POS_2D;
        } else {
            FlipPicture(esp, esp->flag);
            low_RotMatrix(m, esp->ang);
            PSMTXConcat(m, esp->mat, esp->mat);
            if (esp->flag & 0x80000) {
                Mtx pan;

                PSMTXRotRad(pan, 'y', RAD(EspGetCameraPan()));
                PSMTXConcat(pan, esp->mat, esp->mat);
            }
            esp->mat[3][0] += esp->pos.x;
            esp->mat[3][1] += esp->pos.y;
            esp->mat[3][2] += esp->pos.z;
            PSMTXConcat(esp->parent->field_0x10, esp->mat, esp->mat);
            PSMTXConcat(pG->camera.view, esp->mat, esp->mat);
            esp->field_0x13 = ESP_POS_3D;
        }
    }
    if (esp->flag2 & 0x10) {
        EspTransDivided(esp);
    } else if (esp->flag2 & 0x20) {
        EspTransScr(esp);
    } else {
        EspTransCommon(esp);
    }
    if (esp->flag & 0x10000) {
        SetScissorState();
    }
}



