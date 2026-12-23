/* 80% [regs], same length: the original has found, old, i, pos in $s1 to $s4, ours i, found, old, pos.
   `range` in the middle of the parameters is an advance (it was 74% at the end). Tried: for, while, do, goto; int and u32 i;
   continue against nested; three forms of the end. Next idea: something that uses `i` less or keeps it longer.
   When it is in: this and isLockTarget become static again.
   Numbers of .lreg: i 9 uses / 54 long (0.50), found 6 / 30 (0.40), old 6 / 35 (0.34), pos 6 / 36 (0.33). The game's order found, old, i, pos needs 8 uses
   for found and for old: one more each inside the loop that leaves no instruction. 600 forms of loop, tests and end compiled, none has them. */
/* The best target but for the old one, which is taken when there is no other. */
static cEm* searchEm(Vec* pos, float range, cEm* old)
{
    cEm* found = NULL;
    float min = 1e12f;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (em != old && isLockTarget(em, pos)) {
            float dist = rangeDist(pos, em, range);
            if (dist < min) {
                found = em;
                min = dist;
            }
        }
    }
    if (!found && old) {
        if (isLockTarget(old, pos)) {
            found = old;
        }
    }
    return found;
}
