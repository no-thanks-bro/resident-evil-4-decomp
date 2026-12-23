/* getKeyAt, r206: 86.36%, flow. The original is a real loop (its label is aligned) whose two numbers 3 and 0xA3 stay inside, both in $v0;
   every plain loop moves them out into saved registers (24 instructions, 41%), a loop with goto keeps them but has no aligned label
   and one block more. Tried: about 80 forms with while, for, do, continue, key variable, numbers in a variable, inline checks of
   type and id. Next idea: a check in a header (sce_at.h) that other rooms use too; compare with their functions that look for an item. */
/* The place where the key lies. */
static SCE_AT_DATA* getKeyAt()
{
    SCE_AT_DATA* at = sceAtSetOtStart();
    SCE_AT_DATA* key;

again:
    at = sceAtGetOtAddr(at);
    key = NULL;
    if (at) {
        if (at->type != 3 || at->item.id != 0xA3) {
            goto again;
        }
        key = at;
    }
    return key;
}
