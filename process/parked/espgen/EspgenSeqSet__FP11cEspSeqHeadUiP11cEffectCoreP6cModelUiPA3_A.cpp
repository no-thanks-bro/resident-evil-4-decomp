/* EspgenSeqSet: 94.94% [flow]: all three `return 0` are one block in the game that
   stands behind the first test. Tried: nested ifs with one return 0 at the end, `if (EspgenSetFreeWork(...)) return 1;` first. */
/* Makes the generator of one line of an effect file. */
int EspgenSeqSet(cEspSeqHead* head, u32 no, cEffectCore* core, cModel* model, u32 parts_no, float ((*mat)[4])[4], tagVec* pos, tagVec* ang,
                 ESPSEQ_CONTROL* ctrl, int use_pos)
{
    cEspSeqTbl* tbl = &head->tbl[no];
    cEspgen* gen;

    if (GetEspgenIdMax() <= tbl->gen_id && tbl->gen_id != 0xFF) {
        return 0;
    }
    if (tbl->gen_id == 0xFF) {
        EspGenSetMoveLoop(tbl->gen_life);
        return 1;
    }
    if (!PullEspEspgen(&gen, core->field_0x00, core->field_0x02, core->field_0x04, core->owner, core->field_0x03, 0)) {
        return 0;
    }
    gen->id = tbl->gen_id;
    gen->field_0x0e = tbl->field_0x10a;
    if (!EspgenSetFreeWork(gen, tbl, head, model, parts_no, mat, pos, ang, ctrl, use_pos)) {
        PushEspgen(gen);
        return 0;
    }
    return 1;
}
