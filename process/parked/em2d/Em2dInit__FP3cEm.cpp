/* Best: 47.4%, code: the game keeps the pointer twice (s0 in front of the constructor, s1 behind it).
   Tried: `EmMgr.cknew<cEm2d>(em)`, `new (em) cEm2d` with 7 ways to take the pointer, the line in the constructor in 5 forms.
   Next: what ends the block between the copy and the constructor, so that the two pointers stay apart; the same function is in em2c. */
void Em2dInit(cEm* em)
{
    cEm2d* e = EmMgr.cknew<cEm2d>(em);

    e->motion.state |= 0x800000;
}
