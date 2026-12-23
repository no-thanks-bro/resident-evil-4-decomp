/* Best: 54.8%, flow.
   Next: the game has the code of se_no 1 and 2 once, with only the number of the part (18, 22) loaded before: a variable for the part and one common call, or the cases in another order. */
void Em2cFootMove(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    cParts* parts;

    if (em->motion.se_no == 0) {
        return;
    }
    if (em->field_0x11d != 0) {
        return;
    }
    switch (em->motion.se_no) {
    default:
        break;
    case 1:
        parts = em->getPartsPtr(18);
        em->getPartsPtr(0);
        if (wk->field_0x6a0.y < 0.0f) {
            EstSet(NULL, -1, &parts->world, NULL, 0x24, 0xD, 0, 0, NULL, NULL);
        }
        break;
    case 2:
        parts = em->getPartsPtr(22);
        em->getPartsPtr(0);
        if (wk->field_0x6a0.y < 0.0f) {
            EstSet(NULL, -1, &parts->world, NULL, 0x24, 0xD, 0, 0, NULL, NULL);
        }
        break;
    case 5:
        em->motion.se_no = 0;
        Em2cFootEffSet(em, 0);
        break;
    case 6:
        em->motion.se_no = 0;
        Em2cHandSeCall(em);
        break;
    case 15:
        em->motion.se_no = 0;
        Em2cBodySeCall(em);
        break;
    }
}
