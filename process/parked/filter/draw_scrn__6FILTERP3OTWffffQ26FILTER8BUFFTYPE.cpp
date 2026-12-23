/* FILTER::draw_scrn with floats: needs the asm helper PutST of FILTER09::draw_scrn, which is not allowed
   (process/parked/filter09/). Not compiled; read from the asm, the order of s and t in the four corners is still to be checked. */
void FILTER::draw_scrn(OTW* otw, f32 s0, f32 t0, f32 s1, f32 t1, BUFFTYPE dst)
{
    u16 w, h, top, bottom, fbw;
    if (dst < BUFF_SCREEN) {
        w = mEnv.width;
        h = mEnv.height;
        top = 0;
        bottom = h;
        fbw = mEnv.fbw;
    } else {
        w = 512;
        h = 448;
        top = mEnv.y;
        bottom = mEnv.h;
        fbw = 8;
    }
    u16 x = 0x700;
    u16 y = 0x720;
    for (u32 i = 0; i < fbw; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, top, bottom - 1), SCE_GS_SCISSOR_2);
        PutST(otw->vif1_ptr, s0, t0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0), SCE_GS_XYZ3);
        PutST(otw->vif1_ptr, s1, t0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + w) << 4, y << 4, 0), SCE_GS_XYZ3);
        PutST(otw->vif1_ptr, s0, t1);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, (y + h) << 4, 0), SCE_GS_XYZ2);
        PutST(otw->vif1_ptr, s1, t1);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + w) << 4, (y + h) << 4, 0), SCE_GS_XYZ2);
    }
}
