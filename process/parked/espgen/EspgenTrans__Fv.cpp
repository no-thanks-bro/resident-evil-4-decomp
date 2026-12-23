/* EspgenTrans: 91.80%, only the second `lbu id` is missing: the game reads gen->id again in the branch for 0x40 and more, ours keeps it.
   Tried in PushEspgen: else if, two ifs, the address looked up by an inline function, (u8)(id - 0x40), <= 0x3F, & 0x40. The same cause in
   PushEspgen, EspgenMove, EspgenTrans, EspgenSetFreeWork: one of them solved solves all four. */
int EspgenTrans()
{
    cEspgen* gen = espgen_array;

    for (u32 i = 0; i < espgen_num; i++, gen++) {
        if (gen->moved && GetEspgenIdMax() > gen->id) {
            if (gen->id < 0x40) {
                ESPGEN_FUNC func = EspgenTransTbl[gen->id];
                if (func) {
                    func(gen);
                }
            } else {
                ESPGEN_FUNC func = EspgenTransTblApp[gen->id - 0x40];
                if (func) {
                    func(gen);
                }
            }
        }
    }
    return 1;
}
