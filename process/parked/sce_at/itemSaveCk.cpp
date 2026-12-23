/* 65.62% [flow], 32 instructions, the game 29: `return 1` of kind 8 is shared with the switch. `||` for the two kinds gave 31%. Not tried: a switch over eff_type. */
/* The item stays where it is when the player leaves the room */
static int itemSaveCk(u16 id, s8 eff_type)
{
    if (eff_type == 7) {
        return 1;
    }
    if (eff_type == 8) {
        return 1;
    }
    switch (itemKind(id)) {
    case 5:
    case 7:
    case 14:
        return 1;
    }
    return 0;
}
