/* Em21NeckMove, em21: 97.92%, one instruction. The game reads wk->giant a second time after the test of hp (lw v0; beql; lh; blez; lw a0),
   so a label stood between them for cse. Tried about 35 forms of the condition: ||, nested, inline functions, bool, ?:, goto, do while, locals.
   Nearest: `if (giant && giant->hp <= 0) { player } else if (giant) { giant } else { player }` 98.97%: reads twice, but one test too many. */
/* Turns its head to the giant or the player. */
static void Em21NeckMove(cEm21* em)
{
    EM21_WORK* wk = &em->wk;
    cParts* target_parts;
    cParts* parts;
    Mtx mat;
    Vec d;
    float ang;

    target_parts = (wk->giant && wk->giant->hp > 0) ? wk->giant->getPartsPtr(0) : pPL->getPartsPtr(4);
    parts = em->getPartsPtr(4);
    if (wk->flag & 2) {
        ang = Muku(&em->pos, &parts->world, em->ang.y, RAD(60.0f));
        wk->neck_ang_y += Muku2(wk->neck_ang_y, ang, RAD(5.625f));
        PSVECSubtract(&target_parts->world, &parts->world, &d);
        ang = -Vu0Atan2f(d.y, SQRTF(d.x * d.x + d.z * d.z));
        if (ang > RAD(45.0f)) {
            ang = RAD(45.0f);
        }
        if (ang < -RAD(45.0f)) {
            ang = -RAD(45.0f);
        }
        wk->neck_ang_x += Muku2(wk->neck_ang_x, ang, RAD(5.625f));
    } else {
        wk->neck_ang_x *= 0.9f;
        wk->neck_ang_y *= 0.9f;
    }
    ang = wk->neck_ang_y * (1.0f / 3.0f);
    parts = em->getPartsPtr(3);
    parts->field_0x114 |= 0x40000000;
    parts->field_0x1b0.x = 0.0f;
    parts->field_0x1b0.y = ang;
    parts->field_0x1b0.z = 0.0f;
    parts = em->getPartsPtr(4);
    parts->field_0x114 |= 0x40000000;
    parts->field_0x1b0.x = 0.0f;
    parts->field_0x1b0.y = ang;
    parts->field_0x1b0.z = 0.0f;
    parts = em->getPartsPtr(5);
    parts->field_0x114 |= 0x40000000;
    parts->field_0x1b0.x = 0.0f;
    parts->field_0x1b0.y = ang;
    parts->field_0x1b0.z = 0.0f;
    ang = ABSF(wk->neck_ang_x);
    if (ang < 0.01f) {
        return;
    }
    ang = wk->neck_ang_x * (1.0f / 3.0f);
    parts = em->getPartsPtr(3);
    PSMTXRotRad(mat, 'x', ang);
    PSMTXConcat(parts->field_0x50, mat, parts->field_0x50);
    parts = em->getPartsPtr(4);
    PSMTXRotRad(mat, 'x', ang);
    PSMTXConcat(parts->field_0x50, mat, parts->field_0x50);
    parts = em->getPartsPtr(5);
    PSMTXRotRad(mat, 'x', ang);
    PSMTXConcat(parts->field_0x50, mat, parts->field_0x50);
}
