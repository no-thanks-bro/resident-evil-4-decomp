/* EmSetDie__FP3cEm: late load of pG, behind the store to motion.state: 88.37%, everything else fits. */
void EmSetDie(cEm* em)
{
    em->motion.state &= ~0x2000000;
    if (!CkEmDie(em->list_no)) {
        SetEmDie(em->list_no);
    }
}
