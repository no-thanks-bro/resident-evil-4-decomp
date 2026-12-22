/* convertStick__FUcUc, 0x255b08 (static, no name in the game; the name is ours). Best 76.47%, [code]: 15 instructions, the original 17.
   The original keeps `andi a1, v0, 0xff` after the subtraction and has a dead `sll v0, a1, 24` in front of `li v0, 0x7F`: the sign
   extension of `value` is begun before the subtraction and its `sra` is gone. Tried: about 1000 forms (casts, s8 / int / char helpers
   variables, ~ / ^ 0xFF / 0xFF -, ternary, union, references, -O1). Next: `value` must have a second use that disappears late
   (it keeps the `andi` alive): a comparison that is always true or false, or an inline function with an s8 parameter. */
/* The value of a stick's axis as the GameCube has it: 0 in the middle, up and right positive. */
static s8 convertStick(u8 vertical, u8 value)
{
    if (value == 0x80) {
        return 0;
    }
    if (vertical) {
        value = ~value;
    }
    value = 0x7F - value;
    return value;
}
