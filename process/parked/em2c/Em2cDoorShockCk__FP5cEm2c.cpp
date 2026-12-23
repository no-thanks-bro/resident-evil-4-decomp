/* The text below is a MATCH with the compiler copy of process/notes/S3_widths.md (constants of two widths not joined); 83.18% with the present one. */
/* Best: 98.2%, flow.
   Next: the test of hp above 300: the game has slti / bnel to the other branch and that branch behind the loop body; the rest matches. */
void Em2cDoorShockCk(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    Vec pos;

    if (wk->field_0x6bc) {
        return;
    }
    if ((u32)wk->field_0x68c >= 4) {
        return;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEmDoor* door = (cEmDoor*)EmMgr.fastAt(i);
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
        EM_DOOR_WORK* dwk = &door->wk;
        float ang = ABSF(Muku2(dwk->field_0x460, em->ang.y, PI));
        if (ang > RAD(45.0f) && ang < RAD(135.0f)) {
            continue;
        }
        PSMTXMultVec(dwk->field_0x4b0, &em->pos, &pos);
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
        if (pos.x > dwk->width) {
            continue;
        }
        if (pos.x < -dwk->width) {
            continue;
        }
        if (pos.y > 500.0f) {
            continue;
        }
        if (pos.y < -500.0f) {
            continue;
        }
        u32 open = door->ckOpen();
        if (open) {
            if (open < 4) {
                continue;
            }
        }
        if (door->hp > 300) {
            door->setShock(0, &em->pos, 0);
            door->hp -= 800;
            if (door->hp <= 0) {
                door->hp = 1;
            }
            wk->field_0x6bc = (u8)(Rnd() % 15) + 15;
            wk->field_0x6b8 = 150;
            if (em->r_no[0] == 1 && em->r_no[1] == 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        } else if (wk->flag & 0x800) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x19;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 9;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
        }
    }
}
