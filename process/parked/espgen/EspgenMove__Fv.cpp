/* EspgenMove: 97.09%, only the second `lbu id` is missing: the game reads gen->id again in the branch for 0x40 and more, ours keeps it.
   Tried in PushEspgen: else if, two ifs, the address looked up by an inline function, (u8)(id - 0x40), <= 0x3F, & 0x40. The same cause in
   PushEspgen, EspgenMove, EspgenTrans, EspgenSetFreeWork: one of them solved solves all four. */
int EspgenMove()
{
    cEspgen* gen = espgen_array;
    bool stop = STA_CK(STATUS_FLAG_3E) != 0;

    for (u32 i = 0; i < espgen_num; i++, gen++) {
        gen->moved = 0;
        if (gen->be_flag & 2) {
            gen->be_flag &= ~3;
            continue;
        }
        if (!ESPGEN_IsActive(gen)) {
            continue;
        }
        if (GetEspgenIdMax() > gen->id) {
            if (stop && !(gen->core.field_0x00 & 0x8000)) {
                continue;
            }
            if (gen->id < 0x40) {
                EspgenMoveTbl[gen->id](gen);
            } else {
                EspgenMoveTblApp[gen->id - 0x40](gen);
            }
            if (!(gen->be_flag & 2)) {
                gen->moved = 1;
            }
        }
    }
    return 1;
}
