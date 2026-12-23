/* Best: 47.4%, code: the game keeps the pointer twice (s0 in front of the constructor, s1 behind it).
   Next: the operator new with a place, or an inline function around it, that returns the pointer through a variable; the function is the same in em2d. */
void Em2cInit(cEm* em)
{
    cEm2c* e = new (em) cEm2c;

    e->motion.state |= 0x800000;
}
