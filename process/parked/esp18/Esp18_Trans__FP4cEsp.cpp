/* Esp18_Trans: best 98.55% [regs] with the compiler without the alias rule (late load of pG behind the four stores to esp->mat);
   with the rule 96%. All 550 instructions are right and in their places; only two stack slots of the compiler have changed places
   (8 offsets): the address of ofs is at 0x124 in the game and that of st at 0x128, ours the other way round.
   Settled: x + w and y - h are written out everywhere (as variables they are computed at another place); s, t, sw, th behind
   the matrix; half inside the loop; the position of w and h as initialised declarations moves the slots of x + w and y - h.
   Tried without effect: about 180 texts (order and place of the declarations, loop forms, conditions, constants).
   The cause is known (`tools/gcse.py`): both are addresses of the frame, so only the size of the hash table counts. Ours has 451
   instructions in front of gcse (table of 227); the game's order comes with 225 (446 to 449 instructions), 237 (470 to 473) or 241 (478 to 481).
   `th` left out (`t + sw`) gives 450 and the same code: one more is missing. 200 further texts gave no other step down;
   up: `v.x *= 0.5f; v.x += ...` +2, `ofs.y` calculated in two statements +1; the four arms written as eight 469, but other code (82%).
   Third round, 830 texts: 449 (table of 225, the order of the game) comes with z in place of one 1.0f (`z / v.w` 96.9%, `pt[..].w = z`,
   `pos[..].w = z`, z set later) or without z and th, but each of them changes the code. `t + sw` (450) with the same code stays the base:
   one instruction less in front of gcse is wanted that is no constant 1.0f.
   Older idea: what changes the order in which the compiler shares the two addresses: the place of Vec st, of the call
   EspTexSetShimmer, another variable less or more in front of them. */
