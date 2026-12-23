/* Best 75%, flow. The game tests is_set == 1 with beql and returns 0 in two places that are not joined. Tried: early return, nested
   ifs, else if, ?:. Next: tools/variants.py on the forms of the two "return false". */

bool cEmWrap::isAlive()
{
    if (is_set != true) {
        return false;
    } else if (em != NULL) {
        return em->isAlive();
    } else {
        return false;
    }
}
