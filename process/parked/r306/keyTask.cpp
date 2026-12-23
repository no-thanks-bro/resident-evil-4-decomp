/* 70% (69 of 71 instructions), class code: only registers and one copy are missing. The original holds &cMes.mes[0] in two
   registers in front of the loop, `s3 = ...; s1 = s3`, one for each message; ours joins the two (loop.c, combine_movables).
   Tried: every mix of getMes(0) / mes[0] / ->height / getHeight(), a variable for the message or for y, inline functions, nested
   loops, continue; later 54 more (pointer variable, macro, while, goto, do, switch, nested forms): none better. `->line_space` in one of the two keeps two registers but one is then `cMes` without the 4.
   Later: 49 forms with small loops around the two messages and 144 pairs of accessor forms (`p += no`, reference, `cMes` as parameter): none.
   The loop dump (-dL) says: both addresses are "movables" with the same REG_EQUAL constant `cMes + 4`, so the second is matched with the first; the
   number 336 behind them is matched in the original too. The copy is made after the registers are given (the second `addiu` becomes a move), so in the
   original both were taken out of the SAME loop and not matched: the second must count as used outside of the loop, be set twice, or have no
   REG_EQUAL constant. Looking further: which form of the `else` branch does one of these three. A message in a small loop of its own does not move out twice. */
/* Waits until the player uses the card at the lock. */
static void keyTask()
{
    for (;;) {
        while (ItemMgr.check(0x84) != 1) {
            SceSleep(1);
        }
        if (Flg_ck(pG->field_0x1d0, 0)) {
            SndCall(6, 4, NULL, 0, 0, NULL);
            SceMesSet(4, 0, 1, 100, mesBottom());
            Flg_on(pG->door_flag, 18);
            SceAtDataReset(4);
            SceAtSetEnable(6, false);
        } else {
            SceMesSet(2, 0, 1, 100, mesBottom());
        }
    }
}
