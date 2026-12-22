/* Best 70.6 % (flow). The game: `daddu v1,v0; beql v1,a0,+1; addiu v1,v0,0x101`, no andi: r is 32 bits wide there, but then
   our compiler always makes a movz/movn of `if (r == old) r += 0x101`. With u16 r the branch stays, with an andi too many.
   Tried (about 700 forms): u8/u16/u32/s32/u64/s64 for old and r, bytes apart, while / goto / ?: / two stores, return types.
   Next idea: what else stops the conditional move (a second instruction in the branch that disappears later). */
extern u16 Random;

u8 Rnd()
{
    u16 old = Random;
    u32 a = old;
    u32 r = (((a >> 1) + (a >> 8)) & 0xff) << 8 | ((a >> 1) & 0xff);

    if (r == old) {
        r += 0x101;
    }
    Random = r;
    return r >> 8;
}
