/* 88.00%, 24 of 25 instructions, [flow]: the game loads `*now` again and jumps to the common `return value`; ours returns at once.
   Tried: about 200 forms (goto, else, do-while, loops, switch, `return *now`, a second variable, int / u8, the flag test and the
   step in inline functions). Something must make the compiler forget `*now` and `now` there without leaving an instruction. */
int cLightPath::movePath()
{
    u8 value = *now;

    if (value > 200) {
        if (flag & 1) {
            value = *now;
            return value;
        }
        now = top;
        value = *now;
    }
    if (flag & 2) {
        value = 200 - value;
    }
    now++;
    return value;
}
