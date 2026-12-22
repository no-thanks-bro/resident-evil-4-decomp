/* GXSetChanCtrl: best 50.00%, class flow.
   Tried: switch with cases 0/4, 1/5 (compare tree too short), with 2, 3, 6, 7, 8 as empty cases too (becomes a table).
   Next: The tree of the game: 4; < 5: 1, 0; else >= 9 nothing, >= 6 nothing, 5. The loops: the base register is ps2gl + 64 * i with offsets 0x29C.., so light[i] is reached through another type or an inline of PS2GLOBAL, not as ps2gl.light[i]. */
void GXSetChanCtrl(int id, u8 enable, u32 amb_src, u32 mat_src, u32 mask, u32 diff_fn, u32 attn_fn)
{
    if (id == 0 || id == 4) {
        if (enable == 1) {
            ps2gl.light_mask = mask;
            for (u32 i = 0; i < 8; i++) {
                if (mask & (1 << i)) {
                    ps2gl.light[i].on = 1;
                } else {
                    ps2gl.light[i].on = 0;
                    ps2gl.light[i].a0 = 0.0f;
                    ps2gl.light[i].a1 = 0.0f;
                    ps2gl.light[i].a2 = 0.0f;
                    ps2gl.light[i].k2 = 0.0f;
                    ps2gl.light[i].k1 = 0.0f;
                    ps2gl.light[i].k0 = 1.0f;
                    ps2gl.light[i].color[0] = 0.0f;
                    ps2gl.light[i].color[1] = 0.0f;
                    ps2gl.light[i].color[2] = 0.0f;
                }
            }
        } else {
            for (u32 i = 0; i < 8; i++) {
                ps2gl.light[i].on = 0;
                ps2gl.light[i].a0 = 0.0f;
                ps2gl.light[i].a1 = 0.0f;
                ps2gl.light[i].a2 = 0.0f;
                ps2gl.light[i].k2 = 0.0f;
                ps2gl.light[i].k1 = 0.0f;
                ps2gl.light[i].k0 = 1.0f;
                ps2gl.light[i].color[0] = 0.0f;
                ps2gl.light[i].color[1] = 0.0f;
                ps2gl.light[i].color[2] = 0.0f;
            }
        }
    }
    switch (id) {
    case 0:
    case 4:
        ps2gl.chan[0].id = id;
        ps2gl.chan[0].amb_src = amb_src;
        ps2gl.chan[0].mat_src = mat_src;
        break;
    case 1:
    case 5:
        ps2gl.chan[1].id = id;
        ps2gl.chan[1].amb_src = amb_src;
        ps2gl.chan[1].mat_src = mat_src;
        break;
    }
}
