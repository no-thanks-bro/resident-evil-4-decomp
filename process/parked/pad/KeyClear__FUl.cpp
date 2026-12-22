/* 83.33%, late load: the load of pG in the first STA_OFF behind the stores to Key. This text matches without the alias rule
   (process/notes/F2_compiler.md). Tried: 52 forms (place and form of the two trigger statements, pointer, inline). */
void KeyClear(u64 mask)
{
    if (mask) {
        key_mask = mask;
    }
    Key.on &= key_mask;
    Key.trg &= key_mask;
    Key.rel &= key_mask;
    Key.rep &= key_mask;
    Key.rep2 &= key_mask;
    Key.trigger_l = 0;
    Key.trigger_r = 0;
    STA_OFF(STATUS_FLAG_11);
    STA_OFF(STATUS_FLAG_01);
    STA_OFF(STATUS_FLAG_02);
}
