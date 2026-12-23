/* Esp08_Trans, 98.78% (980 of 980 instructions, 13 rows differ). Left: four float registers in the last branch: t0', s0', s1' - s0', t1' - t0'
   are $f8 $f6 $f7 $f5 in the game, $f7 $f5 $f6 $f12 here, and with them the load of s1. The order of the allocation is the game's; ours gives
   t1' - t0' a preference for $f2 / $f12 (global.c, dump -dg, "754 preferences: 34 44"), so it skips $f5. Next idea: find where that
   preference comes from (an argument of fptoui, kept in rep_x / rep_y?).
   Decided: the numbers go into the packet as *(u32*)&x: this alone gives the second read of `anm`, the sums 0 + 1 and the places on the stack
   (s1, rest_x, rest_y last, in the order of their first `&`); s0 to t1 and the rests are changed in place; 0x3F800000 is written as
   a number; `num = 0` in front of st_w; DMA_CNT in the first packet, DMA_TAG in the last; ta and sb set in both arms of the first loop
   (two copies more: then the mask of the colour stays inside that loop, threshold of loop.c).
   Tried without gain: 24 orders of the four texture places, about 700 orders and forms of the sums, packets between the sums.
   Needs in libdma.h: #define VIF_STCYCL(cl, wl) (0x01000000 | ((wl) << 8) | (cl))
                      #define VIF_UNPACK_V4_32(num, adr) (0x6C008000 | ((num) << 16) | (adr))
   and in front: #include "vu0packet.h", void func_00289970(cEsp08* esp, u8 no); */
