/* Best: 98.43% (190 of 191 instructions), class code: `pl` is not loaded again behind ABSF.
   Matches as it stands when the asm of ABSF (vu0math.h) also names "memory" (tried in a lane, taken back:
   the text is fixed in tools/check_rules.py). The same reason as Em10ActBtnCk. Next: put it in when ABSF is changed. */
/* Looks for a rack in front of him, and at which side of it he stands. */
int cPlPush::catchCheck()
{
    static const Vec speed = { 0.0f, 0.0f, 300.0f };
    cEm* em = pl;
    Vec pos = em->pos;

    AddSpeed(em, speed);
    target = NULL;
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* rack = EmMgr.fastAt(i);

        if (rack->isAlive()) {
            if (rack->id != 0x55 || rack->field_0x11d == 4 || rack->hp <= 0) {
                continue;
            }
            if (ABSF(pl->pos.y - rack->pos.y) > 500.0f) {
                continue;
            }
            Vec to;
            to.x = rack->pos.x;
            to.y = rack->pos.y + 300.0f;
            to.z = rack->pos.z;
            if (SatMgr.hitCheck(pl->getPartsPtr(0)->world, to, NULL, NULL, 0, 0x800)) {
                continue;
            }
            if (At_em_rect_rect_ck(pl, rack)) {
                target = (cEmRack*)rack;
                break;
            }
        }
    }
    em->pos = pos;
    if (target == NULL) {
        return 0;
    }

    Vec d;
    Vec ang;
    PSVECSubtract(&em->pos, &target->pos, &d);
    ang.x = 0.0f;
    ang.y = -target->ang.y;
    ang.z = 0.0f;
    RotVector(&d, &ang, &d);

    float w = target->atari_info.field_0x10;
    float h = target->atari_info.field_0x14;
    dir = PUSH_DIR_NONE;
    if (d.z < h && d.z > -h) {
        if (d.x > w) {
            dir = PUSH_DIR_3;
        } else if (d.x < -w) {
            dir = PUSH_DIR_1;
        }
    }
    if (d.x < w && d.x > -w) {
        if (d.z > h) {
            dir = PUSH_DIR_0;
        } else if (d.z < -h) {
            dir = PUSH_DIR_2;
        }
    }
    if (dir == PUSH_DIR_NONE || target->field_0xec0 & 0x20) {
        return 0;
    }
    field_0x08 = 0;
    return 1;
}
