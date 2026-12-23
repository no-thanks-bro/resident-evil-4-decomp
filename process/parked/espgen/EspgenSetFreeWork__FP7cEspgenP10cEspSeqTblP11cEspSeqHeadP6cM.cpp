/* EspgenSetFreeWork: 91.25%, only the second `lbu id` is missing: the game reads gen->id again in the branch for 0x40 and more, ours keeps it.
   Tried in PushEspgen: else if, two ifs, the address looked up by an inline function, (u8)(id - 0x40), <= 0x3F, & 0x40. The same cause in
   PushEspgen, EspgenMove, EspgenTrans, EspgenSetFreeWork: one of them solved solves all four. */
int EspgenSetFreeWork(cEspgen* gen, cEspSeqTbl* tbl, cEspSeqHead* head, cModel* model, u32 parts_no, float ((*mat)[4])[4], tagVec* pos,
                      tagVec* ang, ESPSEQ_CONTROL* ctrl, int use_pos)
{
    int ret = 1;

    if (GetEspgenIdMax() > gen->id) {
        if (gen->id < 0x40) {
            ESPGEN_SET_FUNC func = EspgenSetFreeWorkTbl[gen->id];
            if (func) {
                ret = func(gen, tbl, head, model, parts_no, mat, pos, ang, ctrl, use_pos);
            }
        } else {
            ESPGEN_SET_FUNC_APP func = EspgenSetFreeWorkTblApp[gen->id - 0x40];
            if (func) {
                ret = func(gen, tbl, head, model, parts_no, mat, pos, ang, ctrl);
            }
        }
    }
    return ret;
}
