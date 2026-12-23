/* 84.62% [order], same length. Left: the original computes `no & 7` before `no >> 3`; EspCoreKindOn, the same text with |=,
   matches. Tried: a pointer to the byte, the bit as u32, the bit turned round in its variable, `~(u8)(1 << ...)`.
   Needs the headers and helpers of src/eff_sys.cpp. */
static void EspCoreKindOff(u8 no)
{
    cEspSystem* sys = g_pEspSys;
    EspCoreKindCk(no);
    u8 bit = 1 << (no & 7);
    sys->core_kind_flag[no >> 3] &= ~bit;
}
