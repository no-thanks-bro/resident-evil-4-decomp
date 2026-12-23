/* MATCH with the helper below, which is not allowed yet (a new asm helper: lq x4 into $8-$11, sq x4, the pointer 64 further).
   No struct assignment, memcpy or copy through variables gives it (process/leads.md, ps2trans).
   Next: when the helper is allowed, put it into include/vu0packet.h and this function in place of its INCLUDE_ASM line. */
inline void PutMatrix(u128 *&p, const Mtx m)
{
    asm("lq $8, 0x00(%1)\n"
        "lq $9, 0x10(%1)\n"
        "lq $10, 0x20(%1)\n"
        "lq $11, 0x30(%1)\n"
        "sq $8, 0x00(%0)\n"
        "sq $9, 0x10(%0)\n"
        "sq $10, 0x20(%0)\n"
        "sq $11, 0x30(%0)\n"
        "addiu %0, %0, 64"
        : "=&r"(p) : "r"(m), "0"(p) : "$8", "$9", "$10", "$11", "memory");
}

inline void AppendMatrix(OTW* otw, const Mtx m)
{
    u128* p = otw->vif1_ptr;
    PutMatrix(p, m);
    otw->vif1_ptr = p;
}

/* The matrices of the camera, and the registers that stay the same for all models. */
void Trans_before()
{
    ps2gl.clip_matrix(ZNEAR, ZFAR);
    CameraCurrentProjection();
    if (SYS_CK(SYSTEM_FLAG_14)) {
        pG->status_flag[3] |= 0x10000000;
        SetScissorState();
    }
    OTW otw;
    otw.Open();
    AppendQuad(&otw, DMA_CNT(18), 0x01000404, 0x6C080000);
    AppendMatrix(&otw, ps2gl.proj);
    AppendMatrix(&otw, ps2gl.clip);
    AppendQuad(&otw, 0, 0, 0x01000404, 0x6C04034E);
    AppendMatrix(&otw, ps2gl.screen);
    AppendQuad(&otw, 0, 0, VIF_FLUSHE, VIF_DIRECT(4));
    AppendQuad(&otw, SCE_GIF_SET_TAG(3, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(&otw, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1);
    AppendQuad(&otw, SCE_GS_SET_CLAMP(0, 0, 0x3F0, 0, 0x3F0, 0), SCE_GS_CLAMP_1);
    AppendQuad(&otw, SCE_GS_SET_CLAMP(0, 0, 0x3F0, 0, 0x3F0, 0), SCE_GS_CLAMP_2);
    otw.Close();
}
