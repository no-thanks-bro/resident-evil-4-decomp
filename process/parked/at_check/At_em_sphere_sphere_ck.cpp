/* 91.93% [order], 16 places. Only ONE thing is wrong: in the two `if (sub)` blocks the game has the loaded sub model in $a1 and a copy
   in $a0 (`lw a1; beqz a1; a0 = a1; a2 = a1 + 0x360; vector block with 0xC0(a0); a0 = a0 + 0x320`), ours has it in $a0 and the copy
   in $a1. The order of $a0 / $a1 in the blocks of a and b follows from that: as soon as the `lw` goes to $a1 they are right
   (seen with `a->atari_info.field_0x2c->atari_info.getPos(sub, sub->atari_info.pos)`, 92.6%, which loads the member a second time).
   So the source has two variables for the sub model, one for the arguments, one for the vector function and `this`, which cse, gcse and
   cse2 do not join: the copy must not be a plain one when they run. About 130 forms compiled in all: helpers with every order of
   parameters, by pointer, reference and reference to a pointer; the member read again at each of the five places (32 combinations);
   for / while / do / switch around it; union, struct, volatile, casts over long; info, position and model as locals. `tools/permute.py` (7 minutes) finds only the
   92.6% form above. */
int At_em_sphere_sphere_ck(cModel* a, cModel* b)
{
    Vec pos_a = a->atari_info.pos;
    Vec pos_b = b->atari_info.pos;
    float h = a->atari_info.h + b->atari_info.h;

    if (pos_a.y < pos_b.y - h) {
        return 0;
    }
    if (pos_a.y > pos_b.y + h) {
        return 0;
    }

    Vec d;
    PSVECSubtract(&pos_b, &pos_a, &d);
    d.y = 0.0f;
    float dist = RootSumSquare3(&d);
    float r = a->atari_info.d + b->atari_info.d;
    if (dist < r) {
        if (dist < 0.1f) {
            d.x += 0.1f;
        }
        VECNormalize(&d, &d);
        PSVECScale(&d, &d, r - dist);
        PSVECSubtract(&a->pos, &d, &a->pos);
        a->atari_info.getPos(a, a->atari_info.pos);
        cModel* sub = a->atari_info.sub_model;
        if (sub) {
            PSVECSubtract(&sub->pos, &d, &sub->pos);
            sub->atari_info.getPos(sub, sub->atari_info.pos);
        }
        if (!(b->atari_info.flag & 0x1C)) {
            if (a < b) {
                PSVECScale(&d, &d, 0.3f);
                PSVECAdd(&b->pos, &d, &b->pos);
                b->atari_info.getPos(b, b->atari_info.pos);
                sub = b->atari_info.sub_model;
                if (sub) {
                    PSVECAdd(&sub->pos, &d, &sub->pos);
                    sub->atari_info.getPos(sub, sub->atari_info.pos);
                }
            }
        }
        return 1;
    }
    return 0;
}
