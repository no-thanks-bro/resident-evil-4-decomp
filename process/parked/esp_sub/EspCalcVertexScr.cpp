/* Tried without effect: 130 forms (order of operands, variables, pointers). Only the order of the constants taken out of the
 * loop differs: game 224, 1792, 1824, 0, 4/3; ours 224, 0, 4/3, 1792, 1824. Perhaps the first loop pass takes only some of them. */
/* EspCalcVertexScr, 91.51% (106 of 106 instructions): only the order of the constants in front of the loop is left
   (the game: 224, 1792, 1824, 0, 1.3333; ours: 224, 0, 1.3333, 1792, 1824), and with it three float registers.
   Decided: `Vec* p = &v[i];` in the loop (with `v[i].x` 1792 and 1824 stay in the loop: 80%).
   Tried without effect: the clamp as an inline function, sums in variables, other ways to write the 4:3 sum.
   Worse: 1792 and 1824 in variables or as arguments of an inline function (71%). */
int EspCalcVertexScr(int (*scr)[4], tagVec* poly, float ((*m)[4])[4], int num, bool wide)
{
    Vec v[4];

    if (num > 4) {
        num = 4;
    }
    EspCalcViewPos(poly, v, m, num);
    for (int i = 0; i < num; i++) {
        Vec* p = &v[i];

        if (wide) {
            p->y = (p->y - 224.0f) * (4.0f / 3.0f) + 224.0f;
        }
        p->x += 1792.0f;
        p->y += 1824.0f;
        if (p->x < 0.0f) {
            p->x = 0.0f;
        } else if (p->x > 4095.0f) {
            p->x = 4095.0f;
        }
        if (p->y < 0.0f) {
            p->y = 0.0f;
        } else if (p->y > 4095.0f) {
            p->y = 4095.0f;
        }
        scr[i][0] = (u32)p->x << 4;
        scr[i][1] = (u32)p->y << 4;
        scr[i][2] = 0xFFFFFF - ((u32)p->z << 4);
    }
    return 1;
}
