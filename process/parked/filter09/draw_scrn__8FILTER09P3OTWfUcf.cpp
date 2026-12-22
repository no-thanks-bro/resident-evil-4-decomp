/* FILTER09::draw_scrn: not a match yet (46%), everything else of the unit is done. Needs the helper PutST below (instructions
   seen in the asm; ordinary ones, a seventh helper, not allowed so far). Open besides it: the two calls of __fixunssfdi for 112.0f
   and 224.0f (the constants are not folded in the game: they reached the conversion as variables whose value the compiler did not
   know there; tried without success: literals, products of w and h as float or int, 288 versions), y = 0x720 is loaded again inside the loop in the game (no register left for it). dx, dy, bottom before the loop: right. */
inline void PutST(u128 *&p, f32 s, f32 t)
{
    asm("lw $8, 0(%2)\n"
        "lw $9, 0(%3)\n"
        "sw $8, 0(%0)\n"
        "sw $9, 4(%0)\n"
        "sd %4, 8(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(p) : "0"(p), "r"(&s), "r"(&t), "r"(SCE_GS_ST) : "$8", "$9", "memory");
}
/* Draws the picture over the screen, larger by grow at each side. */
void FILTER09::draw_scrn(OTW* otw, f32 z, u8 alpha, f32 grow)
{
    u32 x = 0x700;
    u32 y = 0x720;
    f32 fbp = 112.0f;
    f32 zbp = 224.0f;

    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(fbp, 8, 0, 0xFF000000), SCE_GS_FRAME_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ZBUF(zbp, 0x31, 1), SCE_GS_ZBUF_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEST(1, 1, 0, 3, 0, 0, 1, 1), SCE_GS_TEST_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, 511, 0, 447), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(mEnv.tbp[0], mEnv.fbw, 0, mEnv.tw, mEnv.th, 0, 0, 0, 0, 0, 0, 0), SCE_GS_TEX0_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 1, 0), SCE_GS_PRIM);
    f32 bottom = 0.875f;
    f32 dx = grow * 0.8f;
    f32 dy = grow * (448.0f / 480.0f);
    for (u32 i = 0; i < 8; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, mEnv.y, mEnv.h - 1), SCE_GS_SCISSOR_2);
        PutST(otw->vif1_ptr, 0.0f, 0.0f);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x - (u32)dx) << 4, (y - (u32)dy) << 4, z), SCE_GS_XYZ3);
        PutST(otw->vif1_ptr, 1.0f, 0.0f);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + 512 + (u32)dx) << 4, (y - (u32)dy) << 4, z), SCE_GS_XYZ3);
        PutST(otw->vif1_ptr, 0.0f, bottom);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x - (u32)dx) << 4, (y + 448 + (u32)dy) << 4, z), SCE_GS_XYZ2);
        PutST(otw->vif1_ptr, 1.0f, bottom);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + 512 + (u32)dx) << 4, (y + 448 + (u32)dy) << 4, z), SCE_GS_XYZ2);
    }
}
