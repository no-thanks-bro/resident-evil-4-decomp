/* The text below is a MATCH with the compiler copy of process/notes/S3_widths.md (constants of two widths not joined); em10 82.92% with the present one. */
// Em10DoorCk (em10 0x35078, em40 0x581a0): MATCH at -O0, 82.92% at -O1 [calls].
// One cause at -O1: the constant 1 (`ckOpen() == 1`, `r_no[0] = 1`) is moved out of the loop into $s7, the game loads it each time.
// All else follows from it (`if (Em10OtherWaitCk(em) == true)`, wrong at -O0, leaves only that difference).
// No change from: door, dw, pos, i, dis, ang in and outside the loop, order of default / case 0, `return false` or `else` in the
// cases, without case 3, a variable or another width for the state, the other text of ABSF (process/notes/S2_helpers.md).
// Next: what makes the loop longer for the compiler, or the uses of the constant fewer, with the same -O0 code.

bool Em10DoorCk(cEm10* em, u32 mode)
{
    EM10_WORK* wk = &em->wk;
    EM_DOOR_WORK* dw;
    cEmDoor* door;

    if (wk->field_0x364 % 15 != 9) {
        return false;
    }
    if (wk->field_0x3a8) {
        mode = 1;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        door = (cEmDoor*)EmMgr.fastAt(i);
        if (!door->isAlive()) {
            continue;
        }
        if (door->id != 0x51) {
            continue;
        }
        if (door->hp <= 0) {
            continue;
        }
        float dis = SQ_DIST(&em->pos, &door->pos);
        if (dis > 6250000.0f) {
            continue;
        }
        dw = &door->wk;
        Vec pos;
        float ang = Muku2(dw->field_0x460, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang > RAD(45.0f) && ang < RAD(135.0f)) {
            continue;
        }
        PSMTXMultVec(dw->field_0x4b0, &em->pos, &pos);
        if (ang < RAD(90.0f)) {
            if (pos.z > 0.0f) {
                continue;
            }
            if (pos.z < -800.0f) {
                continue;
            }
        } else {
            if (pos.z < 0.0f) {
                continue;
            }
            if (pos.z > 800.0f) {
                continue;
            }
        }
        if (pos.x > dw->width) {
            continue;
        }
        if (pos.x < -dw->width) {
            continue;
        }
        if (pos.y > 500.0f) {
            continue;
        }
        if (pos.y < -500.0f) {
            continue;
        }
        switch (door->ckOpen()) {
        default:
        case 0:
            if (wk->flag & 0x4000) {
                door->setOpen(&em->pos, 0, 0, 0);
                return true;
            }
            if (em->pl_dist < 25000000.0f && mode == 0) {
                if (Em10OtherWaitCk(em)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x3D;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return true;
                }
            } else {
                door->setOpen(&em->pos, 0, 0, 0);
            }
            break;
        case 1:
            break;
        case 2:
            if (wk->flag & 0x4000) {
                door->setOpen(&em->pos, 0, 0, 0);
                return true;
            }
            if (Em10OtherWaitCk(em)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x3D;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
            break;
        case 3:
            break;
        }
        return false;
    }
    return false;
}
