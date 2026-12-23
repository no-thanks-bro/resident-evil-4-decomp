/* EspCommonTrans, 97.14% (279 of 280 instructions). Left: one copy. The game has the address of esp->mat for the unit matrix in $v0
   and copies it to $s2 behind it; ours has it in $s2 at once.
   Decided: `u32 flag = esp->flag;` in the branch of the screen, `float px = x * w, py = y * h;`; w and h get their registers ($f4, $f3) only
   when `-h` stands one loop deeper (`do { } while (0)` around that `if`; no natural form found, a macro would explain it).
   Cause of the copy, from the compiler's own output: it is made by the pass "gcse" when none of the later uses of esp->mat is joined to the
   first one by the pass "cse" before it (EspCommonTransVu1 has it, there the only use is behind a join of branches). Here all twelve are
   joined. A `do { } while (0)` around PSMTXIdentity alone separates them, then the copy is there, but the last two PSMTXConcat still use the first
   register in "cse2" (one saved register too many, 90.4%): they would have to be out of reach there too, or esp->mat used once more
   behind the last branch.
   Tried without effect: a pointer to the matrix (made before, behind the unit matrix, behind the stores), set-up and mirror functions,
   the test for the screen as an inline function, `else` arms, the test for the camera in a variable: 500 forms.
   3rd session, about 1,000 forms and 14,000 by the search tool: nothing better. New:
   - `float (*mat)[4] = esp->mat;` behind the unit matrix, used in the PSMTXConcat calls: "cse" makes exactly the game's copy (`mat = m`), but "gcse" puts the
     first register in the place of all uses again, and the copy is gone. A place that "gcse" cannot see through would keep it.
   - Which form the test for the screen has (macro, inline function, variable), and `do { } while (0)` around any of 16 statements: worse.
   - w and h: without the loop, w is dealt out first (4 uses over 37 instructions, h 4 over 42). `h = -h; py = -py;` in the arm turns it (h has more uses) and is
     natural, but then the results have other registers (95.71%). So h has one more use in the game that vanishes later. */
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
        }        do {
        if (!(flag & 4)) {
            esp->mat[1][1] = -h;
            esp->mat[3][1] = -py;
        }
        } while (0);        PSMTXRotRad(m, 'z', esp->ang.z);
        PSMTXConcat(m, esp->mat, esp->mat);
        esp->mat[3][0] += esp->pos.x;
        esp->mat[3][1] += esp->pos.y;
        esp->mat[3][2] += esp->pos.z;
        esp->pos_type = ESP_POS_SCREEN;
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
            PSMTXConcat(pG->camera.view, esp->parent->mat, view);
            PSMTXMultVec(view, &esp->pos, &pos);
            esp->mat[3][0] += pos.x;
            esp->mat[3][1] += pos.y;
            esp->mat[3][2] += pos.z;
            esp->pos_type = ESP_POS_2D;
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
            PSMTXConcat(esp->parent->mat, esp->mat, esp->mat);
            PSMTXConcat(pG->camera.view, esp->mat, esp->mat);
            esp->pos_type = ESP_POS_3D;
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
