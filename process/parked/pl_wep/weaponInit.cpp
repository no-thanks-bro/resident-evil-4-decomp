/* 77.6% [flow], 49 instructions, the original 48. Left: the original loads the constant 1 (for r_no[3]) in front of the
   test of r_no[0] and r_no[1], in the slot of the branch behind STA_CK; ours loads it in the last block.
   Tried: the 1 in a local (u8, int, u32, bool) before or inside the first `if`, a flag that is cleared, an inline
   function for the condition, return early, setRno() against four lines, all orders of the lines at the end.
   Next idea: what makes a constant live across the label of the `||`: a second use of 1 in the condition. */
void cPlayer::weaponInit()
{
    for (u32 i = 0; i < 95; i++) {
        field_0x528[i] = 0;
    }
    if (WeaponInitFunc) {
        WeaponInitFunc(this);
    }
    if (!STA_CK(STATUS_FLAG_2A)) {
        if (r_no[0] != 0 || r_no[1] != 0x11 || r_no[2] == 0x14) {
            Flg_off(&field_0x524, 25);
            setRno(0, 0, 0, 1);
            field_0x621 = 0;
            field_0x620 = 0;
        }
    }
}
