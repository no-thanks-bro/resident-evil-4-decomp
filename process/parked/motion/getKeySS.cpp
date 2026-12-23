/* getKeySS: 94.12% [regs]: key is copied to t2 in the game, to t1 in ours; nothing else differs.
   Tried: the pointers shared by both halves, arrays instead of pointers, an early return, a copy of key.
   Nor do: a sixth form of the index, a struct for a key, a copy of key, KEY_FLOAT tmp in either half.
   t1 must be in use where key is live, by something that leaves no instruction.
   `tools/permute.py` for 5 minutes, 20470 versions: nothing better. */
static void getKeySS(u32 key, int from, int to, f32* value, f32* tangent)
{
    if (key_is_aligned) {
        s16* a = (s16*)(from * 6 + key);
        s16* b = (s16*)(to * 6 + key);
        value[0] = a[0] * 0.0001f;
        value[1] = b[0] * 0.0001f;
        tangent[0] = a[2] * 0.0001f;
        tangent[1] = b[1] * 0.0001f;
    } else {
        u8* a = (u8*)(from * 6 + key);
        u8* b = (u8*)(to * 6 + key);
        READ_SHORT(value[0], a);
        READ_SHORT(value[1], b);
        READ_SHORT(tangent[0], a + 4);
        READ_SHORT(tangent[1], b + 2);
    }
}
