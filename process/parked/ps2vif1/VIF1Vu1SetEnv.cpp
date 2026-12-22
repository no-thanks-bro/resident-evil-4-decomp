/* VIF1Vu1SetEnv, build_model_trans_packet: no match yet, VIF1Vu1SetEnv 83% (order: the game makes the 0 before 0x70000001), the other 16% with
   the forms below; the number of instructions is right in both (30, 83). With plain C++ in place of the two others 30% and 14%.
   The first helper is allowed and stands in include/vu0packet.h. The two others (four words: sw, sw, sw, sw, addiu;
   sd, sw, sw, addiu) are ordinary instructions that tools/check_rules.py does not allow: they need the user's yes. */
inline void AddQuad(u64*& p, u64 lo, u64 hi)
{
    asm("sd %1, 0(%0)\n"
        "sd %2, 8(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(p) : "r"(lo), "r"(hi), "0"(p) : "memory");
}

inline void AddQuad(u64*& p, u32 x, u32 y, u32 z, u32 w)
{
    asm("sw %1, 0(%0)\n"
        "sw %2, 4(%0)\n"
        "sw %3, 8(%0)\n"
        "sw %4, 12(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(p) : "r"(x), "r"(y), "r"(z), "r"(w), "0"(p) : "memory");
}

inline void AddQuad(u64*& p, u64 lo, u32 z, u32 w)
{
    asm("sd %1, 0(%0)\n"
        "sw %2, 8(%0)\n"
        "sw %3, 12(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(p) : "r"(lo), "r"(z), "r"(w), "0"(p) : "memory");
}

/* The double buffer of the vector unit 1 */
void PS2VIF1::VIF1Vu1SetEnv(u32 base, u32 offset)
{
    u64 packet[4] __attribute__((aligned(16)));
    u64* p = packet;

    AddQuad(p, 0x70000001, 0);
    AddQuad(p, 0, 0x10000000, 0x3000000 | base, 0x2000000 | offset);
    PS2DMA::ExecVIF1((u32)packet, false);
    PS2DMA::SyncPath();
}

/* The packet that sets the registers for models. */
void PS2VIF1::build_model_trans_packet()
{
    u64* p;

    gs_setting = (u32)modelPacket;
    p = (u64*)UNCACHED(gs_setting);
    AddQuad(p, 0x60000008, 0x11000000, 0x50000005);
    AddQuad(p, 0x1000000000008004, 0xE);
    AddQuad(p, 0, 0x7F);
    AddQuad(p, 0x310000E0, 0x4E);
    AddQuad(p, 0x60, 0x14);
    AddQuad(p, 0x3F0003F00, 0x8);
    AddQuad(p, 0, 0, 0x13000000, 0x50000002);
    AddQuad(p, 0x1000000000008001, 0xE);
    AddQuad(p, 0, 0x3F);
}