/* A square whose picture is repeated: in pieces when it must be cut or lies on the screen, else the vector unit does it. */
void Esp08_Trans(cEsp* esp)
{
    ESP08_WORK* wk = &((cEsp08*)esp)->work;
    _GXColor color;
    cAnm* anm;
    int num;
    float x, y;

    if (esp->type != 0) {
        func_00289970((cEsp08*)esp, esp->field_0x121);
        return;
    }
    if (!EspGetAnmAddr(esp->tex_id, &anm)) {
        return;
    }
    if (!esp->ColorSet(color)) {
        return;
    }

    if (IS_SCREEN_PARTS(esp->parts_no)) {
        PSMTXRotRad(esp->mat, 'z', esp->ang.z);
        TransMatrix(esp->mat, esp->pos);
        esp->field_0x13 = ESP_POS_SCREEN;
    } else {
        CameraCurrentProjection();
        if (!(esp->flag & 1)) {
            Vec pos;
            Mtx view;

            PSMTXRotRad(esp->mat, 'z', esp->ang.z);
            esp->mat[0][0] = -esp->mat[0][0];
            esp->mat[3][0] = -esp->mat[3][0];
            esp->mat[1][1] = -esp->mat[1][1];
            esp->mat[3][1] = -esp->mat[3][1];
            if (esp->flag & 0x80000) {
                PSMTXRotRad(view, 'x', RAD(-EspGetCameraPan2()));
                PSMTXConcat(view, esp->mat, esp->mat);
            }
            PSMTXConcat(pG->camera.view, esp->parent->field_0x10, view);
            PSMTXMultVec(view, &esp->pos, &pos);
            esp->mat[3][0] = pos.x;
            esp->mat[3][1] = pos.y;
            esp->mat[3][2] = pos.z;
            esp->field_0x13 = ESP_POS_2D;
        } else {
            Mtx view;

            RotMatrix(esp->mat, esp->ang);
            TransMatrix(esp->mat, esp->pos);
            PSMTXConcat(pG->camera.view, esp->parent->field_0x10, view);
            PSMTXConcat(view, esp->mat, esp->mat);
            esp->field_0x13 = ESP_POS_3D;
        }
    }

    float s = 0.0f;
    float t = 0.0f;
    float sw = 1.0f;
    float th = 1.0f;
    float w = esp->width * esp->scale;
    float h = esp->height * esp->scale;
    float px = anm->ofs_x ? -anm->ofs_x : -anm->width * 0.5f;
    float py = anm->ofs_y ? anm->ofs_y : anm->height * 0.5f;
    x = px * w / anm->width;
    y = py * h / anm->height;
    float z = 1.0f;
    float s0, t0, s1, t1;
    if (esp->flag & 2) {
        if ((IS_SCREEN_PARTS(esp->parts_no) && !(esp->flag & 4)) || (!IS_SCREEN_PARTS(esp->parts_no) && (esp->flag & 4))) {
            s0 = s + sw;
            t0 = t + th;
            s1 = s;
            t1 = t;
        } else {
            s0 = s + sw;
            t0 = t;
            s1 = s;
            t1 = t + th;
        }
    } else {
        if ((IS_SCREEN_PARTS(esp->parts_no) && !(esp->flag & 4)) || (!IS_SCREEN_PARTS(esp->parts_no) && (esp->flag & 4))) {
            s0 = s;
            t0 = t + th;
            s1 = s + sw;
            t1 = t;
        } else {
            s0 = s;
            t0 = t;
            s1 = s + sw;
            t1 = t + th;
        }
    }

    Vec poly[4];
    Vec st[4];
    u16 tex;
    u32 num_x, num_y;
    num = 0;
    float st_w = s1 - s0;
    float st_h = t1 - t0;
    poly[0].z = poly[1].z = poly[2].z = poly[3].z = z;
    poly[0].w = poly[1].w = poly[2].w = poly[3].w = 1.0f;

    float rest_x = 1.0f - (wk->rep_x - (u32)wk->rep_x);
    float rest_y = 1.0f - (wk->rep_y - (u32)wk->rep_y);
    num_x = (u32)wk->rep_x + 1;
    num_y = (u32)wk->rep_y + 1;
    if (rest_x == 1.0f) {
        rest_x = 0.0f;
        num_x--;
    }
    if (rest_y == 1.0f) {
        rest_y = 0.0f;
        num_y--;
    }
    float step_x = w / wk->rep_x;
    float step_y = -h / wk->rep_y;
    float xa, xb, ya, yb, sa, sb, ta, tb;
    u32 i, j;

    tex = EspTexSet(esp->tex_id, esp->anm_no, esp);
    esp->otw.Open();
    if ((pG->disp_flag[0] & 0x200) || (esp->flag & 0x10000) || esp->field_0x13 == ESP_POS_SCREEN) {
        if (wk->scroll_x != 0.0f) {
            if (wk->scroll_y != 0.0f) {
                ya = y;
                yb = ya + step_y * wk->scroll_y;
                xa = x;
                xb = xa + step_x * wk->scroll_x;
                ta = t0 + st_h * (1.0f - wk->scroll_y);
                tb = t1;
                sa = s0 + st_w * (1.0f - wk->scroll_x);
                sb = s1;
                poly[0].x = xa;
                poly[0].y = ya;
                poly[1].x = xb;
                poly[1].y = ya;
                poly[2].x = xb;
                poly[2].y = yb;
                poly[3].x = xa;
                poly[3].y = yb;
                st[0].x = sa;
                st[0].y = ta;
                st[1].x = sb;
                st[1].y = ta;
                st[2].x = sb;
                st[2].y = tb;
                st[3].x = sa;
                st[3].y = tb;
                st[0].z = st[1].z = st[2].z = st[3].z = 0.0f;
                st[0].w = st[1].w = st[2].w = st[3].w = 1.0f;
                if (EspTransPoly(esp, poly, st, color, tex)) {
                    num++;
                }
            }
            ya = y + step_y * wk->scroll_y;
            for (i = 0; i < num_y; i++) {
                if (i == num_y - 1) {
                    ta = t0;
                    sb = s1;
                    yb = y - h;
                    tb = t1 - st_h * (rest_y + wk->scroll_y);
                } else {
                    ta = t0;
                    sb = s1;
                    yb = ya + step_y;
                    tb = t1;
                }
                xa = x;
                xb = xa + step_x * wk->scroll_x;
                sa = s0 + st_w * (1.0f - wk->scroll_x);
                poly[0].x = xa;
                poly[0].y = ya;
                poly[1].x = xb;
                poly[1].y = ya;
                poly[2].x = xb;
                poly[2].y = yb;
                poly[3].x = xa;
                poly[3].y = yb;
                st[0].x = sa;
                st[0].y = ta;
                st[1].x = sb;
                st[1].y = ta;
                st[2].x = sb;
                st[2].y = tb;
                st[3].x = sa;
                st[3].y = tb;
                st[0].z = st[1].z = st[2].z = st[3].z = 0.0f;
                st[0].w = st[1].w = st[2].w = st[3].w = 1.0f;
                if (EspTransPoly(esp, poly, st, color, tex)) {
                    num++;
                }
                ya = yb;
            }
        }
        if (wk->scroll_y != 0.0f) {
            ya = y;
            yb = ya + step_y * wk->scroll_y;
            ta = t0 + st_h * (1.0f - wk->scroll_y);
            tb = t1;
            xa = x + step_x * wk->scroll_x;
            for (i = 0; i < num_x; i++) {
                if (i == num_x - 1) {
                    xb = x + w;
                    sb = s1 - st_w * (rest_x + wk->scroll_x);
                } else {
                    xb = xa + step_x;
                    sb = s1;
                }
                sa = s0;
                poly[0].x = xa;
                poly[0].y = ya;
                poly[1].x = xb;
                poly[1].y = ya;
                poly[2].x = xb;
                poly[2].y = yb;
                poly[3].x = xa;
                poly[3].y = yb;
                st[0].x = sa;
                st[0].y = ta;
                st[1].x = sb;
                st[1].y = ta;
                st[2].x = sb;
                st[2].y = tb;
                st[3].x = sa;
                st[3].y = tb;
                st[0].z = st[1].z = st[2].z = st[3].z = 0.0f;
                st[0].w = st[1].w = st[2].w = st[3].w = 1.0f;
                if (EspTransPoly(esp, poly, st, color, tex)) {
                    num++;
                }
                xa = xb;
            }
        }
        ya = y + step_y * wk->scroll_y;
        for (i = 0; i < num_y; i++) {
            if (i == num_y - 1) {
                yb = y - h;
                tb = t1 - st_h * (rest_y + wk->scroll_y);
            } else {
                yb = ya + step_y;
                tb = t1;
            }
            xa = x + step_x * wk->scroll_x;
            for (j = 0; j < num_x; j++) {
                if (j == num_x - 1) {
                    xb = x + w;
                    sb = s1 - st_w * (rest_x + wk->scroll_x);
                } else {
                    xb = xa + step_x;
                    sb = s1;
                }
                poly[0].x = xa;
                poly[0].y = ya;
                poly[1].x = xb;
                poly[1].y = ya;
                poly[2].x = xb;
                poly[2].y = yb;
                poly[3].x = xa;
                poly[3].y = yb;
                st[0].x = s0;
                st[0].y = t0;
                st[1].x = sb;
                st[1].y = t0;
                st[2].x = sb;
                st[2].y = tb;
                st[3].x = s0;
                st[3].y = tb;
                st[0].z = st[1].z = st[2].z = st[3].z = 0.0f;
                st[0].w = st[1].w = st[2].w = st[3].w = 1.0f;
                if (EspTransPoly(esp, poly, st, color, tex)) {
                    num++;
                }
                xa = xb;
            }
            ya = yb;
        }
        if (num <= 0) {
            return;
        }
    } else {
        AppendQuad(&esp->otw, DMA_TAG(6, 1), 0, VIF_DIRECT(6));
        AppendQuad(&esp->otw, SCE_GIF_SET_TAG(5, 1, 0, 0, 0, 1), 0xE);
        AppendQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
        AppendQuad(&esp->otw, GetBlendMode(esp->blend), SCE_GS_ALPHA_1);
        if ((!STA_CK(STATUS_FLAG_38) && (esp->flag & 0x8000)) || (STA_CK(STATUS_FLAG_38) && (esp->flag & 0x800000))) {
            AppendQuad(&esp->otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0), SCE_GS_FRAME_1);
        } else {
            AppendQuad(&esp->otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);
        }
        AppendQuad(&esp->otw, SCE_GS_SET_SCISSOR(0, 511, 0, 447), SCE_GS_SCISSOR_1);
        if (esp->flag & 0x200000) {
            AppendQuad(&esp->otw, SCE_GS_SET_ZBUF(0xE0, SCE_GS_PSMZ24, 0), SCE_GS_ZBUF_1);
        } else {
            AppendQuad(&esp->otw, SCE_GS_SET_ZBUF(0xE0, SCE_GS_PSMZ24, 1), SCE_GS_ZBUF_1);
        }

        s0 += st_w * (1.0f - wk->scroll_x);
        t0 += st_h * (1.0f - wk->scroll_y);
        s1 += st_w * (1.0f - wk->scroll_x);
        t1 += st_h * (1.0f - wk->scroll_y);
        s1 -= s0;
        t1 -= t0;
        rest_x = s1 - rest_x * st_w;
        rest_y = t1 - rest_y * st_h;
        float last_w = w - (num_x - 1) * step_x;
        float last_h = -(h + (num_y - 1) * step_y);

        AppendQuad(&esp->otw, DMA_CNT(10), VIF_STCYCL(4, 4), VIF_UNPACK_V4_32(10, 0));
        AppendQuad(&esp->otw, *(u32*)&x, *(u32*)&y, *(u32*)&z, *(u32*)&y);
        AppendQuad(&esp->otw, *(u32*)&step_x, *(u32*)&step_y, *(u32*)&last_w, *(u32*)&last_h);
        AppendQuad(&esp->otw, *(u32*)&s0, *(u32*)&t0, 0x3F800000, num_x);
        AppendQuad(&esp->otw, *(u32*)&s1, *(u32*)&t1, *(u32*)&rest_x, *(u32*)&rest_y);
        AppendMatrix(&esp->otw, esp->mat);
        AppendQuad(&esp->otw, color.r, color.g, color.b, color.a);
        AppendQuad(&esp->otw, SCE_GIF_SET_TAG(4, 1, 1, SCE_GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 0, 0), 0, 3), 0x512, num_y);
        AppendQuad(&esp->otw, DMA_TAG(0, 1), 0, VIF_MSCAL(0x600));
    }
    esp->otw.Close();
    if (esp->flag & 0x10000) {
        SetScissorState();
    }
}
