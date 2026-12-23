/* 91.93% [order], 16 places, and registers. The game sets $a1 (the model) before $a0 (this) at each getPos and keeps the
   sub model in $a1 with a copy in $a0. Tried without any change: inline helpers with model, reference, info or position
   parameters, local copies of the pointers, the sub model declared inside the if; reading the member again is worse (87%).
   Next ideas: getPos through another inline member, another order of the position and the getPos lines. */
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
