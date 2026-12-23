/* Em21EscapeCall, em21: 87.88%, code. Two widths: `li 1` for the compare of r_no[0] and for the store stand in two registers, ours in one
   (process/notes/S3_widths.md); waits for the decision on the compiler. The flow is right (order of the tests 4, 0, 2).
   Also tried: setRno, inline setters with u8, int and u32, an inline check, a switch. With this text in place all other bytes of the module
   are the game's, its data too: only this function is missing. */
/* The other dogs near it run away too. */
static void Em21EscapeCall(cEm21* em)
{
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* p = EmMgr.at(i);

        if (!(p->be_flag & 1)) {
            continue;
        }
        if (!(p->be_flag & 0x20)) {
            continue;
        }
        if (p->id != 0x21) {
            continue;
        }
        if (p->hp <= 0) {
            continue;
        }
        if (p == em) {
            continue;
        }
        if (p->r_no[0] != 1) {
            continue;
        }
        if (p->r_no[1] != 4 && p->r_no[1] != 0 && p->r_no[1] != 2) {
            continue;
        }
        if (SQ_DIST_XZ(&em->pos, &p->pos) > 9000000.0f) {
            continue;
        }
        p->r_no[0] = 1;
        p->r_no[1] = 3;
        p->r_no[2] = 0;
        p->r_no[3] = 0;
    }
}
