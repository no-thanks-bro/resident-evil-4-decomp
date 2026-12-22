/* GSWait__6PS2DMA, 0x2517e0. MATCH with the helper below, which tools/check_rules.py does not allow: its three
   instructions are ordinary ones. It is what the original had: `sd, sd, addiu 16` always stand together, and the
   pointer goes to 0(sp) after each, as after PutQuad() (vu0packet.h). In plain C the pointer never goes to the stack
   (best 67%: 13 forms: reference, pointer, class, union, returned pointer, volatile).
   The same helper stands in 20 functions: create_screen_tex, create_screen_tex_sci (eff_sys), EspTransMesh, 0x20a000 (fade),
   gif_end__6FILTERP3OTW, 0x2206d8 (id_tex), 5 of light, otw_copy_buffer, otw_draw_env (ps2_dealtim2), 0x2564a8 (ps2sofdec),
   VIF1Vu1SetEnv, build_model_trans_packet (ps2vif1, 7 times), 0x282c78 (cloth), Esp03_Trans, Esp04_Trans.
   Next: when the helper is allowed (say as a second PutQuad for u64 in vu0packet.h), put this into src/ps2_dma.cpp. */
static u64 finishPacket[8] __attribute__((aligned(64)));

inline void AddQuad(u64*& p, u64 lo, u64 hi)
{
    asm("sd %1, 0(%0)\n"
        "sd %2, 8(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(p) : "r"(lo), "r"(hi), "0"(p) : "memory");
}

/* Waits until everything sent to the graphics synthesizer is drawn. */
void PS2DMA::GSWait()
{
    u64* packet = (u64*)UNCACHED(finishPacket);
    u64* p = packet;

    AddQuad(p, 0x1000000000008002, 0xE);
    AddQuad(p, 0, 0x3F);
    AddQuad(p, 0, 0x61);
    while (*D2_CHCR & CHCR_STR) {
    }
    *GS_CSR = CSR_FINISH;
    *D2_QWC = 3;
    *D2_MADR = (u32)packet & 0xFFFFFFF;
    *D2_CHCR = 0x101;
    SyncL();
    SyncP();
    while (*D2_CHCR & CHCR_STR) {
    }
    while (!(*GS_CSR & CSR_FINISH)) {
    }
}