void Esp18_Trans(cEsp* esp)
{
    cAnm* anm;
    _GXColor color;
    float x;
    float y;
    float px;
    float py;
    float s0;
    float t0;
    float s1;
    float t1;
    float z;
    float ang;
    u32 i;

    if (!EspGetAnmAddr(esp->tex_id, &anm)) {
        return;
    }
    if (!esp->ColorSet(color)) {
        return;
    }

    if (esp->parts_no >= 0xF8 && esp->parts_no < 0xFE) {
        PSMTXRotRad(esp->mat, 'z', esp->ang.z);
        TransMatrix(esp->mat, esp->pos);
        esp->field_0x13 = 2;
    } else {
        CameraCurrentProjection();
        if (!(esp->flag & 1)) {
            Vec view;
            Mtx m;

            PSMTXRotRad(esp->mat, 'z', esp->ang.z);
            esp->mat[0][0] = -esp->mat[0][0];
            esp->mat[3][0] = -esp->mat[3][0];
            esp->mat[1][1] = -esp->mat[1][1];
            esp->mat[3][1] = -esp->mat[3][1];
            PSMTXConcat(pG->camera.view, esp->parent->field_0x10, m);
            PSMTXMultVec(m, &esp->pos, &view);
            esp->mat[3][0] = view.x;
            esp->mat[3][1] = view.y;
            esp->mat[3][2] = view.z;
            esp->field_0x13 = 0;
        } else {
            Mtx m;

            low_RotMatrix(esp->mat, esp->ang);
            TransMatrix(esp->mat, esp->pos);
            PSMTXConcat(pG->camera.view, esp->parent->field_0x10, m);
            PSMTXConcat(m, esp->mat, esp->mat);
            esp->field_0x13 = 1;
        }
    }

    Vec ofs[4];
    float s = 0.0f;
    float t = 0.0f;
    float sw = 1.0f;
    float th = 1.0f;

    float w = esp->width * esp->scale;
    float h = esp->height * esp->scale;
    px = anm->ofs_x ? -anm->ofs_x : -anm->width * 0.5f;
    py = anm->ofs_y ? anm->ofs_y : anm->height * 0.5f;
    x = px * w / anm->width;
    y = py * h / anm->height;
    z = 1.0f;
    if (esp->flag & 2) {
        if (((esp->parts_no >= 0xF8 && esp->parts_no < 0xFE) && !(esp->flag & 4)) || (!(esp->parts_no >= 0xF8 && esp->parts_no < 0xFE) && (esp->flag & 4))) {
            s0 = s + sw;
            s1 = s;
            t0 = t + th;
            t1 = t;
        } else {
            s0 = s + sw;
            s1 = s;
            t0 = t;
            t1 = t + th;
        }
    } else {
        if (((esp->parts_no >= 0xF8 && esp->parts_no < 0xFE) && !(esp->flag & 4)) || (!(esp->parts_no >= 0xF8 && esp->parts_no < 0xFE) && (esp->flag & 4))) {
            s0 = s;
            s1 = s + sw;
            t0 = t + th;
            t1 = t;
        } else {
            s0 = s;
            s1 = s + sw;
            t0 = t;
            t1 = t + th;
        }
    }

    if (!EspGetTexWk(esp->tex_id, 1)) {
        EspTexSetShimmer(0, 0, esp, NULL, NULL, 0);
    } else {
        Vec v;
        Vec pt[4];
        int vtx[4][4];
        Vec st[4];

        pt[0].x = x;
        pt[0].y = y;
        pt[1].x = x + w;
        pt[1].y = y;
        pt[2].x = x + w;
        pt[2].y = y - h;
        pt[3].x = x;
        pt[3].y = y - h;
        pt[0].z = pt[1].z = pt[2].z = pt[3].z = z;
        pt[0].w = pt[1].w = pt[2].w = pt[3].w = 1.0f;
        if (esp->field_0x13 == 2) {
            u32 scr = esp->flag2 & 0x100;
            EspCalcVertexScr(vtx, pt, &esp->mat, 4, scr == 0);
        } else {
            for (int j = 0; j < 4; j++) {
                PSMTXMultVec(esp->mat, &pt[j], &v);
                PSMTXMultVec(ps2gl.proj, &v, &v);
                PSVECScale(&v, &v, 1.0f / v.w);
                sceVu0FTOI4Vector(vtx[j], (float*)&v);
            }
        }
        for (int k = 0; k < 4; k++) {
            int* q = vtx[k];
            v.x = ((u16)q[0] >> 4) - 1792.0f;
            v.y = ((u16)q[1] >> 4) - 1824.0f;
            float half = 0.5f;
            ofs[k].x = v.x / Screen.w;
            ofs[k].y = (v.y / Screen.h - 0.0625f - half) * 0.875f + half;
            v.x = v.x * 0.5f + 1792.0f;
            v.y = v.y * 0.5f + 1824.0f;
            sceVu0FTOI4Vector(q, (float*)&v);
        }
        st[0].x = s0;
        st[0].y = t0;
        st[1].x = s1;
        st[1].y = t0;
        st[2].x = s1;
        st[2].y = t1;
        st[3].x = s0;
        st[3].y = t1;
        EspTexSetShimmer(esp->tex_id, esp->anm_no, esp, vtx, st, 0);
    }

    Vec pos[4];

    ang = 0.0f;
    pos[0].z = pos[1].z = pos[2].z = pos[3].z = z;
    pos[0].w = pos[1].w = pos[2].w = pos[3].w = 1.0f;
    for (i = 0; i < 8; i++) {
        float dx = Vu0Sinf(ang) * 5.0f * esp->a * 0.01f;
        float dy = Vu0Cosf(ang) * 5.0f * esp->a * 0.01f;
        float alpha;

        pos[0].x = x + dx;
        pos[0].y = y + dy;
        pos[1].x = x + w + dx;
        pos[1].y = y + dy;
        pos[2].x = x + w + dx;
        pos[2].y = y - h + dy;
        pos[3].x = x + dx;
        pos[3].y = y - h + dy;
        alpha = esp->a;
        if (alpha > 16.0f) {
            alpha = 255.0f;
        } else {
            alpha -= 4.0f;
            if (alpha < 0.0f) {
                alpha = 0.0f;
            } else {
                alpha *= 21.25f;
            }
        }
        color.r = (u8)esp->r >> 1;
        color.g = (u8)esp->g >> 1;
        color.b = (u8)esp->b >> 1;
        color.a = (u8)(alpha * (1.0f / (i + 2))) >> 1;
        if (Esp18_CalcVertexSimmer(esp, pos, ofs, &esp->mat)) {
            EspTransMesh(esp, 4, 4, color, 0);
        }
        ang += PI / 4.0f;
    }
}
