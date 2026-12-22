/* cEsp12::move: late load of pEffParentWorld behind the store to field_0xd8. Best 93.75% [order].
   Test with the compiler without the alias rule: MATCH, 80 of 80. Nothing else to do here. */
void cEsp12::move()
{
    ESP12_WORK* wk = &work;

    if (CommonMove()) {
        if (!AnmMove()) {
            PushEsp(this);
            return;
        }

        Vec world;
        u32 i;

        field_0xd8 = 1.0e8f;
        if (parent == pEffParentWorld) {
            world = pos;
        } else {
            PSMTXMultVec(parent->field_0x10, &pos, &world);
        }
        for (i = wk->num - 1; i != 0; i--) {
            *Esp3f_GetVecPtr(wk->line, i) = *Esp3f_GetVecPtr(wk->line, i - 1);
        }
        *Esp3f_GetVecPtr(wk->line, 0) = world;
    }
}
