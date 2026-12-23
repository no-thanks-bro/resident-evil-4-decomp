/* 99.7% (353 of 353 instructions, class code): one instruction. In front of the loop the game makes `ang = 0.0f` with
   `mtc1 $zero, $f21`, ours copies it from `add` (`mov.s $f21, $f22`), which was set to 0 a few lines above.
   A label between the two lines gives the game's instruction (tried with an inline function that tests its pointer:
   right there, but its `beqz; nop` is one test too many). So something stands between them that makes a label and no code.
   Tried without effect: empty `if`, `do { } while (0)`, `setMove(true)`, an inline function with a constant flag, the zeros as
   int / double / literal / in the loop, `for (ang = 0.0f, count = 0;;)`, other orders of the declarations.
   Next idea: what `add` and `pos_old` (never read) were for; perhaps a test of them whose text came to nothing. */
/* The player takes it, turns to the enemy and throws. */
void cLanternUnit::throwLantern(cLanternUnit* unit)
{
    Vec pos;
    Vec pos_old;
    float ang;
    int count;

    unit->state = STATE_THROW;
    unit->step = 0;
    pPL->beginEvent(0);
    pPL->atari_info.onSca();
    pPL->dmg_info.set(0, 0x80);
    unit->target = unit->getTargetPos(pos);
    pPL->cModel::motionSet(unit->motion[0], 10, 0, 1, 0);
    float add = 0.0f;
    unit->em->be_flag |= 0x20;
    pos_old = pos;
    ang = 0.0f;
    count = 0;
    for (;;) {
        if (!(PlGetStatus() & 0x20000) || MotionGetState(pPL) == 4) {
            goto end;
        }
        if (unit->target) {
            pos = unit->target->pos;
        }
        switch (unit->step) {
        case 0:
            ang = Muku(&pPL->pos, &unit->em->pos, pPL->ang.y, PI);
            pPL->ang.y = LIMIT_ANGLE(ang + pPL->ang.y);
            unit->step++;
        case 1:
            if (MotionCheckCrossFrame(&pPL->motion, 10.0f) == 1) {
                Vec em_pos = { -132.59999f, -245.22f, -174.37f };
                Vec em_ang = { 1.5118269f, -0.35282877f, -1.6762177f };

                unit->em->pos = em_pos;
                unit->em->ang = em_ang;
                unit->em->setParent(pPL, 10, 0);
                count = 0;
                unit->step++;
                float pl_ang = LIMIT_ANGLE(add + pPL->ang.y);
                ang = Muku(&pPL->pos, &pos, pl_ang, PI) / 15.0f;
                pos_old = pos;
            }
            break;
        case 2:
            pPL->ang.y = LIMIT_ANGLE(ang + pPL->ang.y);
            if (count == 15) {
                unit->step++;
            }
            count++;
            break;
        case 3:
            if (MotionCheckCrossFrame(&pPL->motion, 33.0f) == 1) {
                unit->setThrowLantern(pos);
                SndCall(1, 0xF, NULL, 0, 0, NULL);
                SndCall(1, 0x11, NULL, 0, 0, NULL);
                unit->state = STATE_END;
                unit->step++;
            }
            break;
        case 4:
            break;
        }
        if (unit->em) {
            unit->em->matUpdate();
        }
        SceSleep(1);
    }
end:
    pPL->dmg_info.clear();
    pPL->endEvent(2);
    SceExit();
}

