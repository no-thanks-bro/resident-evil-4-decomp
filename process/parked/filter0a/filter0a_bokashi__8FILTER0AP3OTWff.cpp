/* FILTER0A::filter0a_bokashi: MATCH, only to be put into src/filter0a.cpp. One variable num for the width of the picture and later for the number of strips. */
/* Adds the small picture to the larger one, moved by dx, dy. */
void FILTER0A::filter0a_bokashi(OTW* otw, f32 dx, f32 dy)
{
    u16 tw = Calc_twh((u32)Screen.w / 8);
    u16 th = Calc_twh((u32)Screen.h / 8);
    u16 tbw = (u32)Screen.w / 8 / 64;
    u16 tbp = mEnv.tbp[2];
    u32 num = (u32)Screen.w / 4;
    u16 fbw = num / 64;
    u16 fbp = mEnv.fbp[3];
    u16 x = 0x800 - (u32)Screen.w / 4;
    u16 y = 0x800 - (u32)Screen.h / 4;

    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(fbp, fbw, 0, 0), SCE_GS_FRAME_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_XYOFFSET(x << 4, y << 4), SCE_GS_XYOFFSET_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 0, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, (u32)Screen.w / 8 - 1, 0, (u32)Screen.h / 8 - 1), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(tbp, tbw, 0, tw, th, 1, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 2, 1, 0x30), SCE_GS_ALPHA_2);

    f32 left = dx + 0.0f;
    f32 right = dx + 1.0f;
    f32 top = dy + 0.0f;
    f32 bottom = 1.0f;
    for (int i = 0; i < th; i++) {
        bottom *= 2.0f;
    }
    bottom = ((u32)Screen.h / 8) / bottom + dy;
    num = (u32)Screen.w / 4 / 64;
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, (u32)Screen.h / 4 - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, *(u32*)&left, *(u32*)&top, SCE_GS_ST, 0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, *(u32*)&right, *(u32*)&bottom, SCE_GS_ST, 0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + (u32)Screen.w / 4) << 4, (y + (u32)Screen.h / 4) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }
}

