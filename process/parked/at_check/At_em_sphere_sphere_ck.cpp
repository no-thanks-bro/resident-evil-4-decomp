/* 91.93% [order], 16 places, and registers. The game sets $a1 (the model) before $a0 (this) at each getPos and keeps the
   sub model in $a1 with a copy in $a0. 40 more forms compiled, all with exactly the same code: inline helpers for "move and
   getPos" with model, info, position, world position and vector as parameters in 7 orders, by pointer and reference, a second
   local for the model, the sub model read again or in a local, a cast to cEm. Worse: one variable for all models (74%), the
   sum over a local Vec (60%). So it is not the form of these lines: the model argument itself must be computed earlier.
   Next ideas: how the finished users of getPos in at_check order $a0 and $a1; getPos with another declaration (static,
   const, a result); the subtraction as part of the argument. */
int At_em_sphere_sphere_ck(cModel* a, cModel* b)
{
    Vec pos_a = a->atari_info.pos;
    Vec pos_b = b->atari_info.pos;
    float h = a->atari_info.field_0x18 + b->atari_info.field_0x18;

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
    float r = a->atari_info.field_0x14 + b->atari_info.field_0x14;
    if (dist < r) {
        if (dist < 0.1f) {
            d.x += 0.1f;
        }
        VECNormalize(&d, &d);
        PSVECScale(&d, &d, r - dist);
        PSVECSubtract(&a->pos, &d, &a->pos);
        a->atari_info.getPos(a, a->atari_info.pos);
        cModel* sub = a->atari_info.field_0x2c;
        if (sub) {
            PSVECSubtract(&sub->pos, &d, &sub->pos);
            sub->atari_info.getPos(sub, sub->atari_info.pos);
        }
        if (!(b->atari_info.flag & 0x1C)) {
            if (a < b) {
                PSVECScale(&d, &d, 0.3f);
                PSVECAdd(&b->pos, &d, &b->pos);
                b->atari_info.getPos(b, b->atari_info.pos);
                sub = b->atari_info.field_0x2c;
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
