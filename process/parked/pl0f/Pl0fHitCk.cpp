/* Pl0fHitCk, pl0f:0x4938, 146 instructions, 87.67%: same operations but for two places.
 * 1. The second value of the first call: the original has v1 = aim, a2 = 1, movz a2,v1 (two variables), ours merges
 *    them into movn a2,1.
 * 2. In the loop over the objects ours takes the constant 0x1C out of the loop, the original loads it at each turn
 *    (more instructions in the loop when the compiler decides?). All other rows follow from these two.
 * Found: `p` declared once for both loops gives it the register a1; an inline function with two returns gives movz.
 * Tried (180 + 140 forms): order and nesting of the tests, size, inline distance checks, aim in a variable or in an
 * inline function with the monster's flag. Next: the RTL dumps of loop.c for the count that decides about 0x1C.
 */
/* Has it hit the monster or an island? */
static int Pl0fHitCk(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;
    PL0F_POINT* p;
    u32 i;
    u32 j;

    for (i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* boss = EmMgr.fastAt(i);

        if (boss->isAlive() && boss->id == 0x2F && boss->hp > 0) {
            for (j = 0; j < 2; j++) {
                Vec hit;

                p = &wk->point[j];
                if (EmYarareContactCk(boss, &p->pos, 800.0f, &hit)) {
                    int back = BoatAimCk();

                    if (boss->field_0x4ac & 4) {
                        back = 1;
                    }
                    Pl0fHitBack(em, &hit, back);
                    return 1;
                }
            }
        }
    }
    for (i = 0; i < ObjMgr.getArrayNum(); i++) {
        cObj* obj = ObjMgr.fastAt(i);

        if (obj->isAlive() && obj->id == 0x1C) {
            float size = obj->sca.x * 1800.0f;

            for (j = 0; j < 2; j++) {
                p = &wk->point[j];
                if (SQ_DIST_XZ(&p->pos, &obj->pos) < size * size) {
                    ((cObj1c*)obj)->setCrash();
                    Pl0fHitBack(em, &obj->pos, BoatAimCk());
                    return 1;
                }
            }
        }
    }
    return 0;
}
