/* 88.00%, 24 of 25 instructions, [flow]: the game loads `*now` again and jumps to the common `return value`; ours returns at once.
   Tried: 7 forms (goto, else, do-while, `return *now`, int value). Next idea: a second variable for the result. */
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
