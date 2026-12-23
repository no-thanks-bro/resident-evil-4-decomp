/* PushEspgen: 77.27%, only the second `lbu id` is missing: the game reads gen->id again in the branch for 0x40 and more, ours keeps it.
   Tried in PushEspgen: else if, two ifs, the address looked up by an inline function, (u8)(id - 0x40), <= 0x3F, & 0x40. The same cause in
   PushEspgen, EspgenMove, EspgenTrans, EspgenSetFreeWork: one of them solved solves all four. */
void PushEspgen(cEspgen* gen)
{
    if (gen->be_flag & 1 && !(gen->be_flag & 2)) {
        gen->be_flag |= 2;
        if (GetEspgenIdMax() > gen->id) {
            if (gen->id < 0x40) {
                ESPGEN_FUNC func = EspgenDestructTbl[gen->id];
                if (func) {
                    func(gen);
                }
            } else {
                ESPGEN_FUNC func = EspgenDestructTblApp[gen->id - 0x40];
                if (func) {
                    func(gen);
                }
            }
        }
    }
}
