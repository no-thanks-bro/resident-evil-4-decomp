/* EspTransDivided (0x1f0c18), 98.75% (320 of 320 instructions): only two places on the stack are swapped, those of
   `&esp->otw` (the game 0x180) and of the outer loop's next `i` (0x184).
   Decided: next_x, next_s, next_y, next_t in variables, but `x += step_x;` at the end; first `y`, then `t`.
   Tried: i and j declared at the top (92%), only i (98.12%), i in front of y or of tex, `for (...; i++, y += step_x)`,
   a pointer to the OTW (92.81%), and 25 more forms
   that change no instruction (small inline functions, other places of the declarations). Esp16_Trans has the same thing left. */
/* What the effects that are drawn in parts have in their work */
struct ESP_DIVIDED_WORK {
    u32 num;             /* 0x00: parts in a line, and lines */
    u32 field_0x04[3];   /* 0x04 */
    Vec corner[3];       /* 0x10: how far the corners are moved; the last one stays */
};

/* A square with moved corners, drawn as num x num small ones. */
void EspTransDivided(cEsp* esp)
{
    ESP_DIVIDED_WORK* wk = (ESP_DIVIDED_WORK*)(esp + 1);
    _GXColor color;

    if (!esp->ColorSet(color)) {
        return;
    }

    Vec corner[4];
    int count = 0;
    u32 num = wk->num;

    corner[0].x = 0.0f;
    corner[0].y = 1.0f;
    corner[0].z = 1.0f;
    corner[1].x = wk->corner[0].x + 1.0f;
    corner[1].y = wk->corner[0].y + 1.0f;
    corner[1].z = wk->corner[0].z + 1.0f;
    corner[2].x = wk->corner[1].x + 1.0f;
    corner[2].y = wk->corner[1].y + 0.0f;
    corner[2].z = wk->corner[1].z + 1.0f;
    corner[3].x = wk->corner[2].x + 0.0f;
    corner[3].y = wk->corner[2].y + 0.0f;
    corner[3].z = wk->corner[2].z + 1.0f;

    float y = 0.0f;
    float t = 0.0f;
    float step_x = 1.0f / num;
    float step_s = 1.0f / num;
    u16 tex = EspTexSet(esp->tex_id, esp->anm_no, esp);

    esp->otw.Open();
    for (u32 i = 0; i < num; i++) {
        float x = 0.0f;
        float s = 0.0f;
        float next_y = y + step_x;
        float next_t = t + step_s;

        for (u32 j = 0; j < num; j++) {
            Vec poly[4];
            Vec st[4];
            int scr[4][4];
            float next_x = x + step_x;
            float next_s = s + step_s;

            EspGetSurfacePos(&corner[0], &corner[1], &corner[2], &corner[3], x, y, &poly[0]);
            EspGetSurfacePos(&corner[0], &corner[1], &corner[2], &corner[3], next_x, y, &poly[1]);
            EspGetSurfacePos(&corner[0], &corner[1], &corner[2], &corner[3], next_x, next_y, &poly[2]);
            EspGetSurfacePos(&corner[0], &corner[1], &corner[2], &corner[3], x, next_y, &poly[3]);
            st[0].x = s;
            st[0].y = t;
            st[1].x = next_s;
            st[1].y = t;
            st[2].x = next_s;
            st[2].y = next_t;
            st[3].x = s;
            st[3].y = next_t;
            st[0].z = st[1].z = st[2].z = st[3].z = 0.0f;
            st[0].w = st[1].w = st[2].w = st[3].w = 1.0f;
            if (esp->field_0x13 != ESP_POS_2D) {
                ST4 cut = *(ST4*)st;

                if (EspCalcVertex3D(scr, poly, st, &esp->mat, 4)) {
                    EspTrans3D(esp, scr, st, color, tex);
                    count++;
                } else if (!(esp->flag & 0x10000)) {
                    int cut_num = EspCalcVertexScissor(poly, cut.v, &esp->mat, 4);

                    if (cut_num >= 3) {
                        EspTransFan(esp, cut_num, color, tex);
                    }
                }
            } else {
                if (EspCalcVertex2D(scr, poly, &esp->mat, 4)) {
                    EspTrans2D(esp, scr, st, color, tex);
                    count++;
                }
            }
            x += step_x;
            s += step_s;
        }
        y += step_x;
        t += step_s;
    }
    if (count > 0) {
        esp->otw.Close();
    }
}
