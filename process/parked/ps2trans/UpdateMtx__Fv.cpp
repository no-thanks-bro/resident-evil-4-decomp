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

/* The matrices of the camera again, after they changed in the middle of the picture. */
void UpdateMtx()
{
    ps2gl.clip_matrix(ZNEAR, ZFAR);
    CameraCurrentProjection();
    OTW otw;
    otw.Open();
    u64 nop = 0;
    AppendQuad(&otw, DMA_CNT(9), nop);
    AppendQuad(&otw, 0, 0x10000000, 0x01000404, 0x6C080000);
    AppendMatrix(&otw, ps2gl.proj);
    AppendMatrix(&otw, ps2gl.clip);
    otw.Close();
}
